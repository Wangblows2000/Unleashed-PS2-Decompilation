/* PS2 hardware registers -> native Dreamcast device layer.
 *
 * Game code reaches these entry points for every load/store to a PS2 hardware address that the build tools
 * could resolve statically (tools/mips2c.py constant tracking, tools/gamelink.py literal-address rewrite).
 * Nothing is trapped or interpreted at runtime: the calls are compiled in.
 *
 *  0x1000xxxx  EE timers, VIF/GIF FIFOs and registers, DMAC channels, D_CTRL/D_STAT...: shadow registers.
 *              Starting a channel (CHCR.STR) runs the transfer synchronously through the native consumers
 *              (VIF1 -> dc_vif1_*, GIF -> dc_gif_*), then completes it (STR cleared, D_STAT.CIS set) exactly as
 *              the hardware reports completion to code that polls it.
 *  0x1100xxxx  VU0/VU1 micro and data memory: plain memory (written by VIF UNPACK/MPG or directly).
 *  0x1200xxxx  GS privileged registers (PMODE, DISPFB, CSR, IMR...): shadow; CSR.FIELD follows the DC vblank.
 *
 * VIF streams keep command state across DMA packets (TTE tag VIFcodes, split payloads); see vif_stream().
 * Transfer accounting (bytes / synchronous time per channel) is in dc_ps2hw_report(); docs/DMA.md. */
#include <stdint.h>
void dc_ps2k_dmac_complete(int channel);
#include <stdio.h>
#include <string.h>
#include <arch/timer.h>
#include "dc_gs_pvr.h"
#include "dc_vu1.h"

static uint32_t hw10[0x10000 / 4];                       /* 0x10000000..0x1000FFFF */
uint8_t dc_vumem[0x10000] __attribute__((aligned(16)));  /* 0x11000000..0x1100FFFF */
/* VU0 data memory (EE 0x11004000, 4 KiB) under the name the translated VU0 microcode uses (dc_vu1.c, vu1c --vu0) */
__asm__(".global _dc_vu0_data\n\t.set _dc_vu0_data, _dc_vumem + 0x4000");
static uint64_t gspriv[0x2000 / 8];                      /* 0x12000000..0x12001FFF */
static uint64_t timer_t0[4];                             /* per-timer count origin (ns) */

#define R10(a) hw10[((a) & 0xFFFF) >> 2]

/* ---------------- statistics ---------------- */
static struct {
    unsigned kicks[10], tags, tag_id[8], vif[0x80], vif_bytes_unpack, mpg_bytes, direct_qw, gif_tags, gif_mode[4],
             gif_qw, prim[8], regs[0x64], image_qw, bad, split[2], staged_words;
    uint32_t bytes[10];       /* bytes moved per channel (tag data, not the tags) */
    uint64_t ns[10];          /* SH-4 time inside the channel's synchronous transfer (consumers included) */
} st;

void dc_ps2hw_report(void) {
    printf("HW: kicks vif0 %u vif1 %u gif %u | dmatags %u (cnt %u next %u ref %u call %u ret %u end %u) | vif unpack %u "
           "(%u B) mscal %u mscnt %u mpg %u (%u B) direct %u (%u qw) | split vif0 %u vif1 %u (%u words staged) | bad %u\n",
           st.kicks[0], st.kicks[1], st.kicks[2], st.tags, st.tag_id[1], st.tag_id[2], st.tag_id[3] + st.tag_id[4], st.tag_id[5],
           st.tag_id[6], st.tag_id[7], st.vif[0x60], st.vif_bytes_unpack, st.vif[0x14] + st.vif[0x15], st.vif[0x17],
           st.vif[0x4A], st.mpg_bytes, st.vif[0x50] + st.vif[0x51], st.direct_qw, st.split[0], st.split[1], st.staged_words, st.bad);
    printf("HW: dma bytes vif0 %lu vif1 %lu gif %lu | sync time us vif0 %lu vif1 %lu gif %lu\n",
           (unsigned long)st.bytes[0], (unsigned long)st.bytes[1], (unsigned long)st.bytes[2],
           (unsigned long)(st.ns[0] / 1000), (unsigned long)(st.ns[1] / 1000), (unsigned long)(st.ns[2] / 1000));
    { extern volatile uint32_t dc_hwtrap_count; printf("HW: trapped pointer accesses %u\n", (unsigned)dc_hwtrap_count); }
    dc_gs_pvr_report();
}
/* First kicks, then at most every DC_PS2HW_REPORT_MS: a report is ~600 bytes of polled serial output (tens of ms on
 * a 115200-baud console), so a per-N-kicks report scaled its cost with the frame rate (docs/DMA.md). */
#ifndef DC_PS2HW_REPORT_MS
#define DC_PS2HW_REPORT_MS 10000u
#endif
static void maybe_report(void) {
    static uint64_t last_ms;
    unsigned k = st.kicks[0] + st.kicks[1] + st.kicks[2];
    uint64_t now = timer_ms_gettime64();
    if (k <= 4 || now - last_ms >= DC_PS2HW_REPORT_MS) { last_ms = now; dc_ps2hw_report(); }
}

/* ---------------- GIF (PATH1/2/3 packets) ---------------- */
/* Parsing and rendering live in dc_gs_pvr.c (GS -> PowerVR2); any path (DMA ch1 DIRECT, ch2, GIF FIFO, VU1 XGKICK) calls this. */
void dc_gif_stream(const uint64_t *p, uint32_t qwc) { dc_gs_gif_stream(p, qwc); }   /* also VU1 XGKICK (dc_vu1.c) */

/* ---------------- VIF0 / VIF1 streams ---------------- */
/* The VIF sees one continuous word stream per channel; DMA packets (and FIFO qwords) are pieces of it. A VIFcode's
 * data may therefore continue in the next packet: with CHCR.TTE the tag's upper 64 bits carry VIFcodes (typically
 * STCYCL + UNPACK/DIRECT) whose data is the tag's packet (ref addr / cnt payload), and large UNPACK/MPG payloads may be
 * split across tags. State is kept per VIF:
 *  - DIRECT/DIRECTHL (VIF1): the remaining qword count is forwarded to the GIF packet by packet (dc_gs_gif_stream is
 *    itself stateful), no copy;
 *  - UNPACK/MPG/STMASK/STROW/STCOL: the consumer (dc_vu1.c) needs the whole payload at once; it gets a pointer into
 *    the packet when the payload is contiguous (normal case, no copy) and a staging copy only when it is split. */
typedef int (*vif_handler_t)(uint32_t code, const uint32_t *data, uint32_t avail);
typedef struct {
    uint32_t code, need, got;        /* pending command: data words needed / collected in buf */
    uint32_t direct;                 /* VIF1 DIRECT qwords still owed to the GIF */
    uint32_t cl, wl;                 /* STCYCL (snooped: UNPACK source length in fill mode) */
    uint32_t buf[1024] __attribute__((aligned(16)));   /* largest payload: UNPACK 256 x V4-32 = 1024 words */
} vif_state_t;
static vif_state_t vifs[2] = { { .cl = 1, .wl = 1 }, { .cl = 1, .wl = 1 } };

extern int dc_vu0_vifcode(uint32_t code, const uint32_t *data, uint32_t avail);
static int vu1_vifcode(uint32_t code, const uint32_t *data, uint32_t avail) {
    static int vu1_ready;
    if (!vu1_ready) { dc_vu1_init(); vu1_ready = 1; }
    return dc_vu1_vifcode(code, data, avail);
}

/* Data words that follow a VIFcode (DIRECT excluded: streamed). Same lengths as dc_vu1.c consumes. */
static uint32_t vif_payload_words(const vif_state_t *s, uint32_t code) {
    uint32_t cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF;
    if (cmd >= 0x60) {
        uint32_t vl = cmd & 3, vn = (cmd >> 2) & 3, n = num ? num : 256, cl = s->cl, wl = s->wl ? s->wl : 1;
        uint32_t bits = vl == 3 ? 16 : (32u >> vl) * (vn + 1), reads = n;
        if (cl < wl) reads = (n / wl) * cl + ((n % wl) < cl ? (n % wl) : cl);
        return (reads * bits + 31) / 32;
    }
    switch (cmd) {
    case 0x20: return 1;                                   /* STMASK */
    case 0x30: case 0x31: return 4;                        /* STROW, STCOL */
    case 0x4A: return (num ? num : 256) * 2;               /* MPG */
    default: return 0;
    }
}

static void vif_dispatch(int unit, uint32_t code, const uint32_t *data, uint32_t words) {
    uint32_t cmd = (code >> 24) & 0x7F;
    int n = unit ? vu1_vifcode(code, data, words) : dc_vu0_vifcode(code, data, words);
    if (n < 0 && cmd != 0x00) {                            /* not a VIF code (NOP is valid) */
        st.bad++;
        if (st.bad <= 8) printf("VIF%d: unhandled code %08lx\n", unit, (unsigned long)code);
    }
    if (cmd == 0x4A) st.mpg_bytes += words * 4;
    else if (cmd >= 0x60) st.vif_bytes_unpack += words * 4;
}

static void vif_stream(int unit, const uint32_t *w, uint32_t nwords) {
    vif_state_t *s = &vifs[unit];
    while (nwords) {
        if (s->direct) {                                   /* DIRECT payload: whole qwords to the GIF */
            uint32_t q = nwords / 4;
            if (!q) { st.bad++; return; }                  /* partial qword (malformed stream) */
            if (q > s->direct) q = s->direct;
            st.direct_qw += q; dc_gif_stream((const uint64_t *)w, q);
            s->direct -= q; w += q * 4; nwords -= q * 4;
            continue;
        }
        if (s->need && !s->got && nwords >= s->need) {     /* whole payload in this packet (TTE tag code): in place */
            uint32_t n = s->need; s->need = 0;
            vif_dispatch(unit, s->code, w, n); w += n; nwords -= n;
            continue;
        }
        if (s->need) {                                     /* payload split across packets: collect */
            uint32_t take = s->need - s->got;
            if (take > nwords) take = nwords;
            memcpy(s->buf + s->got, w, take * 4);
            st.staged_words += take;
            s->got += take; w += take; nwords -= take;
            if (s->got == s->need) { s->need = 0; vif_dispatch(unit, s->code, s->buf, s->got); }
            continue;
        }
        uint32_t code = *w++, cmd = (code >> 24) & 0x7F, imm = code & 0xFFFF; nwords--;
        st.vif[cmd >= 0x60 ? 0x60 : cmd]++;
        if (cmd == 0x01) { s->cl = imm & 0xFF; s->wl = (imm >> 8) & 0xFF; }
        if (unit == 1 && (cmd == 0x50 || cmd == 0x51)) {   /* DIRECT/DIRECTHL: imm qwords, qword-aligned data */
            s->direct = imm ? imm : 65536;
            while (((uintptr_t)w & 15) && nwords) { w++; nwords--; }
            continue;
        }
        uint32_t dw = vif_payload_words(s, code);
        if (dw <= nwords) { vif_dispatch(unit, code, w, dw); w += dw; nwords -= dw; continue; }
        s->code = code; s->need = dw; s->got = nwords;     /* continues in the next packet */
        memcpy(s->buf, w, nwords * 4);
        st.split[unit]++; st.staged_words += nwords;   /* staged only if the payload really is split (above) */
        return;
    }
}

/* ---------------- DMAC source-chain walker ---------------- */
/* DMA addresses are EE physical: bit 31 selects scratchpad (mapped at 0x70000000 by dc_psmem); otherwise the
 * low 28 bits are the RAM address, which equals the PS2 virtual address mapped by dc_psmem (window + heap).
 * The walker is zero-copy: consumers read the packets in place through the dc_psmem mapping. */
static const void *dma_ptr(uint32_t addr) {
    if (addr & 0x80000000u) return (const void *)(uintptr_t)(0x70000000u | (addr & 0x3FF0u));
    return (const void *)(uintptr_t)(addr & 0x0FFFFFF0u);
}
static void dma_data(int ch, uint32_t addr, uint32_t qwc) {
    if (!qwc) return;
    const void *p = dma_ptr(addr);
    st.bytes[ch] += qwc * 16;
    if (ch == 2) dc_gif_stream((const uint64_t *)p, qwc);
    else vif_stream(ch, (const uint32_t *)p, qwc * 4);
}
static void dma_run(int ch) {
    uint32_t base = 0x10008000u + ch * 0x1000u;
    uint32_t chcr = R10(base), mod = (chcr >> 2) & 3, tte = (chcr >> 6) & 1;
    st.kicks[ch]++;
    maybe_report();
    uint64_t t0 = timer_ns_gettime64();
    if (mod == 0) { dma_data(ch, R10(base + 0x10), R10(base + 0x20) & 0xFFFF); R10(base + 0x20) = 0; goto out; }
    uint32_t tadr = R10(base + 0x30), asr[2] = { 0, 0 }, asp = (chcr >> 4) & 3;
    for (int guard = 0; guard < 65536; guard++) {
        const uint32_t *tag = (const uint32_t *)dma_ptr(tadr);
        uint32_t qwc = tag[0] & 0xFFFF, id = (tag[0] >> 28) & 7, irq = tag[0] >> 31, addr = tag[1];
        st.tags++; st.tag_id[id]++;
        if (ch < 2 && tte) vif_stream(ch, tag + 2, 2);   /* VIF receives the tag's upper 64 bits as VIFcodes */
        uint32_t next = tadr + 16;
        switch (id) {
        case 0: dma_data(ch, addr, qwc); goto done;                                  /* refe */
        case 1: dma_data(ch, next, qwc); tadr = next + qwc * 16; break;              /* cnt */
        case 2: dma_data(ch, next, qwc); tadr = addr; break;                         /* next */
        case 3: case 4: dma_data(ch, addr, qwc); tadr = next; break;                 /* ref / refs */
        case 5: dma_data(ch, next, qwc); if (asp < 2) asr[asp++] = next + qwc * 16; tadr = addr; break;   /* call */
        case 6: dma_data(ch, next, qwc); if (!asp) goto done; tadr = asr[--asp]; break;                  /* ret */
        default: dma_data(ch, next, qwc); goto done;                                 /* end */
        }
        if (irq && (chcr & 0x80)) goto done;   /* TIE: stop on tag IRQ */
    }
    st.bad++;
done:
    R10(base + 0x30) = tadr;
out:
    st.ns[ch] += timer_ns_gettime64() - t0;
}

/* ---------------- register access ---------------- */
static uint32_t ps2_timer_count(int t) {
    uint32_t mode = R10(0x10000010u + t * 0x800);
    static const uint32_t div[4] = { 1, 16, 256, 9370 };   /* bus clock / 16 / 256 / ~hblank (NTSC 15.734 kHz) */
    uint64_t ticks = (timer_ns_gettime64() - timer_t0[t]) * 147456ull / 1000000ull / div[mode & 3];
    return (uint32_t)ticks & 0xFFFF;
}
uint32_t dc_hw_r32(uint32_t a) {
    if (a >= 0x11000000u && a < 0x11010000u) return *(uint32_t *)(dc_vumem + (a & 0xFFFF));
    if (a >= 0x12000000u && a < 0x12002000u) {
        uint64_t v = gspriv[(a & 0x1FFF) >> 3];
        if (a == 0x12001000u) {   /* CSR: FINISH set (drawing is synchronous), FIELD from the DC vblank count */
            extern uint32_t dc_vblank_count(void);
            v |= 2u; v = (v & ~(1u << 13)) | ((dc_vblank_count() & 1u) << 13);
        }
        return (uint32_t)(v >> ((a & 4) * 8));
    }
    if (a < 0x10000000u || a >= 0x10010000u) { st.bad++; return 0; }
    if ((a & 0xF7FF) == 0x0000 && (a & 0xFFFF) < 0x2000) return ps2_timer_count((a >> 11) & 3);   /* Tn_COUNT */
    if ((a & 0xFFFF) == 0xF000) { extern uint32_t dc_ps2k_istat_read(void); return dc_ps2k_istat_read(); }   /* I_STAT */
    return R10(a);
}
void dc_hw_w32(uint32_t a, uint64_t v64) {
    uint32_t v = (uint32_t)v64;
    if (a >= 0x11000000u && a < 0x11010000u) { *(uint32_t *)(dc_vumem + (a & 0xFFFF)) = v; return; }
    if (a >= 0x12000000u && a < 0x12002000u) {
        uint64_t *g = &gspriv[(a & 0x1FFF) >> 3]; int sh = (a & 4) * 8;
        if (a == 0x12001000u) { *g &= ~((uint64_t)(v & 0x1F)); *g = (*g & ~0xFFFFFFE0ull) | (v & 0xFFFFFFE0u & ~0x200u); return; }
        *g = (*g & ~(0xFFFFFFFFull << sh)) | ((uint64_t)v << sh);
        dc_gs_pvr_priv_write(a, gspriv); return;   /* DISPFB/DISPLAY: flip + display geometry */
    }
    if (a < 0x10000000u || a >= 0x10010000u) { st.bad++; return; }
    uint32_t o = a & 0xFFFF;
    if (o == 0xF000) { extern void dc_ps2k_istat_write(uint32_t); dc_ps2k_istat_write(v); return; }   /* I_STAT: W1C */
    if (o == 0xE010) { uint32_t s = R10(a); R10(a) = (s & ~(v & 0xFFFF)) ^ (v & 0xFFFF0000u); return; }   /* D_STAT */
    if (o < 0x2000 && (o & 0x7FF) == 0x10) timer_t0[o >> 11] = timer_ns_gettime64();                   /* Tn_MODE */
    if (o < 0x2000 && (o & 0x7FF) == 0x00) timer_t0[o >> 11] = timer_ns_gettime64() - (uint64_t)v * 1000000ull / 147456ull;
    R10(a) = v;
    if ((o == 0x8000 || o == 0x9000 || o == 0xA000) && (v & 0x100)) {   /* VIF0 / VIF1 / GIF channel start */
        int ch = (o >> 12) - 8;
        dma_run(ch);
        R10(a) &= ~0x100u;               /* transfer complete */
        R10(0x1000E010u) |= 1u << ch;    /* D_STAT.CIS */
        dc_ps2k_dmac_complete(ch);       /* DMAC channel-end interrupt -> AddDmacHandler handlers (dc_ps2k_intc.c) */
    }
}
uint32_t dc_hw_r8(uint32_t a)  { return (dc_hw_r32(a & ~3u) >> ((a & 3) * 8)) & 0xFF; }
uint32_t dc_hw_r16(uint32_t a) { return (dc_hw_r32(a & ~3u) >> ((a & 2) * 8)) & 0xFFFF; }
uint64_t dc_hw_r64(uint32_t a) { return dc_hw_r32(a) | ((uint64_t)dc_hw_r32(a + 4) << 32); }
uint64_t dc_hw_r128(uint32_t a, uint64_t *hi) { *hi = dc_hw_r64(a + 8); return dc_hw_r64(a); }
void dc_hw_w8(uint32_t a, uint64_t v)  { uint32_t s = (a & 3) * 8, o = dc_hw_r32(a & ~3u); dc_hw_w32(a & ~3u, (o & ~(0xFFu << s)) | ((uint32_t)(v & 0xFF) << s)); }
void dc_hw_w16(uint32_t a, uint64_t v) { uint32_t s = (a & 2) * 8, o = dc_hw_r32(a & ~3u); dc_hw_w32(a & ~3u, (o & ~(0xFFFFu << s)) | ((uint32_t)(v & 0xFFFF) << s)); }
void dc_hw_w64(uint32_t a, uint64_t v) {
    if (a == 0x10006000u || a == 0x10005000u) { uint64_t q[2] = { v, 0 }; (void)q; st.bad++; return; }   /* FIFO via 64-bit: unexpected */
    dc_hw_w32(a, v); dc_hw_w32(a + 4, v >> 32);
}
void dc_hw_w128(uint32_t a, uint64_t lo, uint64_t hi) {
    if (a == 0x10006000u) { uint64_t q[2] = { lo, hi }; dc_gif_stream(q, 1); return; }        /* GIF FIFO (PATH3 by CPU) */
    if (a == 0x10005000u || a == 0x10004000u) {                                                /* VIF1 / VIF0 FIFO */
        uint32_t q[4] __attribute__((aligned(16))) = { (uint32_t)lo, (uint32_t)(lo >> 32), (uint32_t)hi, (uint32_t)(hi >> 32) };
        vif_stream(a == 0x10005000u, q, 4); return;
    }
    dc_hw_w64(a, lo); dc_hw_w64(a + 8, hi);
}

/* EE COP0 condition (bc0f/bc0t, e.g. the DMA wait loop func_00551A10): CPCOND0 = 1 when every channel selected
 * in D_PCR.CPC (bits 0-9) has its D_STAT.CIS bit set. DMA here completes synchronously and sets CIS (dc_hw_w32). */
int ps2_cpcond0(void) {
    uint32_t pcr = R10(0x1000E020u) & 0x3FFu, cis = R10(0x1000E010u) & 0x3FFu;
    return (pcr & ~cis) == 0;
}
