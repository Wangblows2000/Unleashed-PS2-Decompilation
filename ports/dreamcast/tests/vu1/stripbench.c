/* Cycles of the VU1 mesh path in the cache simulator (docs/SH4_PERF.md "Cache simulator").  TEST ONLY.
 * The embedded corpus (sd_corpus: a native corpus, tests/vu1/vmc_nm1.py), every mesh through the game's VIF1 path with the
 * direct TA path over tests/vu1/ta_stub.c, again and again; sb_upd is stored once per round (cachesim's updaddr).
 *   tests/vu1/stripbench.sh CORPUS */
#include <kos.h>
#include <arch/mmu.h>
#include <stdio.h>
#include <string.h>
#include "dc_vu1.h"
#include "dc_sd.h"
#include "vmc.h"
const dc_vu1_prog_t dc_vu0_progs[1];
const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i;
uint32_t dc_vu0_vi[32];
extern uint8_t sd_corpus[], sd_corpus_end[];
void dc_vu1_ta_close(void); void ta_stub_reset(void); uint32_t ta_stub_hash(uint32_t *nent); uint32_t ta_stub_pool_hash(void);
const uint32_t *ta_stub_pool(uint32_t *nent);
volatile uint32_t sb_upd;
int gs_pvr_prmode(uint32_t v) { (void)v; return 1; }           /* (dc_vu1.c notes the inits only with it) */
/* the corpus' TEST and ZBUF (mesh_corpus.py): what gs_pvr_vu_depth is asked */
extern uint64_t ta_stub_test[2], ta_stub_zbuf[2];
static void regs(const uint32_t *w, const uint32_t *const e) {
    if ((w[1] >> 26 & 3) || w[1] >> 28 != 1 || (w[2] & 15) != 0xE) return;
    for (uint32_t n = w[0] & 0x7FFF; n && (w += 4) < e; n--) {
        const uint32_t r = w[2] & 255; const uint64_t v = (uint64_t)w[1] << 32 | w[0];
        if (r == 0x47 || r == 0x48) ta_stub_test[r - 0x47] = v; else if (r == 0x4E || r == 0x4F) ta_stub_zbuf[r - 0x4E] = v;
    }
}
#ifdef SB_CMP
/* packets the VU library sends as GIF data (the environment programs at the near plane): their entries in the pool too, while comparing */
#include "dc_vu1_ta.h"
static int gifon;
void dc_gif_stream(const uint64_t *p, uint32_t qwc) {
    extern volatile uint32_t dc_vu1_ta_sopen;
    const uint32_t *w = (const uint32_t *)p, *const e = w + 4 * qwc;
    regs(w, e);
    while (gifon && w < e) {
        const uint32_t n = w[0] & 0x7FFF, ty = w[1] >> 15 & 7, nr = w[1] >> 28; uint32_t rec[3][8]; dc_vu1_ta_t k; int st;
        if ((w[1] >> 26 & 3) || nr != 3 || (w[2] & 0xFFF) != 0x412 || (ty != 4 && ty != 5)) { w += 4 + 4 * n * (nr ? nr : 16); continue; }
        if (dc_vu1_ta_sopen) dc_vu1_ta_close();
        const uint32_t tag[4] = { 0x8000u | (n < 3 ? 3 : n), w[1], w[2], w[3] }; w += 4;
        memset(&k, 0, sizeof k);
        if (!(st = gs_pvr_vu_state(tag)) || !gs_pvr_vu_open(tag, &k, st)) { printf("STRIPCMP: GIF packet lost\n"); w += 12 * n; continue; }
        const uint32_t *const w0 = w; int o1 = 1;    /* (the stub's depth fit is not the corpora's: only a packet with every Q = 1 is orthographic) */
        for (uint32_t i = 0; i < n; i++) o1 &= ((const float *)w)[12 * i + 2] == 1.0f;
        for (uint32_t i = 0; i < n; i++, w += 12) {
            const float q = ((const float *)w)[2]; union { float f; uint32_t u; } c; uint32_t *const r = rec[i < 2 ? i : 2];
            r[0] = 0xE0000000u;
            c.f = ((float)(w[8] & 0xFFFF) - k.ofx) * k.kx; r[1] = c.u; c.f = ((float)(w[9] & 0xFFFF) - k.ofy) * k.ky; r[2] = c.u; c.f = q; if (o1) { const float z = ((float)(int32_t)((w[10] >> 4 & 0xFFFFFF) >> 1) * 2.0f - k.zsub) * k.zmul; if (!(z > 0.99f && z < 1.01f)) c.f = z; } r[3] = c.u;
            c.f = ((const float *)w)[0] / q; r[4] = c.u; c.f = ((const float *)w)[1] / q; r[5] = c.u;
            r[6] = (uint32_t)k.c8[w[7] & 255] << 24 | (uint32_t)k.c8[w[4] & 255] << 16 | (uint32_t)k.c8[w[5] & 255] << 8 | k.c8[w[6] & 255];
            r[7] = (255 - (w[11] >> 4 & 255)) << 24 & k.fogmask;
            if (i < 2) continue;
            if (!(w[11] >> 15 & 1)) {       /* a triangle of its own (odd ones with the first vertex twice: the winding) */
                const uint32_t odd = ty == 4 && (i & 1);
                for (int j = odd ? -1 : 0; j < 3; j++) { if (k.d >= k.dend) gs_pvr_vu_grow(&k); memcpy(k.d, rec[j < 0 ? 0 : j], 32); if (j == 2) k.d[0] = 0xF0000000u; k.d += 8; }
            }
            memcpy(ty == 4 ? rec[0] : rec[1], ty == 4 ? rec[1] : rec[2], 32); if (ty == 4) memcpy(rec[1], rec[2], 32);
        }
        k.pre = 0; k.last = NULL; gs_pvr_vu_end(&k, w0, n ? n : 1);
    }
}
#else
void dc_gif_stream(const uint64_t *p, uint32_t qwc) { regs((const uint32_t *)p, (const uint32_t *)p + 4 * qwc); }
#endif
#ifdef SB_CMP                       /* a second native corpus of the same meshes by the kernels (vmc_nm1.py without PVR colours): entries compared */
#include "dc_strip.h"
#include "dc_nnmesh.h"
/* batches the strips took, of a mesh packet (stripbench.sh: ld --wrap) and by program.  A two-layer program's batch left to the program is a FAIL, unless SB_REFUSED (stripbreak.sh part, q) */
static uint32_t took;
__typeof__(dc_strip_run) __real_dc_strip_run, __wrap_dc_strip_run; __typeof__(dc_skin_run) __real_dc_skin_run, __wrap_dc_skin_run;
uint32_t __wrap_dc_strip_run(dc_vu1_t *v, const uint32_t fam, const dc_nm1_t *const h, const dc_nnmesh_pk_t *t, const uint32_t nt, const uint32_t **const pp, const uint32_t top[2]) {
    const uint32_t c = __real_dc_strip_run(v, fam, h, t, nt, pp, top); took += c; return c;
}
uint32_t __wrap_dc_skin_run(dc_vu1_t *v, const uint32_t fam, const uint32_t *ns, const uint32_t nb, const uint32_t set, const dc_nm1_ev_t *rec, const uint32_t top[2], const dc_nm1_part_t *p) {
    const uint32_t c = __real_dc_skin_run(v, fam, ns, nb, set, rec, top, p); took += c; return c;
}
static struct { uint32_t key, nb, took, left; } pr[24];           /* left: meshes the converter leaves alone */
static void count(vmc_t *v, const uint32_t i) {
    uint32_t n, k = 0; const uint32_t *const w = vmc_stream(v, v->m[i].s_mesh, &n);
    while (k < 23 && pr[k].key && pr[k].key != v->m[i].chunk) k++;
    const uint32_t nb = w[0] == DC_NM1_MAGIC ? ((const dc_nm1_t *)w)->nb : 0;
    if (nb && took != nb) printf("STRIPCMP: mesh %lu %08lx: %lu of %lu batches taken\n", (unsigned long)i, (unsigned long)v->m[i].chunk, (unsigned long)took, (unsigned long)nb);
    pr[k].key = v->m[i].chunk; pr[k].took += took; pr[k].nb += nb; pr[k].left += !nb; took = 0;
}
static int two_layers(const uint32_t k) {
    return k == 0x404d6534u || k == 0x4428160bu || k == 0x95a108bbu || k == 0xbca5ca92u || k == 0x03863a48u || k == 0x1ff34e24u || k == 0x82b9cf29u || k == 0xdc3bcfb6u;
}
extern uint8_t sd_corpus2[], sd_corpus2_end[];
static uint32_t other[8 * 32768];
static float fa(uint32_t a, uint32_t b, int rel) {
    union { uint32_t u; float f; } x, y; x.u = a; y.u = b;
    const float d = __builtin_fabsf(x.f - y.f), m = __builtin_fabsf(y.f); return !rel ? d : m > 0.0f ? d / m : d;
}
/* both pools drawn into a 160 x 120 depth buffer (nearest 1 / w wins): pixels that differ by more than 1/64 in 1 / w */
#define RW 160
#define RH 120
enum { PA, PU, PV, PR, PG, PB, PF, NAT };                      /* alpha, u, v, red, green, blue, fog */
static float zb[2][RW * RH], at[2][RW * RH][NAT];              /* depth; the rest there, perspective correct as the PVR draws them */
static uint8_t tie[2][RW * RH];
static inline void attr(const uint32_t *e, float *o) {
    const uint32_t c = e[6]; o[PA] = (float)(c >> 24); o[PR] = (float)(c >> 16 & 255); o[PG] = (float)(c >> 8 & 255); o[PB] = (float)(c & 255);
    o[PU] = ((const float *)e)[4]; o[PV] = ((const float *)e)[5]; o[PF] = (float)(e[7] >> 24);
}
extern uint32_t ta_stub_cull;
static void draw(const uint32_t *p, uint32_t n, int to, uint32_t cull) {   /* cull: PVR_CULLING_* (2: negative, 3: positive ones dropped) */
    float *const z = zb[to];
    memset(z, 0, 4 * RW * RH);
    for (uint32_t i = 0, r = 0; i < n; r = p[8 * i] == 0xF0000000u ? 0 : r + 1, i++) {
        if (r < 2) continue;
        const float *a = (const float *)p + 8 * i - 16, *b = a + 8, *c = b + 8;
        const float ax = a[1] * 0.25f, ay = a[2] * 0.25f, bx = b[1] * 0.25f, by = b[2] * 0.25f, cx = c[1] * 0.25f, cy = c[2] * 0.25f;
        const float ar = (bx - ax) * (cy - ay) - (cx - ax) * (by - ay);
        if (__builtin_fabsf(ar) < 1e-6f || (cull > 1 && ((ar > 0.0f) ^ (r & 1)) == (cull == 3))) continue;
        float x0 = ax < bx ? ax : bx, x1 = ax > bx ? ax : bx, y0 = ay < by ? ay : by, y1 = ay > by ? ay : by;
        x0 = cx < x0 ? cx : x0; x1 = cx > x1 ? cx : x1; y0 = cy < y0 ? cy : y0; y1 = cy > y1 ? cy : y1;
        x0 = x0 < 0 ? 0 : x0; y0 = y0 < 0 ? 0 : y0; x1 = x1 > RW - 1 ? RW - 1 : x1; y1 = y1 > RH - 1 ? RH - 1 : y1;
        if (x0 > x1 || y0 > y1) continue;
        float t0[NAT], t1[NAT], t2[NAT]; attr(p + 8 * i - 16, t0); attr(p + 8 * i - 8, t1); attr(p + 8 * i, t2);
        for (int y = (int)y0; y <= (int)y1; y++) for (int x = (int)x0; x <= (int)x1; x++) {
            const float X = (float)x + 0.5f, Y = (float)y + 0.5f;
            const float u = ((bx - X) * (cy - Y) - (cx - X) * (by - Y)) / ar, w = ((cx - X) * (ay - Y) - (ax - X) * (cy - Y)) / ar, t = 1.0f - u - w;
            if (u < 0 || w < 0 || t < 0) continue;
            const float q = u * a[3] + w * b[3] + t * c[3];
            const float was = z[y * RW + x], tol = q * 0x1p-10f;      /* two surfaces at one depth: either may win (no culling: the back of a sheet) */
            if (was > q + tol) continue;
            tie[to][y * RW + x] = was >= q - tol;
            if (!(q > was)) continue;
            const float qa = u * a[3] / q, qb = w * b[3] / q, qc = t * c[3] / q;
            z[y * RW + x] = q; for (int k = 0; k < NAT; k++) at[to][y * RW + x][k] = qa * t0[k] + qb * t1[k] + qc * t2[k];
        }
    }
}
/* how far (1/1000 px of the screen) pixel x y's sample lies from the nearest triangle edge of a pool */
static uint32_t edge(const uint32_t *p, uint32_t n, uint32_t x, uint32_t y) {
    const float X = ((float)x + 0.5f) * 4.0f, Y = ((float)y + 0.5f) * 4.0f; float m = 1e12f;
    for (uint32_t i = 0, r = 0; i < n; r = p[8 * i] == 0xF0000000u ? 0 : r + 1, i++) for (uint32_t j = 1; j <= 2 && j <= r; j++) {
        const float *a = (const float *)p + 8 * (i - j), *b = (const float *)p + 8 * i, dx = b[1] - a[1], dy = b[2] - a[2], l = dx * dx + dy * dy;
        float t = l > 0.0f ? ((X - a[1]) * dx + (Y - a[2]) * dy) / l : 0.0f; t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        const float ex = a[1] + t * dx - X, ey = a[2] + t * dy - Y, d = ex * ex + ey * ey; if (d < m) m = d;
    }
    m = __builtin_sqrtf(m) * 1000.0f; return m < 1e9f ? (uint32_t)m : 1000000000u;
}
/* the attributes of a pool at a point of the screen (px), as draw(); 0: nothing there */
static int point(const uint32_t *p, uint32_t n, float X, float Y, uint32_t cull, float *o) {
    float z = 0.0f;
    for (uint32_t i = 0, r = 0; i < n; r = p[8 * i] == 0xF0000000u ? 0 : r + 1, i++) {
        if (r < 2) continue;
        const float *a = (const float *)p + 8 * i - 16, *b = a + 8, *c = b + 8, ar = (b[1] - a[1]) * (c[2] - a[2]) - (c[1] - a[1]) * (b[2] - a[2]);
        if (__builtin_fabsf(ar) < 1.6e-5f || (cull > 1 && ((ar > 0.0f) ^ (r & 1)) == (cull == 3))) continue;
        const float u = ((b[1] - X) * (c[2] - Y) - (c[1] - X) * (b[2] - Y)) / ar, w = ((c[1] - X) * (a[2] - Y) - (a[1] - X) * (c[2] - Y)) / ar, t = 1.0f - u - w, q = u * a[3] + w * b[3] + t * c[3];
        if (u < 0 || w < 0 || t < 0 || !(q > z)) continue;
        float t0[NAT], t1[NAT], t2[NAT]; attr(p + 8 * i - 16, t0); attr(p + 8 * i - 8, t1); attr(p + 8 * i, t2);
        z = q; for (int k = 0; k < NAT; k++) o[k] = (u * a[3] * t0[k] + w * b[3] * t1[k] + t * c[3] * t2[k]) / q;
    }
    return z > 0.0f;
}
/* how far the kernels' picture must move (1/1000 px, 8 ways, steps of 2 ^ 0.5) before it has the attributes at of pixel x y */
static uint32_t moved(const uint32_t *p, uint32_t n, uint32_t x, uint32_t y, const float *at) {
    const float X = ((float)x + 0.5f) * 4.0f, Y = ((float)y + 0.5f) * 4.0f; float lo[NAT], hi[NAT], o[NAT];
    static const float DX[8] = { 1, 1, 0, -1, -1, -1, 0, 1 };
    if (!point(p, n, X, Y, 0, o)) return 9999;
    memcpy(lo, o, sizeof o); memcpy(hi, o, sizeof o);
    for (float d = 0.0055f; d < 1.0f; d *= 1.41421356f) {
        for (int k = 0; k < 8; k++) if (point(p, n, X + d * DX[k], Y + d * DX[(k + 6) & 7], 0, o)) for (int j = 0; j < NAT; j++) { if (o[j] < lo[j]) lo[j] = o[j]; if (o[j] > hi[j]) hi[j] = o[j]; }
        int in = 1; for (int j = 0; j < NAT; j++) { const float e = j == PU || j == PV ? 0.002f : 1.0f; in &= at[j] >= lo[j] - e && at[j] <= hi[j] + e; }
        if (in) return (uint32_t)(d * 1000.0f);
    }
    return 9999;
}
/* 404d6534, 4428160b, 95a108bb and bca5ca92 draw every strip twice, natively all first layers of a run before the second ones: here first layers in order, then second ones, a
 * second one = the words 1..3 of an earlier unpaired strip.  Returns the strips without a second layer */
static uint32_t layers(uint32_t *const p, const uint32_t n, uint32_t *const n1) {
    static uint32_t t[8 * 32768]; static uint16_t at[16384], ln[16384]; static uint8_t two[16384];   /* 0 unpaired, 1 paired first, 2 second */
    uint32_t c = 0, o = 0, un = 0;
    for (uint32_t i = 0, b = 0; i < n; i++) if (p[8 * i] == 0xF0000000u) {
        at[c] = (uint16_t)b; ln[c] = (uint16_t)(i + 1 - b); two[c] = 0;
        for (uint32_t s = 0; s < c && !two[c]; s++) if (!two[s] && ln[s] == ln[c]) {
            uint32_t d = 0;
            for (uint32_t j = 0; j < ln[c]; j++) for (int k = 1; k < 4; k++) d |= p[8 * (at[s] + j) + k] ^ p[8 * (b + j) + k];
            if (!d) { two[s] = 1; two[c] = 2; }
        }
        c++; b = i + 1;
    }
    for (int l = 0; l < 2; *n1 = l++ ? *n1 : o) for (uint32_t s = 0; s < c; s++) if ((two[s] == 2) == l) { memcpy(t + 8 * o, p + 8 * at[s], 32u * ln[s]); o += ln[s]; un += !two[s]; }
    memcpy(p, t, 32 * o);
    return un;
}
static void compare(vmc_t *v) {
    vmc_t o; uint32_t same = 0, eol = 0, nc = 0, nm = 0, dc = 0; float mx = 0, mq = 0, mu = 0; uint32_t fail = 0, n2 = 0, d2 = 0, u2 = 0, g2 = 0, a2 = 0, px = 0, bad = 0, cd[NAT] = { 0 }, ramp = 0, far = 0, nt = 0;
    uint32_t eh[6] = { 0 }, ah[6] = { 0 }, big[NAT] = { 0 }, real = 0, most = 0, looked = 0, shown = 0; uint32_t zs[3] = { 0, 0, 0 }; int32_t zu = 0, zd = 0;   /* depth words: equal, farther, nearer than the kernels'; the most, in float steps */
    if (vmc_open(&o, sd_corpus2, (uint32_t)(sd_corpus2_end - sd_corpus2)) || o.h->nmesh != v->h->nmesh) { printf("STRIPCMP: corpora differ\n"); return; }
    for (uint32_t i = 0; i < v->h->nmesh; i++) {
        uint32_t a, b; const uint32_t *p;
        ta_stub_reset(); vmc_kick(&o, i, VMC_PATH_VIF); dc_vu1_ta_close(); p = ta_stub_pool(&a); memcpy(other, p, 32 * a);
        took = 0; ta_stub_cull = 0; ta_stub_reset(); vmc_kick(v, i, VMC_PATH_VIF); dc_vu1_ta_close(); p = ta_stub_pool(&b); count(v, i);
        if (two_layers(v->m[i].chunk)) {
            uint32_t na, nb, d = 0, n = 0, eu = 0, eg = 0, ea = 0;
            uint32_t x, y;
            x = layers(other, a, &na); y = layers((uint32_t *)p, b, &nb);
            draw(other + 8 * na, a - na, 0, 0); draw(p + 8 * nb, b - nb, 1, ta_stub_cull);   /* the second layers alone: u + 2 v, green and alpha */
            for (uint32_t j = 0; j < RW * RH; j++) {
                const float g = zb[0][j], h = zb[1][j], m = g > h ? g : h; n += m > 0;
                if (__builtin_fabsf(g - h) > m * (1.0f / 64.0f)) d++;
                else if (m > 0 && !(tie[0][j] | tie[1][j])) { const float *e = at[0][j], *f = at[1][j]; eu += __builtin_fabsf(e[PU] + 2.0f * e[PV] - f[PU] - 2.0f * f[PV]) > 0.004f; eg += __builtin_fabsf(e[PG] - f[PG]) > 2.0f; ea += __builtin_fabsf(e[PA] - f[PA]) > 2.0f; }
            }
            fail |= x != y; n2 += n; d2 += d; u2 += eu; g2 += eg; a2 += ea;
            printf("STRIPCMP: mesh %lu: strips with one layer: kernels %lu, entries %lu; second layer: pixels %lu, differing %lu, another u %lu, green %lu, alpha %lu\n",
                   (unsigned long)i, (unsigned long)x, (unsigned long)y, (unsigned long)n, (unsigned long)d, (unsigned long)eu, (unsigned long)eg, (unsigned long)ea);
        }
        nm += b;
        for (uint32_t j = 0; j < b; j++) { const float *e = (const float *)p + 8 * j; far += !(__builtin_fabsf(e[1]) < 2400.0f && __builtin_fabsf(e[2]) < 2560.0f); }
        draw(other, a, 0, 0); draw(p, b, 1, ta_stub_cull);
        uint32_t w = 0;
        for (uint32_t j = 0; j < RW * RH; j++) { const float x = zb[0][j], y = zb[1][j], m = x > y ? x : y; px += m > 0; w += __builtin_fabsf(x - y) > m * (1.0f / 64.0f);
            if (m > 0 && (tie[0][j] | tie[1][j])) nt++;
            else if (m > 0 && __builtin_fabsf(x - y) <= m * 0x1p-10f) { for (int k = 0; k < NAT; k++) cd[k] += __builtin_fabsf(at[0][j][k] - at[1][j][k]) > (k == PU || k == PV ? 0.02f : 3.0f); ramp += at[0][j][PA] > 3.0f && at[0][j][PA] < 252.0f; } }
        bad += w;
        for (uint32_t j = 0; j < RW * RH; j++) {        /* each pixel that differs: is it one an edge passes over within the two pools' difference in x y? */
            const float x = zb[0][j], y = zb[1][j], m = x > y ? x : y; const int dz = __builtin_fabsf(x - y) > m * (1.0f / 64.0f); uint32_t da = 0;
            if (!dz && m > 0 && !(tie[0][j] | tie[1][j]) && __builtin_fabsf(x - y) <= m * 0x1p-10f) for (int k = 0; k < NAT; k++) {
                const float e = __builtin_fabsf(at[0][j][k] - at[1][j][k]) * (k == PU || k == PV ? 1000.0f : 1.0f); if (e > (k == PU || k == PV ? 20.0f : 3.0f)) { da = 1; if ((uint32_t)e > big[k]) big[k] = (uint32_t)e; } }
            if (!(dz | (int)da)) continue; looked++;
            const uint32_t e0 = looked < 4000 ? edge(other, a, j % RW, j / RW) : 1000000, e1 = looked < 4000 ? edge(p, b, j % RW, j / RW) : 1000000, e = e0 < e1 ? e0 : e1, /* the rest counts as far from an edge */ c = e < 32 ? 0 : e < 63 ? 1 : e < 125 ? 2 : e < 250 ? 3 : e < 1000 ? 4 : 5;
            if (dz) { eh[c]++; if (e >= 125) { real++; if (real < 12) printf("STRIPCMP: mesh %lu %08lx x %lu y %lu: nearest edge %lu/1000 px, 1/w %08lx %08lx\n", (unsigned long)i, (unsigned long)v->m[i].chunk, (unsigned long)(j % RW), (unsigned long)(j / RW), (unsigned long)e, (unsigned long)((uint32_t *)zb[0])[j], (unsigned long)((uint32_t *)zb[1])[j]); } } else {
                ah[c]++; const uint32_t mv = shown < 200 ? moved(other, a, j % RW, j / RW, at[1][j]) : 9999; shown++; if (mv > most) most = mv;
                if (mv >= 63 && shown < 20) { const float *f = at[0][j], *g = at[1][j];
                    printf("STRIPCMP: mesh %lu %08lx x %lu y %lu: edge %lu, moved %lu/1000 px; u %d %d v %d %d a %d %d r %d %d g %d %d b %d %d\n", (unsigned long)i, (unsigned long)v->m[i].chunk, (unsigned long)(j % RW), (unsigned long)(j / RW), (unsigned long)e, (unsigned long)mv,
                           (int)(f[PU] * 1e3f), (int)(g[PU] * 1e3f), (int)(f[PV] * 1e3f), (int)(g[PV] * 1e3f), (int)f[PA], (int)g[PA], (int)f[PR], (int)g[PR], (int)f[PG], (int)g[PG], (int)f[PB], (int)g[PB]); } }
        }
        if (w > 8) for (uint32_t j = 0, o = 0; j < RW * RH && o < 3; j++) if (zb[0][j] != zb[1][j] && __builtin_fabsf(zb[0][j] - zb[1][j]) > zb[0][j] / 64) { o++;
            printf("STRIPCMP:  x %lu y %lu: kernels %08lx entries %08lx\n", (unsigned long)(j % RW), (unsigned long)(j / RW), (unsigned long)((uint32_t *)zb[0])[j], (unsigned long)((uint32_t *)zb[1])[j]); }
        if (w > 8) printf("STRIPCMP: mesh %lu entries %lu, kernels %lu: %lu pixels\n", (unsigned long)i, (unsigned long)b, (unsigned long)a, (unsigned long)w);
        if (a != b) { nc++; continue; }
        for (uint32_t j = 0; j < a; j++) {
            const uint32_t *x = p + 8 * j, *y = other + 8 * j; float d;
            eol += x[0] != y[0]; same++;
            for (int k = 1; k < 3; k++) if ((d = fa(x[k], y[k], 0) / (1.0f + __builtin_fabsf(((const float *)y)[k]) * 0.001f)) > mx) { mx = d; if (d > 0.13f) printf("STRIPCMP: mesh %lu entry %lu word %d %08lx %08lx\n", (unsigned long)i, (unsigned long)j, k, (unsigned long)x[k], (unsigned long)y[k]); }
            if ((d = fa(x[3], y[3], 1)) > mq) mq = d;
            { const int32_t e = (int32_t)(x[3] - y[3]); zs[e ? 1 + (e > 0) : 0]++; if (e > zu) zu = e; if (e < zd) zd = e; }
            for (int k = 4; k < 6; k++) if ((d = fa(x[k], y[k], 0)) > mu) mu = d;
            for (int k = 6; k < 8; k++) for (int s = 0; s < 32; s += 8) { const int e = (int)(x[k] >> s & 255) - (int)(y[k] >> s & 255); const uint32_t g = (uint32_t)(e < 0 ? -e : e); if (g > dc) { dc = g; printf("STRIPCMP: mesh %lu entry %lu word %d %08lx %08lx\n", (unsigned long)i, (unsigned long)j, k, (unsigned long)x[k], (unsigned long)y[k]); } }
        }
    }
    printf("STRIPCMP: %lu entries, %lu compared, %lu meshes with another count; command words %lu, x y %d/1000 px (+ 1/1000 of it), 1/w %d * 2^-30, u v %d/1000000, colour / fog %lu\n",
           (unsigned long)nm, (unsigned long)same, (unsigned long)nc, (unsigned long)eol, (int)(mx * 1000.0f), (int)(mq * 0x1p30f), (int)(mu * 1e6f), (unsigned long)dc);
    printf("STRIPCMP: 1/w: %lu equal, %lu farther (%ld steps at most), %lu nearer (%ld)\n", (unsigned long)zs[0], (unsigned long)zs[1], (long)-zd, (unsigned long)zs[2], (long)zu);
    printf("STRIPCMP: pixels drawn %lu, differing %lu; same depth: another alpha %lu (alpha between the ends: %lu), u %lu, v %lu, red %lu, green %lu, blue %lu, fog %lu (not compared, two surfaces there: %lu); vertices beyond the GS range %lu\n",
           (unsigned long)px, (unsigned long)bad, (unsigned long)cd[PA], (unsigned long)ramp, (unsigned long)cd[PU], (unsigned long)cd[PV], (unsigned long)cd[PR], (unsigned long)cd[PG], (unsigned long)cd[PB], (unsigned long)cd[PF], (unsigned long)nt, (unsigned long)far);
    printf("STRIPCMP: differing pixels by their distance to an edge, px: <1/32 %lu, <1/16 %lu, <1/8 %lu, <1/4 %lu, <1 %lu, more %lu; pixels of another colour, u or v: %lu %lu %lu %lu %lu %lu; the kernels' picture has all of them within %lu/1000 px; most: alpha %lu, u %lu/1000, v %lu/1000, rgb %lu %lu %lu, fog %lu\n",
           (unsigned long)eh[0], (unsigned long)eh[1], (unsigned long)eh[2], (unsigned long)eh[3], (unsigned long)eh[4], (unsigned long)eh[5], (unsigned long)ah[0], (unsigned long)ah[1], (unsigned long)ah[2], (unsigned long)ah[3], (unsigned long)ah[4], (unsigned long)ah[5], (unsigned long)most,
           (unsigned long)big[PA], (unsigned long)big[PU], (unsigned long)big[PV], (unsigned long)big[PR], (unsigned long)big[PG], (unsigned long)big[PB], (unsigned long)big[PF]);
    /* the limits: twice what the corpora of docs/VU1.md show (edges of a pixel, colours of steep ones); tests/vu1/stripbreak.sh's copies are 5 times over or more (figures there).
     * Pixels drawn by one of the two only: 1 / 100, of them 1 / 1000 further than 1/8 px from an edge (dr_bf: 106 of 19,081, all within 1/32 px) */
    for (int k = 0; k < NAT; k++) fail |= cd[k] > px / 250;
    fail |= (px == 0) | (bad > px / 100) | (real > px / 1000) | (d2 > n2 / 250) | (u2 > n2 / 16) | (g2 > n2 / 250) | (a2 > n2 / 250);
    printf("STRIPCMP: second layers: pixels %lu, differing %lu, another u %lu, green %lu, alpha %lu\n", (unsigned long)n2, (unsigned long)d2, (unsigned long)u2, (unsigned long)g2, (unsigned long)a2);
    for (uint32_t k = 0; k < 24 && pr[k].key; k++) {
        printf("STRIPCMP: program %08lx: batches %lu, taken by the strips %lu, refused %lu; meshes not converted %lu\n", (unsigned long)pr[k].key, (unsigned long)pr[k].nb, (unsigned long)pr[k].took,
               (unsigned long)(pr[k].nb - pr[k].took), (unsigned long)pr[k].left);
#ifndef SB_REFUSED
        fail |= two_layers(pr[k].key) & (pr[k].took != pr[k].nb);
#endif
    }
    printf("STRIPCMP: %s\n", fail ? "FAIL" : "PASS");
    dc_strip_report();
}
#endif
/* SB_NEAR (corpora with the camera inside): there w is a small difference of large terms, whose rounding the factor changes: 1 / w may be 2 ^ -17 off (a factor
 * left out or put in twice is 2 ^ -12), x y outside the screen are not judged */
#ifdef SB_NEAR
#define STEP_Q 0x1p-17f
#define STEP_XY(nx, n) 0
#else
#define STEP_Q 0x1p-19f
#define STEP_XY(nx, n) ((nx) > (n) / 1000)
#endif
#ifdef SB_STEP                      /* every mesh again behind eight depth steps (gs_pvr.c rs_z): the same entries, 1 / w times their factor */
#include "dc_strip.h"
extern float ta_stub_zf; extern uint32_t ta_stub_states, ta_stub_cut, ta_stub_cutat;
static uint32_t one[8 * 32768];
static void step(vmc_t *v) {
    const float f = 1.0f + 8.0f / 32768.0f;
    uint32_t n = 0, nc = 0, cmd = 0, col = 0, fog = 0, far = 0, nx = 0, bad; float mq = 0, mx = 0, mu = 0, ms = 0;
    for (uint32_t i = 0; i < v->h->nmesh; i++) {
        uint32_t a, b; const uint32_t *p;
        ta_stub_zf = 1.0f; ta_stub_reset(); vmc_kick(v, i, VMC_PATH_VIF); dc_vu1_ta_close(); p = ta_stub_pool(&a); memcpy(one, p, 32 * a);
        ta_stub_zf = f; ta_stub_reset(); vmc_kick(v, i, VMC_PATH_VIF); dc_vu1_ta_close(); p = ta_stub_pool(&b);
        if (a != b) { nc++; continue; }
        for (uint32_t j = 0; j < a; j++) {
            const uint32_t *const x = p + 8 * j, *const y = one + 8 * j; const float *const X = (const float *)x, *const Y = (const float *)y; float d;
            n++; cmd += x[0] != y[0]; col += x[6] != y[6];
            const int g = (int)(x[7] >> 24) - (int)(y[7] >> 24); fog += g > 1 || g < -1;
            if ((d = __builtin_fabsf(X[3] / (Y[3] * f) - 1.0f)) > mq) mq = d;
            far += d > STEP_Q;
            const int on = __builtin_fabsf(Y[1] - 320.0f) < 400.0f && __builtin_fabsf(Y[2] - 240.0f) < 300.0f; int o = 0;
            for (int k = 1; k < 3; k++) {
                const float e = __builtin_fabsf(X[k] - Y[k]); if (on && e > ms) ms = e;
                if ((d = e / (1.0f + __builtin_fabsf(Y[k]))) > mx) mx = d;
                o |= d > 0x1p-18f;
            }
            if (o && nx++ < 6) printf("STRIPSTEP: mesh %lu %08lx entry %lu: x %d/1000 +%d/1000000, y %d/1000 +%d/1000000, 1/w %d/1000000\n", (unsigned long)i, (unsigned long)v->m[i].chunk, (unsigned long)j,
                                      (int)(Y[1] * 1e3f), (int)((X[1] - Y[1]) * 1e6f), (int)(Y[2] * 1e3f), (int)((X[2] - Y[2]) * 1e6f), (int)(Y[3] * 1e6f));
            for (int k = 4; k < 6; k++) if ((d = __builtin_fabsf(X[k] - Y[k]) / (1.0f + __builtin_fabsf(Y[k]))) > mu) mu = d;
        }
    }
    /* the scene is cut in the middle of a mesh, before the first state of a slice (skin_two asks for two a slice): the entries behind it without the factor */
    uint32_t cm = 0, cn = 0, ct = 0, two = 0, c2 = 0; float cq = 0;
    for (uint32_t i = 0; i < v->h->nmesh; i++) {
        uint32_t a, b; const uint32_t *p; const uint32_t key = v->m[i].chunk, t2 = key == 0x404d6534u || key == 0x4428160bu || key == 0x82b9cf29u || key == 0xdc3bcfb6u;
        ta_stub_zf = 1.0f; ta_stub_states = ta_stub_cut = 0; ta_stub_reset(); vmc_kick(v, i, VMC_PATH_VIF); dc_vu1_ta_close(); p = ta_stub_pool(&a); memcpy(one, p, 32 * a);
        for (uint32_t at = 3, all = ta_stub_states; at <= all && at < 9; at += 2) {
            ta_stub_zf = f; ta_stub_states = 0; ta_stub_cut = at; ta_stub_reset(); vmc_kick(v, i, VMC_PATH_VIF); dc_vu1_ta_close(); p = ta_stub_pool(&b);
            uint32_t w = a != b;
            for (uint32_t j = 0; j < a && a == b; j++) {
                const float x = ((const float *)p)[8 * j + 3], y = ((const float *)one)[8 * j + 3] * (j < ta_stub_cutat ? f : 1.0f);
                const float d = __builtin_fabsf(x / y - 1.0f); w |= !(d <= STEP_Q); if (d > cq) cq = d;
            }
            ct++; cm += w; two += t2; c2 += t2 & w;
            if (w && cn++ < 6) printf("STRIPSTEP: mesh %lu %08lx cut at state %lu, entry %lu of %lu: wrong\n", (unsigned long)i, (unsigned long)key, (unsigned long)at, (unsigned long)ta_stub_cutat, (unsigned long)a);
        }
        ta_stub_cut = 0;
    }
    printf("STRIPSTEP: %lu cuts inside a mesh, wrong %lu; of a two-layer skin %lu, wrong %lu; 1/w off at most %d * 2^-24: %s\n", (unsigned long)ct, (unsigned long)cm, (unsigned long)two, (unsigned long)c2, (int)(cq * 0x1p24f), cm || !two ? "FAIL" : "PASS");
    ta_stub_zf = 1.0f;
    bad = (n == 0) | nc | cmd | col | fog | far | (ms > 0.01f) | STEP_XY(nx, n) | (mu > 0x1p-18f);   /* (x y: a cut's vertex has the difference of two w in it) */
    printf("STRIPSTEP: %lu entries, meshes with another count %lu, command %lu, colour %lu, fog %lu, 1/w off the factor %lu (most %d * 2^-24), x y on the screen %d/1000000 px, elsewhere over 2^-18 of it %lu (most %d * 2^-24), u v %d * 2^-24: %s\n", (unsigned long)n, (unsigned long)nc,
           (unsigned long)cmd, (unsigned long)col, (unsigned long)fog, (unsigned long)far, (int)(mq * 0x1p24f), (int)(ms * 1e6f), (unsigned long)nx, (int)(mx * 0x1p24f), (int)(mu * 0x1p24f), bad ? "FAIL" : "PASS");
    dc_strip_report();
}
#endif
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));
    mmu_init_basic();
    vmc_t v;
    if (vmc_open(&v, sd_corpus, (uint32_t)(sd_corpus_end - sd_corpus))) { printf("STRIPBENCH: corpus rejected\n"); return 1; }
    dc_vu1_ta_on = 1; dc_vu1_init(); memset(dc_vu1.mem, 0, sizeof dc_vu1.mem);
    uint32_t nv = 0, ne = 0, nb = 0, ph = 0;
    for (uint32_t i = 0; i < v.h->nmesh; i++) {
        uint32_t e; ta_stub_reset(); vmc_kick(&v, i, VMC_PATH_VIF); dc_vu1_ta_close(); ta_stub_pool(&e); ne += e; ph = (ph ^ ta_stub_pool_hash()) * 16777619u;
        nv += v.m[i].nvert; nb += v.m[i].nbatch;
    }
    dc_vu1_report();
#ifdef SB_CMP
    gifon = 1; compare(&v); gifon = 0;
#endif
#ifdef SB_STEP
    step(&v);
#endif
    printf("STRIPBENCH: meshes %lu vertices %lu strips %lu entries %lu, pool %08lx\n", (unsigned long)v.h->nmesh, (unsigned long)nv, (unsigned long)nb, (unsigned long)ne, (unsigned long)ph);
    for (;;) {
        for (uint32_t i = 0; i < v.h->nmesh; i++) {
            ta_stub_reset(); vmc_kick(&v, i, VMC_PATH_VIF); dc_vu1_ta_close();
        }
        sb_upd++;
    }
}
