/* The quad packet of dc_particle.c (22 quadwords, dc_quad.c) against the same codes in its three former packets through the VU1 kernels' C passes, over
 * ta_stub.c: TA entries, VIF / VU state for what follows.  TEST ONLY (tests/vu1/quad_eq.sh) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include VU1_C
#include "dc_vu1_ta.h"
#include "dc_quad.h"
static uint32_t gifs, dropped;
const dc_vu1_prog_t dc_vu0_progs[1]; const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i; uint32_t dc_vu0_vi[32];
void dc_gif_stream(const uint64_t *p, uint32_t q) { (void)p; (void)q; gifs++; }
int gs_pvr_prmode(uint32_t v) { (void)v; return 1; }
void ta_stub_reset(void); const uint32_t *ta_stub_pool(uint32_t *n); void ta_stub_eol(void);
extern float ta_stub_win[6], ta_stub_zf; extern int ta_stub_off;
/* dc_strip.c's part of the init note: only its presence is asked */
uint32_t dc_strip_run(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *h, const struct dc_nnmesh_pk *t, uint32_t n, const uint32_t **p, const uint32_t top[2]) { abort(); }
uint32_t dc_strip_rec(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *h, const uint32_t **p, const uint32_t t[2]) { abort(); }
uint32_t dc_strip_lit(dc_vu1_t *v, uint32_t f, const struct dc_nm1 *h, const uint32_t t[2]) { abort(); }
/* the kernels' run helpers are SH-4 only: the same over the stub */
uint32_t dc_vu1n_run_room(const uint32_t *tag) { return dc_vu1_ta_sopen && gs_pvr_vu_fuse2(tag, &dc_vu1n_fb_k, 1) ? 1000 : 0; }
int dc_vu1n_run_open(const uint32_t *tag, int st) {
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    if (!gs_pvr_vu_open(tag, k, st)) return 0;
    ++dc_vu1n_fb_gen; k->ntri = 0; k->pre = 0; k->last = NULL; return 1;
}
static float rf(float a, float b) { return a + (b - a) * (float)(rand() / (double)RAND_MAX); }
static uint32_t cl = 4, wl = 4; static unsigned vc[128], ub, mb;
static void con(uint32_t ad, const void *p, uint32_t n) {
    static uint32_t w[4 * 40]; w[0] = 0x01000404u; w[1] = w[2] = 0; w[3] = 0x6C000000u | n << 16 | ad; memcpy(w + 4, p, 16 * n);
    if (dc_vu1_packet(w, n + 1, &cl, &wl) != DC_PKT_CONST) abort();
}
static float nr = 1;                           /* the near plane; the depth's line: clip z / w = 1 there, -1 at 65536 */
#define ZB (2 / (1 / nr - 1 / 65536.0f))
#define ZA (1 - ZB / nr)
static void material(int seed, int cull) {
    srand(seed);
    float f[4][4] = { { 0 } }; uint32_t u[2][4] = { { 0x8001, 0x10000000, 0xE, 0 }, { 0, 0, 0x1B, 0 } };
    con(504, u, 2);
    const float g[2][4] = { { 0, 0, cull ? cull > 0 ? 1 : -1 : 0, nr }, { 4095, 4095, 2048, 65536.0f } }; con(506, g, 2);
    const float s[2][4] = { { 320, -224, 8388607, 1 }, { 2048, 2048, 8388607, 2040 } }; con(730, s, 2);
    float o[2][4] = { { rf(-1, 1), rf(-1, 1), 0, rf(200, 400) }, { rf(.5, 2), rf(.5, 2), 0, rf(-2000, 100) } }; if (seed & 1) { o[0][3] = 200; o[1][3] = 0; } con(218, o, 2);
    f[0][0] = 0; uint32_t on[4] = { 1, 0x3002C000u, 0, seed & 1 ? 0x43480000u : 0x437F0000u }; con(220, on, 1);   /* (y, w: the library's polygons, a fan, and their fog) */
    const float c[4][4] = { { 1, 1, 1, 1 }, { 1, 1, 1, 1 }, { 0 }, { 0, 128, 128, 0 } }; con(496, c, 4);
    float id[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 }; con(1008, id, 4); con(1016, id, 4); con(1020, id, 4);
}
static uint32_t col_n;                         /* quads through the near plane with four colours */
/* what is left of the quad behind the near plane lies inside the clipper's window */
static int near_only(const float *m, const uint32_t *w) {
    float c[4][3]; int in = 0, cut = 0;
    for (int i = 0; i < 4; i++) { const float *f = (const float *)(w + 36 + 12 * i); for (int k = 0; k < 3; k++) { const int l = k == 2 ? 3 : k; c[i][k] = m[l] * f[0] + m[4 + l] * f[1] + m[12 + l]; } in += c[i][2] > nr; }
#define WIN(x, y, w) (fabsf(320 * (x)) < 1900 * (w) && fabsf(224 * (y)) < 1900 * (w))
    if (!in || in == 4) return 0;
    for (int i = 0; i < 4; i++) {
        if (c[i][2] > nr && !WIN(c[i][0], c[i][1], c[i][2])) return 0;
        for (int j = 0; j < i; j++) if ((c[i][2] > nr) != (c[j][2] > nr)) { const float u = (nr - c[i][2]) / (c[j][2] - c[i][2]); cut++;
            if (!WIN(c[i][0] + (c[j][0] - c[i][0]) * u, c[i][1] + (c[j][1] - c[i][1]) * u, nr)) return 0; }
    }
    return cut > 0;
}
static void quad(uint32_t *w, int kind) {      /* kind: 0 on the screen, 1 anywhere, 2 through the near plane */
    memset(w, 0, 88 * 4);
    float *m = (float *)w + 4;
    const int steep = kind == 2 && rand() % 3 == 0;   /* small and close: the near plane alone cuts most of these */
    const float sz = steep ? rf(.5f, 4) * nr : rf(.1f, 60), d = steep ? nr + rf(-.3f, .3f) * sz : kind == 2 ? rf(-2, 4) : rf(5, 900), a = rf(0, 6.28f), e = kind ? 3 : .7f, tl = steep ? .8f : .02f;
    m[0] = sz * cosf(a); m[1] = sz * sinf(a); m[4] = -sz * sinf(a); m[5] = sz * cosf(a); m[10] = 1; m[3] = rf(-tl, tl) * sz; m[7] = rf(-tl, tl) * sz;
    m[12] = rf(-e, e) * d; m[13] = rf(-e, e) * d; m[2] = ZA * m[3]; m[6] = ZA * m[7]; m[14] = ZA * d + ZB; m[15] = d;
    w[0] = 0x01000404u; w[3] = 0x6C0401FCu; w[20] = 0x03000000u; w[21] = 0x02000200u; w[22] = 0x14000000u; w[24] = 0x01000404u; w[27] = 0x6C0E0200u;
    w[28] = 4; w[31] = 832; w[32] = 0x8004; w[33] = 0x30024000u; w[34] = 0x412;
    for (int i = 0; i < 4; i++) {
        uint32_t *v = w + 36 + 12 * i; float *f = (float *)v;
        f[0] = i & 2 ? .5f : -.5f; f[1] = i & 1 ? .5f : -.5f; f[8] = i & 2 ? 1 : 0; f[9] = i & 1; f[8] += rf(0, 1); f[9] += rf(0, 1);
        for (int j = 0; j < 4; j++) v[4 + j] = i ? w[40 + j] : rand() % 129;
    }
    /* four colours only where the near plane alone cuts: at the window's edges the library takes colour (as fog, see picture) along the edge on the
     * screen, dc_quad.c in space, as the PVR does for the uncut quad */
    if (kind == 2 && near_only(m, w)) { col_n++; for (int i = 1; i < 4; i++) for (int j = 0; j < 4; j++) w[40 + 12 * i + j] = rand() % 129; }
    w[84] = 0x17000000u;
}
/* the same quad as the game's three streams (VIF codes), PRIM as the meshes' */
static void streams(const uint32_t *q) {
    static uint32_t c[64] __attribute__((aligned(16))); uint32_t *d = c + 3;
    *d++ = 0x01000404u; *d++ = 0x6C028000u; memcpy(d, q + 28, 32); d[5] = 0x300E4000u; d += 8; *d++ = 0x01000103u;
    *d++ = 0x78048002u; for (int i = 0; i < 4; i++, d += 3) memcpy(d, q + 36 + 12 * i, 12);
    *d++ = 0x7E04C003u; for (int i = 0; i < 4; i++) { const uint32_t *v = q + 40 + 12 * i; *d++ = v[0] | v[1] << 8 | v[2] << 16 | v[3] << 24; }
    *d++ = 0x74048004u; for (int i = 0; i < 4; i++, d += 2) memcpy(d, q + 44 + 12 * i, 8);
    *d++ = 0x17000000u;
    dc_vu1_vif1_run(c + 3, (uint32_t)(d - (c + 3)), vc, &ub, &mb, &cl, &wl);
}
/* the codes of a quad from an address that is no multiple of 16: no stream-direct match, one by one through the kernels */
static void codes(const uint32_t *q) {
    static uint32_t c[70] __attribute__((aligned(16))); memcpy(c + 2, q + 24, 256);
    dc_vu1_vif1_run(c + 2, 64, vc, &ub, &mb, &cl, &wl);
}
static uint32_t A[8 * 4096], B[8 * 4096], C[8 * 4096];
/* the depth samples a cut quad gives to the scene's fit: on the line of the projection */
static uint32_t zl_n, zl_bad, zl_far; static float zl_max;
static void zline(void) {
    const dc_vu1_ta_t *k = &dc_vu1n_fb_k;
    for (const float *f = (const float *)(k->d - 8 * k->npos); f < (const float *)k->d && dc_vu1_ta_sopen; f += 8)   /* the corners: inside the clipper's window */
        if (f[1] < -1721 || f[1] > 2361 || f[2] < -1947 || f[2] > 2427) zl_far++;
    const float z[2] = { k->zlo, k->zhi }, w[2] = { k->qlo, k->qhi };
    if (z[0] == 0 && z[1] == 0) return;
    for (int i = 0; i < 2; i++) { const double e = 8388607.0 * (ZA + (double)ZB * w[i]) + 8388607.0, d = fabs(e - z[i]); zl_n++; if (d > zl_max) zl_max = d;
        if (d > 64 && zl_bad++ < 4) printf("  depth: near %g, 1/w %g: %.0f, the line has %.0f\n", nr, w[i], z[i], e); }
}
/* the quads in one DC_QUADS packet: the corners and texture places of the first */
static const uint32_t *many(const uint32_t *q, uint32_t n) {
    static uint32_t w[DC_QUADS_HEAD + 64 * DC_QUADS_EACH] __attribute__((aligned(16)));
    w[0] = DC_QUADS; w[1] = n; w[2] = w[3] = 0;
    for (int i = 0; i < 4; i++) { memcpy(w + 4 + 3 * i, q + 36 + 12 * i, 12); w[16 + i] = q[44 + 12 * i]; w[20 + i] = q[45 + 12 * i]; }
    uint32_t *d = w + DC_QUADS_HEAD;
    for (uint32_t i = 0; i < n; i++, q += 88, d += DC_QUADS_EACH) {
        memcpy(d, q + 4, 64); d[16] = q[40] | q[41] << 8 | q[42] << 16 | q[43] << 24; d[17] = d[18] = d[19] = 0;
        ((float *)d)[17] = (float)(i & 3) * .25f; ((float *)d)[18] = (float)(i % 3) * .5f;
    }
    return w;
}
static uint32_t run(const uint32_t *q, int n, int one, uint32_t *out, uint32_t *state) {
    ta_stub_reset(); gifs = 0;
    if (one == 4) {
        if (dc_vu1_packet(many(q, n), (DC_QUADS_HEAD + DC_QUADS_EACH * n) / 4, &cl, &wl) != DC_PKT_QUADS) { printf("quad_eq: node packet not recognised\n"); exit(1); }
        if (dc_vu1_ta_sopen && dc_vu1n_fb_k.d > dc_vu1n_fb_k.dend) { printf("quad_eq: beyond the chunk\n"); exit(1); }
        n = 0;
    }
    for (int i = 0; i < n; i++, q += 88) {
        const uint32_t cq = dc_quad_stats.cut, dq = dc_quad_stats.drawn;
        if (one >= 2) {
            if (dc_vu1_packet(q, 5, &cl, &wl) != DC_PKT_CONST || dc_vu1_packet(q + 20, 1, &cl, &wl) != DC_PKT_INIT) abort();
            if (one == 2) streams(q); else { static uint32_t c[64] __attribute__((aligned(16))); memcpy(c, q + 24, 256); dc_vu1_vif1_run(c, 64, vc, &ub, &mb, &cl, &wl); }   /* 3: one V4-32 UNPACK */
            cl = wl = 4;
        } else if (one) { if (dc_vu1_packet(q, 22, &cl, &wl) != DC_PKT_QUAD) { printf("quad_eq: packet not recognised\n"); exit(1); }
            if (dc_quad_stats.cut != cq && dc_quad_stats.drawn != dq) zline();
            if (dc_vu1_ta_sopen && dc_vu1n_fb_k.d > dc_vu1n_fb_k.dend) { printf("quad_eq: beyond the chunk\n"); exit(1); } }
        else {
            if (dc_vu1_packet(q, 5, &cl, &wl) != DC_PKT_CONST || dc_vu1_packet(q + 20, 1, &cl, &wl) != DC_PKT_INIT) abort();
            codes(q);
        }
    }
    if (dc_vu1_ta_sopen) dc_vu1_ta_close();
    ta_stub_eol();
    uint32_t c; const uint32_t *p = ta_stub_pool(&c); memcpy(out, p, 32 * c);
    state[0] = dc_vu1.tpc; state[1] = dc_vu1.tops; state[2] = cl; state[3] = wl; state[4] = ta_stub_off ? 0 : gifs;   /* (a state that draws nothing: the kernels hand some to the GIF, which drops them) */
    dc_vu1_sync(); memcpy(state + 5, dc_vu1.vf[1], 64); memcpy(state + 21, dc_vu1.vf[24], 64); state[37] = dc_vu1.vi[6]; state[38] = dc_vu1.vi[7]; memcpy(state + 39, dc_vu1.vf[16], 8);
    return c;
}
/* the strips with a vertex on this side of every edge of the drawn area (quads behind the guard band are sent to the PVR by the kernels wherever they are) */
static uint32_t seen(uint32_t *p, uint32_t n) {
    uint32_t o = 0, a = 0, out = 15;
    for (uint32_t i = 0; i < n; i++) {
        const float x = ((float *)p)[8 * i + 1], y = ((float *)p)[8 * i + 2];
        out &= (uint32_t)(x < 0.0f) | (uint32_t)(x > 640.0f) << 1 | (uint32_t)(y < 0.0f) << 2 | (uint32_t)(y > 480.0f) << 3;
        if (p[8 * i] != 0xF0000000u) continue;
        if (!out) { memmove(p + 8 * o, p + 8 * a, 32 * (i + 1 - a)); o += i + 1 - a; } else dropped++;
        a = i + 1; out = 15;
    }
    return o + (n - a) * 100000;                                  /* (an open strip at the end: an error) */
}
/* quads cut by dc_quad.c have the kernels' picture, not their corners: at points of the screen the triangles in order, 1 / w, u, v, colour of each.  A
 * point nearer to an edge than 1/4 pixel in one of the two is not compared.  Colours to 3 steps (the kernels cut them to integers at the corners) */
static uint32_t px_n, px_skip, px_bad, px_cov; static float px_du, px_dc, px_dq, px_df;
static int hits(const uint32_t *p, uint32_t n, float X, float Y, float (*h)[8], int *edge) {
    int m = 0;
    for (uint32_t i = 0, a = 0; i < n; i++) {
        if (i >= a + 2) {
            const float *t[3] = { (const float *)p + 8 * (i - 2), (const float *)p + 8 * (i - 1), (const float *)p + 8 * i };
            double x[3], y[3], b[3], A = 0; for (int j = 0; j < 3; j++) { x[j] = t[j][1] - X; y[j] = t[j][2] - Y; }
            int in = 1, close = 0;
            for (int j = 0; j < 3; j++) { const int e = (j + 1) % 3, f = (j + 2) % 3; b[j] = x[e] * y[f] - x[f] * y[e]; A += b[j]; }
            for (int j = 0; j < 3; j++) { const int e = (j + 1) % 3, f = (j + 2) % 3; const double l = hypot(x[e] - x[f], y[e] - y[f]), d = (A < 0 ? -b[j] : b[j]) / (l > 0 ? l : 1); if (d < -.25) in = 0; else if (d < .25) close = 1; }
            if (in && close) *edge = 1;
            else if (in && m < 512) {
                double q = 0; float *o = h[m++]; memset(o, 0, 32);
                for (int j = 0; j < 3; j++) { b[j] /= A; q += b[j] * t[j][3]; }
                for (int j = 0; j < 3; j++) { const double w = b[j] * t[j][3] / q; const uint32_t c = ((const uint32_t *)t[j])[6];
                    o[1] += w * t[j][4]; o[2] += w * t[j][5]; for (int l = 0; l < 4; l++) o[3 + l] += w * (c >> 8 * l & 255); o[7] += w * (((const uint32_t *)t[j])[7] >> 24); }
                o[0] = q;
            }
        }
        if (p[8 * i] == 0xF0000000u) a = i + 1;
    }
    return m;
}
/* fog: compared where it is one value (odd rounds).  Else the kernels take it linear along the cut edge on the screen, dc_quad.c along the edge in space,
 * so its cut quad has the fog of the uncut one on the PVR */
static int picture(const uint32_t *a, uint32_t na, const uint32_t *b, uint32_t nb, int one) {
    static float ha[512][8], hb[512][8]; int bad = 0;
    for (int i = 0; i < 60; i++) {
        const float X = rf(1, 639), Y = rf(1, 479); int edge = 0;
        const int n = hits(a, na, X, Y, ha, &edge), m = hits(b, nb, X, Y, hb, &edge);
        if (edge) { px_skip++; continue; }
        px_n++; px_cov += n; int e = n != m;
        for (int j = 0; !e && j < n; j++) {
            const float dq = fabsf(ha[j][0] - hb[j][0]) / ha[j][0]; if (dq > px_dq) px_dq = dq; e |= dq > 1e-2f;
            for (int l = 1; l < 3; l++) { const float d = fabsf(ha[j][l] - hb[j][l]); if (d > px_du) px_du = d; e |= d > 2e-2f; }
            for (int l = 3; l < 7; l++) { const float d = fabsf(ha[j][l] - hb[j][l]); if (d > px_dc) px_dc = d; e |= d > 3.0f; }
            const float d = fabsf(ha[j][7] - hb[j][7]); if (one) { if (d > px_df) px_df = d; e |= d > 1.0f; }
        }
        if (e && px_bad < 6) { printf("  point %.1f %.1f: %d %d triangles", X, Y, n, m); if (n == m) for (int j = 0; j < n && j < 3; j++) printf(" | %g %g  %g %g  %g %g  %g %g", ha[j][0], hb[j][0], ha[j][1], hb[j][1], ha[j][2], hb[j][2], ha[j][6], hb[j][6]); printf("\n"); }
        px_bad += e; bad |= e;
    }
    return bad;
}
int main(int c, char **v) {
    static uint32_t q[88 * 60], S0[64], S1[64]; const int N = c > 1 ? atoi(v[1]) : 3000; long quads = 0, bad = 0, ent = 0, stepbad = 0, sbad = 0, sdrawn = 0, ubad = 0, udrawn = 0, mbad = 0, mdrawn = 0; float du = 0; long cuts = 0;
    dc_vu1_init(); dc_vu1.vf[0][3] = 1.0f; dc_vu1_ta_on = 1;
    for (unsigned i = 0; i < dc_vu1_nprogs; i++) if (dc_vu1_progs[i].key == 0xd8dd38e2u) {
        pm[0].a = (uint16_t)dc_vu1_progs[i].addr; pm[0].n = (uint16_t)dc_vu1_progs[i].num; pm[0].idx = (uint16_t)i; pm_n = 1; dc_vu1_prog_calls[i] = 1;
    }
    for (int r = 0; r < N; r++) {
        const int n = 1 + r % 50, kind = r % 3, cull = r % 7 == 3 ? 1 : r % 7 == 5 ? -1 : 0;
        ta_stub_off = r % 41 == 40;
        ta_stub_win[4] = r % 5 == 1 ? 3.0e38f : 1e-5f; ta_stub_win[5] = r % 5 == 1 ? -3.0e38f : .9f;
        nr = r / 3 % 3 == 0 ? 1 : r / 3 % 3 == 1 ? .3f : .15f;
        srand(r + 1); for (int i = 0; i < n; i++) quad(q + 88 * i, kind);
        material(r, cull); const uint32_t a = seen(A, run(q, n, 0, A, S0)), cut0 = dc_quad_stats.cut;
        material(r, cull); const uint32_t b = seen(B, run(q, n, 1, B, S1)); const int cut = dc_quad_stats.cut != cut0;
        if (cut) { cuts++; srand(r + 77); }
        if ((kind == 2) | cut) S1[4] = S0[4], S1[38] = S0[38];             /* (GIF packets: the library's empty ones; VI7: its own, every init sets it) */
        quads += n; ent += a;
        const uint32_t t0 = S0[0], t1 = S1[0], u0 = S0[1], u1 = S1[1]; int e = cut ? picture(A, a, B, b, r & 1) || memcmp(S0, S1, 8) : a != b || memcmp(S0, S1, sizeof S0);
        /* behind eight depth steps (gs_pvr.c rs_z): the same but for 1 / w, once their factor (the kernels' first quad of a batch and the direct ones alike) */
        ta_stub_zf = 1.0f + 8.0f / 32768.0f; material(r, cull); const uint32_t c = seen(C, run(q, n, 1, C, S1)); ta_stub_zf = 1.0f; if ((kind == 2) | cut) S1[4] = S0[4], S1[38] = S0[38];
        int es = b != c || memcmp(S0, S1, sizeof S0);
        const uint32_t dr = dc_quad_stats.drawn; static uint32_t D[8 * 4096], S2[64];
        material(r, cull); const uint32_t dn = seen(D, run(q, n, 2, D, S2)); sdrawn += dc_quad_stats.drawn - dr;
        if ((kind == 2) | cut) S2[4] = S0[4], S2[38] = S0[38];                              /* (near plane: the streams' handler sends its pieces in fewer GIF packets) */
        if (dn != b || memcmp(D, B, 32 * b) || memcmp(S0, S2, sizeof S0)) { if (sbad++ < 3) { printf("round %d: as streams: entries %u %u, state %d\n", r, b, dn, memcmp(S0, S2, sizeof S0)); for (int i = 0; i < 64; i++) if (S0[i] != S2[i]) printf("  S %d %08x %08x\n", i, S0[i], S2[i]); } }
        const uint32_t dr3 = dc_quad_stats.drawn;
        material(r, cull); const uint32_t un = seen(D, run(q, n, 3, D, S2)); udrawn += dc_quad_stats.drawn - dr3;
        if ((kind == 2) | cut) S2[4] = S0[4], S2[38] = S0[38];
        if (un != b || memcmp(D, B, 32 * b) || memcmp(S0, S2, sizeof S0)) { if (ubad++ < 3) printf("round %d: as one UNPACK: entries %u %u, state %d\n", r, b, un, memcmp(S0, S2, sizeof S0)); }
        /* one packet a node against a packet a quad */
        static uint32_t q1[88 * 64], E[8 * 4096], S3[64]; const uint32_t *const mw = many(q, n), dr4 = dc_quad_stats.drawn;
        for (int i = 0; i < n; i++) dc_quads_one(mw, i, q1 + 88 * i);
        material(r, cull); const uint32_t mn = seen(D, run(q, n, 4, D, S2)); mdrawn += dc_quad_stats.drawn - dr4;
        material(r, cull); const uint32_t sn = seen(E, run(q1, n, 1, E, S3));
        int em = mn != sn || memcmp(S2, S3, sizeof S2);
        for (uint32_t i = 0; !em && i < 8 * mn; i++) {                                       /* u v: summed in another order */
            if ((i & 7) != 4 && (i & 7) != 5) em = D[i] != E[i];
            else { const float x = ((float *)E)[i], y = ((float *)D)[i], d = fabsf(x - y); if (d > du) du = d; em = !(d <= 2e-6f * (1 + fabsf(x))); }
        }
        if (em) { if (mbad++ < 5) { printf("round %d kind %d cull %d n %d: one packet a node: entries %u %u, state %d\n", r, kind, cull, n, sn, mn, memcmp(S2, S3, sizeof S2));
            for (int i = 0; i < 64; i++) if (S2[i] != S3[i]) printf("  S %d %08x %08x\n", i, S3[i], S2[i]); } }
        for (uint32_t i = 0; !es && i < 8 * b; i++) { float y; memcpy(&y, &B[i], 4); y *= 1.0f + 8.0f / 32768.0f; es = (i & 7) == 3 ? memcmp(&C[i], &y, 4) : C[i] != B[i]; }
        if (es && stepbad++ < 3) printf("round %d: entries %u %u behind the steps differ\n", r, b, c);
        for (uint32_t i = 0; !e && !cut && i < a; i++) for (int j = 0; j < 8; j++) {
            if (j != 4 && j != 5) e |= A[8 * i + j] != B[8 * i + j];
            else { const float x = ((float *)A)[8 * i + j], y = ((float *)B)[8 * i + j], d = fabsf(x - y); if (d > du) du = d; e |= !(d <= 2e-6f * (1 + fabsf(x))); }
        }
        if (e && bad++ < 5) { printf("round %d kind %d cull %d n %d: entries %u %u, state %d, TPC %u %u, TOP %u %u\n", r, kind, cull, n, a, b, memcmp(S0, S1, sizeof S0), t0, t1, u0, u1);
            for (uint32_t i = 0; i < 64; i++) if (S0[i] != S1[i]) { printf("  state %u: %08x %08x\n", i, S0[i], S1[i]); break; }
            for (uint32_t i = 0; i < 8 * (a < b ? a : b); i++) if (A[i] != B[i] && (i & 7) != 4 && (i & 7) != 5) { printf("  entry %u word %u: %08x %08x\n", i / 8, i & 7, A[i], B[i]); break; } }
    }
    const dc_quad_stats_t *s = &dc_quad_stats;
    printf("quad_eq: %s: %d rounds, %ld quads, %ld entries, largest u v difference %g; direct %u, outside %u, undrawn %u; to the kernels: near %u, state %u, other %u\n", bad ? "FAIL" : "PASS", N, quads, ent, du,
           s->drawn, s->out, s->undrawn, s->near, s->state, s->other);
    printf("quad_eq: %ld rounds with cut quads (%u quads): %u points, %u triangles over them, %u left out at an edge, %u differ; largest difference 1/w %g, u v %g, colour %g, fog %g\n", cuts, s->cut, px_n, px_cov, px_skip, px_bad, px_dq, px_du, px_dc, px_df);
    printf("quad_eq: %u depth samples of cut quads, %u off the line, largest distance %g of 2^24; %u corners beyond the window; %u quads of four colours\n", zl_n, zl_bad, zl_max, zl_far, col_n);
    printf("quad_eq: behind depth steps: %ld rounds differ\n", stepbad);
    printf("quad_eq: as streams: %ld rounds differ, %ld quads direct\n", sbad, sdrawn);
    printf("quad_eq: one packet a node: %ld rounds differ, %ld quads direct\n", mbad, mdrawn);
    printf("quad_eq: as one UNPACK: %ld rounds differ, %ld quads direct\n", ubad, udrawn);
    return bad != 0 || zl_bad || zl_far || zl_n < 1000 || col_n < N / 10 || stepbad || sbad || !sdrawn || ubad || mbad || !mdrawn || udrawn != sdrawn || !s->drawn || !s->out || !s->cut || px_cov < 1000;
}
