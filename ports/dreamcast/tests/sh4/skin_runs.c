/* dc_skin_sh4.c's loops over a part's runs (dc_skin_p1, _p2, _lc, _n2, and _lf behind it; the colours: dc_skin_c of the light sums) against the same sums a vertex at a time, on sh4run -a (skin_runs.sh): every bit, and nothing written beside the entries */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "dc_nnmesh.h"
typedef struct { float fa, fb, qm, qc, r2, w1; uint32_t fogmask, x80; } dc_skin_k_t;
uint32_t dc_skin_p1(const dc_skin_k_t *, const dc_nm1_sk_t *, uint32_t *, const dc_nm1_run_t *, uint32_t, const float *), dc_skin_p2(const dc_skin_k_t *, const dc_nm1_sk_t *, uint32_t *, const dc_nm1_run_t *, uint32_t, const float *);
void dc_skin_lc(const float *, const int16_t *, uint32_t *, const dc_nm1_run_t *, uint32_t, const float *, uint32_t), dc_skin_lf(const float *, const float *, uint32_t *, uint32_t, uint32_t), dc_skin_c(const float *, const float *, uint32_t *, uint32_t, uint32_t), dc_strip_xm(const float *), dc_skin_n2(const int16_t *, float *, const dc_nm1_run_t *, uint32_t, const float *, const float *);
static uint32_t seed = 7;
static uint32_t rnd(uint32_t n) { seed = seed * 1103515245u + 12345u; return (seed >> 8) % n; }
static float fr(float a, float b) { return a + (b - a) * (float)rnd(1 << 20) * (1.0f / (1 << 20)); }
static void ft(const float *m, float *v) {
    register float a __asm__("fr0") = v[0]; register float b __asm__("fr1") = v[1]; register float c __asm__("fr2") = v[2]; register float d __asm__("fr3") = v[3];
    __asm__ __volatile__("fschg\n fmov @%4+,xd0\n fmov @%4+,xd2\n fmov @%4+,xd4\n fmov @%4+,xd6\n fmov @%4+,xd8\n fmov @%4+,xd10\n fmov @%4+,xd12\n fmov @%4+,xd14\n fschg\n ftrv xmtrx,fv0" : "+f"(a), "+f"(b), "+f"(c), "+f"(d), "+r"(m));
    v[0] = a; v[1] = b; v[2] = c; v[3] = d;
}
static float sr(float x) { __asm__ __volatile__("fsrra %0" : "+f"(x)); return x; }
static float sq(float x, float y, float z) { register float a __asm__("fr4") = x; register float b __asm__("fr5") = y; register float c __asm__("fr6") = z; register float d __asm__("fr7") = 0.0f;
    __asm__ __volatile__("fipr fv4,fv4" : "+f"(a), "+f"(b), "+f"(c), "+f"(d)); return d; }
static float ab(float x) { return __builtin_fabsf(x); }
static uint32_t ix(float x) { return (uint32_t)(int32_t)x; }
#define V DC_NM1_UMAX
static float M[28 * 16] __attribute__((aligned(32))), nl[2][3 * (V + 4)];
static uint32_t U[2][6 * (V + 4)], D[8 * (V + 4)] __attribute__((aligned(32))); static float C[16] __attribute__((aligned(32))), L[16] __attribute__((aligned(32))), li[3 * (V + 4)]; static dc_nm1_sk_t R[V + 8]; static struct { dc_nm1_run_t q[V + 1]; uint32_t end[4]; } Q;
static uint32_t run(void) {        /* runs of random length; neighbours often share their first bone, as in the game's */
    uint32_t n = 0, k = 0, a = rnd(28); const uint32_t two = rnd(2);
    do { uint32_t c = 1 + rnd(rnd(3) ? 5 : 20); if (n + c > V) c = V - n; if (!two || rnd(3) == 0) a = rnd(28); Q.q[k].a = a; Q.q[k].b = two && rnd(8) ? rnd(28) : a; Q.q[k].n = c; n += c; k++; } while (n < V && rnd(12));
    for (int i = 0; i < 4; i++) Q.end[i] = seed * 5;
    return k;
}
int main(int argc, char **argv) {
    uint32_t bad[5] = { 0 }, cnt = 0, in = 0, runs = 0, sat = 0;
    static const float w1 = 1.0f / 65535.0f;
    for (int t = 0; t < 600; t++) {
        const uint32_t k = run(), pos = t & 1; uint32_t two = 0;
        for (uint32_t i = 0; i < k; i++) two |= Q.q[i].a != Q.q[i].b;
        for (int i = 0; i < 28 * 16; i++) M[i] = (i & 15) == 15 ? pos ? fr(3, 9) : 1.0f : fr(-1, 1);
        for (int i = 0; i < V + 8; i++) { for (int j = 0; j < 3; j++) { R[i].p[j] = fr(-1, 1); R[i].n[j] = (int16_t)rnd(65536); } R[i].w = (uint16_t)rnd(65536); }
        for (int i = 0; i < 28 * 16 && !pos; i++) if ((i & 3) == 3) M[i] = (i & 15) == 15;   /* (a light matrix's lane 3) */
        const uint32_t co = rnd(256) << 24 | (rnd(2) ? 0 : rnd(1 << 24));
        for (int i = 0; i < 16; i++) { C[i] = fr(-0.2f, 1) * (rnd(4) ? 2.0e4f : 4.0e4f); L[i] = (i & 3) == 3 ? i == 15 : fr(-1, 1); }
        memset(U, 0x33, sizeof U); memset(nl, 0x33, sizeof nl); runs += k;
        dc_skin_k_t K = { fr(-9, 9), fr(1e6f, 1e8f), fr(0, .3f), fr(1, 9), fr(.1f, .8f), w1, 0xFF000000u, 0x80000000u };
        uint32_t v = 0, ok = 0, got = 0;
        for (uint32_t i = 0; i < k; i++) for (uint32_t j = 0; j < Q.q[i].n; j++, v++) {
            const float *const A = M + 16 * Q.q[i].a, *const B = M + 16 * Q.q[i].b, w = (float)R[v].w * w1;
            if (pos) {
                float x[4] = { R[v].p[0], R[v].p[1], R[v].p[2], 1.0f }, y[4]; memcpy(y, x, 16); ft(A, x);
                if (two) { ft(B, y); x[0] = x[0] + (y[0] - x[0]) * w; x[1] = x[1] + (y[1] - x[1]) * w; x[3] = (y[3] - x[3]) * w + x[3]; }
                float s = sr(x[3]); s *= s; float e[3] = { x[0] * s, x[1] * s, s }; uint32_t *const u = U[0] + 6 * v;
                memcpy(u + 1, e, 12); u[5] = (ix(s * K.fb + K.fa) ^ K.x80) & K.fogmask; ok += K.r2 > sq(e[0], e[1], (s - K.qm) * K.qc);
            } else {
                float x[4] = { R[v].n[0], R[v].n[1], R[v].n[2], two ? 0.0f : 1.0f }, y[4]; memcpy(y, x, 16); ft(A, x);
                if (two) { ft(B, y); for (int c = 0; c < 3; c++) x[c] = x[c] + (y[c] - x[c]) * w; const float s = sr(sq(x[0], x[1], x[2])); for (int c = 0; c < 3; c++) x[c] *= s; }
                if (two) { memcpy(nl[0] + 3 * v, x, 12); x[3] = 1.0f; ft(L, x); }
                for (int c = 0; c < 3; c++) x[c] += ab(x[c]);
                memcpy(li + 3 * v, x, 12);
            }
        }
        if (pos) got = (two ? dc_skin_p2 : dc_skin_p1)(&K, R, U[1], Q.q, k, M); else if (two) dc_skin_n2(R[0].n, nl[1], Q.q, k, M, &w1);
        if (!pos) {
            dc_skin_c(C, li, D, v, co);
            for (uint32_t i = 0; i < v; i++) { U[0][6 * i + 4] = D[8 * i + 6]; sat += (D[8 * i + 6] & 255) == 255; }
            if (two) { dc_strip_xm(L); dc_skin_lf(C, nl[1], U[1], v, co); } else dc_skin_lc(C, R[0].n, U[1], Q.q, k, M, co);
        }
        for (uint32_t i = 6 * v; pos && i < 6 * v + 6; i++) U[0][i] = U[1][i] = 0;       /* (the position loops may write a vertex past the last) */
        if (!pos && two) bad[4] += memcmp(U[0], U[1], sizeof U[0]) != 0;
        bad[2 * !pos + two] += (memcmp(U[0], U[1], sizeof U[0]) != 0 && (pos || !two)) || memcmp(nl[0], nl[1], sizeof nl[0]) != 0 || (pos && ok != got);
        cnt += v; in += ok;
    }
    printf("skin_runs: %u vertices, %u runs, %u inside; parts that differ: p1 %u p2 %u lc %u n2 %u lf %u; %u blues at 255: %s\n", cnt, runs, in, bad[0], bad[1], bad[2], bad[3], bad[4], sat, bad[0] | bad[1] | bad[2] | bad[3] | bad[4] ? "FAIL" : "PASS");
    return 0;
}
