/* see light_memo.sh */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define NI static __attribute__((noinline))
#define AI static inline
#define DC_NM1_VMAX 26
enum { DC_STRIP_SKIN2 = 3, DC_STRIP_LIT = 8, DC_STRIP_ENV = 16 };
static uint32_t fu(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static struct { float L[16], C[16], N[16], V[4]; uint32_t a; } SL;
static struct { uint32_t fam; } row; static struct { struct { uint32_t fam; } *r; struct { uint32_t co; } k; float yu, yv; } S;
static uint32_t frame = 1, calls;
uint32_t gs_pvr_frame_no(void) { return frame; }
static const float *xm;
static void dc_strip_xm(const float *m) { xm = m; }
static uint32_t mix(uint32_t h, uint32_t x) { h ^= x; h *= 0x9E3779B1u; return h ^ h >> 15; }
static void dc_lit_l(const uint32_t *nrm, float *l, uint32_t n) {
    calls++;
    for (uint32_t i = 0; i < n; i++, nrm += 6) { uint32_t h = 1; for (int k = 0; k < 16; k++) if (k % 4 < 3) h = mix(h, fu(xm[k])); h = mix(mix(h, nrm[0]), nrm[1] & 0xFFFF); for (int k = 0; k < 3; k++) l[3 * i + k] = (float)(mix(h, k) >> 8); }
}
static void dc_lit_e(const uint32_t *nrm, float *l, uint32_t n, uint32_t *d, const float *v) {
    dc_lit_l(nrm, l, n);
    for (uint32_t i = 0; i < n; i++, nrm += 6, d += 8) { uint32_t a = mix(nrm[0], nrm[1]), b = a; for (int k = 0; k < 4; k++) a = mix(a, fu(xm[4 * k + 3])), b = mix(b, fu(v[k])); d[4] = a & 0x3FFFFFFF; d[5] = b & 0x3FFFFFFF; }
}
static void dc_skin_c(const float *C, const float *l, uint32_t *d, uint32_t n, uint32_t co) {
    for (uint32_t i = 0; i < n; i++, d += 8) { uint32_t h = co; for (int k = 0; k < 16; k++) h = mix(h, fu(C[k])); for (int k = 0; k < 3; k++) h = mix(h, fu(l[3 * i + k])); d[6] = h; }
}
static void dc_lit_c(const float *C, const uint32_t *nrm, uint32_t *d, uint32_t n, uint32_t co) {
    float l[3 * 66]; dc_lit_l(nrm, l, n); dc_skin_c(C, l, d, n, co);
}
static void turn(const uint32_t *r, uint32_t sw, uint32_t *d, uint32_t n) { for (; n; n--, r += sw, d += 8) { d[4] ^= mix(*r, fu(S.yu)); d[5] ^= mix(*r, fu(S.yv)); } }
#define ST(x) ((void)0)
/* (light()'s way out for colours without a light is not this test's: never taken) */
static uint32_t flat(const float *c) { return 0; }
static uint32_t flat_word(const float *c, uint32_t co) { return co; }
static void fill(uint32_t *d, uint32_t n, uint32_t sw, uint32_t w) { do { *d = w; d += sw; } while (--n); }
#include "cut.h"
static uint32_t rnd(void) { static uint64_t x = 88172645463325252ull; x ^= x << 13; x ^= x >> 7; x ^= x << 17; return (uint32_t)(x >> 16); }
static uint32_t mem[6 * 700];
static void plain(const uint32_t *rec, uint32_t *d, uint32_t n) {
    float l[3 * 28];
    dc_strip_xm(SL.N);
    if (row.fam & DC_STRIP_ENV) dc_lit_e(rec + 4, l, n, d, SL.V); else dc_lit_l(rec + 4, l, n);
    dc_skin_c(SL.C, l, d, n, S.k.co);
    if (S.yu != 0.0f || S.yv != 0.0f) turn(rec, 6, d, n);
}
int main(void) {
    static float pool[3][37]; long bad = 0, runs = 0, kept = 0; int now = 0;
    S.r = (void *)&row; SL.N[0] = 1;
    for (int i = 0; i < 6 * 700; i++) mem[i] = rnd();
    float cur[36]; for (int i = 0; i < 36; i++) cur[i] = (float)(rnd() % 1000);
    S.k.co = 5;
    for (long t = 0; t < 60000; t++) {
        switch (rnd() % 24) {                                      /* what changes before the next mesh */
        case 0: case 1: cur[rnd() % 36] = (float)(rnd() % 1000); break;
        case 2: S.k.co = rnd(); break;
        case 3: S.yu = rnd() % 2 ? 0.5f : -0.0f; S.yv = rnd() % 4 ? 0.0f : 2.0f; break;
        case 4: frame++; for (int i = 0; i < 6 * 700; i++) if (rnd() % 2) mem[i] = rnd(); break;   /* another model at the address, the same light */
        case 5: S.yu = S.yv = 0.0f; break;
        }
        row.fam = rnd() % 12 ? DC_STRIP_LIT | DC_STRIP_ENV : DC_STRIP_LIT;
        memcpy(SL.N, cur, 64); memcpy(SL.V, cur + 16, 16); memcpy(SL.C, cur + 20, 64);
        consts();
        static uint32_t mesh; if (rnd() % 10 == 0) mesh = rnd() % 4;
        const uint32_t *m = mem + (uint32_t[]){ 0, 6 * 113, 6 * 300 + 2, 6 * 420 }[mesh]; const uint32_t nv = (uint32_t[]){ 113, 60, 113, 260 }[mesh];
        for (uint32_t v = 0; v < nv; ) {
            uint32_t n = 3 + rnd() % 24, o = 0; if (n > nv - v) n = nv - v;
            const uint32_t c = rnd() % 8; uint32_t w = n;
            if (c == 1 && n > 4) { o = rnd() % (n - 3); w = 3 + rnd() % (n - o - 2); }       /* a part of it (near_batch, the chunk's end) */
            if (c) {
                uint32_t a[8 * 26], b[8 * 26]; memset(a, 0xA5, sizeof a); memcpy(b, a, sizeof a);
                const uint32_t k = calls; light(m + 6 * (v + o), a, w); kept += k == calls;
                plain(m + 6 * (v + o), b, w); runs++;
                if (memcmp(a, b, sizeof a) && bad++ < 4) printf("light_memo: MISMATCH mesh %ld vertex %u n %u\n", t, v + o, w);
            }
            v += n;
        }
    }
    printf("light_memo: %ld batches, %ld from the kept colours, %ld mismatches\n", runs, kept, bad);
    return bad || kept < 40000 || runs - kept < 40000;
}
