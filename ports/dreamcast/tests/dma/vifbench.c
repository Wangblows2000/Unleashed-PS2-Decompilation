/* VIF1 DMA chain walker: equivalence + timing on game-shaped chains (links one dc_ps2hw.c with recording stubs).
 * The chains follow the g132 DR mix (HW report: ~3,400 tags per frame, 63 % ref NOP + DIRECT, cnt code streams,
 * call / ret, ref STCYCL + UNPACK, count-only codes in tag words) plus edge cases (DIRECT continuing over packets,
 * DIRECT shorter than its packet, DIRECTHL, NLOOP / QWC 0, a TTE-less chain).  Every consumer event (VU1 code + data
 * pointer + words, GIF pointer + qwords) and the HW report counters go into one hash: two builds of dc_ps2hw.c are
 * equivalent when "VIFBENCH hash" and the "HW:" lines match.  Then "VIFBENCH ns/tag": the walker's time per tag with
 * near-free consumers (dc_vu1_vif1_run here is a stub: the real one's per-call cost is not in the number).
 * Build: make -C tests/dma vifbench (PS2HW_OLD=<file> for a second ELF from another dc_ps2hw.c). */
#include <kos.h>
#include <malloc.h>
#include <string.h>
#include <stdio.h>
#include <arch/mmu.h>
#include <arch/timer.h>

static uint32_t H = 2166136261u;
static inline void mix(uint32_t v) { H = (H ^ v) * 16777619u; }
static uint32_t cl1 = 1, wl1 = 1, nev;
static uint32_t payload(uint32_t code) {      /* same lengths as dc_vu1.c */
    uint32_t cmd = (code >> 24) & 0x7F, num = (code >> 16) & 0xFF;
    if (cmd >= 0x60) {
        uint32_t vl = cmd & 3, vn = (cmd >> 2) & 3, n = num ? num : 256, c = cl1, w = wl1 ? wl1 : 1;
        uint32_t bits = vl == 3 ? 16 : (32u >> vl) * (vn + 1), reads = n;
        if (c < w) reads = (n / w) * c + ((n % w) < c ? (n % w) : c);
        return (reads * bits + 31) / 32;
    }
    if (cmd == 0x20) return 1;
    if (cmd == 0x30 || cmd == 0x31) return 4;
    if (cmd == 0x4A) return (num ? num : 256) * 2;
    return 0;
}
/* dc_vu1.c's semantics: NOP / DIRECT* are the caller's (-1); MSKPATH3, MARK, FLUSHE, FLUSH, FLUSHA change nothing (0) */
static int rec(int u, uint32_t code, const uint32_t *d, uint32_t avail) {
    uint32_t cmd = (code >> 24) & 0x7F, need = payload(code), n = need < avail ? need : avail;
    if (cmd == 0x00 || cmd == 0x50 || cmd == 0x51) return -1;
    if (cmd == 0x06 || cmd == 0x07 || cmd == 0x10 || cmd == 0x11 || cmd == 0x13) return 0;
    if (cmd == 0x01 && u) { cl1 = code & 0xFF; wl1 = (code >> 8) & 0xFF; }
    mix(0x100 | u); mix(code); mix((uint32_t)(uintptr_t)d); mix(n); nev++;
    return (int)n;
}
int dc_vu1_vifcode(uint32_t code, const uint32_t *d, uint32_t avail) { return rec(1, code, d, avail); }
int dc_vu0_vifcode(uint32_t code, const uint32_t *d, uint32_t avail) { return rec(0, code, d, avail); }
void dc_vu1_init(void) {}
void dc_vu1_report(void) {}
/* every packet by its codes (the whole-packet forms: tests/dma/walk_eq.c, against the real dc_vu1.c) */
void dc_vu1_call(uint32_t what) { (void)what; }
uint32_t dc_vu1_const(uint32_t code, const uint32_t *w, uint32_t *c, uint32_t *l) { (void)code; (void)w; (void)c; (void)l; return 0; }
uint32_t dc_vu1_packet(const uint32_t *w, uint32_t qwc, uint32_t *c, uint32_t *l) { (void)w; (void)qwc; (void)c; (void)l; return 0; }
uint32_t dc_vu1_tag_unpack(uint32_t code, const uint32_t *w, uint32_t qwc) { (void)code; (void)w; (void)qwc; return 0; }
void dc_vu1_prog_check(const uint32_t *w) { (void)w; }
void dc_vu1_mask_check(void) {}
void dc_vu1_ref_check(uint32_t flush, uint32_t code, const uint32_t *w, uint32_t qwc) { (void)flush; (void)code; (void)w; (void)qwc; }
uint32_t dc_nnmesh_run(const uint32_t *w, uint32_t nwords, unsigned *a, unsigned *b, unsigned *d, uint32_t *c, uint32_t *l) {   /* no native mesh packets here */
    (void)w; (void)a; (void)b; (void)d; (void)c; (void)l; return nwords;
}
uint32_t dc_vu1_vif1_run(const uint32_t *w, uint32_t nwords, unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes,
                         uint32_t *c, uint32_t *l) {
    uint32_t left = nwords;
    while (left) {
        const uint32_t code = w[0], cmd = (code >> 24) & 0x7F;
        if (cmd == 0x50 || cmd == 0x51) break;
        const uint32_t dw = payload(code);
        if (dw >= left) break;
        if (rec(1, code, w + 1, dw) < 0 && cmd) break;
        vifcnt[cmd >= 0x60 ? 0x60 : cmd]++;
        if (cmd == 0x01) { *c = code & 0xFF; *l = (code >> 8) & 0xFF; }
        if (cmd >= 0x60) *ubytes += dw * 4; else if (cmd == 0x4A) *mbytes += dw * 4;
        w += 1 + dw; left -= 1 + dw;
    }
    return nwords - left;
}
static uint32_t vumem_stub[0x10000 / 4];
uint32_t *dc_vu_ee_ptr(uint32_t ea) { return &vumem_stub[(ea & 0xFFFF) >> 2]; }
void dc_gs_gif_stream(const uint64_t *p, uint32_t qwc) { mix(0x200); mix((uint32_t)(uintptr_t)p); mix(qwc); nev++; }
void dc_gs_pvr_report(void) {}
uint32_t gs_pvr_upl_run(const uint32_t *pic, uint32_t n) { (void)pic; (void)n; return 0; }   /* no upload packets: tag by tag */
void gs_pvr_regset(uint32_t p, const uint32_t *w) { (void)p; (void)w; }
void gs_pvr_regs(uint32_t lo, uint32_t rec) { (void)lo; (void)rec; }            /* no register records */
void gs_pvr_reg(uint32_t lo, uint32_t hi, uint32_t r) { (void)lo; (void)hi; (void)r; }
void gs_pvr_kept(uint32_t sum, uint32_t which) { (void)sum; (void)which; }
void dc_gs_pvr_priv_write(uint32_t a, const uint64_t *g) { (void)a; (void)g; }
void dc_ps2k_dmac_complete(int ch) { (void)ch; }
void dc_ps2k_dmac_unmask(void) { }
uint32_t dc_vblank_count(void) { return 0; }
uint32_t dc_ps2k_istat_read(void) { return 0; }
void dc_ps2k_istat_write(uint32_t v) { (void)v; }
volatile uint32_t dc_hwtrap_count;

extern void dc_hw_w32(uint32_t a, uint64_t v);
extern void dc_ps2hw_report(void);

#define PS2 0x00600000u
static uint32_t *W(uint32_t a) { return (uint32_t *)(uintptr_t)a; }
static uint32_t seed = 12345;
static uint32_t rnd(uint32_t n) { seed = seed * 1103515245u + 12345u; return (seed >> 8) % n; }
static void tag(uint32_t a, uint32_t id, uint32_t qwc, uint32_t addr, uint32_t v0, uint32_t v1) {
    W(a)[0] = (id << 28) | qwc; W(a)[1] = addr; W(a)[2] = v0; W(a)[3] = v1;
}
static const uint32_t cnt0[] = { 0x00000000u, 0x00000000u, 0x00000000u, 0x13000000u, 0x11000000u, 0x06000000u, 0x10000000u, 0x07000000u };
static uint32_t c0(void) { return cnt0[rnd(8)] | (rnd(4) == 0 ? rnd(0x10000) : 0); }   /* count-only (imm ignored) */
/* a VIF code stream of whole qwords at a: STCYCL / UNPACK V4-32 / STMASK / MSCAL / NOPs; returns qwords */
static uint32_t codes(uint32_t a, int tail_direct) {
    uint32_t *w = W(a), i = 0;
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
    if (tail_direct) {   /* DIRECT n at the end of a qword, its n qwords after it */
        while ((i & 3) != 3) w[i++] = 0;
        uint32_t n = 1 + rnd(3);
        w[i++] = 0x50000000u | n;
        for (uint32_t j = 0; j < 4 * n; j++) w[i++] = 0x9000 + j;
    }
    while (i & 3) w[i++] = 0;
    return i / 4;
}
/* one game-shaped TTE chain of about nt tags at a (a data area at d); returns the address after it */
static uint32_t chain(uint32_t a, uint32_t d, uint32_t nt, uint32_t sub) {
    for (uint32_t t = 0; t < nt; t++) {
        uint32_t r = rnd(100);
        if (r < 63) {                                            /* ref NOP + DIRECT / DIRECTHL: the packet */
            uint32_t q = 1 + rnd(24), c1 = (rnd(8) ? 0x50000000u : 0x51000000u) | q;
            tag(a, 3, q, d + 16 * rnd(4096), c0(), c1); a += 16;
        } else if (r < 70) {                                     /* ref STCYCL + UNPACK V4-32 n from the data area */
            uint32_t n = 1 + rnd(16);
            tag(a, 3, n, d + 16 * rnd(4096), 0x01000000u | 0x0101, 0x6C000000u | (n << 16) | rnd(512)); a += 16;
        } else if (r < 85) {                                     /* cnt NOP NOP + a code stream (some ending in DIRECT) */
            uint32_t q = codes(a + 16, rnd(4) == 0);
            tag(a, 1, q, 0, c0(), c0()); a += 16 + 16 * q;
        } else if (r < 90) {                                     /* cnt NOP + DIRECT n over its own payload */
            uint32_t q = 1 + rnd(6);
            tag(a, 1, q, 0, c0(), 0x50000000u | q);
            for (uint32_t j = 0; j < 4 * q; j++) W(a + 16)[j] = j;
            a += 16 + 16 * q;
        } else if (r < 94) {                                     /* refs MSKPATH3 + STCYCL (other code second) */
            tag(a, 4, 0, d, 0x06000000u, 0x01000000u | 0x0404); a += 16;
        } else if (r < 97) {                                     /* ref FLUSHA + DIRECT, DIRECT shorter than the packet:
                                                                  * the rest are VIFcodes (NOPs in the data) */
            uint32_t q = 2 + rnd(4), dd = d + 0x40000;
            tag(a, 3, q, dd, 0x13000000u, 0x50000000u | (q - 1)); a += 16;
        } else if (r < 99) {                                     /* ref with QWC 0, NOP NOP */
            tag(a, 3, 0, d, 0, 0); a += 16;
        } else if (sub) {                                        /* call: 1 qw codes, the subroutine at sub returns */
            tag(a, 5, 1, sub, 0, 0); W(a + 16)[0] = 0x14000000u; W(a + 16)[1] = W(a + 16)[2] = W(a + 16)[3] = 0; a += 32;
        }
    }
    return a;
}
static uint64_t kick(uint32_t tadr, int tte) {
    const uint64_t t0 = timer_ns_gettime64();
    dc_hw_w32(0x10009030u, tadr);
    dc_hw_w32(0x10009000u, 0x100 | (1 << 2) | (tte << 6) | 1);
    return timer_ns_gettime64() - t0;
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    uint8_t *mem = memalign(1 << 20, 1 << 20);
    mmu_init_basic();
    mmu_page_map_static(PS2, (uint32_t)mem & 0x1FFFFFFFu, PAGE_SIZE_1M, MMU_ALL_RDWR, true);
    printf("VIFBENCH START\n");
    const uint32_t d = PS2 + 0x80000;                            /* data area: 64 KiB GIF / UNPACK data + NOP area */
    for (uint32_t i = 0; i < 0x10000 / 4; i++) W(d)[i] = 0x1000 + i * 7;
    memset(W(d + 0x40000), 0, 0x100);
    /* subroutine (call target): NOP + DIRECT 2 cnt, then ret with a code qword */
    const uint32_t sub = PS2 + 0x7F000;
    tag(sub, 1, 2, 0, 0, 0x50000002u); tag(sub + 48, 6, 1, 0, 0, 0); W(sub + 64)[0] = 0x14000000u;
    /* the frame chain: ~3,400 tags */
    uint32_t a = chain(PS2, d, 3400, sub);
    tag(a, 7, 0, 0, 0, 0);
    if (a >= PS2 + 0x7E000) { printf("VIFBENCH chain too long (%08lx)\n", (unsigned long)a); return 1; }
    /* edge chain without TTE: DIRECT continuing over three cnt packets, then a code stream */
    const uint32_t e = PS2 + 0x7E000;
    tag(e, 1, 2, 0, 0, 0); W(e + 16)[3] = 0x50000005u; W(e + 32)[0] = 1;
    tag(e + 48, 1, 2, 0, 0, 0); tag(e + 96, 1, 2, 0, 0, 0); W(e + 128)[0] = 0x14000001u;
    tag(e + 144, 7, 0, 0, 0, 0);
    kick(e, 0);
    uint64_t ns = 0, best = ~0ull;
    const int reps = 20;
    for (int r = 0; r < reps; r++) { const uint64_t t = kick(PS2, 1); ns += t; if (t < best) best = t; }
    dc_ps2hw_report();
    printf("VIFBENCH hash %08lx events %lu\n", (unsigned long)H, (unsigned long)nev);
    printf("VIFBENCH ns/tag %lu (best %lu), %d kicks of %lu tags\n", (unsigned long)(ns / reps / 3400),
           (unsigned long)(best / 3400), reps, 3400ul);
    printf("UNLEASHED-DC: exit\n");
    for (;;) thd_sleep(100);
    return 0;
}
