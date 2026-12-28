/* dc_quads_draw (dc_quad.c: a group's corners through the matrix unit) against dc_quad_draw, a quad at a time, on sh4run -a -m (quad_many.sh).  x y may be 1/16 pixel off (cut to 1/16), depth and
 * u v in their last bits, the fog byte by one; everything else is the same: which quads are left out, colours, strip ends, far ranges, counts */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "dc_vu1.h"
#include "dc_vu1_ta.h"
#include "dc_quad.h"
#include "pvr_ta.h"
#define MAXN 48
static uint32_t seed = 11;
static uint32_t rnd(uint32_t n) { seed = seed * 1103515245u + 12345u; return (seed >> 8) % n; }
static float fr(float a, float b) { return a + (b - a) * (float)rnd(1 << 20) * (1.0f / (1 << 20)); }
static dc_vu1_t v;
dc_vu1_ta_t dc_vu1n_fb_k; uint32_t dc_vu1n_fb_last[12], dc_vu1n_fb_n, dc_tp_n; const uint32_t *dc_vu1n_fb_g; int dc_vu1_ta_on = 1; volatile uint32_t dc_vu1_ta_sopen;
uint32_t ta_less[TA_NLISTS], ta_farn[TA_NLISTS], ta_cnt[TA_NLISTS], *ta_wp[TA_NLISTS]; uint16_t ta_farr[TA_NLISTS][TA_FAR_MAX][2];
static uint32_t pool[2][8 * 4 * (MAXN + 8)] __attribute__((aligned(32))), chunk; static int side_, win; static float wr[6]; static uint32_t *base;
void gs_pvr_tp_flush(void) {}
int gs_pvr_vu_state(const uint32_t *t) { (void)t; return 1; }
int gs_pvr_vu_room(uint32_t n) { (void)n; return 1; }
uint32_t dc_vu1n_run_room(const uint32_t *t) { (void)t; return 1000; }
int dc_vu1n_run_open(const uint32_t *t, int st) { (void)t; (void)st; return 1; }
void dc_vu1_ta_close(void) { dc_vu1_ta_sopen = 0; }
void gs_pvr_vu_cancel(void) {}
int gs_pvr_vu_fuse_done(dc_vu1_ta_t *k, uint32_t n) { (void)k; (void)n; return 1; }
int gs_pvr_vu_window(const uint32_t *t, float *r) { (void)t; memcpy(r, wr, 24); return win; }
uint32_t *gs_pvr_vu_grow(dc_vu1_ta_t *k) { k->dend += chunk; return k->d; }      /* (the next chunk lies behind this one here) */
static uint8_t al[256], c8[256];
static uint32_t w[DC_QUADS_HEAD + MAXN * DC_QUADS_EACH] __attribute__((aligned(16))), one[88] __attribute__((aligned(16)));
typedef struct { uint32_t done, n, nput, ntri, less, farn, far[8], last[12]; dc_quad_stats_t s; } res_t;
static dc_vu1_ta_t k0;
static uint32_t icount(void) { register uint32_t r0 __asm__("r0"); __asm__ __volatile__("trapa #2" : "=r"(r0) : : "memory"); return r0; }
static uint32_t insn, idrawn;
static void draw(int which, res_t *r) {
    dc_vu1n_fb_k = k0; dc_vu1n_fb_k.d = pool[which]; dc_vu1n_fb_k.dend = pool[which] + 8 * (1 + seed % 7); chunk = 64; dc_vu1n_fb_k.less = &ta_less[TA_TR];
    memset(ta_less, 0, sizeof ta_less); memset(ta_farn, 0, sizeof ta_farn); memset(ta_farr, 0, sizeof ta_farr); memset(ta_cnt, 0, sizeof ta_cnt); for (int l = 0; l < 3; l++) ta_wp[l] = pool[which];
    memset(&dc_quad_stats, 0, sizeof dc_quad_stats); memset(dc_vu1n_fb_last, 0, sizeof dc_vu1n_fb_last); dc_vu1_ta_sopen = 0; base = pool[which];
    if (!which) { const uint32_t t0 = icount(); r->done = dc_quads_draw(&v, w, 0); insn += icount() - t0; idrawn += dc_quad_stats.drawn; }
    else { uint32_t i = 0; for (; i < w[1]; i++) { dc_quads_one(w, i, one); memcpy(&v.mem[508], one + 4, 64); if (!dc_quad_draw(&v, one + 28)) break; } r->done = i; }
    r->n = (uint32_t)(dc_vu1n_fb_k.d - base) / 8; r->nput = dc_vu1n_fb_k.nput; r->ntri = dc_vu1n_fb_k.ntri; r->less = ta_less[TA_TR]; r->farn = ta_farn[TA_TR];
    memcpy(r->far, ta_farr[TA_TR], sizeof r->far); memcpy(r->last, dc_vu1n_fb_last, sizeof r->last); r->s = dc_quad_stats;
}
static float ab(float x) { return __builtin_fabsf(x); }
int main(int argc, char **argv) {
    uint32_t bad[6] = { 0 }, quads = 0, drawn = 0, out = 0, cut = 0, off = 0, left = 0; (void)argc; (void)argv;
    for (int i = 0; i < 256; i++) { al[i] = (uint8_t)(i * 7 / 4 > 255 ? 255 : i * 7 / 4); c8[i] = (uint8_t)(255 - i); }
    for (int t = 0; t < 1500; t++) {
        static res_t a, b;
        memset(&k0, 0, sizeof k0); memset(pool, 0x55, sizeof pool);
        k0.kx = 1.0f / 16.0f; k0.ky = 1.0f / 16.0f * 480.0f / 448.0f; k0.ofx = 16.0f * 1728.0f; k0.ofy = 16.0f * 1824.0f; k0.ua = fr(0.3f, 1); k0.ub = fr(0, 0.5f); k0.va = fr(0.3f, 1); k0.vb = fr(0, 0.5f);
        k0.fogmask = rnd(3) ? 0xFF000000u : 0; k0.rgbor = rnd(4) ? 0 : 0x10203u; k0.alut = al; k0.c8 = c8; k0.mode = 1; k0.vs = 24;
        memset(&v, 0, sizeof v);
        float *const A = v.mem[730].f, *const B = v.mem[731].f, *const f24 = v.mem[218].f, *const f25 = v.mem[219].f; const int far = !rnd(4);
        A[0] = 320; A[1] = rnd(2) ? 224 : -224; A[2] = 8388608; A[3] = 1; B[0] = 2048; B[1] = 2048; B[2] = 8388608; B[3] = 0;
        f24[0] = rnd(2) ? 0 : fr(0, 1); f24[1] = 0; f24[3] = fr(0, 300); f25[0] = 1; f25[1] = rnd(2) ? 1 : fr(0.5f, 2); f25[3] = fr(-300, 300); v.mem[220].f[3] = 10;
        v.mem[220].u[0] = v.mem[221].u[0] = 0xFFFF; v.mem[506].f[2] = rnd(2) ? 0.0f : A[1] < 0 ? 1.0f : -1.0f; v.mem[506].f[3] = far ? 0.2f : 1.0f; v.mem[507].f[3] = 4000;
        win = rnd(4) != 0; wr[0] = 2048 - 200; wr[1] = 2048 + 200; wr[2] = 2048 - 140; wr[3] = 2048 + 140; wr[4] = rnd(3) ? 0.0f : 0.02f; wr[5] = 2.0f;
        const uint32_t n = 1 + rnd(rnd(2) ? 4 : MAXN);
        w[0] = DC_QUADS; w[1] = n; w[2] = w[3] = 0; float *const c = (float *)w + 4;
        static const float q[12] = { -1, 1, 0, 1, 1, 0, -1, -1, 0, 1, -1, 0 };
        for (int i = 0; i < 12; i++) c[i] = q[i] + fr(-0.1f, 0.1f);
        for (int i = 0; i < 4; i++) { c[12 + i] = (float)(i & 1) + fr(0, 0.1f); c[16 + i] = (float)(i >> 1); }
        for (uint32_t i = 0; i < n; i++) {
            float *const m = (float *)w + DC_QUADS_HEAD + DC_QUADS_EACH * i; const float z = far ? fr(0.3f, 3) : rnd(12) ? fr(2, 60) : fr(-2, 4), s = fr(0.1f, 2), e = fr(-0.5f, 0.5f);
            for (int j = 0; j < 16; j++) m[j] = 0;
            m[0] = s; m[1] = e * s; m[4] = -e * s; m[5] = s; m[3] = rnd(4) ? 0 : fr(-0.05f, 0.05f); m[10] = 1; m[12] = fr(-1.4f, 1.4f) * z; m[13] = fr(-1.4f, 1.4f) * z; m[14] = z * 0.99f; m[15] = z; if (!rnd(8)) m[12 + rnd(2)] *= 8;   /* (beyond the 2,040 pixels a depth plane is good for) */
            if (A[1] > 0) { m[4] = -m[4]; }
            ((uint32_t *)m)[16] = rnd(1 << 24) | (rnd(6) ? 1 + rnd(255) : 0) << 24; m[17] = rnd(2) ? 0 : fr(0, 1); m[18] = rnd(2) ? 0 : fr(0, 1); m[19] = 0;
        }
        quads += n; draw(0, &a);
        draw(1, &b);
        left += n - b.done; drawn += b.s.drawn; out += b.s.out; cut += b.s.cut;
        if (a.done != b.done || a.n != b.n || a.nput != b.nput || a.ntri != b.ntri || a.less != b.less || memcmp(&a.s, &b.s, sizeof a.s)) { if (!bad[0]++) printf("case %d: %u entries, %u; out %u, %u; drawn %u, %u\n", t, a.n, b.n, a.s.out, b.s.out, a.s.drawn, b.s.drawn); continue; }
        if (a.farn != b.farn || memcmp(a.far, b.far, sizeof a.far)) bad[1]++;
        for (uint32_t i = 0; i < a.n; i++) {
            const uint32_t *const x = pool[0] + 8 * i, *const y = pool[1] + 8 * i; const float *const f = (const float *)x, *const g = (const float *)y;
            if (x[0] != y[0] || x[6] != y[6]) bad[2]++;
            const float d = ab(f[1] - g[1]) + ab(f[2] - g[2]); if (d != 0.0f) off++; if (!(ab(f[1] - g[1]) <= 0.07f && ab(f[2] - g[2]) <= 0.07f)) { if (!bad[3]++) printf("case %d entry %u: x y off by %d/1000\n", t, i, (int)(d * 1000)); }
            if (!(ab(f[3] - g[3]) <= 1e-6f * ab(g[3]) && ab(f[4] - g[4]) <= 2e-6f * (1 + ab(g[4])) && ab(f[5] - g[5]) <= 2e-6f * (1 + ab(g[5])))) { if (!bad[4]++) printf("case %d entry %u: %x %x %x, %x %x %x\n", t, i, x[3], x[4], x[5], y[3], y[4], y[5]); }
            const int h = (int)(x[7] >> 24) - (int)(y[7] >> 24); if (h > 1 || h < -1 || (x[7] ^ y[7]) << 8) bad[5]++;
        }
    }
    printf("quad_many: %u quads, %u drawn, %u outside, %u cut, %u behind one left to the kernels; %u corners 1/16 off; entries %u, far %u, colour %u, place %u, depth u v %u, fog %u: %s\n", quads, drawn, out, cut, left, off, bad[0], bad[1], bad[2], bad[3], bad[4], bad[5],
           bad[0] | bad[1] | bad[2] | bad[3] | bad[4] | bad[5] ? "FAIL" : "PASS");
    printf("quad_many: dc_quads_draw %u instructions, %u a quad drawn\n", insn, insn / idrawn);
    return 0;
}
