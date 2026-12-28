/* dc_strip.c near_batch (dc_near_m, the batch's own vertex loop, entries straight into the list) against the C it replaces (near_ref.h).  TEST ONLY.
 * Random perspective matrices, windows, batches of 3-26 vertices with strip starts, all record forms, chunk ends anywhere, alpha table, back faces.
 * Equal: the reference's triangles in their order (others only outside the drawn area; winding where it counts), 1 / w, colour; u v within 2^-21 of the largest
 * term, fog within 1 of 255 (the vertex loop's rounding, which the uncut batches of the same mesh have).  A cut vertex: 1 / w 2^-20, x y 0.01, colour 1.
 * Then all again under a 10 kHz interrupt that uses both FP banks, SZ = 1 and writes the operand cache back (movca.l lines in the making).
 *   tests/vu1/near_eq.sh */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#ifndef STRIP_C
#define STRIP_C "../../src/platform/dc_strip.c"
#endif
uint32_t dc_skin_mesh, dc_skin_more;                  /* (dc_vu1.c's) */
#include STRIP_C
dc_sqs_t dc_sqs;                                        /* no store-queue window: the cached loops (tests/sh4/sq_strip.sh has the others) */
#include "near_ref.h"
#define CH 128
static uint32_t pool[64 * CH * 8] __attribute__((aligned(32)));
static uint32_t refb[(NEAR_MAX + DC_NM1_VMAX) * 8] __attribute__((aligned(32)));
static uint32_t nextc;
uint32_t dc_vu1n_ivb[8 * DC_VU1N_IVMAX] __attribute__((aligned(32)));
uint32_t gs_pvr_vu_more(dc_vu1_ta_t *k) { (void)k; return 0; }
uint32_t *gs_pvr_vu_grow(dc_vu1_ta_t *k) {
    if (k->d != k->dend) printf("NEAR_EQ grow before the chunk's end\n");
    nextc += 2; k->d = pool + 8 * CH * nextc; k->dend = k->d + 8 * CH; return k->d;      /* every second chunk: a write past the end shows */
}
ta_hot_t ta_hot; uint32_t ta_farn[3]; uint16_t ta_farr[3][TA_FAR_MAX][2];
uint8_t ta_whole[TA_NCHUNKS];                    /* pvr_ta.c: chunks ta_opb_est reads whole (ta_look) */
uint8_t ta_pool[32] __attribute__((aligned(32)));                              /* its address only: ta_look */
uint32_t dc_vu1_kgen; volatile uint32_t dc_vu1_ta_sopen; int dc_vu1_ta_on; uint32_t dc_vu1n_fb_gen, dc_vu1n_fb_last[12]; const uint32_t *dc_vu1n_fb_g; uint32_t dc_vu1n_fb_n; dc_vu1_ta_t dc_vu1n_fb_k;
int dc_vu1n_run_open(const uint32_t *t, int s) { (void)t; (void)s; return 0; } uint32_t dc_vu1n_run_room(const uint32_t *t) { (void)t; return 0; }
void dc_vu1n_xgkick(dc_vu1_t *v, uint32_t a) { (void)v; (void)a; } void dc_vu1_ta_close(void) {} void gs_pvr_vu_shut(void) {} void gs_pvr_vu_cancel(void) {} void gs_pvr_vu_cull(uint32_t c) { (void)c; } uint32_t gs_pvr_uv_next; uint32_t gs_pvr_vu_uv16(float s, float t) { (void)s; (void)t; return 0; } float dc_skin_uvmax[2];
int gs_pvr_vu_depth(void) { return 0; } int gs_pvr_vu_fuse_done(dc_vu1_ta_t *k, uint32_t n) { (void)k; (void)n; return 0; } int gs_pvr_vu_low(uint32_t n) { (void)n; return 0; }
int gs_pvr_vu_mark(dc_vu1_mark_t *m, uint32_t a) { (void)m; (void)a; return 0; } int gs_pvr_vu_two(dc_vu1_out_t *o, const dc_vu1_mark_t *m, dc_vu1_ta_t *k, uint32_t a, uint32_t n) { (void)o; (void)m; (void)k; (void)a; (void)n; return 0; }
void gs_pvr_vu_two_grow(dc_vu1_out_t *o) { (void)o; } void gs_pvr_vu_two_end(dc_vu1_out_t *o, dc_vu1_ta_t *k, int f) { (void)o; (void)k; (void)f; }
int gs_pvr_vu_run(uint32_t p, dc_strip_s_t *s, int n) { (void)p; (void)s; (void)n; return 0; } void gs_pvr_vu_run_open(dc_vu1_ta_t *k, dc_strip_s_t *s) { (void)k; (void)s; } void gs_pvr_vu_cull_end(void) {}
uint32_t dc_tp_n; dc_tp_t *gs_pvr_tp_new(uint32_t n, uint32_t a, const float *z) { (void)n; (void)a; (void)z; return 0; } void gs_pvr_tp_flush(void) { } void gs_pvr_vu_unseen(uint32_t p) { (void)p; } int gs_pvr_vu_area(void) { return 1; }
void gs_pvr_vu_steps(const dc_vu1_ta_t *k) { (void)k; } int gs_pvr_vu_room(uint32_t n) { (void)n; return 0; } int gs_pvr_vu_state(const uint32_t *t) { (void)t; return 0; } int gs_pvr_vu_window(const uint32_t *t, float *r) { (void)t; (void)r; return 0; }
static uint32_t sd = 0x1234567;
static uint32_t rnd(void) { sd ^= sd << 13; sd ^= sd >> 17; sd ^= sd << 5; return sd; }
static float rf(float a, float b) { return a + (b - a) * (float)(int32_t)(rnd() & 0xFFFFF) * 0x1p-20f; }
static uint8_t at[256];
static uint32_t rec[6 * (DC_NM1_VMAX + 4)] __attribute__((aligned(32)));
static volatile uint32_t irqs; static uint32_t purge = 1;
#define TMU_TSTR  (*(volatile uint8_t  *)0xFFD80004u)
#define TMU_TCOR1 (*(volatile uint32_t *)0xFFD80014u)
#define TMU_TCNT1 (*(volatile uint32_t *)0xFFD80018u)
#define TMU_TCR1  (*(volatile uint16_t *)0xFFD8001Cu)
static void isr(irq_t src, irq_context_t *cx, void *data) {
    (void)src; (void)cx; (void)data;
    static float m[16] __attribute__((aligned(32))) = { 3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7, 9, 3 };
    TMU_TCR1 = 0x0020u; irqs++;
    dc_strip_xm(m);
    register float x __asm__("fr0") = 1, y __asm__("fr1") = 2, z __asm__("fr2") = 3, w __asm__("fr3") = 4;
    __asm__ volatile("ftrv xmtrx,fv0" : "+f"(x), "+f"(y), "+f"(z), "+f"(w));
    m[15] = x * 1e-9f + 3;
    if (purge && !(irqs & 15)) dcache_purge_all();
}
static uint32_t ul(const float f) { const int32_t i = (int32_t)fu(f); return (uint32_t)(i < 0 ? (int32_t)0x80000000 - i : i); }
static uint32_t dist(const uint32_t a, const uint32_t b) { union { uint32_t u; float f; } x = { a }, y = { b }; const int32_t d = (int32_t)(ul(x.f) - ul(y.f)); return (uint32_t)(d < 0 ? -d : d); }
static float ff(const uint32_t a) { union { uint32_t u; float f; } x = { a }; return x.f; }
static uint32_t wd[8], bad, cnt, ents, cases, none, spl; static uint32_t mu, mq; static float mxy;
static uint64_t tr, tn;
static uint32_t most, big[20];           /* the largest cut polygon of the one-triangle batches; how often each size came */
/* corner: a triangle whose cut has its points within 3 float steps of the clipper's window's corners: rounding makes more than a convex one's 8.
 * Found on the host: 2 x 10^8 random ones gave 9 points 807 times rounded to nearest, never rounded toward zero (the game's mode); 10 by changing those
 * by single float steps.  Window (S.g), S.r->lo, three x y w; points rounded to nearest */
static const uint32_t CT[][14] = {
    { 0xC4E8C4C1, 0x45240AF4, 0xC4D5399F, 0x4503FAE2, 0x3FC1DA44, 0x4ACFFE86, 0xCAB0F726, 0x00000000, 0xC5306FD1, 0x45481467, 0x3FC20BC9, 0xC726E07B, 0x473D3D18, 0x41B78830 },   /* 9 */
    { 0xC4B1E99E, 0x44F16409, 0xC4D7B0F9, 0x45060306, 0x3F2F3BB8, 0xC68D9C67, 0x46D555EE, 0x414BC3ED, 0xC4BB9AEF, 0xC43C3781, 0x3EDF6401, 0x46C02314, 0xC6ABAE6A, 0x414BC3EE },   /* 9 */
    { 0xC4FD462B, 0x45307A7A, 0xC4ED50B1, 0x4514B26C, 0x3F624670, 0xC4E16F36, 0xC4D33AD1, 0x3F63DC58, 0xC5DB5EA1, 0xC5CD8C0B, 0x405DBB0B, 0x4916661A, 0x4904A7BA, 0x00000000 },   /* 9 */
    { 0xC4F5EB9E, 0x45288F2F, 0xC4E5D8CF, 0x450F4863, 0x400C5484, 0x476C30B8, 0x4748C5AC, 0x41B35B84, 0x3B7FFFEB, 0x00000000, 0x00000000, 0xC6F8D859, 0xC6E89499, 0x418185B5 },   /* 10 */
    { 0xC4FD2D2C, 0x452EC736, 0xC4E78921, 0x45139D95, 0x4019545C, 0xC728CD9B, 0x4744D7BB, 0x41AAAF8B, 0x00000000, 0x3B80004F, 0x00000000, 0x47691055, 0xC71A5FE9, 0x41AAAF9C },   /* 10 */
    { 0xC4F5EB5C, 0x45288F41, 0xC4E5D8E0, 0x450F4886, 0x400C54B8, 0x476C30DF, 0x4748C5E9, 0x41B35B8E, 0x3B800011, 0x00000000, 0x00000000, 0xC6F8D806, 0xC6E8949C, 0x418185AD },   /* 10 */
};
#define NCT (sizeof CT / sizeof CT[0])
static void corner_tri(uint32_t *const r, const uint32_t sw, const uint32_t *const t) {
    for (int i = 0; i < 16; i++) S.M[i] = 0;
    S.M[0] = S.M[5] = S.M[11] = 1; S.M[10] = 0.5f;                /* x y w = the record's x y z */
    for (int i = 0; i < 4; i++) S.g[i] = ff(t[i]);
    S.r->lo = S.ln = ff(t[4]); S.wk = 0;
    for (uint32_t i = 0; i < 9; i++) r[sw * (i / 3) + 1 + i % 3] = t[5 + i];
}
/* more points than cut()'s arrays hold: said here, not called (it would write over the stack) */
static uint32_t over_chunk(void) {
    if (ref_most <= CUT_PTS) return 0;
    if (bad++ < 12) printf("NEAR_EQ case %lu: a cut of %lu points, the array holds %lu\n", (unsigned long)cases, (unsigned long)ref_most, (unsigned long)CUT_PTS);
    return 1;
}
typedef struct { const uint32_t *v[3]; uint32_t par; } tri_t;
static uint32_t extra;
/* the triangles of n entries from the i-th on (chunked: in the pool's chunks), without those with a vertex twice; ~0: the last strip is open */
static uint32_t tris(tri_t *t, const uint32_t *b, uint32_t i, const uint32_t n, const int chunked) {
    const uint32_t *w[2] = { NULL, NULL }; uint32_t k = 0, in = 0, m = 0, open = 0;
    for (uint32_t j = 0; j < n; j++, i++) {
        if (chunked && i == CH) { i = 0; k += 2; }
        const uint32_t *const e = b + 8 * (CH * k + i);
        if (in >= 2 && memcmp(w[0] + 1, w[1] + 1, 28) && memcmp(w[1] + 1, e + 1, 28)) { t[m].v[0] = w[0]; t[m].v[1] = w[1]; t[m].v[2] = e; t[m++].par = in & 1; }
        w[0] = w[1]; w[1] = e; in++; open = 1;
        if (e[0] == EOL) in = open = 0; else if (e[0] != 0xE0000000u) return ~0u;
    }
    return open ? ~0u : m;
}
static uint32_t vdiff(const uint32_t *const x, const uint32_t *const y) {
    const uint32_t q = dist(x[3], y[3]);
    const float ex = fabsf(ff(x[1]) - ff(y[1])) / (1 + 1e-3f * fabsf(ff(y[1]))), ey = fabsf(ff(x[2]) - ff(y[2])) / (1 + 1e-3f * fabsf(ff(y[2])));
    uint32_t f = (uint32_t)(q > 8) << 1 | (uint32_t)!(ex < 0.01f && ey < 0.01f) << 2;
    for (int z = 4; z < 6; z++) { const float e = fabsf(ff(x[z]) - ff(y[z])) * 1e7f / (4.0f + fabsf(ff(y[z]))); f |= (uint32_t)!(e < 40) << 3; }
    for (int s = 0; s < 32; s += 8) { const int e = (int)(x[6] >> s & 255) - (int)(y[6] >> s & 255), g = (int)(x[7] >> s & 255) - (int)(y[7] >> s & 255); f |= (uint32_t)(e < -1 || e > 1) << 4 | (uint32_t)(g < -1 || g > 1) << 5; }
    return f;
}
/* one axis in eight: a shift of the target that puts 0 outside the clipper's window (S.g), left / above or right / below it */
static float off_mid(const float k) { const uint32_t r = rnd() & 15; return r > 1 ? 0.0f : r ? rf(1800, 4500) * k : -rf(2400, 5000) * k; }
static void one(const uint32_t *const corner) {
    const uint32_t form = rnd() % 5, lit = form >= 3, env = form == 4, rn = rnd() % 32, n = corner ? 3 : rn < 3 ? rn : rn == 3 ? DC_NM1_VMAX : 3 + rnd() % 24, sw = lit ? 6 : 5;
    S.r->fam = lit ? DC_STRIP_CLIP | DC_STRIP_LIT | (env ? DC_STRIP_ENV : 0) : DC_STRIP_CLIP;
    const float kx = rf(0.8f, 1.3f), ky = rf(0.9f, 1.1f), ox = -rf(1700, 1740) * kx + off_mid(kx), oy = -rf(1800, 1840) * ky + off_mid(ky);
    S.g[0] = 8 * kx + ox; S.g[1] = 4088 * kx + ox; S.g[2] = 8 * ky + oy; S.g[3] = 4088 * ky + oy;
    S.wk = (rnd() & 7) != 0; S.win[0] = 1728; S.win[1] = 2368; S.win[2] = 1824; S.win[3] = 2272;
    S.r->lo = S.ln = rf(0.5f, 3.0f); S.r->hi = 1e5f;
    /* rows: a camera at a random turn; x = (centre w + f p) */
    float R[3][3]; for (int i = 0; i < 3; i++) { float l = 0; for (int j = 0; j < 3; j++) { R[i][j] = rf(-1, 1); l += R[i][j] * R[i][j]; } l = 1 / root(l + 1e-6f); for (int j = 0; j < 3; j++) R[i][j] *= l; }
    float cx = 2048 * kx + ox, cy = 2048 * ky + oy;               /* (0 outside the window: the picture's middle between 0 and just inside the edge next to it) */
    if (S.g[0] > 0 || S.g[1] < 0) cx = (S.g[0] > 0 ? S.g[0] : S.g[1]) * rf(0, 1.2f);
    if (S.g[2] > 0 || S.g[3] < 0) cy = (S.g[2] > 0 ? S.g[2] : S.g[3]) * rf(0, 1.2f);
    const float fx = rf(200, 900), fy = rf(200, 900), t[3] = { rf(-20, 20), rf(-20, 20), rf(-10, 25) };
    for (int j = 0; j < 4; j++) {
        const float a = j < 3 ? R[0][j] : t[0], b = j < 3 ? R[1][j] : t[1], c = j < 3 ? R[2][j] : t[2];
        S.M[4 * j] = fx * a + cx * c; S.M[4 * j + 1] = fy * b + cy * c; S.M[4 * j + 2] = c * 0.5f; S.M[4 * j + 3] = c;
    }
    S.k.ua = rf(-1, 1) / 2048; S.k.ub = rf(-2, 2); S.k.va = rf(-1, 1) / 2048; S.k.vb = rf(-2, 2);
    ref_fog[0] = rf(-50, 300); ref_fog[1] = rf(-500, 500);
    S.k.fa = (128.0f - ref_fog[0]) * 16777216.0f - 4096.0f; S.k.fb = ref_fog[1] * -16777216.0f; S.k.x80 = 0x80000000u;
    S.k.fogmask = rnd() & 1 ? 0xFF000000u : 0;
    S.at = NULL; S.k.cm = ~0u; S.k.co = rnd() & 3 ? 0 : 0xFFFFFFu;
    if (lit || (rnd() & 3) == 0) { S.k.cm = 0xFFFFFFu; S.k.co |= (rnd() & 255) << 24; } else if (rnd() & 1) S.at = at;
    S.fn = lit ? (S.k.fogmask ? dc_lit_f : dc_lit_n) : S.k.fogmask ? dc_strip_f : dc_strip_n;
    S.r->cull = rnd() & 1 ? PVR_CULLING_SMALL : PVR_CULLING_CW;
    for (int i = 0; i < 16; i++) { SL.N[i] = rf(-1, 1) * (i < 12 ? 1.0f / 32767 : 1.0f); SL.C[i] = rf(0, 40) * 0x1p23f; }
    SL.N[3] = rf(-1, 1) * 1e-4f; SL.N[7] = rf(-1, 1) * 1e-4f; SL.N[11] = rf(-1, 1) * 1e-4f; SL.N[15] = rf(-1, 1);
    if (!env) { SL.N[3] = SL.N[7] = SL.N[11] = 0.0f; SL.N[15] = 1.0f; }      /* (dc_lit_c: lane 3 is 0 0 0 1, as rows() makes it) */
    for (int i = 0; i < 4; i++) SL.V[i] = rf(-1, 1) * (i < 3 ? 1e-4f : 1.0f);
    const float sz = rf(0.5f, 60);
    float p[3] = { rf(-30, 30), rf(-30, 30), rf(-30, 30) };
    for (uint32_t i = 0; i < n; i++) {
        uint32_t *const r = rec + sw * i; f32a *const q = (f32a *)r;
        r[0] = rnd(); for (int j = 0; j < 3; j++) { p[j] += rf(-sz, sz); q[1 + j] = p[j]; }
        r[4] = rnd(); if (lit) r[5] = rnd() & 0xFFFF;
    }
    if (corner) corner_tri(rec, sw, corner);
    uint32_t st = 0;
    if (rnd() & 1) for (uint32_t i = 3; i + 3 <= n; i++) if (!(rnd() % 5)) { st |= 1u << i; i += 2; }
    dc_strip_xm(S.M);
    uint64_t t0 = timer_ns_gettime64();
    ref_most = 0;
    const uint32_t a = n < 3 ? 0 : ref_near_batch(refb, rec, n, st);
    if (over_chunk()) { cases++; return; }
    if (S.at && a) ptab(refb, a);
    uint64_t t1 = timer_ns_gettime64();
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    nextc = 0; const uint32_t o0 = rnd() % (CH + 1);
    k->d = pool + 8 * o0; k->dend = pool + 8 * CH;
    for (uint32_t i = 0; i < 8; i++) pool[8 * CH + i] = 0xDEADBEEF;
    uint32_t *d = k->d;
    dc_strip_xm(S.M);
    uint32_t behind = rnd() & 1;                                  /* (0 only when all are in front) */
    for (uint32_t i = 0; i < n; i++) { const f32a *const q = (const f32a *)rec + sw * i + 1; if (!((S.M[3] * q[0] + S.M[7] * q[1]) + S.M[11] * q[2] + S.M[15] > S.ln * 1.001f)) behind = 1; }
    near_edges();
    uint64_t t2 = timer_ns_gettime64();
    const uint32_t b = near_batch(k, &d, rec, n, st, behind);
    uint64_t t3 = timer_ns_gettime64();
    tr += t1 - t0; tn += t3 - t2;
    cases++; if (n == 3 && b < 40) { const uint32_t pt = b ? (b >> 1) + 2 : 0; big[pt < 20 ? pt : 19]++; if (pt > most) most = pt; }
    if (b > NEAR_MAX) { bad++; printf("NEAR_EQ case %lu: %lu entries, more than the batch's room\n", (unsigned long)cases, (unsigned long)b); }
    {   /* the end it returns, and the chunk's */
        uint32_t e = o0 + b, g = 0; for (; e > CH; e -= CH) g += 2;
        if (d != pool + 8 * (CH * g + e) || k->dend != pool + 8 * CH * (g + 1)) { bad++; if (bad < 12) printf("NEAR_EQ case %lu n %lu: end %ld, chunk's end %ld; expected %lu, %lu\n", (unsigned long)cases, (unsigned long)n,
            (long)(d - pool) / 8, (long)(k->dend - pool) / 8, (unsigned long)(CH * g + e), (unsigned long)(CH * (g + 1))); }
    }
    ents += a; none += !a; spl += nextc != 0;
    if (pool[8 * CH] != 0xDEADBEEF) { bad++; printf("NEAR_EQ case %lu: a write past the chunk\n", (unsigned long)cases); }
    cnt += a != b;
    /* triangle by triangle: the reference's, in its order, are all there; one more of ours has its vertices beyond one edge of the drawn area */
    static tri_t A[NEAR_MAX + DC_NM1_VMAX], B[NEAR_MAX + DC_NM1_VMAX];
    const uint32_t na = tris(A, refb, 0, a, 0), nb = tris(B, pool, o0, b, 1), odd = S.r->cull != PVR_CULLING_SMALL;
    if (na == ~0u || nb == ~0u) { if (bad++ < 12) printf("NEAR_EQ case %lu: an open strip at the end\n", (unsigned long)cases); return; }
    uint32_t j = 0;
    for (uint32_t i = 0; i < nb; i++) for (int v = 0; v < 3; v++) for (int z = 0; z < 2; z++) {   /* nothing drawn from beyond the clipper's window */
        const float c = ff(B[i].v[v][1 + z]);
        if (c < S.g[2 * z] - 2.0f || c > S.g[2 * z + 1] + 2.0f) { if (bad++ < 12) printf("NEAR_EQ case %lu form %lu n %lu: triangle %lu has %c %d beyond the window %d .. %d\n", (unsigned long)cases, (unsigned long)form, (unsigned long)n, (unsigned long)i, "xy"[z], (int)c, (int)S.g[2 * z], (int)S.g[2 * z + 1]); return; }
    }
    for (uint32_t i = 0; i < nb; i++) {
        uint32_t f = j < na ? odd & (A[j].par ^ B[i].par) : 64;
        for (int v = 0; v < 3 && j < na; v++) f |= vdiff(B[i].v[v], A[j].v[v]);
        if (!f) { j++; continue; }
        extra++;
        uint32_t all = 15;
        for (int v = 0; v < 3; v++) { const float x = ff(B[i].v[v][1]), y = ff(B[i].v[v][2]); uint32_t w = 0;
            for (int z = 0; z < 4; z++) { const float g0 = S.g[z & 2], kk = (S.g[(z & 2) + 1] - g0) * (0.5f / GSW), oo = g0 - (GSC - GSW) * kk, g = S.wk ? (S.win[z] + (z & 1 ? 2.0f : -2.0f)) * kk + oo : S.g[z];
                const float p = z & 2 ? y : x; w |= (uint32_t)(z & 1 ? p > g - 0.05f : p < g + 0.05f) << z; }
            all &= w; }
        if (!all) { if (bad++ < 12) printf("NEAR_EQ case %lu form %lu n %lu: triangle %lu of %lu is not the reference's %lu of %lu, faults %lx\n", (unsigned long)cases, (unsigned long)form, (unsigned long)n, (unsigned long)i, (unsigned long)nb, (unsigned long)j, (unsigned long)na, (unsigned long)f); return; }
    }
    if (j != na && bad++ < 12) printf("NEAR_EQ case %lu form %lu n %lu: triangle %lu of %lu is missing (%lu of ours)\n", (unsigned long)cases, (unsigned long)form, (unsigned long)n, (unsigned long)j, (unsigned long)na, (unsigned long)nb);
}
NI uint32_t new_tests(const dc_nnmesh_pk_t *const t) { return tests(t); }
static void spheres(void) {             /* the seven sphere tests: the same bits; planes near the sphere, zero, huge and with NaN */
    uint32_t diff = 0, set = 0; uint64_t to = 0, tm = 0; static float q[7][5];
    for (int c = 0; c < 40000; c++) {
        dc_nnmesh_pk_t t; for (int i = 0; i < 3; i++) t.q[i] = (uint16_t)rnd(); t.r = (uint16_t)(rnd() >> (rnd() & 15)); t.rs = (uint16_t)(rnd() % (t.r + 1u));
        for (int i = 0; i < 7; i++) {
            float d = 0; for (int j = 0; j < 3; j++) { q[i][j] = rf(-1, 1); d += q[i][j] * (float)t.q[j]; } q[i][3] = rf(-2, 2);
            q[i][4] = rnd() & 1 ? -d - q[i][3] * (float)(i == 6 ? t.rs : t.r) + rf(-1, 1) * (rnd() & 1 ? 100.0f : 0.01f) : rf(-60000, 60000);
            if (!(rnd() & 63)) { union { uint32_t u; float f; } x = { 0x7F800000u }; q[i][rnd() % 5] = rnd() & 1 ? 0.0f : rnd() & 1 ? 3.0e38f : x.f; }
            for (int j = 0; j < 5; j++) S.p[i][j] = j < 4 ? q[i][j] : -q[i][j];
        }
        const uint64_t t0 = timer_ns_gettime64(); const uint32_t a = ref_tests(&t, q); const uint64_t t1 = timer_ns_gettime64(); const uint32_t b = new_tests(&t);
        tm += timer_ns_gettime64() - t1; to += t1 - t0;
        if (a != b && diff++ < 5) printf("NEAR_EQ spheres %d: %02lx, reference %02lx\n", c, (unsigned long)b, (unsigned long)a);
        set += (uint32_t)__builtin_popcount(a);
    }
    printf("NEAR_EQ spheres: 40000 cases, %lu bits set, %lu differ; ns %lu -> %lu\n", (unsigned long)set, (unsigned long)diff, (unsigned long)(to / 40000), (unsigned long)(tm / 40000));
}
/* the skinned vertices' loops against the ones a strip vertex had at 5b081e326 (near_eq.sh renames them): x, y, 1 / w within 6 float steps (FSRRA), the fog byte
 * within 1, normals and colours every bit; the count of dc_skin_p1 / _p2: none that lies outside; dc_skin_e: the uv every bit, the rest copied, nothing else written */
typedef struct { uint16_t b, a; float p[3]; int16_t uv[2], n[3]; uint16_t w; } orec_t;
typedef struct { float fa, fb, ua, ub, va, vb, qm, qh; uint32_t fogmask, x80; const float *mb; float w1; const float *lb, *rb, *L; } ok_t;
uint32_t ref_dc_skin_p(const ok_t *k, const orec_t *rec, uint32_t *d, uint32_t n, uint32_t eol);
void ref_dc_skin_c(const float *C, const float *l, uint32_t *d, uint32_t n, uint32_t or_);
void ref_dc_skin_n(const ok_t *k, const orec_t *rec, float *l, uint32_t n);
static uint32_t steps(const uint32_t a, const uint32_t b) { const int32_t d = (int32_t)((a ^ (uint32_t)((int32_t)a >> 31 & 0x7FFFFFFF)) - (b ^ (uint32_t)((int32_t)b >> 31 & 0x7FFFFFFF))); return (uint32_t)(d < 0 ? -d : d); }
static void skin(void) {
    enum { N = DC_NM1_VMAX };
    static float mm[8 * 16] __attribute__((aligned(32))), la[3 * (N + 4)] __attribute__((aligned(32))), LM[16] __attribute__((aligned(32))), one[16] __attribute__((aligned(32)));
    static orec_t r[N + 2]; static dc_nm1_sk_t q[N + 4]; static dc_nm1_ev_t e[N + 2];
    static uint32_t A[8 * (N + 3)] __attribute__((aligned(32))), B[8 * (N + 3)] __attribute__((aligned(32))), V[6 * (N + 4)] __attribute__((aligned(32)));
    uint32_t dp = 0, dn = 0, dc = 0, de = 0, dk = 0, de1 = 0, de3 = 0, far = 0, most[2] = { 0, 0 }, vs = 0, good = 0;
    static const float w1 = 1.0f / 65535.0f;
    for (int c = 0; c < 8000; c++) {
        const uint32_t n = 1 + rnd() % N, two = rnd() & 1, a = rnd() & 7, b = two ? (a + 1 + rnd() % 7) & 7 : a, o = rnd() & 0xFF000000u;
        ok_t K = { rf(-1e9f, 1e9f), rf(-1e9f, 1e9f), rf(-3, 3), rf(-3, 3), rf(-3, 3), rf(-3, 3), rf(0, 0.1f), rf(0.001f, 0.1f), 0xFF000000u, 0x80000000u, mm, w1, NULL, mm, LM };
        const dc_skin_k_t k = { K.fa, K.fb, K.qm, 2000.0f / K.qh, 4.0e6f, w1, K.fogmask, K.x80 };
        const float uv[4] = { K.ua, K.ub, K.va, K.vb };
        if (!(c & 15)) {
            for (int i = 0; i < 128; i++) mm[i] = rf(-2, 2) * (i % 4 == 3 ? 0.1f : 100.0f) + (i % 16 == 15 ? 20.0f : 0.0f);
            for (int i = 0; i < 16; i++) LM[i] = i % 4 == 3 ? (float)(i == 15) : rf(-1, 1);
        }
        for (uint32_t i = 0; i < n + 1; i++) {
            r[i].b = (uint16_t)(64 * b); r[i].a = (uint16_t)(64 * a); r[i].w = q[i].w = two ? (uint16_t)rnd() : 0;
            for (int j = 0; j < 3; j++) { r[i].p[j] = q[i].p[j] = rf(-10, 10); r[i].n[j] = q[i].n[j] = (int16_t)rnd(); }
            r[i].uv[0] = e[i].uv[0] = (int16_t)rnd(); r[i].uv[1] = e[i].uv[1] = (int16_t)rnd(); e[i].o = (uint16_t)(24 * i);
        }
        for (uint32_t i = 0; i < 6 * (N + 4); i++) V[i] = i % 6 ? rnd() : 0xE0000000u;
        for (uint32_t i = 0; i < 8 * (N + 3); i++) A[i] = B[i] = rnd();
        ref_dc_skin_p(&K, r, A + 8, n, 0);
        uint32_t ok;
        const dc_nm1_run_t run[2] = { { (uint8_t)a, (uint8_t)b, (uint16_t)n } };   /* (several runs: tests/sh4/skin_runs.sh) */
        ok = (two ? dc_skin_p2 : dc_skin_p1)(&k, q, V, run, 1, mm);
        K.lb = two ? NULL : mm; ref_dc_skin_n(&K, r, la, n);
        if (two) { dc_skin_n2(q->n, nl, run, 1, mm, &w1); dc_strip_xm(LM); }
        ref_dc_skin_c(one, la, A + 8, n, o); for (int i = 0; i < 16; i++) one[i] = SL.C[i];
        ref_dc_skin_c(one, la, A + 8, n, o); if (two) dc_skin_lf(one, nl, V, n, o); else dc_skin_lc(one, q->n, V, run, 1, mm, o);
        for (uint32_t i = 0; i < n; i++) dn += V[6 * i + 4] != A[8 + 8 * i + 6];   /* light and colour in one */
        dc_skin_e(e, V, B + 8, n, uv);
        {   /* dc_skin_e1, _e3: the colours of a second layer in the command words' place; e1 as e, e3's u v within FTRV's error of the products */
            static uint32_t D[8 * (N + 3)] __attribute__((aligned(32))); static uint32_t W[6 * (N + 4)] __attribute__((aligned(32)));
            const float M[16] __attribute__((aligned(8))) = { K.ua, K.fa * 1e-9f, 0, 0, K.fb * 1e-9f, K.va, 0, 0, K.ub, K.vb };
            memcpy(W, V, sizeof W); for (uint32_t i = 0; i < n; i++) W[6 * i] = rnd();
            for (uint32_t i = 0; i < 8 * (N + 3); i++) D[i] = i < 8 || i >= 8 + 8 * n ? B[i] : rnd();
            dc_skin_e1(e, W, D + 8, n, uv); de1 += memcmp(B, D, sizeof D) != 0;
            for (uint32_t i = 8; i < 8 + 8 * n; i++) D[i] = rnd();
            dc_skin_e3(e, W, D + 8, n, M);
            for (uint32_t i = 0; i < n; i++) {
                const uint32_t *const y = D + 8 + 8 * i, *const v = W + 6 * i; const float *const f = (const float *)y, a = (float)e[i].uv[0], b = (float)e[i].uv[1];
                const float gu = (a * M[0] + b * M[4]) + M[8], gv = (a * M[1] + b * M[5]) + M[9], t = 4.0e-7f * (fabsf(a) + fabsf(b) + 1.0f) * 3.0f;
                de3 += y[0] != 0xE0000000u || y[1] != v[1] || y[2] != v[2] || y[3] != v[3] || y[6] != v[0] || y[7] != v[5] || !(fabsf(f[4] - gu) <= t && fabsf(f[5] - gv) <= t);
            }
            de3 += memcmp(B, D, 32) != 0 || memcmp(B + 8 + 8 * n, D + 8 + 8 * n, sizeof D - 32 - 32 * n) != 0;
        }
        uint32_t out = 0;
        for (uint32_t i = 0; i < n; i++) {
            const uint32_t *const x = A + 8 + 8 * i, *const y = B + 8 + 8 * i; const float *const f = (const float *)y;
            uint32_t m = 0; for (int j = 1; j < 4; j++) { const uint32_t t = steps(x[j], y[j]); if (t > m) m = t; }
            const float w = 1.0f / ((const float *)x)[3];
            if (w > 1.0f) { if (m > most[two]) most[two] = m; dp += m > 6u; const int32_t g = (int32_t)(x[7] >> 24) - (int32_t)(y[7] >> 24); dp += g > 1 || g < -1; } else far++;
            dc += x[6] != y[6]; de += x[4] != y[4] || x[5] != y[5] || y[0] != 0xE0000000u;
            out += !(fabsf(f[1]) <= 2048.0f && fabsf(f[2]) <= 2048.0f && fabsf(f[3] - k.qm) <= K.qh * 1.0001f);
        }
        de += memcmp(A, B, 32) != 0 || memcmp(A + 8 + 8 * n, B + 8 + 8 * n, sizeof A - 32 - 32 * n) != 0;
        dk += ok > n - out; good += ok; vs += n;
    }
    printf("NEAR_EQ skin: 8000 runs, %lu vertices, %lu inside, %lu behind or near; position / fog %lu wrong (at most %lu, two bones %lu steps), inside %lu, normals %lu, colours %lu, entries %lu, second layer %lu + %lu differ\n", (unsigned long)vs, (unsigned long)good, (unsigned long)far,
           (unsigned long)dp, (unsigned long)most[0], (unsigned long)most[1], (unsigned long)dk, (unsigned long)dn, (unsigned long)dc, (unsigned long)de, (unsigned long)de1, (unsigned long)de3);
}
/* dc_strip_f / _n, dc_lit_f / _n (the batch cut into up to four, in one call) against the loops with a divide: x, y, 1 / w within 4 float steps (FSRRA), the fog byte within 1, the rest equal */
typedef void (*vloop_t)(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, uint32_t eol); typedef void (*vnew_t)(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, const uint32_t *ends);
void ref_dc_strip_f(const dc_strip_k_t *, const uint32_t *, uint32_t *, uint32_t); void ref_dc_strip_n(const dc_strip_k_t *, const uint32_t *, uint32_t *, uint32_t);
void ref_dc_lit_f(const dc_strip_k_t *, const uint32_t *, uint32_t *, uint32_t); void ref_dc_lit_n(const dc_strip_k_t *, const uint32_t *, uint32_t *, uint32_t);
static void vloops(void) {
    static const struct { vloop_t a; vnew_t b; } F[4] = { { ref_dc_strip_f, dc_strip_f }, { ref_dc_strip_n, dc_strip_n }, { ref_dc_lit_f, dc_lit_f }, { ref_dc_lit_n, dc_lit_n } };
    static uint32_t A[8 * (DC_NM1_VMAX + 2)] __attribute__((aligned(32))), B[8 * (DC_NM1_VMAX + 2)] __attribute__((aligned(32)));
    uint32_t diff = 0, vs = 0, st = 0, fg = 0;
    for (int c = 0; c < 20000; c++) {
        const uint32_t v = rnd() & 3, n = 1 + rnd() % DC_NM1_VMAX, cut = rnd() & rnd() & rnd() & ((1u << n) - 1u) & ~1u, eol = (rnd() & rnd() & ((1u << n) - 1u)) | 1u << n | cut;
        uint32_t ends[DC_NM1_VMAX + 2], ne = 0;
        for (uint32_t a = 0, b = 1; b <= n; b++) if ((cut | 1u << n) >> b & 1) { ends[ne++] = eol >> (a + 1) & ((1u << (b - a)) - 1u); a = b; }
        ends[ne] = 0;
        dc_strip_k_t K = S.k; f32a *const kf = (f32a *)&K;
        for (int i = 0; i < 6; i++) kf[i] = rf(-3, 3);
        kf[0] = rf(-1e9f, 1e9f); kf[1] = rf(-1e9f, 1e9f); K.cm = rnd(); K.co = rnd(); K.fogmask = v & 1 ? 0 : 0xFF000000u; K.x80 = 0x80000000u;
        if (!(c & 15)) { for (int i = 0; i < 16; i++) S.M[i] = rf(-2, 2) * (i % 4 == 3 ? 0.1f : 100.0f) + (i == 15 ? 20.0f : 0.0f); }
        for (uint32_t i = 0; i < 6 * (DC_NM1_VMAX + 4); i++) rec[i] = rnd();
        for (uint32_t i = 0; i < n; i++) for (int j = 1; j < 4; j++) ((f32a *)rec)[(v < 2 ? 5 : 6) * i + (uint32_t)j] = rf(-10, 10);
        for (uint32_t i = 0; i < 8 * (DC_NM1_VMAX + 2); i++) A[i] = B[i] = rnd();
        dc_strip_xm(S.M); F[v].a(&K, rec, A + 8, eol); dc_strip_xm(S.M); F[v].b(&K, rec, B + 8, ends); vs += n;
        if (v > 1) for (uint32_t i = 1; i <= n; i++) A[8 * i + 6] = B[8 * i + 6] = 0;   /* the lit ones leave the colour word: whatever MOVCA.L had there */
        for (uint32_t i = 1; i <= n; i++) {
            for (uint32_t j = 1; j < 4; j++) { const uint32_t e = dist(A[8 * i + j], B[8 * i + j]); if (e > st) st = e; if (e <= 4) A[8 * i + j] = B[8 * i + j]; }
            if (((A[8 * i + 7] >> 24) - (B[8 * i + 7] >> 24) + 1) <= 2) { fg += A[8 * i + 7] != B[8 * i + 7]; A[8 * i + 7] = B[8 * i + 7]; }
        }
        if (memcmp(A, B, sizeof A) && diff++ < 5) {
            uint32_t w = 0; while (w < sizeof A / 4 - 1 && A[w] == B[w]) w++;
            printf("NEAR_EQ loop %lu n %lu: first word %ld: %08lx, reference %08lx\n", (unsigned long)v, (unsigned long)n, (long)w - 8, (unsigned long)B[w], (unsigned long)A[w]);
        }
    }
    printf("NEAR_EQ vertex loops: 20000 batches, %lu vertices, %lu differ; x y 1/w at most %lu steps, fog one off %lu\n", (unsigned long)vs, (unsigned long)diff, (unsigned long)st, (unsigned long)fg);
}
/* cut() alone with entries and records that do not belong together: polygons that cross themselves, up to 16 points; `left` and the chunk's end anywhere */
static void cuts(void) {
    uint32_t pts = 0, not_ = 0, asd = 0, diff = 0, uvs = 0; static uint32_t e[24] __attribute__((aligned(32)));
    S.k.cm = ~0u; S.k.co = 0;                                     /* (a whole vertex is its entry's bits, masked already; the reference masks here) */
    for (int c = 0; c < 40000; c++) {
        const uint32_t f = 1 + rnd() % 7, rev = rnd() & 1; ref_cv_t T[3];
        for (int i = 0; i < 16; i++) S.M[i] = 0;
        S.M[0] = S.M[5] = S.M[11] = 1; dc_strip_xm(S.M);
        for (uint32_t i = 0; i < 3; i++) {
            f32a *const v = (f32a *)e + 8 * i, *const q = (f32a *)rec + 5 * i; const uint32_t h = rnd();
            const float x = rnd() & 7 ? S.g[h & 1] + (h & 2 ? 100.0f : -100.0f) : rf(-9e3f, 9e3f), y = rnd() & 7 ? S.g[2 + (h >> 2 & 1)] + (h & 8 ? 100.0f : -100.0f) : rf(-9e3f, 9e3f);
            e[8 * i] = 0xE0000000u; v[1] = x; v[2] = y; v[3] = rf(0.01f, 1); v[4] = rf(-9, 9); v[5] = rf(-9, 9); e[8 * i + 6] = rnd(); e[8 * i + 7] = 0;
            const uint32_t m = rnd(); const int in = (int)(f >> i & 1);   /* the point at w = lo half way between a vertex in front and one at 0: anywhere */
            q[1] = in ? 2 * S.r->lo * (S.g[m & 1] + (m & 2 ? 100.0f : -100.0f)) : 0; q[2] = in ? 2 * S.r->lo * (S.g[2 + (m >> 2 & 1)] + (m & 8 ? 100.0f : -100.0f)) : 0; q[3] = in ? 2 * S.r->lo : 0;
            T[i].x = q[1]; T[i].y = q[2]; T[i].w = q[3]; T[i].u = v[4]; T[i].v = v[5]; T[i].c = e[8 * i + 6]; memcpy(T[i].e, e + 8 * i, 16); T[i].o = ref_beyond(x, y);
        }
        ref_most = 0;
        const uint32_t a = (uint32_t)(ref_cut(refb, T, f, rev) - refb) >> 3, p = a ? (a >> 1) + 2 : 0, left = rnd() & 3 ? 288 : rnd() % 40, o = rnd() % (CH + 1);
        if (p > pts) pts = p;
        if (over_chunk()) { diff++; continue; }
        for (uint32_t i = 0; i < 8 * 40; i++) pool[8 * CH + i] = 0xDEADBEEF;
        uint32_t *const d = pool + 8 * o, *const x = cut(d, pool + 8 * CH, left, e, rec, 5, f, rev), *const w = a <= left && a > CH - o ? aside : d;
        const uint32_t want = a <= left ? a : 0; uint32_t k = x != w + 8 * want; not_ += a > left; asd += w != d;
        for (uint32_t i = 0; i < 8 * want; i++) {                   /* u v of the triangle's own vertices: their entry's bits, the reference has u q / q */
            if (w[i] == refb[i] || (i & 7) == 7) continue;
            const uint32_t q = (i & 7) == 4 || (i & 7) == 5 ? dist(w[i], refb[i]) : ~0u;
            if (q > uvs && q != ~0u) uvs = q;
            k |= q > 4;
        }
        for (uint32_t i = 0; i < 8 * 40; i++) k |= pool[8 * CH + i] != 0xDEADBEEF;
        if (k && diff++ < 5) printf("NEAR_EQ cut case %d front %lu left %lu at %lu: end %ld, reference %lu entries\n", c, (unsigned long)f, (unsigned long)left, (unsigned long)o, (long)(x - w) / 8, (unsigned long)a);
    }
    printf("NEAR_EQ cuts: 40000 polygons, up to %lu points, %lu refused, %lu over a chunk's end, %lu differ; u v at most %lu steps\n", (unsigned long)pts, (unsigned long)not_, (unsigned long)asd, (unsigned long)diff, (unsigned long)uvs);
}
/* planes: its planes against the C before it.  A test may cull less by the slack's difference, never more */
static void plane_eq(void) {
    static float g[4], w[4] __attribute__((aligned(8))) = { 1726, 2370, 1822, 2274 };
    uint32_t bad_ = 0, less_ = 0; float md = 0, ms = 0; uint64_t to = 0, tn_ = 0;
    for (int c = 0; c < 20000; c++) {
        if (!(c & 255)) { w[0] = rf(-2, 1800); w[1] = w[0] + rf(100, 700); w[2] = rf(-2, 1800); w[3] = w[2] + rf(100, 700); }
        S.r->fam = rnd() & 1 ? DC_STRIP_NC : DC_STRIP_CLIP;
        const float f = rf(200, 900), sc = rf(0.01f, 3), o = (rnd() & 15) ? 1.0f : 0.0f;       /* o 0: orthographic */
        for (int j = 0; j < 4; j++) { const float a = rf(-1, 1) * (j == 3 ? 300.0f : 1.0f), b = rf(-1, 1) * (j == 3 ? 300.0f : 1.0f), d = rf(-1, 1) * (j == 3 ? 300.0f : 1.0f) * o + (j == 3 ? 1.0f - o : 0.0f);
            S.r->R[0][j] = (a * f + 2048 * d) * sc; S.r->R[1][j] = (b * f + 2048 * d) * sc; S.r->R[2][j] = d; S.r->R[3][j] = d * sc; }
        for (int i = 0; i < 3; i++) g[i] = rf(-500, 500);
        g[3] = rf(0.0005f, 0.02f);
        const float *const win = rnd() & 31 ? w : NULL;
        const uint64_t t0 = timer_ns_gettime64(); ref_planes(g, win); const uint64_t t1 = timer_ns_gettime64(); planes(g, win); const uint64_t t2 = timer_ns_gettime64();
        to += t1 - t0; tn_ += t2 - t1;
        uint32_t k = 0;
        for (int i = 0; i < 7; i++) {
            float m = fabsf(O.p[i][3]); for (int j = 0; j < 3; j++) m += fabsf(O.p[i][j]);
            for (int j = 0; j < 4; j++) { const float e = fabsf(O.p[i][j] - S.p[i][j]); if (win && m > 1e-6f && m < 1e25f && e / m > md) md = e / m; k |= !(e <= m * 4e-6f + 1e-13f); }
            if (i == 4 && O.gk > 1e25f) k &= ~1u;
            if (i == 4 || i == 5) continue;                       /* (range() sets their last) */
            const float sl = i < 4 && win ? (O.p[i][4] + ((i & 1 ? 1.0f : -1.0f) * (S.G[i >> 1][3] - w[i] * S.G[2][3]))) : 0.0f, e = S.p[i][4] - O.p[i][4];   /* the old slack */
            if (i < 4 && win && sl > 0) { if (e / sl > ms) ms = e / sl; k |= (uint32_t)!(e >= sl * -0.05f && e <= sl * 25.0f) << 1; less_ += e < 0; } else if (i == 6 || !win) k |= (uint32_t)!(fabsf(e) <= 1e-5f * (fabsf(O.p[i][4]) + O.e * 1e5f)) << 2;
        }
        k |= (uint32_t)!(fabsf(O.gk - S.gk) <= O.gk * 1e-5f || (O.gk > 1e25f && S.gk > 1e25f)) << 3 | (uint32_t)!(fabsf(O.n - S.n) <= O.n * 1e-5f + 1e-13f) << 4 | (uint32_t)!(fabsf(O.e - S.e) <= O.e * 1e-5f) << 5;
        dc_nnmesh_pk_t t = { .q = { 1, 2, 3 }, .r = 5 };
        inwin(&t, g); for (int i = 0; i < 2; i++) k |= (uint32_t)!(fabsf(O.gn[i] - S.gn[i]) <= O.gn[i] * 1e-5f) << 6;
        if (k && bad_++ < 4) { printf("NEAR_EQ planes case %d: faults %lx, win %d fam %lu\n", c, (unsigned long)k, win != NULL, (unsigned long)S.r->fam);
            for (int i = 0; i < 7; i++) printf("  %d: %d %d %d %d %d / %d %d %d %d %d (10^-6)\n", i, (int)(S.p[i][0] * 1e6f), (int)(S.p[i][1] * 1e6f), (int)(S.p[i][2] * 1e6f), (int)(S.p[i][3] * 1e6f), (int)(S.p[i][4] * 1e6f), (int)(O.p[i][0] * 1e6f), (int)(O.p[i][1] * 1e6f), (int)(O.p[i][2] * 1e6f), (int)(O.p[i][3] * 1e6f), (int)(O.p[i][4] * 1e6f)); }
    }
    printf("NEAR_EQ planes: 20000 cases, %lu differ; a normal by %d/10^9 of its length, slack by up to %d/100 of the old, %lu a hair under it; ns %lu -> %lu\n", (unsigned long)bad_, (int)(md * 1e9f), (int)(ms * 100), (unsigned long)less_, (unsigned long)(to / 20000), (unsigned long)(tn_ / 20000));
}
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    for (int rm = 1; rm >= 0; rm--) for (int on = 0; on < 2; on++) {       /* the game's rounding (toward zero), then to nearest */
        __builtin_sh_set_fpscr((__builtin_sh_get_fpscr() & ~3u) | (uint32_t)rm | 1u << 18);
        for (int i = 0; i < 256; i++) at[i] = (uint8_t)(255 - i);
        if (on) { irq_set_handler(EXC_TMU1_TUNI1, isr, NULL); TMU_TCOR1 = TMU_TCNT1 = 50000000u / (4u * 10000u); TMU_TCR1 = 0x0020u; irq_set_priority(IRQ_SRC_TMU1, 15); TMU_TSTR = TMU_TSTR | 2u; }
        extra = bad = cnt = ents = cases = none = spl = mu = mq = 0; mxy = 0; tr = tn = 0; sd = 0x1234567u + (uint32_t)on;
        for (int i = 0; i < 20000; i++) one(NULL);
memset(big, 0, sizeof big); most = 0;
        for (uint32_t i = 0; i < 100 * NCT; i++) one(CT[i % NCT]);
        printf("NEAR_EQ window corners: %lu cases, largest cut %lu points; 9 points %lu, 10 points %lu\n", (unsigned long)(100 * NCT), (unsigned long)most, (unsigned long)big[9], (unsigned long)big[10]);
        cuts(); plane_eq(); spheres(); skin(); vloops();
        if (on) { TMU_TSTR = TMU_TSTR & ~2u; TMU_TCR1 = 0; irq_set_priority(IRQ_SRC_TMU1, 0); }
        printf("NEAR_EQ words not the same bits: command %lu, x %lu, y %lu, 1/w %lu, u %lu, v %lu, colour %lu, fog %lu\n", (unsigned long)wd[0], (unsigned long)wd[1], (unsigned long)wd[2], (unsigned long)wd[3], (unsigned long)wd[4], (unsigned long)wd[5], (unsigned long)wd[6], (unsigned long)wd[7]);
        memset(wd, 0, sizeof wd);
        printf("NEAR_EQ rounding %d interrupts %lu: %lu cases (%lu empty, %lu over a chunk's end), %lu entries; another count %lu, triangles outside %lu, bad %lu; most: 1/w %lu steps, x y %d/10^6, u v %lu/10^7; ns per case %lu -> %lu\n", rm, (unsigned long)irqs,
               (unsigned long)cases, (unsigned long)none, (unsigned long)spl, (unsigned long)ents, (unsigned long)cnt, (unsigned long)extra, (unsigned long)bad, (unsigned long)mq, (int)(mxy * 1e6f), (unsigned long)mu, (unsigned long)(tr / cases), (unsigned long)(tn / cases));
    }
    printf("NEAR_EQ DONE\n");
    for (;;) thd_sleep(100);
}
