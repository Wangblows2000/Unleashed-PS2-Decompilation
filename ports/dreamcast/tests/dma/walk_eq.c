/* VIF1 DMA chain walker equivalence, host (docs/VU1.md "Chain-level VIF1 entry").  TEST ONLY.
 * Links one tree's dc_ps2hw.c + dc_vu1.c + native kernels + dc_sd.c (the game's VIF1 path) and kicks, through
 * dc_hw_w32(D1_TADR / D1_CHCR):
 *  - every mesh of a corpus (tests/vu1/vmc.h) as a source chain built with a seeded random mix of tag forms: ref, cnt,
 *    call / ret subroutines, next jumps, count-only codes in the tag words, ref NOP + DIRECT GIF packets between the
 *    streams, refe / end; streams cut into several tags, with TTE where a code starts a qword, without TTE (a quarter
 *    of the chains) at any qword (split UNPACK / MPG payloads, batches the stream-direct matcher cannot see whole);
 *  - tests/dma/vifbench.c's synthetic game-shaped chain (random codes, DIRECT continuing over packets, DIRECT shorter
 *    than its packet, QWC 0, a TTE-less chain).
 * After every kick: D1_TADR, the VU1 registers and memory (after dc_vu1_sync), every GIF qword (DMA DIRECT and XGKICK)
 * go into hashes; at the end the HW / VU1 / VU1SD counter lines.  Two trees are equivalent when the outputs are
 * identical: tests/vu1/sd.mk `walkeq` builds this from the work tree and from WALK_REF (default HEAD) and compares. */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#ifdef _arch_dreamcast          /* sd.mk walkbench: the same on SH-4 (flycast) with the embedded corpus, dense chains, kick time */
#include <kos.h>
#include <malloc.h>
#include <arch/mmu.h>
#include <arch/timer.h>
#define NOW() timer_ns_gettime64()
#define REG (4u << 20)
#else
#include <sys/mman.h>
#define NOW() 0ull
#define REG (8u << 20)
#endif
#include "dc_vu1.h"
#include "dc_nnmesh.h"
#include "vmc.h"
/* dc_quad.c is not linked: the chains here hold no DC_QUADS packet */
void dc_quads_one(const uint32_t *w, uint32_t i, uint32_t *o);
void dc_quads_one(const uint32_t *w, uint32_t i, uint32_t *o) { (void)w; (void)i; (void)o; abort(); }

const dc_vu1_prog_t dc_vu0_progs[1]; const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i; uint32_t dc_vu0_vi[32];
static uint32_t GH = 2166136261u, ngq;
void dc_gs_gif_stream(const uint64_t *p, uint32_t qwc) {
    const uint32_t *w = (const uint32_t *)p;
    GH = (GH ^ qwc) * 16777619u; ngq += qwc;
    for (uint32_t k = 0; k < 4 * qwc; k++) GH = (GH ^ w[k]) * 16777619u;
}
void dc_gs_pvr_report(void) {}
uint32_t gs_pvr_upl_run(const uint32_t *pic, uint32_t n) { (void)pic; (void)n; return 0; }   /* no upload packets: tag by tag */
/* a register record (dc_gspacket.c gp_rec) counts as the packet it stands for; -DWALK_PKT: the chains hold that packet (sd.mk recwalk) */
static uint32_t reg_pkt(uint32_t *w, uint32_t lo, uint32_t rec) {
    const uint32_t n = 1 + (rec >> 8 & 1);
    w[0] = 0x8000u | n; w[1] = 0x10000000u; w[2] = 0xE; w[3] = 0;
    for (uint32_t k = 1; k <= n; k++) { w[4 * k] = lo; w[4 * k + 1] = rec >> 16 & 0xFF; w[4 * k + 2] = (rec & 0xFF) + k - 1; w[4 * k + 3] = 0; }
    return n + 1;
}
void gs_pvr_reg(uint32_t lo, uint32_t hi, uint32_t r) { const uint32_t p[8] = { 0x8001, 0x10000000u, 0xE, 0, lo, hi, r, 0 }; dc_gs_gif_stream((const uint64_t *)p, 2); }
void gs_pvr_kept(uint32_t sum, uint32_t which) { GH ^= sum ^ which; }
void gs_pvr_regs(uint32_t lo, uint32_t rec) { uint64_t p[6]; const uint32_t q = reg_pkt((uint32_t *)p, lo, rec); dc_gs_gif_stream(p, q); }
/* registers together (GP_REGS_CODE) likewise: n values w at the places p, as one packet */
static uint32_t set_pkt(uint32_t *q, uint32_t p, const uint32_t *w) {
    uint32_t n = 0;
    for (uint32_t k = 0; p >> k; k++) if (p >> k & 1) { n++; q[4 * n] = *w++; q[4 * n + 1] = *w++; q[4 * n + 2] = 0x40 + k; q[4 * n + 3] = 0; }
    q[0] = 0x8000u | n; q[1] = 0x10000000u; q[2] = 0xE; q[3] = 0;
    return n + 1;
}
void gs_pvr_regset(uint32_t p, const uint32_t *w) { uint64_t q[2 * 24]; const uint32_t n = set_pkt((uint32_t *)q, p, w); dc_gs_gif_stream(q, n); }
void dc_gs_pvr_priv_write(uint32_t a, const uint64_t *g) { (void)a; (void)g; }
void dc_ps2k_dmac_complete(int ch) { (void)ch; }
void dc_ps2k_dmac_unmask(void) { }
uint32_t dc_vblank_count(void) { return 0; }
uint32_t dc_ps2k_istat_read(void) { return 0; }
void dc_ps2k_istat_write(uint32_t v) { (void)v; }
volatile uint32_t dc_hwtrap_count;
extern void dc_hw_w32(uint32_t a, uint64_t v);
extern uint32_t dc_hw_r32(uint32_t a);
extern void dc_ps2hw_report(void);

#define PS2 0x00600000u                 /* the chains live at PS2 addresses (dma_ptr: the low 28 bits) */
#define CH  PS2                         /* chain area */
#define DA  (PS2 + REG / 4)          /* stream copies / GIF data */
#define SB  (PS2 + REG / 4 * 3)          /* subroutines, next targets */
static uint32_t *W(uint32_t a) { return (uint32_t *)(uintptr_t)a; }
static uint32_t seed = 12345;
static uint32_t rnd(uint32_t n) { seed = seed * 1103515245u + 12345u; return (seed >> 8) % n; }
static void tag(uint32_t a, uint32_t id, uint32_t qwc, uint32_t addr, uint32_t v0, uint32_t v1) {
    W(a)[0] = (id << 28) | qwc; W(a)[1] = addr; W(a)[2] = v0; W(a)[3] = v1;
}
static const uint32_t cnt0[] = { 0x00000000u, 0x00000000u, 0x00000000u, 0x13000000u, 0x11000000u, 0x06000000u, 0x10000000u, 0x07000000u };
static uint32_t c0(void) { return cnt0[rnd(8)] | (rnd(4) == 0 ? rnd(0x10000) : 0); }   /* count-only (imm ignored) */
static uint32_t SH = 2166136261u;
static uint32_t fnv(uint32_t h, const void *p, size_t n) { const uint8_t *b = p; while (n--) h = (h ^ *b++) * 16777619u; return h; }
static uint64_t kns;                    /* time inside the kicks (SH-4) */
static void kickc(uint32_t tadr, uint32_t chcr);
static void kick(uint32_t tadr, int tte) { kickc(tadr, 0x100 | (1 << 2) | ((uint32_t)tte << 6) | 1); }
static void kickc(uint32_t tadr, uint32_t chcr) {
    dc_hw_w32(0x10009020u, 0);
    dc_hw_w32(0x10009030u, tadr);
    const uint64_t t0 = NOW();
    dc_hw_w32(0x10009000u, chcr);
    kns += NOW() - t0;
    const uint32_t t = dc_hw_r32(0x10009030u), c = dc_hw_r32(0x10009000u);
    dc_vu1_sync();
    SH = fnv(SH, &t, 4); SH = fnv(SH, &c, 4);
    SH = fnv(SH, &dc_vu1, offsetof(dc_vu1_t, mem)); SH = fnv(SH, dc_vu1.mem, sizeof dc_vu1.mem);
}

/* ---- corpus meshes as chains ---- */
static uint32_t a, d, s;                /* cursors: chain, data, subroutine area */
static uint32_t put(uint32_t *at, const uint32_t *w, uint32_t q) { const uint32_t r = *at; memcpy(W(r), w, 16 * q); *at = r + 16 * q; return r; }
static void gif_ref(void) {             /* ref NOP + DIRECT q: a GIF packet from the data area */
#ifdef WALK_REC
    if (rnd(4) == 0) {
        uint32_t w[44], p = 0, n = 0;
        while (n < 2) { p |= rnd(1u << 22) & rnd(1u << 22); n = (uint32_t)__builtin_popcount(p); }
        for (uint32_t j = 0; j < 44; j++) w[j] = j < 2 * n ? 0x7000 + j * 5 + rnd(9) : 0;
        const uint32_t q = (n + 1) / 2, k = set_pkt(W(d), p, w), c = rnd(6) ? c0() : rnd(2) ? 0x01000404u : 0x03000000u | rnd(512);
#ifdef WALK_PKT
        tag(a, 3, k, d, c, 0x51000000u | k); tag(a + 16, 2, 0, a + 16 + 16 * q, 0, 0);     /* and on to where the other form's data ends */
        a += 16 + 16 * q;
#else
        tag(a, 1, q, 0, c, 0x0E000000u | p); a += 16;
        put(&a, w, q);
#endif
        d += 16 * k;
        return;
    }
    if (rnd(2)) {
        const uint32_t lo = rnd(3) ? rnd(0x10000) : 0xF0000000u | rnd(0x10000), hi = rnd(2) ? rnd(256) : rnd(0x10000) * 0x10001u, one = hi > 0xFF, r = 0x40 + rnd(8),
                       rec = one ? 0x09000000u | (hi & 0xFFFFFF) : 0x08000000u | hi << 16 | rnd(2) << 8 | r, q = one ? 2 : reg_pkt(W(d), lo, rec),
                       c = rnd(6) ? c0() : rnd(2) ? 0x01000404u : 0x03000000u | rnd(512);         /* a first code with an effect too: tag1_slow */
        if (one) { uint32_t *w = W(d); w[0] = 0x8001; w[1] = 0x10000000u; w[2] = 0xE; w[3] = 0; w[4] = lo; w[5] = hi; w[6] = r; w[7] = 0; }
#ifdef WALK_PKT
        tag(a, 3, q, d, c, 0x51000000u | q);
#else
        tag(a, 3, one ? r << 8 | hi >> 24 : 0, lo, c, rec);
#endif
        d += 16 * q; a += 16;
        return;
    }
#endif
    const uint32_t q = 1 + rnd(6), r = d;
    for (uint32_t j = 0; j < 4 * q; j++) W(d)[j] = 0x5000 + j * 3 + rnd(7);
    d += 16 * q;
    tag(a, 3, q, r, c0(), (rnd(8) ? 0x50000000u : 0x51000000u) | q); a += 16;
}
static void piece(const uint32_t *w, uint32_t q) {      /* q qwords of a stream as one tag */
    switch (rnd(6)) {
    case 0: case 1: tag(a, 3 + rnd(2), q, put(&d, w, q), c0(), c0()); a += 16; break;           /* ref / refs */
    case 2: case 3: tag(a, 1, q, 0, c0(), c0()); a += 16; put(&a, w, q); break;                 /* cnt */
    case 4: {                                                                                     /* call: cnt in a subroutine, ret */
        tag(a, 5, 0, s, c0(), c0()); a += 16;
        if (rnd(2)) { tag(s, 1, q, 0, c0(), c0()); s += 16; put(&s, w, q); tag(s, 6, 0, 0, c0(), c0()); s += 16; }
        else { tag(s, 6, q, 0, c0(), c0()); s += 16; put(&s, w, q); }                           /* the ret tag carries the data */
        break; }
    default: { const uint32_t t = a + 16 + 16 * q + 16 * rnd(5);                                 /* next: the chain goes on past a gap */
        tag(a, 2, q, t, c0(), c0()); a += 16; put(&a, w, q); a = t; break; }
    }
}
/* With TTE a tag's two code words are part of the VIF stream, so a stream is cut only where a code starts on a qword
 * boundary (cut[]: those qword offsets); without TTE anywhere (payloads split over packets: vif_stream's staging). */
static int tte, dense;                   /* dense: the game's shape, a tag every few codes and GIF packets between */
static uint32_t scl = 1, swl = 1, cut[1 << 16], ncut;
static void bounds(const uint32_t *w, uint32_t nw) {
    uint32_t i = 0; ncut = 0;
    while (i < nw) {
        if (!(i & 3) && i && ncut < (1 << 16)) cut[ncut++] = i / 4;
        const uint32_t code = w[i++], cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF;
        if (cmd >= 0x60) {
            const uint32_t vl = cmd & 3, vn = (cmd >> 2) & 3, n = num ? num : 256, c = scl, l = swl ? swl : 1;
            const uint32_t bits = vl == 3 ? 16 : (32u >> vl) * (vn + 1);
            uint32_t reads = n;
            if (c < l) reads = (n / l) * c + ((n % l) < c ? (n % l) : c);
            i += (reads * bits + 31) / 32;
        } else if (cmd == 0x01) { scl = code & 0xFF; swl = (code >> 8) & 0xFF; }
        else if (cmd == 0x20) i += 1;
        else if (cmd == 0x30 || cmd == 0x31) i += 4;
        else if (cmd == 0x4A) i += (num ? num : 256) * 2;
        else if (cmd == 0x50 || cmd == 0x51) { i = (i + 3) & ~3u; i += 4 * ((code & 0xFFFF) ? (code & 0xFFFF) : 65536); }
    }
}
static void stream(const uint32_t *w, uint32_t q) {
    if (tte && rnd(3) == 0) gif_ref();
    if (w[0] == DC_NM1_MAGIC) { piece(w, q); return; }     /* a native mesh packet is never cut: the parts would be read as VIF codes */
    bounds(w, 4 * q);
    if (dense || rnd(3) == 0) {
        uint32_t at = 0;
        if (tte) {
            for (uint32_t k = 0; k < ncut; k++)
                if (cut[k] > at && rnd(dense ? 2 : 4) == 0) { piece(w + 4 * at, cut[k] - at); at = cut[k]; if (dense && rnd(2)) gif_ref(); }
        } else
            while (q - at > 1 && rnd(8)) { const uint32_t k = 1 + rnd(q - at - 1 < 12 ? q - at - 1 : 12); piece(w + 4 * at, k); at += k; }
        if (q > at) piece(w + 4 * at, q - at);
    } else if (q) piece(w, q);
}
#ifdef WALK_REC
/* a program start (0) or a mask of 0 (1), q quadwords of a mesh behind it in the same tag (0: none): as dc_gspacket.c's second code, or as the packet and the data */
static void call_tag(uint32_t what, const uint32_t *w, uint32_t q) {
    static const uint32_t pk[2][4] = { { 0x03000000u, 0x02000200u, 0x14000000u, 0 }, { 0x20000000u, 0, 0, 0 } };
    const uint32_t p = put(&d, pk[what], 1), c = rnd(6) ? c0() : 0x01000404u;     /* a first code with an effect too: tag1_slow */
    if (q) put(&d, w, q);
#ifdef WALK_PKT                                              /* (two tags: a native mesh packet is one only at the start of its tag's data) */
    tag(a, 3, 1, p, c, 0); tag(a + 16, 3, q, p + 16, 0, 0);
#else
    tag(a, 3, q, p + 16, c, 0x0B000000u | what); tag(a + 16, 3, 0, p, 0, 0);
#endif
    a += 32;
}
#endif
/* the next material of the mesh and its strips again, in the game's small packets: some constants as they were, some with a
 * word changed; UNPACK as a packet (STCYCL 4/4, NOP, NOP) or with its code in the ref tag, a mask, BASE / OFFSET / MSCAL 0 */
static void material(vmc_t *v, const vmc_mesh_t *m) {
    static const uint16_t ad[] = { 496, 504, 506, 508, 218, 730, 1016, 1020, 1008, 220, 384, 1022, 200 };
    for (int rep = rnd(5); rep; rep--) {
        uint32_t h[260 * 4], n;
        const int chg = rnd(3) == 0;
        for (int k = rnd(5); k; k--) {
            const uint32_t at = ad[rnd(13)], r = 1 + rnd(4), q = at == 200 ? 30 : r > 1024 - at ? 1024 - at : r;
            h[0] = 0x01000404u; h[1] = h[2] = 0; h[3] = 0x6C000000u | q << 16 | at;
            memcpy(h + 4, dc_vu1.mem[at].u, 16 * q);
            if (chg && at != 504 && at != 220) { const uint32_t w = rnd(4 * q); if ((h[4 + w] & 0x7F800000u) - 0x30000000u < 0x20000000u) h[4 + w] ^= 1u << rnd(20); }
            if (rnd(3)) { tag(a, 3, q + 1, put(&d, h, q + 1), c0(), c0()); a += 16; }
            else { tag(a, 3, q, put(&d, h + 4, q), rnd(2) ? 0x01000404u : c0(), h[3]); a += 16; }
        }
        if (rnd(2)) { h[0] = 0x20000000u; h[1] = rnd(2) ? 0 : 0x55u; h[2] = h[3] = 0; tag(a, 1, 1, 0, c0(), c0()); a += 16; put(&a, h, 1); }
#ifdef WALK_REC
        if (rnd(4) == 0) call_tag(1, 0, 0);
        if (rnd(2)) { if (rnd(3)) { const uint32_t *w = vmc_stream(v, m->s_mesh, &n); call_tag(0, w, n / 4); } else call_tag(0, 0, 0); }
#endif
        if (rnd(5)) { h[0] = 0x03000000u; h[1] = 0x02000200u; h[2] = 0x14000000u; h[3] = 0; tag(a, 1, 1, 0, c0(), c0()); a += 16; put(&a, h, 1); }
        if (rnd(3)) { const uint32_t *w = vmc_stream(v, m->s_mesh, &n); tag(a, 3, n / 4, put(&d, w, n / 4), c0(), c0()); a += 16; }
    }
}
static int mesh_chain(vmc_t *v, uint32_t i) {
    const vmc_mesh_t *m = &v->m[i];
    uint32_t si[4]; int ns = 0;
    if (!v->lib_done) { si[ns++] = m->s_lib; v->lib_done = 1; }
    if (v->cur_prog != m->s_prog) { si[ns++] = m->s_prog; v->cur_prog = m->s_prog; }
    si[ns++] = m->s_const; si[ns++] = m->s_mesh;
    a = CH; d = DA; s = SB;
    tte = dense || rnd(4) != 0;
    for (int k = 0; k < ns; k++) { uint32_t n; const uint32_t *w = vmc_stream(v, si[k], &n); stream(w, n / 4); }
    if (tte) material(v, m);
    if (!tte || rnd(2)) tag(a, 7, 0, 0, c0(), c0());    /* end / refe with a last GIF packet */
    else { W(d)[0] = 1; W(d)[1] = W(d)[2] = W(d)[3] = 0; tag(a, 0, 1, d, 0, 0x50000001u); d += 16; }
    if (a >= DA - 0x1000 || d >= SB - 0x1000 || s >= PS2 + REG - 0x20000) return -1;
    kick(CH, tte);
    return 0;
}

/* ---- tests/dma/vifbench.c's synthetic chain ---- */
static uint32_t codes(uint32_t at, int tail_direct) {
    uint32_t *w = W(at), i = 0;
    int k = 1 + rnd(4);
    while (k--) {
        switch (rnd(5)) {
        case 0: w[i++] = 0x01000000u | (rnd(2) ? 0x0404 : 0x0101); break;
        case 1: { uint32_t n = 1 + rnd(8); w[i++] = 0x6C000000u | (n << 16) | rnd(512); for (uint32_t j = 0; j < 4 * n; j++) w[i++] = j; } break;
        case 2: w[i++] = 0x20000000u; w[i++] = 0x5555u; break;
        case 3: w[i++] = 0x14000000u | rnd(1024); break;
        default: w[i++] = c0(); break;
        }
    }
    if (tail_direct) {
        while ((i & 3) != 3) w[i++] = 0;
        uint32_t n = 1 + rnd(3);
        w[i++] = 0x50000000u | n;
        for (uint32_t j = 0; j < 4 * n; j++) w[i++] = 0x9000 + j;
    }
    while (i & 3) w[i++] = 0;
    return i / 4;
}
static uint32_t synth(uint32_t at, uint32_t dd, uint32_t nt, uint32_t sub) {
    for (uint32_t t = 0; t < nt; t++) {
        uint32_t r = rnd(100);
        if (r < 63) { uint32_t q = 1 + rnd(24), c1 = (rnd(8) ? 0x50000000u : 0x51000000u) | q; tag(at, 3, q, dd + 16 * rnd(4096), c0(), c1); at += 16; }
        else if (r < 70) { uint32_t n = 1 + rnd(16); tag(at, 3, n, dd + 16 * rnd(4096), 0x01000000u | 0x0101, 0x6C000000u | (n << 16) | rnd(512)); at += 16; }
        else if (r < 85) { uint32_t q = codes(at + 16, rnd(4) == 0); tag(at, 1, q, 0, c0(), c0()); at += 16 + 16 * q; }
        else if (r < 90) { uint32_t q = 1 + rnd(6); tag(at, 1, q, 0, c0(), 0x50000000u | q); for (uint32_t j = 0; j < 4 * q; j++) W(at + 16)[j] = j; at += 16 + 16 * q; }
        else if (r < 94) { tag(at, 4, 0, dd, 0x06000000u, 0x01000000u | 0x0404); at += 16; }
        else if (r < 97) { uint32_t q = 2 + rnd(4); tag(at, 3, q, dd + 0x40000, 0x13000000u, 0x50000000u | (q - 1)); at += 16; }
        else if (r < 99) { tag(at, 3, 0, dd, 0, 0); at += 16; }
        else if (sub) { tag(at, 5, 1, sub, 0, 0); W(at + 16)[0] = 0x14000000u; W(at + 16)[1] = W(at + 16)[2] = W(at + 16)[3] = 0; at += 32; }
    }
    return at;
}
static int synth_run(void) {
    const uint32_t dd = DA;
    for (uint32_t i = 0; i < 0x10000 / 4; i++) W(dd)[i] = 0x1000 + i * 7;
    memset(W(dd + 0x40000), 0, 0x100);
    const uint32_t sub = SB;
    tag(sub, 1, 2, 0, 0, 0x50000002u); tag(sub + 48, 6, 1, 0, 0, 0); W(sub + 64)[0] = 0x14000000u;
    W(sub + 64)[1] = W(sub + 64)[2] = W(sub + 64)[3] = 0;
    const uint32_t e = SB + 0x1000;                      /* TTE-less: DIRECT continuing over three cnt packets, then codes */
    memset(W(e), 0, 0x200);
    tag(e, 1, 2, 0, 0, 0); W(e + 16)[3] = 0x50000005u; W(e + 32)[0] = 1;
    tag(e + 48, 1, 2, 0, 0, 0); tag(e + 96, 1, 2, 0, 0, 0); W(e + 128)[0] = 0x14000001u;
    tag(e + 144, 7, 0, 0, 0, 0);
    /* edge chains: a tag IRQ with and without CHCR.TIE; calls nested three deep (ASR holds two) and a ret on an empty
     * stack; QWC 0 in several tag forms */
    const uint32_t g = SB + 0x2000, cq[4] = { 0x01000404u, 0x6C010010u, 0, 0 };
    memset(W(g), 0, 0x1000);
    tag(g, 1, 1, 0, 0, 0); memcpy(W(g + 16), cq, 16);
    tag(g + 32, 1, 1, 0, 0, 0); W(g + 32)[0] |= 0x80000000u; W(g + 48)[0] = 0x14000002u;
    tag(g + 64, 1, 1, 0, 0, 0); W(g + 80)[0] = 0x14000003u;
    tag(g + 96, 7, 0, 0, 0, 0);
    kickc(g, 0x145 | 0x80); kickc(g, 0x145);
    const uint32_t h = SB + 0x3000;
    memset(W(h), 0, 0x1000);
    tag(h, 5, 0, h + 0x100, 0, 0); tag(h + 16, 1, 1, 0, 0, 0); W(h + 32)[0] = 0x14000004u; tag(h + 48, 6, 0, 0, 0, 0);
    tag(h + 0x100, 5, 1, h + 0x200, 0, 0); W(h + 0x110)[0] = 0x14000005u; tag(h + 0x120, 6, 0, 0, 0, 0);
    tag(h + 0x200, 5, 0, h + 0x300, 0, 0); tag(h + 0x210, 6, 0, 0, 0, 0);
    tag(h + 0x300, 2, 0, h + 0x310, 0, 0); tag(h + 0x310, 4, 0, dd, 0, 0); tag(h + 0x320, 6, 1, 0, 0, 0); W(h + 0x330)[0] = 0x14000006u;
    kickc(h, 0x145);
    for (int r = 0; r < 8; r++) {
        memset(W(CH), 0, 1u << 20);
        const uint32_t at = synth(CH, dd, 3400, sub);
        if (at >= CH + (1u << 20)) return -1;
        tag(at, 7, 0, 0, 0, 0);
        kick(e, 0);
        kick(CH, 1);
    }
    return 0;
}

int main(int argc, char **argv) {
#ifdef _arch_dreamcast
    extern uint8_t sd_corpus[], sd_corpus_end[];
    static char *av[2] = { "walkbench", "corpus" };
    (void)argc; argv = av; argc = 2;
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));   /* the game's FPSCR (src/main.c) */
    uint8_t *mem = memalign(1 << 20, REG);
    mmu_init_basic();
    for (uint32_t k = 0; k < REG >> 20; k++)
        mmu_page_map_static(PS2 + (k << 20), ((uint32_t)(uintptr_t)mem & 0x1FFFFFFFu) + (k << 20), PAGE_SIZE_1M, MMU_ALL_RDWR, true);
    printf("WALKEQ START\n");
#else
    if (argc < 2) { fprintf(stderr, "usage: walk_eq corpus.vmc...\n"); return 2; }
    void *mem = mmap((void *)(uintptr_t)PS2, REG, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (mem != (void *)(uintptr_t)PS2) { perror("mmap PS2 window"); return 2; }
#endif
    for (int c = 1; c < argc; c++) {
#ifdef _arch_dreamcast
        void *blob = sd_corpus; const long sz = sd_corpus_end - sd_corpus;
#else
        FILE *f = fopen(argv[c], "rb"); if (!f) { perror(argv[c]); return 2; }
        fseek(f, 0, SEEK_END); const long sz = ftell(f); fseek(f, 0, SEEK_SET);
        void *blob = aligned_alloc(32, ((size_t)sz + 31) & ~(size_t)31);
        if (fread(blob, 1, (size_t)sz, f) != (size_t)sz) { perror("read"); return 2; }
        fclose(f);
#endif
        vmc_t v;
        if (vmc_open(&v, blob, (uint32_t)sz)) { fprintf(stderr, "bad corpus %s\n", argv[c]); return 2; }
        int bad = 0;
        for (int round = 0; round < 3; round++) {        /* other tag forms each round (the seed runs on); the third dense */
#ifdef _arch_dreamcast
            dense = 1;
#else
            dense = round == 2;
#endif
            const uint64_t k0 = kns;
            for (uint32_t i = 0; i < v.h->nmesh; i++) bad += mesh_chain(&v, i) != 0;
#ifdef _arch_dreamcast
            printf("WALKEQ round %d: kicks %lu us\n", round, (unsigned long)((kns - k0) / 1000));
#else
            (void)k0;
#endif
        }
        dense = 0;
        printf("WALKEQ %s: %u meshes x 3, %d not kicked | gif %08x (%u qw) state %08x\n", argv[c], (unsigned)v.h->nmesh, bad,
               (unsigned)GH, (unsigned)ngq, (unsigned)SH);
#ifndef _arch_dreamcast
        free(blob);
#endif
    }
    const int sb = synth_run();
    printf("WALKEQ synthetic: %s | gif %08x (%u qw) state %08x\n", sb ? "TOO LONG" : "8 x (TTE-less + 3400 tags)", (unsigned)GH,
           (unsigned)ngq, (unsigned)SH);
    dc_ps2hw_report();
    printf("WALKEQ done\n");
    return 0;
}
