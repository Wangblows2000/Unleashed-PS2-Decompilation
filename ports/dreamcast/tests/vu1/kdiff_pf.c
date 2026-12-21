/* differential test: the work tree's fused prelit pass dc_sd_pf_PIv / Pv (sd_sh4.s SD_PF: the compact records and the
 * TA entries in one call) against the two calls it replaces, dc_sd_p2_PIv / Pv then vu1n_ta_ivf_s on the records
 * (the work tree's, each checked against KDIFF_REF by kdiff sp2 / the sdviewta corpora), on random batches (|w| < FMIN,
 * Q <= ZMIN, NaN / huge positions, ADC anywhere) and on planar strips with every w > 0 (no ADC vertex: the joined
 * case).  Answer 0: nothing else compared.  Else records and h[] equal; no ADC vertex i >= 2 (the reference's answer
 * n): the same answer, the n entries and the k copy's words (scan included) equal; ADC: bit 31 set in both.  Always:
 * nothing written past the n entries, the k copy's words but the scan's untouched. */
#include <kos.h>
#include <arch/timer.h>
#include <arch/mmu.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef struct { const float *K; const uint32_t *pos, *uv; void *out; uint32_t n; const uint32_t *col; uint32_t kc, d; float h[8]; } p2_t;
uint32_t dc_sd_p2_PIv(p2_t *a); uint32_t dc_sd_p2_Pv(p2_t *a); uint32_t dc_sd_pf_PIv(p2_t *a); uint32_t dc_sd_pf_Pv(p2_t *a);
uint32_t vu1n_ta_ivf_s(uint32_t *k, const uint32_t *v, uint32_t n, uint32_t *d);
typedef uint32_t (*kfn)(p2_t *);
static const kfn fr[2] = { dc_sd_p2_Pv, dc_sd_p2_PIv }, ff[2] = { dc_sd_pf_Pv, dc_sd_pf_PIv };
static const char *const fname[2] = { "Pv", "PIv" };
static uint32_t rs = 0x2468ACE1;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float rf(float s) { return ((int32_t)rnd() / 2147483648.0f) * s; }
#define NMAX 70
static float K[44] __attribute__((aligned(32)));
static uint32_t posb[NMAX * 3 + 9], uvb[NMAX * 2 + 9], col[NMAX + 8];
static uint32_t o1[NMAX * 8 + 32] __attribute__((aligned(32))), o2[NMAX * 8 + 32] __attribute__((aligned(32)));
static uint32_t d1[NMAX * 8 + 64] __attribute__((aligned(32))), d2[NMAX * 8 + 64] __attribute__((aligned(32)));
static uint32_t k0[32] __attribute__((aligned(32))), k1[32] __attribute__((aligned(32))), k2[32] __attribute__((aligned(32)));
static uint8_t c8tab[256];
static p2_t A __attribute__((aligned(8))), B __attribute__((aligned(8))), A0;
static int nclean, nadc, nzero;
/* scan words (dc_vu1_ta_t: qlo zlo qhi zhi npos, amin) */
static int scanw(int i) { return (i >= 20 && i <= 24) || i == 30; }
static void setup(int u16, int n, int mode, int strip) {
    for (int i = 0; i < 44; i++) K[i] = rf(mode == 3 ? 1e20f : 3.0f);
    K[0] = 1.0f / 4096.0f; { uint32_t m = 0x7F7FFFFFu; memcpy(&K[1], &m, 4); } K[2] = (mode == 1 || mode == 2) ? 0.5f : 7.88860905e-31f; K[3] = 0;
    if (mode == 2) { K[13] = K[15] = K[17] = 0; K[19] = (rnd() & 1) ? 0.0f : rf(1e-6f); }
    if (mode == 4) { K[37] = rf(3000.0f); K[38] = rf(300.0f); }
    if (strip) { K[13] = rf(0.01f); K[15] = rf(0.01f); K[17] = rf(0.01f); K[19] = 5.0f + rf(1.0f); }   /* w in (3.1, 6.9) */
    K[39] = 255.0f; K[40] = 16.0f; K[41] = 7.88860905e-31f; K[42] = 2147483648.0f;
    K[28] = 0.0f; K[33] = -1.0f; K[34] = 1.0f;      /* the w test: w = clip.w * 0 is inside (kdiff_sw.c tests it) */
    const int off = rnd() & 1;
    if (strip) {   /* a planar zigzag: every triangle the same winding (the cull sign alternates per vertex) */
        float o[3], a[3], b[3];
        for (int j = 0; j < 3; j++) { o[j] = rf(10.0f); a[j] = rf(4.0f); b[j] = rf(4.0f); }
        for (int i = 0; i < n + 3; i++) for (int j = 0; j < 3; j++) { float f = o[j] + (float)(i >> 1) * a[j] + (float)(i & 1) * b[j]; memcpy(&posb[off + 3 * i + j], &f, 4); }
    } else for (int i = 0; i < n * 3 + 9; i++) { float f = rf(mode == 3 ? 1e15f : 30.0f); memcpy(&posb[i], &f, 4); }
    for (int i = 0; i < n * 2 + 9; i++) { if (u16) uvb[i] = rnd(); else { float f = rf(8.0f); memcpy(&uvb[i], &f, 4); } }
    for (int i = 0; i < n + 8; i++) col[i] = rnd();
    for (int i = 0; i < 32; i++) k0[i] = rnd();
    {   float *const kf = (float *)k0;
        kf[2] = rf(1.0f); kf[3] = rf(1.0f); kf[4] = rf(2048.0f); kf[5] = rf(2048.0f);       /* kx ky ofx ofy */
        kf[6] = rf(2.0f); kf[7] = rf(1.0f); kf[8] = rf(2.0f); kf[9] = rf(1.0f);             /* ua ub va vb */
        k0[15] = (rnd() & 1) ? 0xFF000000u : 0; k0[16] = rnd() & 0x00010101u;               /* fogmask rgbor */
        k0[17] = k0[18] = (uint32_t)(uintptr_t)c8tab; k0[19] = 1;                            /* alut == c8, STQ */
    }
    memset(o1, 0x5A, sizeof o1); memset(o2, 0x5A, sizeof o2); memset(d1, 0xA5, sizeof d1); memset(d2, 0xA5, sizeof d2);
    A.K = K; A.pos = posb + off; A.uv = uvb + (u16 ? 0 : off); A.out = o1 + 16; A.n = n; A.col = col + off;
    for (int i = 0; i < 8; i++) A.h[i] = rf(100.0f);
    A.h[6] = (rnd() & 1) ? 1.0f : -1.0f;
    A.kc = (uint32_t)(uintptr_t)k2; A.d = (uint32_t)(uintptr_t)(d2 + 16);
    A0 = A;
}
static uint32_t ref(int u16) {          /* the two calls (frame A, k copy k1, entries d1) */
    memcpy(k1, k0, sizeof k1); memset(o1, 0x5A, sizeof o1); memset(d1, 0xA5, sizeof d1);
    A = A0;
    uint32_t r = fr[u16](&A);
    if (r) r = vu1n_ta_ivf_s(k1, (const uint32_t *)A.out, A.n, d1 + 16);
    return r;
}
static int run(int u16, int n, int mode, int strip) {
    setup(u16, n, mode, strip);
    uint32_t ra = ref(u16);
    if (strip && (ra >> 31)) { A0.h[6] = -A0.h[6]; ra = ref(u16); }        /* the other cull sign */
    memcpy(k2, k0, sizeof k2);
    B = A0; B.out = o2 + 16;
    const uint32_t rb = ff[u16](&B);
    int w = 0;
    if (!ra) { nzero++; return rb != 0; }
    w |= (rb == 0) | ((ra >> 31) != (rb >> 31)) << 1;
    w |= (memcmp(o1, o2, sizeof o1) != 0) << 2 | (memcmp(A.h, B.h, sizeof A.h) != 0) << 3;
    for (uint32_t i = 16 + 8 * n; i < sizeof d2 / 4; i++) if (d2[i] != 0xA5A5A5A5u) { w |= 1 << 4; break; }
    for (int i = 0; i < 16; i++) if (d2[i] != 0xA5A5A5A5u) { w |= 1 << 4; break; }
    for (int i = 0; i < 32; i++) if (!scanw(i) && k2[i] != k0[i]) { w |= 1 << 5; break; }
    if (ra >> 31) { nadc++; return w; }
    nclean++;
    w |= (ra != rb) << 6 | (memcmp(d1, d2, sizeof d1) != 0) << 7 | (memcmp(k1, k2, sizeof k1) != 0) << 8;
    return w;
}
static uint64_t bench(int fused, int u16, int n, int reps) {
    static p2_t a __attribute__((aligned(8)));
    uint64_t t0 = timer_ns_gettime64();
    for (int i = 0; i < reps; i++) {
        a = A0; a.n = n; a.out = o2 + 16;
        if (fused) ff[u16](&a); else if (fr[u16](&a)) vu1n_ta_ivf_s(k2, (const uint32_t *)a.out, n, d2 + 16);
    }
    return timer_ns_gettime64() - t0;
}
int main(void) {
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));
    mmu_init_basic();               /* MMU on, as in the game: flycast charges a block's first 3 memory ops 5 cycles with it (2 without) */
    for (int i = 0; i < 256; i++) c8tab[i] = (uint8_t)(i < 128 ? 2 * i : 255);
    int bad = 0, tot = 0;
    for (int u16 = 0; u16 < 2; u16++) for (int mode = 0; mode < 6; mode++) for (int k = 0; k < 800; k++) {
        const int strip = mode == 5 || (k & 3) == 0, n = (k < 40) ? 3 + k % 4 : 3 + (int)(rnd() % (strip ? 33 : 62));
        const int r = run(u16, n, mode == 5 ? 0 : mode, strip); tot++;
        if (r) { if (bad < 20) printf("KDIFF: MISMATCH %s mode %d n %d strip %d what %d\n", fname[u16], mode, n, strip, r); bad++; }
    }
    printf("KDIFF: pf (Pv PIv) %d batches (joined %d, ADC %d, w outside %d), %d mismatching; fpscr %08x\n", tot, nclean, nadc, nzero, bad,
           (unsigned)__builtin_sh_get_fpscr());
    for (int u16 = 0; u16 < 2; u16++) {
        setup(u16, 36, 0, 1); if (ref(u16) >> 31) A0.h[6] = -A0.h[6];
        memcpy(k2, k0, sizeof k2);
        uint64_t a36 = bench(0, u16, 36, 1000), a6 = bench(0, u16, 6, 1000), b36 = bench(1, u16, 36, 1000), b6 = bench(1, u16, 6, 1000);
        printf("KDIFF: %s ns/vertex calls %u fused %u | per call calls %u fused %u\n", fname[u16], (unsigned)((a36 - a6) / (30 * 1000)),
               (unsigned)((b36 - b6) / (30 * 1000)), (unsigned)((a6 * 6 - a36) / (5 * 1000)), (unsigned)((b6 * 6 - b36) / (5 * 1000)));
    }
    printf("KDIFF: done\n");
    return 0;
}
