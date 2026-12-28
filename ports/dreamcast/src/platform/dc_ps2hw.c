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
 *  0x1100xxxx  VU0/VU1 micro and data memory: dc_vu1.c's memories through dc_vu_ee_ptr (dc_vumem.h): VU1 data is
 *              dc_vu1.mem, VU0 data is dc_vu0_data, so EE stores are seen by the next VU program; holes count as bad.
 *  0x1200xxxx  GS privileged registers (PMODE, DISPFB, CSR, IMR...): shadow; CSR.FIELD follows the DC vblank.
 *
 * VIF streams keep command state across DMA packets (TTE tag VIFcodes, split payloads); see vif_stream().
 * Transfer accounting (bytes / synchronous time per channel) is in dc_ps2hw_report(); docs/DMA.md. */
#include <stdint.h>
void dc_ps2k_dmac_complete(int channel);
void dc_ps2k_dmac_unmask(void);
#include <stdio.h>
#include <string.h>
#include <arch/timer.h>
#include "dc_strip.h"
#include "../pvr/dc_stats.h"   /* DC_STAT: report-only counters (compiled out with DC_NOSTATS, the dist profile) */
#include "dc_gs_pvr.h"
#include "dc_vu1.h"
#include "dc_vumem.h"
#include "dc_nnmesh.h"
#include "dc_quad.h"
#include "dc_gspacket.h"

/* EE register page 0x10000000..0x1000FFFF. Only the 256-byte blocks that hold registers are backed (EE register map:
 * timers 0x0000/0x0800/0x1000/0x1800, IPU 0x2000, GIF 0x3000, VIF0 0x3800-0x39FF, VIF1 0x3C00-0x3DFF, FIFOs
 * 0x4000-0x7000, DMAC channels 0x8000-0xD400, DMAC control 0xE000, INTC 0xF000, SIO 0xF100, SBUS 0xF200, MCH 0xF400,
 * D_ENABLER/W 0xF500): 30 x 256 B instead of a flat 64 KiB shadow (bss_trim, docs/MEMORY_FIT.md section 10).
 * blk10[offset >> 8] = backing block + 1; 0 = reserved range -> a small overflow table (each new address logged). */
#define NBLK10 30
static uint32_t hw10[NBLK10 * 64];
static const uint8_t blk10[256] = {
    [0x00] = 1, [0x08] = 2, [0x10] = 3, [0x18] = 4, [0x20] = 5, [0x30] = 6, [0x38] = 7, [0x39] = 8, [0x3C] = 9,
    [0x3D] = 10, [0x40] = 11, [0x50] = 12, [0x60] = 13, [0x70] = 14, [0x80] = 15, [0x90] = 16, [0xA0] = 17,
    [0xB0] = 18, [0xB4] = 19, [0xC0] = 20, [0xC4] = 21, [0xC8] = 22, [0xD0] = 23, [0xD4] = 24, [0xE0] = 25,
    [0xF0] = 26, [0xF1] = 27, [0xF2] = 28, [0xF4] = 29, [0xF5] = 30,
};
#define NX10 32
static struct { uint32_t o, v; } hw10x[NX10];
static unsigned hw10x_n;
static uint32_t *r10_other(uint32_t o) {
    for (unsigned i = 0; i < hw10x_n; i++) if (hw10x[i].o == o) return &hw10x[i].v;
    if (hw10x_n < NX10) {
        printf("ps2hw: EE register %08lx is in a reserved range (shadow slot %u)\n", 0x10000000ul | o, hw10x_n);
        hw10x[hw10x_n].o = o; hw10x[hw10x_n].v = 0;
        return &hw10x[hw10x_n++].v;
    }
    static int told;
    if (!told) { told = 1; printf("ps2hw: reserved EE register shadow full (%08lx shares the last slot)\n", 0x10000000ul | o); }
    return &hw10x[NX10 - 1].v;
}
static inline uint32_t *r10p(uint32_t a) {
    uint32_t o = a & 0xFFFCu, b = blk10[o >> 8];
    return b ? &hw10[(b - 1) * 64 + ((o & 0xFFu) >> 2)] : r10_other(o);
}
/* GS privileged registers 0x12000000..0x12001FFF: two backed 256-byte blocks, PMODE..BGCOLOR (0x0000-0x00E0) at
 * gspriv[0..31] (the natural index: dc_gs_pvr_priv_write reads DISPFB/DISPLAY as gspriv[off >> 3]) and CSR..SIGLBLID
 * (0x1000-0x1080) at gspriv[32..63]; reserved addresses -> overflow table (logged). Was a flat 8 KiB array. */
static uint64_t gspriv[64];
#define NXGS 8
static struct { uint32_t o; uint64_t v; } gsx[NXGS];
static unsigned gsx_n;
static uint64_t *gs_reg(uint32_t a) {
    uint32_t o = a & 0x1FF8u;
    if (o < 0x100u) return &gspriv[o >> 3];
    if (o - 0x1000u < 0x100u) return &gspriv[32 + ((o - 0x1000u) >> 3)];
    for (unsigned i = 0; i < gsx_n; i++) if (gsx[i].o == o) return &gsx[i].v;
    if (gsx_n < NXGS) {
        printf("ps2hw: GS privileged register %08lx is in a reserved range (shadow slot %u)\n", 0x12000000ul | o, gsx_n);
        gsx[gsx_n].o = o; gsx[gsx_n].v = 0;
        return &gsx[gsx_n++].v;
    }
    return &gsx[NXGS - 1].v;
}
static uint64_t timer_t0[4];                             /* per-timer count origin (ns) */

#define R10(a) (*r10p(a))

/* ---------------- statistics ---------------- */
static struct {
    unsigned kicks[10], tags, tag_id[8], vif[0x80], vif_bytes_unpack, mpg_bytes, direct_qw, gif_tags, gif_mode[4],
             gif_qw, prim[8], regs[0x64], image_qw, bad, split[2], staged_words;
    uint32_t bytes[10];       /* bytes moved per channel (tag data, not the tags) */
} st;

void dc_ps2hw_report(void) {
    printf("HW: kicks vif0 %u vif1 %u gif %u | dmatags %u (cnt %u next %u ref %u call %u ret %u end %u) | vif unpack %u "
           "(%u B) mscal %u mscnt %u mpg %u (%u B) direct %u (%u qw) | split vif0 %u vif1 %u (%u words staged) | bad %u\n",
           st.kicks[0], st.kicks[1], st.kicks[2], st.tags, st.tag_id[1], st.tag_id[2], st.tag_id[3] + st.tag_id[4], st.tag_id[5],
           st.tag_id[6], st.tag_id[7], st.vif[0x60], st.vif_bytes_unpack, st.vif[0x14] + st.vif[0x15], st.vif[0x17],
           st.vif[0x4A], st.mpg_bytes, st.vif[0x50] + st.vif[0x51], st.direct_qw, st.split[0], st.split[1], st.staged_words, st.bad);
    printf("HW: dma bytes vif0 %lu vif1 %lu gif %lu\n",
           (unsigned long)st.bytes[0], (unsigned long)st.bytes[1], (unsigned long)st.bytes[2]);
    { extern volatile uint32_t dc_hwtrap_count; printf("HW: trapped pointer accesses %u\n", (unsigned)dc_hwtrap_count); }
    dc_gs_pvr_report();
    dc_vu1_report();
    if (dc_nnmesh_report) dc_nnmesh_report();   /* "nnmesh:" native mesh packet counters */
    if (dc_strip_report) dc_strip_report();     /* "strips:" the ones sent straight to TA entries */
}
/* First kicks, then at most every DC_PS2HW_REPORT_MS: a report is ~600 bytes of polled serial output (tens of ms on
 * a 115200-baud console), so a per-N-kicks report scaled its cost with the frame rate (docs/DMA.md). The clock is read
 * every 32nd kick only (a DMA kick per GIF / VIF packet: the loading screen and gameplay make hundreds per frame), and
 * the per-kick transfer timing (two more clock reads, "sync time us") is gone. */
#ifndef DC_PS2HW_REPORT_MS
#define DC_PS2HW_REPORT_MS 10000u
#endif
#ifndef DC_NOSTATS
static void maybe_report(void) {
    static uint64_t last_ms;
    unsigned k = st.kicks[0] + st.kicks[1] + st.kicks[2];
    if (k > 4 && (k & 31)) return;
    uint64_t now = timer_ms_gettime64();
    if (k <= 4 || now - last_ms >= DC_PS2HW_REPORT_MS) { last_ms = now; dc_ps2hw_report(); }
}
#endif

/* ---------------- GIF (PATH1/2/3 packets) ---------------- */
/* Parsing and rendering live in src/pvr/gs_pvr.c (GS -> PowerVR2); any path (DMA ch1 DIRECT, ch2, GIF FIFO, VU1 XGKICK) calls this. */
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
static int vu1_ready;
static int vu1_vifcode(uint32_t code, const uint32_t *data, uint32_t avail) {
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

/* ran: dc_vu1_vif1_run already took w's complete codes and stopped at w[0] (vif1_packet): the first pass does not call it
 * again (a second call would take nothing) */
static void vif_stream(int unit, const uint32_t *w, uint32_t nwords, int ran) {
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
        if (unit == 1 && !ran) {                           /* complete VIF1 codes in one call (dc_vu1.c); the code it
                                                            * stops at (DIRECT*, split payload, unhandled) goes below */
            if (!vu1_ready) { dc_vu1_init(); vu1_ready = 1; }
            uint32_t k = (dc_nnmesh_is(w, nwords) ? dc_nnmesh_run : dc_vu1_vif1_run)(w, nwords, st.vif, &st.vif_bytes_unpack, &st.mpg_bytes, &s->cl, &s->wl);
            w += k; nwords -= k;
            if (!nwords) break;
        }
        ran = 0;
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
static __attribute__((noinline)) const void *dma_ptr(uint32_t addr) {
    if (addr & 0x80000000u) return (const void *)(uintptr_t)(0x70000000u | (addr & 0x3FF0u));
    return (const void *)(uintptr_t)(addr & 0x0FFFFFF0u);
}
/* the same for dma_chain1's per-tag path: the scratchpad case out of the way */
static inline __attribute__((always_inline)) const void *dma_ptr_v(uint32_t addr) {
    if (__builtin_expect((int32_t)addr < 0, 0)) return dma_ptr(addr);
    return (const void *)(uintptr_t)(addr & 0x0FFFFFF0u);
}
/* A VIF1 DMA packet: in the normal state (no DIRECT data owed, no payload pending, VU1 set up) its complete codes go
 * straight to dc_vu1_vif1_run and only the code it stops at (DIRECT*, split payload, unhandled) to vif_stream, which
 * does the same in that state (integration19: the game's ~2,200 VIF1 packets per frame paid dma_data + vif_stream
 * frames around every run, 1.8 ms/f in g75 DR) */
static inline __attribute__((always_inline)) void vif1_packet(const uint32_t *w, uint32_t nwords) {
    vif_state_t *s = &vifs[1];
    if (__builtin_expect(!(s->direct | s->need) && vu1_ready, 1)) {
        /* a native mesh packet (dc_nnmesh.h) runs from its batch table: the same arguments and result as the codes */
        const uint32_t k = dc_nnmesh_is(w, nwords) ? dc_nnmesh_run(w, nwords, st.vif, &st.vif_bytes_unpack, &st.mpg_bytes, &s->cl, &s->wl)
                                                   : dc_vu1_vif1_run(w, nwords, st.vif, &st.vif_bytes_unpack, &st.mpg_bytes, &s->cl, &s->wl);
        if (k < nwords) vif_stream(1, w + k, nwords - k, 1);
        return;
    }
    vif_stream(1, w, nwords, 0);
}
/* VIF1 codes whose only effect here is their count (dc_vu1.c: NOP in dc_vu1_vif1_run; MSKPATH3, MARK, FLUSHE, FLUSH,
 * FLUSHA in vif_cmd, synchronous model): bit cmd, cmd < 32 */
#define VIF1_COUNT_ONLY ((1u << 0x00) | (1u << 0x06) | (1u << 0x07) | (1u << 0x10) | (1u << 0x11) | (1u << 0x13))
static inline __attribute__((always_inline)) int vif1_count_only(uint32_t cmd) { return cmd < 32 && ((VIF1_COUNT_ONLY >> cmd) & 1); }
/* A TTE tag's two VIFcodes (tag + 2, the 16-byte aligned tag's upper 64 bits) in the normal state: count-only codes and
 * DIRECT / DIRECTHL in place, exactly as dc_vu1_vif1_run + vif_stream take them (DIRECT: the qwords owed are the tag's
 * packet, nothing to align at tag + 4); any other second code through vif1_packet alone (the first changed nothing it
 * reads). The game's DMA chains are ~3,400 tags per frame (g132 DR), 63 % ref tags with NOP + DIRECT: each paid a
 * dc_vu1_vif1_run call for its NOP and a vif_stream call for its DIRECT, then a vif_stream call for the payload. */
static inline __attribute__((always_inline)) void vif1_tag(const uint32_t *tag) {
    vif_state_t *s = &vifs[1];
    const uint32_t c1 = tag[3], m0 = (tag[2] >> 24) & 0x7F, m1 = (c1 >> 24) & 0x7F;
    if (__builtin_expect(!(s->direct | s->need) && vu1_ready && vif1_count_only(m0), 1)) {
        DC_STAT(st.vif[m0]++);
        if (vif1_count_only(m1)) { DC_STAT(st.vif[m1]++); return; }
        if ((m1 & 0x7E) == 0x50) { DC_STAT(st.vif[m1]++); s->direct = (c1 & 0xFFFF) ? (c1 & 0xFFFF) : 65536; return; }
        vif1_packet(tag + 3, 1);
        return;
    }
    vif1_packet(tag + 2, 2);
}
/* A VIF1 DMA packet of qwc > 0 qwords: DIRECT qwords still owed go to the GIF in place (vif_stream's first case, without
 * its call), the rest as vif1_packet */
static inline __attribute__((always_inline)) void vif1_data(const uint32_t *w, uint32_t qwc) {
    vif_state_t *s = &vifs[1];
    const uint32_t d = s->direct;
    if (d) {
        const uint32_t q = qwc < d ? qwc : d;
        DC_STAT(st.direct_qw += q); dc_gs_gif_stream((const uint64_t *)w, q);
        s->direct = d - q;
        if (q == qwc) return;
        w += 4 * q; qwc -= q;
    }
    if (qwc && !s->need && w[0] == DC_QUADS) {   /* (not the data of an unfinished UNPACK) */
        dc_vu1_packet(w, qwc, &s->cl, &s->wl); return; }
    vif1_packet(w, qwc * 4);
}
static inline __attribute__((always_inline)) void dma_data(int ch, uint32_t addr, uint32_t qwc) {
    if (!qwc) return;
    const void *p = dma_ptr(addr);
    DC_STAT(st.bytes[ch] += qwc * 16);
    if (ch == 2) dc_gs_gif_stream((const uint64_t *)p, qwc);
    else if (ch == 1) vif1_data((const uint32_t *)p, qwc);
    else vif_stream(0, (const uint32_t *)p, qwc * 4, 0);
}
/* Generic source-chain walk: VIF0, GIF and VIF1 chains without TTE (normal mode: one packet). VIF1 TTE chains (the
 * game's) take dma_chain1 below. */
static inline __attribute__((always_inline)) void dma_chain(const int ch) {
    uint32_t base = 0x10008000u + ch * 0x1000u;
    uint32_t chcr = R10(base), mod = (chcr >> 2) & 3, tte = (chcr >> 6) & 1;
    DC_STAT(st.kicks[ch]++; maybe_report());   /* dist builds: no HW report (it was ~600 bytes of serial every 10 s) */
    if (mod == 0) { dma_data(ch, R10(base + 0x10), R10(base + 0x20) & 0xFFFF); R10(base + 0x20) = 0; return; }
    uint32_t tadr = R10(base + 0x30), asr[2] = { 0, 0 }, asp = (chcr >> 4) & 3;
    for (int guard = 0; guard < 65536; guard++) {
        const uint32_t *tag = (const uint32_t *)dma_ptr(tadr);
        uint32_t qwc = tag[0] & 0xFFFF, id = (tag[0] >> 28) & 7, irq = tag[0] >> 31, addr = tag[1];
        DC_STAT(st.tags++; st.tag_id[id]++);
        uint32_t next = tadr + 16;
        if (ch == 0 && tte) vif_stream(0, tag + 2, 2, 0);    /* VIF receives the tag's upper 64 bits as VIFcodes */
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
}
/* VIF1 chain with TTE: the call / ret stack and the stop flag of the walk */
typedef struct { uint32_t asr[2], asp, done; } dma_cs_t;
#define GS_REC_CODE 0x08u          /* second VIFcode of a register record, 0x08-0x0A: dc_gspacket.c gp_regs */
void gs_pvr_regs(uint32_t lo, uint32_t rec);
void gs_pvr_reg(uint32_t lo, uint32_t hi, uint32_t r);
void gs_pvr_kept(uint32_t sum, uint32_t which);
static inline __attribute__((always_inline)) void gs_rec(uint32_t t0, uint32_t v, uint32_t c1) {
#ifndef DC_NOSTATS
    if (c1 >> 24 == 0x0A) { gs_pvr_kept(v, c1 & 0xFFFFFF); return; }
#endif
    if (c1 >> 24 == GS_REC_CODE) gs_pvr_regs(v, c1);
    else gs_pvr_reg(v, t0 << 24 | (c1 & 0xFFFFFF), t0 >> 8 & 0xFF);
}
static inline __attribute__((always_inline)) void vu_call(uint32_t c1) {   /* GP_CALL_CODE */
    DC_STAT(if (c1 & 1) st.vif[0x20]++; else { st.vif[3]++; st.vif[2]++; st.vif[0x14]++; });
    dc_vu1_call(c1 & 1);
}
static __attribute__((noinline)) void vu_const_codes(uint32_t c1, const uint32_t *w) {   /* the codes it stands for, then its data */
    const uint32_t h[4] __attribute__((aligned(16))) = { 0x01000404u, 0, 0, 0x6C000000u | (c1 & 0xFF03FFu) };
    vif_stream(1, h, 4, 0);
    vif_stream(1, w, (c1 >> 16 & 0xFF) * 4, 0);
}
static inline __attribute__((always_inline)) void vu_const(uint32_t c1, const uint32_t *w) {   /* GP_CONST_CODE */
    vif_state_t *s = &vifs[1];
    DC_STAT(st.vif[1]++; st.vif[0x60]++; st.vif_bytes_unpack += (c1 >> 16 & 0xFF) * 16);
    if (__builtin_expect(!dc_vu1_const(c1, w, &s->cl, &s->wl), 0)) vu_const_codes(c1, w);
}
static void tex_list(const uint32_t *pic, uint32_t n);
/* One tag of a VIF1 TTE chain outside dma_chain1's fast case: its two VIFcodes (vif1_tag), its data and the next tag
 * address, as the generic walk takes the tag; cs->done where that walk stops (refe, ret on an empty stack, end; tadr
 * then stays at the tag). Out of line: the fast loop keeps a small frame. */
static __attribute__((noinline)) uint32_t tag1_slow(const uint32_t *tag, uint32_t tadr, dma_cs_t *cs) {
    const uint32_t qwc = tag[0] & 0xFFFF, id = (tag[0] >> 28) & 7, addr = tag[1], next = tadr + 16;
    if ((tag[3] >> 24) - GS_REC_CODE < 3 && id == 3) {   /* a register record behind a first code that does something: that code, then the record */
        const uint32_t t[4] = { tag[0], tag[1], tag[2], 0 };
        vif1_tag(t);
        gs_rec(tag[0], addr, tag[3]);
        return next;
    }
    if (tag[3] >> 24 == GP_CALL_CODE && id == 3) {       /* a program start or a mask likewise, then the tag's data */
        const uint32_t t[4] = { tag[0], tag[1], tag[2], 0 };
        vif1_tag(t);
        vu_call(tag[3]);
        dma_data(1, addr, qwc);
        return next;
    }
    if (tag[3] >> 24 == GP_CONST_CODE && id == 3) {
        const uint32_t t[4] = { tag[0], tag[1], tag[2], 0 };
        vif1_tag(t);
        vu_const(tag[3], (const uint32_t *)dma_ptr(addr));
        return next;
    }
    if (tag[3] >> 24 == GP_TEX_CODE && id == 1) {        /* a texture list likewise */
        const uint32_t t[4] = { tag[0], tag[1], tag[2], 0 };
        vif1_tag(t);
        tex_list((const uint32_t *)dma_ptr(next), tag[3] & 0xFFFF);
        return next + qwc * 16;
    }
    vif1_tag(tag);
    switch (id) {
    case 0: dma_data(1, addr, qwc); cs->done = 1; return tadr;                       /* refe */
    case 1: dma_data(1, next, qwc); return next + qwc * 16;                          /* cnt */
    case 2: dma_data(1, next, qwc); return addr;                                     /* next */
    case 3: case 4: dma_data(1, addr, qwc); return next;                             /* ref / refs */
    case 5: dma_data(1, next, qwc); if (cs->asp < 2) cs->asr[cs->asp++] = next + qwc * 16; return addr;   /* call */
    case 6: dma_data(1, next, qwc); if (!cs->asp) { cs->done = 1; return tadr; } return cs->asr[--cs->asp]; /* ret */
    default: dma_data(1, next, qwc); cs->done = 1; return tadr;                      /* end */
    }
}
#ifndef DC_NOSTATS
/* n upload packets taken whole, counted as their tags: a call; k cnt + k ref with NOP + DIRECTHL, ret with two NOPs */
static void up_count(const uint32_t *pic, uint32_t n) {
    while (n--) {
        uint32_t qw = 0, k = 0;
        for (const uint32_t *t = (const uint32_t *)dma_ptr(*pic++); t[0] >> 28 != 6; t += t[0] >> 28 == 1 ? 4 + 4 * (t[0] & 0xFFFF) : 4) { qw += t[0] & 0xFFFF; k += t[0] >> 28 == 3; }
        st.tags += 2 * k + 2; st.tag_id[5]++; st.tag_id[1] += k; st.tag_id[3] += k; st.tag_id[6]++;
        st.vif[0] += 2 * k + 2; st.vif[0x51] += 2 * k; st.bytes[1] += qw * 16; st.direct_qw += qw;
    }
}
#endif
/* A model's textures (dc_gspacket.h GP_TEX_CODE), as n call tags with two NOPs: what gs_pvr_upl_run does not take goes tag by tag up to its ret */
static __attribute__((noinline)) void tex_list(const uint32_t *pic, uint32_t n) {
    const vif_state_t *const s = &vifs[1];
    while (n) {
        const uint32_t k = s->direct | s->need ? 0 : gs_pvr_upl_run(pic, n);
        DC_STAT(up_count(pic, k); st.vif[0] += 2 * k);
        pic += k; n -= k;
        if (!n) return;
        dma_cs_t cs = { { 0, 0 }, 0, 0 };
        uint32_t at = *pic++, guard = 65536; n--;
        DC_STAT(st.tags++; st.tag_id[5]++; st.vif[0] += 2);
        while (!cs.done && --guard) {
            const uint32_t *const t = (const uint32_t *)dma_ptr(at);
            DC_STAT(st.tags++; st.tag_id[(t[0] >> 28) & 7]++);
            at = tag1_slow(t, at, &cs);
        }
        if (!guard) st.bad++;
    }
}
/* The game's VIF1 chains (TTE), in the normal state (no DIRECT owed, no payload pending, VU1 set up). Four forms are nearly all of its tags
 * (Dragon Road, an update: 750 + 410 + 270 + 120 of 1,556), taken here as vif1_tag + dma_data + vif1_data take them, in few cache lines of code:
 *  - ref / refs / cnt, two count-only codes: the packet to VU1;
 *  - ref / refs / cnt, count-only + DIRECT / DIRECTHL n >= QWC > 0: the packet to the GIF in place, n - QWC DIRECT qwords still owed;
 *  - call without data, two count-only codes: a texture's upload, taken whole; a model's list of them in one tag (GP_TEX_CODE);
 *  - ref, count-only + UNPACK V4-32 of its data: a material.
 * Everything else, a tag with its IRQ bit set too, goes through tag1_slow. Same consumer calls, state and HW counters as the generic walk
 * (tests/dma/vifbench: hash + HW lines; tests/vu1/sd.mk walkeq). The DIRECT tags' counters (report only) are a histogram by (ID, first code,
 * DIRECT / DIRECTHL) and a qword sum, added to st at the end of the chain. */
#ifndef DC_NOSTATS
static uint32_t fh[128];   /* fast-tag histogram: fh_key(); fhk[0..nfk): the keys counted since the last fold */
static uint8_t fhk[128];
static uint32_t nfk;
/* count-only code (0x00 0x06 0x07 0x10 0x11 0x13) -> 0 6 7 8 9 11; DIRECTHL -> +16; ID 1 / 3 / 4 -> +32 / +96 / +0 */
static inline uint32_t fh_key(uint32_t id, uint32_t m0, uint32_t c1) {
    return (m0 & 7) | ((m0 >> 1) & 8) | ((c1 >> 20) & 16) | ((id & 3) << 5);
}
static __attribute__((noinline)) void fh_fold(uint32_t qf) {
    static const uint8_t m0of[16] = { 0x00, 0, 0, 0, 0, 0, 0x06, 0x07, 0x10, 0x11, 0, 0x13, 0, 0, 0, 0 };
    uint32_t nf = 0;
    for (uint32_t i = 0; i < nfk; i++) {
        const uint32_t k = fhk[i], c = fh[k];
        fh[k] = 0; nf += c;
        st.tag_id[(k >> 5) == 0 ? 4 : (k >> 5)] += c; st.vif[m0of[k & 15]] += c; st.vif[0x50 | ((k >> 4) & 1)] += c;
    }
    nfk = 0;
    st.tags += nf; st.bytes[1] += qf * 16; st.direct_qw += qf;
}
#endif
/* The line of the packet the next tag names, asked for while this tag's packet runs (packets are read in the order they were
 * written, one or two lines each: every one was a miss). For tags that tadr + 16 follows for certain: nothing is read that
 * would not be (scratchpad tags wrap at its end: left out). An address that is no RAM (cnt / ret tags, scratchpad) makes a pref without effect or a wrong line, no more. */
#define DMA_AHEAD(tag) do { if ((int32_t)tadr >= 0) __builtin_prefetch((const void *)(uintptr_t)((tag)[5] & 0x0FFFFFF0u)); } while (0)
/* The state all this is for changes only where a consumer leaves something owed (DIRECT data, a payload cut by its packet): asked there and at the start, not for every tag. */
#pragma GCC push_options
#pragma GCC optimize("Os")
static __attribute__((noinline)) void dma_chain1(uint32_t chcr) {
    vif_state_t *const s = &vifs[1];
    dma_cs_t cs = { { 0, 0 }, (chcr >> 4) & 3, 0 };
    uint32_t tadr = R10(0x10009030u), guard = 65536, t0;
    const uint32_t *tag;
#ifndef DC_NOSTATS
    uint32_t qf = 0;
#endif
    if (__builtin_expect(!vu1_ready, 0)) { dc_vu1_init(); vu1_ready = 1; }
#define NEXT() do { if (__builtin_expect(!--guard, 0)) goto bad; goto next; } while (0)
owed:
    if (__builtin_expect(s->direct | s->need, 0)) { tag = (const uint32_t *)dma_ptr_v(tadr); t0 = tag[0]; goto other; }
next:
    tag = (const uint32_t *)dma_ptr_v(tadr); t0 = tag[0];
    {
        const uint32_t qwc = t0 & 0xFFFF, id = t0 >> 28, c1 = tag[3], m1 = c1 >> 24, m0 = tag[2] >> 24;   /* IRQ bits included: with one, other */
        __builtin_prefetch(tag + 8);                                                  /* the tags lie in rows: the next line while this one's packet runs */
        if (__builtin_expect(m0 != 0, 0) && !vif1_count_only(m0)) goto other;
        /* the packet and the next tag: ref / refs at ADDR, cnt behind the tag; a texture's upload is a call. next, ret, the
         * calls of other chains, end, refe, the IRQ bit: tag1_slow (two tags an update) */
        uint32_t pa = tag[1], to = tadr + 16;
        if (__builtin_expect(id - 3 > 1, 0)) {
            if (id == 1) { pa = to; to += qwc * 16; }
            else {
                if (id != 5 || qwc || !vif1_count_only(m1) || cs.asp >= 2) goto other;
                DMA_AHEAD(tag);
                if ((int32_t)pa < 0 || !gs_pvr_upl_run(&tag[1], 1)) goto other;                    /* taken whole (gs_pvr_run.h)? */
                DC_STAT(st.vif[m0]++; st.vif[m1]++; up_count(&tag[1], 1));
                tadr = to;
                NEXT();
            }
        } else DMA_AHEAD(tag);
        const uint32_t *const w = (const uint32_t *)dma_ptr_v(pa);
        if (__builtin_expect(m1 >> 1 == 0x50 >> 1, 1)) {              /* a packet to the GIF in place */
            const uint32_t n = ((c1 - 1) & 0xFFFF) + 1;                               /* DIRECT 0 = 65536 */
            if (__builtin_expect(qwc - 1 >= n, 0)) goto other;
            DC_STAT({ const uint32_t k = fh_key(id, m0, c1); if (!fh[k]++) fhk[nfk++] = (uint8_t)k; qf += qwc; });
            tadr = to;
            dc_gs_gif_stream((const uint64_t *)w, qwc);
            if (__builtin_expect(n != qwc, 0)) { s->direct = n - qwc; if (!--guard) goto bad; goto owed; }
            NEXT();
        }
        /* a material: ref with a count-only code and the UNPACK V4-32 of its data */
        if ((c1 >> 16) == (0x6C00u | qwc)) {
            if (id != 3 || qwc - 1 >= 255) goto other;
            DC_STAT(dc_vu1_ref_check(tag[2], c1, w, qwc));
            if (!dc_vu1_tag_unpack(c1, w, qwc)) goto other;
            DC_STAT(st.tags++; st.tag_id[3]++; st.vif[m0]++; st.vif[0x60]++; st.bytes[1] += qwc * 16; st.vif_bytes_unpack += qwc * 16);
            tadr = to;
            NEXT();
        }
        if (m1 == GP_CONST_CODE) {                                    /* constants (dc_gspacket.c): always ref */
            DC_STAT(st.tags++; st.tag_id[id]++; st.vif[m0]++; st.bytes[1] += qwc * 16);
            tadr = to;
            vu_const(c1, w);
            NEXT();
        }
        if (m1 - GS_REC_CODE < 3) {                                   /* a register record (dc_gspacket.c): always ref, QWC no length */
            DC_STAT(st.tags++; st.tag_id[id]++; st.vif[m0]++; st.vif[m1]++);
            tadr = to;
            gs_rec(t0, tag[1], c1);
            NEXT();
        }
        if (m1 != 0) {
            if (m1 == GP_CALL_CODE) {                                 /* a program start, mostly in its mesh's tag, or a mask */
                if (!(c1 & 1) && qwc && dc_nnmesh_is(w, qwc * 4) && dc_nnmesh_call(w, qwc * 4, st.vif, &st.vif_bytes_unpack, &st.mpg_bytes, &s->cl, &s->wl)) {
                    DC_STAT(st.vif[3]++; st.vif[2]++; st.vif[0x14]++; st.tags++; st.tag_id[id]++; st.vif[m0]++; st.vif[m1]++; st.bytes[1] += qwc * 16);
                    tadr = to;
                    NEXT();
                }
                vu_call(c1);
            }
            else if (m1 == GP_TEX_CODE) {
                if (id != 1) goto other;
                DC_STAT(st.vif[m0]++);
                tex_list(w, c1 & 0xFFFF);
                tadr = to;
                if (!--guard) goto bad;
                goto owed;
            }
            else if (!vif1_count_only(m1)) goto other;
        }
        /* both codes count-only: the packet to vif1_data, which in this state is vif1_packet (no DIRECT owed) */
        DC_STAT(st.tags++; st.tag_id[id]++; st.vif[m0]++; st.vif[m1]++; st.bytes[1] += qwc * 16);
        tadr = to;
        if (__builtin_expect(!qwc, 0)) NEXT();
        if (dc_nnmesh_is(w, qwc * 4)) {                               /* a native mesh packet: all of it, as vif1_packet does in this state */
            dc_nnmesh_run(w, qwc * 4, st.vif, &st.vif_bytes_unpack, &st.mpg_bytes, &s->cl, &s->wl);
            NEXT();
        }
        if (qwc < 32 || w[0] == DC_QUADS) {                           /* a constant, an init call, a mask: most packets */
            const uint32_t k = dc_vu1_packet(w, qwc, &s->cl, &s->wl);
            if (k) {
                DC_STAT(if (k == DC_PKT_CONST) { st.vif[1]++; st.vif[0] += 2; st.vif[0x60]++; st.vif_bytes_unpack += (qwc - 1) * 16; }
                        else if (k == DC_PKT_QUAD) { st.vif[1] += 2; st.vif[0] += 8; st.vif[0x60] += 2; st.vif[3]++; st.vif[2]++; st.vif[0x14]++; st.vif[0x17]++; st.vif_bytes_unpack += 18 * 16; }
                        else if (k == DC_PKT_QUADS) { const uint32_t q = w[1]; st.vif[1] += 2 * q; st.vif[0] += 8 * q; st.vif[0x60] += 2 * q; st.vif[3] += q; st.vif[2] += q; st.vif[0x14] += q; st.vif[0x17] += q; st.vif_bytes_unpack += 18 * 16 * q; }
                        else if (k == DC_PKT_INIT) { st.vif[3]++; st.vif[2]++; st.vif[0x14]++; st.vif[0]++; }
                        else { st.vif[0x20]++; st.vif[0] += 2; });
                NEXT();
            }
        }
        const uint32_t pn = dc_vu1_prog(w, qwc);
        if (pn) {
            DC_STAT(st.vif[0] += 3; st.vif[0x4A] += 1 + (pn > 256); st.mpg_bytes += pn * 8);
            NEXT();
        }
        vif_stream(1, w, qwc * 4, 0);
        if (!--guard) goto bad;
        goto owed;
    }
other:
    DC_STAT(st.tags++; st.tag_id[(t0 >> 28) & 7]++);
    tadr = tag1_slow(tag, tadr, &cs);
    if (!cs.done && !((t0 >> 31) && (chcr & 0x80))) {                                 /* TIE: stop on tag IRQ */
        if (--guard) goto owed;
bad:    st.bad++;
    }
#undef NEXT
    DC_STAT(fh_fold(qf));
    R10(0x10009030u) = tadr;
}
#pragma GCC pop_options
__attribute__((weak)) uint32_t dc_gp_at;              /* dc_gspacket.h */
static __attribute__((noinline)) void dma_run(int ch) {
    if (ch == 1) {
        dc_gp_at = 0;                                 /* (the next chain sends its constants itself) */
        const uint32_t chcr = R10(0x10009000u);
        if (((chcr >> 2) & 3) && ((chcr >> 6) & 1)) { DC_STAT(st.kicks[1]++; maybe_report()); dma_chain1(chcr); }
        else dma_chain(1);
    } else dma_chain(ch);
}

/* ---------------- transfer serial ---------------- */
/* dc_dma_chain_serial identifies one uninterrupted run of GIF / VIF consumer work.  It is incremented
 *  - here, before every transfer the game starts: a DMA channel start (D0 / D1 / D2 CHCR.STR, i.e. once per kick, before
 *    the first tag is read) and every GIF / VIF FIFO qword write (dc_hw_w128);
 *  - by the INTC dispatcher thread before every pass that may run game handlers (dc_ps2k_intc.c intc_thread: vblank,
 *    DMAC, SBUS, alarm and posted calls; the only context that runs game code while an EE thread is inside native code);
 *  - when the EE CPU token changes hands (dc_ps2k_thread.c: another EE thread starts to run game code, which happens
 *    inside a kick only while the kicking thread is blocked in a native wait).
 * Guarantee: two consumer calls (dc_gs_gif_stream, dc_vu1_vif1_run, XGKICK) that read the same value belong to the
 * same kick or FIFO write of the same EE thread, and between them no translated game code has run on any thread: EE
 * memory was written, if at all, only by native port code.  NOT covered: native writers of EE memory on other KOS
 * threads (the IOP service thread, GD-ROM reads, CRI decoders filling buffers the game handed them) and the VU1 / GS
 * consumers themselves; a buffer one of those is filling while the same chain transfers it is the game's own race.
 * The value only grows (wraps after 2^32); increments from the three contexts may coalesce, they never cancel.
 * A reader latches it before its check and compares for equality only. */
volatile uint32_t dc_dma_chain_serial;

/* ---------------- register access ---------------- */
static uint32_t ps2_timer_count(int t) {
    uint32_t mode = R10(0x10000010u + t * 0x800);
    static const uint32_t div[4] = { 1, 16, 256, 9370 };   /* bus clock / 16 / 256 / ~hblank (NTSC 15.734 kHz) */
    uint64_t ticks = (timer_ns_gettime64() - timer_t0[t]) * 147456ull / 1000000ull / div[mode & 3];
    return (uint32_t)ticks & 0xFFFF;
}
uint32_t dc_hw_r32(uint32_t a) {
    if (a >= 0x11000000u && a < 0x11010000u) { uint32_t *p = dc_vu_ee_ptr(a); if (!p) st.bad++; return p ? *p : 0; }
    if (a >= 0x12000000u && a < 0x12002000u) {
        uint64_t v = *gs_reg(a);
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
    if (a >= 0x11000000u && a < 0x11010000u) { uint32_t *p = dc_vu_ee_ptr(a); dc_gp_at = 0; if (p) *p = v; else st.bad++; return; }
    if (a >= 0x12000000u && a < 0x12002000u) {
        uint64_t *g = gs_reg(a); int sh = (a & 4) * 8;
        if (a == 0x12001000u) { *g &= ~((uint64_t)(v & 0x1F)); *g = (*g & ~0xFFFFFFE0ull) | (v & 0xFFFFFFE0u & ~0x200u); return; }
        *g = (*g & ~(0xFFFFFFFFull << sh)) | ((uint64_t)v << sh);
        dc_gs_pvr_priv_write(a, gspriv); return;   /* DISPFB/DISPLAY: flip + display geometry */
    }
    if (a < 0x10000000u || a >= 0x10010000u) { st.bad++; return; }
    uint32_t o = a & 0xFFFF;
    if (o == 0xF000) { extern void dc_ps2k_istat_write(uint32_t); dc_ps2k_istat_write(v); return; }   /* I_STAT: W1C */
    if (o == 0xE010) { uint32_t s = R10(a); R10(a) = (s & ~(v & 0xFFFF)) ^ (v & 0xFFFF0000u); if (v >> 16) dc_ps2k_dmac_unmask(); return; }   /* D_STAT */
    if (o < 0x2000 && (o & 0x7FF) == 0x10) timer_t0[o >> 11] = timer_ns_gettime64();                   /* Tn_MODE */
    if (o < 0x2000 && (o & 0x7FF) == 0x00) timer_t0[o >> 11] = timer_ns_gettime64() - (uint64_t)v * 1000000ull / 147456ull;
    R10(a) = v;
    if ((o == 0x8000 || o == 0x9000 || o == 0xA000) && (v & 0x100)) {   /* VIF0 / VIF1 / GIF channel start */
        int ch = (o >> 12) - 8;
        dc_dma_chain_serial++;
        dma_run(ch);
        if (ch == 1 && dc_gs_pvr_chain_end) dc_gs_pvr_chain_end();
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
    if (a == 0x10006000u) { uint64_t q[2] = { lo, hi }; dc_dma_chain_serial++; dc_gif_stream(q, 1); return; }   /* GIF FIFO (PATH3 by CPU) */
    if (a == 0x10005000u || a == 0x10004000u) {                                                /* VIF1 / VIF0 FIFO */
        dc_dma_chain_serial++;
        uint32_t q[4] __attribute__((aligned(16))) = { (uint32_t)lo, (uint32_t)(lo >> 32), (uint32_t)hi, (uint32_t)(hi >> 32) };
        vif_stream(a == 0x10005000u, q, 4, 0); return;
    }
    dc_hw_w64(a, lo); dc_hw_w64(a + 8, hi);
}

/* EE COP0 condition (bc0f/bc0t, e.g. the DMA wait loop func_00551A10): CPCOND0 = 1 when every channel selected
 * in D_PCR.CPC (bits 0-9) has its D_STAT.CIS bit set. DMA here completes synchronously and sets CIS (dc_hw_w32). */
int ps2_cpcond0(void) {
    uint32_t pcr = R10(0x1000E020u) & 0x3FFu, cis = R10(0x1000E010u) & 0x3FFu;
    return (pcr & ~cis) == 0;
}
