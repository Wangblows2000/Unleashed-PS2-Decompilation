/* Small rings as flat strips (src/platform/dc_ringflat.h; rings() of dc_strip.c and dc_gp_rings of dc_gspacket.c, cut out of them by ringflat.sh).  TEST ONLY, host.
 *  model   what is taken for a ring, and what is not
 *  shape   a ring of 12 x 4 sides, drawn as a mesh and flat at random places and turns, 3 to 20 pixels across: the pixels of both (area, both in both, the middle), the strip's form
 *  places  the tag of dc_gp_rings: the last ring's matrix moved by it is each ring's own
 *  run     rings(): the same entries wherever a chunk ends; near and far limit, no room, a depth refused: nothing drawn, the culling as it was */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include "dc_strip.h"
#include "dc_nnmesh.h"
#include "dc_sd.h"
#include "dc_vu1_ta.h"
#include "dc_strip_s.h"
#include "dc_ringflat.h"
#include "dc_quad.h"
static long bad;
#define CHK(c, ...) do { if (!(c) && ++bad <= 12) { printf("ringflat: "); printf(__VA_ARGS__); printf("\n"); } } while (0)
static uint64_t rs = 0x9E3779B97F4A7C15ull;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (uint32_t)(rs >> 16); }
static double un(void) { return (double)(rnd() % 2000001) / 1000000.0 - 1.0; }

/* ---- a ring's packet ---- */
typedef struct { dc_nm1_t h; dc_nnmesh_pk_t t[13]; struct { int16_t uv[2]; float p[3]; int16_t n[4]; } v[400]; } pk_t;
static uint32_t ring(pk_t *k, const int seg, const float rc, const float rt, const float oval, const int part) {   /* strips along the tube's four sides */
    memset(k, 0, sizeof *k);
    uint32_t n = 0;
    for (int s = 0; s < 4; s++) for (int i = 0; i <= part; i++) for (int j = 0; j < 2; j++) {
        const double a = 2 * M_PI * i / seg, b = M_PI / 2 * (s + j), r = rc + rt * cos(b);
        k->v[n].p[0] = (float)(r * cos(a)); k->v[n].p[1] = (float)(r * sin(a) * oval); k->v[n].p[2] = (float)(rt * sin(b));
        k->v[n].n[0] = (int16_t)(4096 * cos(a) * cos(b)); k->v[n].n[1] = (int16_t)(4096 * sin(a) * cos(b)); k->v[n].n[2] = (int16_t)(4096 * sin(b)); n++;
    }
    k->h.magic = DC_NM1_MAGIC; k->h.nb = 12; k->h.nv = n; k->h.fmt = DC_NM1_LIT | DC_SD_N16 | DC_SD_SHAPE_L | DC_SD_UV16; k->h.grid[0] = rc; k->h.grid[1] = (float)n; k->h.grid[2] = rt; k->h.grid[3] = oval;
    return n;
}
static void models(void) {
    static pk_t k; rf_model_t m; memset(&m, 0, sizeof m);
    ring(&k, 12, 0.245f, 0.0535f, 1, 12);
    CHK(rf_model(&m, &k.h) == 1 && fabsf(m.rc - 0.245f) < 1e-3f && fabsf(m.rt - 0.0535f) < 1e-3f, "the ring is none (rc %f rt %f)", m.rc, m.rt);
    CHK(rf_model(&m, &k.h) == 1, "the ring asked again");
    ring(&k, 16, 0.807f, 0.175f, 1, 16); CHK(rf_model(&m, &k.h) == 1 && fabsf(m.rc - 0.807f) < 1e-3f, "another ring at the same place (rc %f)", m.rc);
    ring(&k, 12, 0.245f, 0.0535f, 0.95f, 12); CHK(!rf_model(&m, &k.h), "an oval passes");
    ring(&k, 12, 0.245f, 0.0535f, 1, 9); CHK(!rf_model(&m, &k.h), "three quarters of a ring pass");
    ring(&k, 12, 0.10f, 0.09f, 1, 12); CHK(!rf_model(&m, &k.h), "a ball passes");
    ring(&k, 12, 0.245f, 0.0535f, 1, 12); k.v[17].p[2] += 0.05f; k.h.grid[1] = 1; CHK(!rf_model(&m, &k.h), "a ring with a spike passes");
    ring(&k, 12, 0.245f, 0.0535f, 1, 12); k.h.fmt &= ~DC_SD_N16; k.h.grid[1] = 2; CHK(!rf_model(&m, &k.h), "normals of another scale pass");
}
/* ---- pictures ---- */
enum { PW = 64 };
static void tri(uint8_t *b, const double *a, const double *c, const double *d) {
    const double D = (c[0] - a[0]) * (d[1] - a[1]) - (d[0] - a[0]) * (c[1] - a[1]);
    if (D == 0) return;
    const double lx = fmin(a[0], fmin(c[0], d[0])), hx = fmax(a[0], fmax(c[0], d[0])), ly = fmin(a[1], fmin(c[1], d[1])), hy = fmax(a[1], fmax(c[1], d[1]));
    for (int y = ly > 0 ? (int)ly : 0; y < PW && y <= hy; y++) for (int x = lx > 0 ? (int)lx : 0; x < PW && x <= hx; x++) {
        const double px = x + .5, py = y + .5, u = ((px - a[0]) * (d[1] - a[1]) - (d[0] - a[0]) * (py - a[1])) / D, v = ((c[0] - a[0]) * (py - a[1]) - (px - a[0]) * (c[1] - a[1])) / D;
        if (u >= 0 && v >= 0 && u + v <= 1) b[y * PW + x] = 1;
    }
}
static void turn(double r[9]) {
    double q[4], n = 0; for (int i = 0; i < 4; i++) { q[i] = un(); n += q[i] * q[i]; }
    n = sqrt(n + 1e-12); for (int i = 0; i < 4; i++) q[i] /= n;
    const double x = q[0], y = q[1], z = q[2], w = q[3];
    const double a[9] = { 1 - 2 * (y * y + z * z), 2 * (x * y + z * w), 2 * (x * z - y * w), 2 * (x * y - z * w), 1 - 2 * (x * x + z * z), 2 * (y * z + x * w), 2 * (x * z + y * w), 2 * (y * z - x * w), 1 - 2 * (x * x + y * y) };
    memcpy(r, a, sizeof a);
}
static void shapes(const int cases) {
    static pk_t k; rf_model_t m; memset(&m, 0, sizeof m);
    const uint32_t nv = ring(&k, 12, 0.245f, 0.0535f, 1, 12); rf_model(&m, &k.h);
    double worst = 1, sumi = 0, suma = 0, sumb = 0, edge = 1e9, off = 0; long cnt = 0, hole = 0, face = 0;
    for (int c = 0; c < cases; c++) {
        double r[9], P[4][4], M[4][4]; turn(r);
        const double size = 5, diam = 3 + 17 * fabs(un()), fx = 512, fy = 548, z = 2 * 0.3 * size * fx / diam, cx = 320 + 300 * un(), cy = 240 + 220 * un();
        const double t[3] = { (cx - 320) * z / fx, (cy - 240) * z / fy, z };
        /* columns: TA x, TA y, -, w of the model's axes and place */
        for (int j = 0; j < 4; j++) { const double *v = j < 3 ? r + 3 * j : t, s = j < 3 ? size : 1; P[j][0] = v[0] * s * fx + 320 * v[2] * s; P[j][1] = v[1] * s * fy + 240 * v[2] * s; P[j][2] = 0; P[j][3] = v[2] * s; }
        memcpy(M, P, sizeof M);
        float f[16]; for (int j = 0; j < 16; j++) f[j] = (float)M[j / 4][j % 4];
        rf_shape_t s; rf_look_t l; memset(&l, 0, sizeof l); for (int i = 0; i < 16; i++) { l.u[i] = i; l.v[i] = -i; l.c[i] = 0x100 + i; }
        rf_shape(&s, &m, f);
        uint32_t o[8 * RF_ENT] __attribute__((aligned(32))); const float *const e = (const float *)o; memset(o, 0xEE, sizeof o);
        rf_put(o, &s, &l, f[12], f[13], 1.0f / f[15], 0x55000000u);
        static uint8_t a[PW * PW], b[PW * PW]; memset(a, 0, sizeof a); memset(b, 0, sizeof b);
        const double x0 = floor(cx) - PW / 2, y0 = floor(cy) - PW / 2;
        static double q[400][2], g[RF_ENT][2];
        for (uint32_t i = 0; i < nv; i++) { double w[4]; for (int j = 0; j < 4; j++) w[j] = M[0][j] * k.v[i].p[0] + M[1][j] * k.v[i].p[1] + M[2][j] * k.v[i].p[2] + M[3][j]; q[i][0] = w[0] / w[3] - x0; q[i][1] = w[1] / w[3] - y0; }
        for (uint32_t i = 0; i < nv; i++) if (i % 26 > 1) tri(a, q[i - 2], q[i - 1], q[i]);
        for (int i = 0; i < RF_ENT; i++) {
            g[i][0] = e[8 * i + 1] - x0; g[i][1] = e[8 * i + 2] - y0;
            CHK(o[8 * i] == (i == RF_ENT - 1 ? 0xF0000000u : 0xE0000000u) && fabs(e[8 * i + 3] * z - 1) < 1e-5 && e[8 * i + 4] == i % 16 && e[8 * i + 5] == -(i % 16) && o[8 * i + 6] == 0x100u + i % 16 && o[8 * i + 7] == 0x55000000u, "case %d entry %d", c, i);
        }
        for (int i = 2; i < RF_ENT; i++) tri(b, g[i - 2], g[i - 1], g[i]);
        CHK(e[1] == e[8 * 16 + 1] && e[8 + 2] == e[8 * 17 + 2], "case %d: the strip is not closed", c);
        for (int i = 0; i < 16; i += 2) {                          /* outer entries are the ones further out */
            const double ax = g[i][0] + x0 - cx, ay = g[i][1] + y0 - cy, bx = g[i + 1][0] + x0 - cx, by = g[i + 1][1] + y0 - cy;
            if (fabs(r[8]) > 0.6) CHK(ax * ax + ay * ay > bx * bx + by * by, "case %d corner %d: inside out", c, i / 2);
        }
        double na = 0, nb = 0, nn = 0, nu = 0, sx = 0, sy = 0, tx = 0, ty = 0;
        for (int i = 0; i < PW * PW; i++) { na += a[i]; nb += b[i]; nn += a[i] & b[i]; nu += a[i] | b[i]; sx += a[i] * (i % PW); sy += a[i] * (i / PW); tx += b[i] * (i % PW); ty += b[i] * (i / PW); }
        CHK(nb > 0, "case %d: nothing drawn, %.1f pixels across", c, diam);
        if (diam > 12) {
            const double iou = nn / nu; sumi += iou; suma += na; sumb += nb; cnt++; if (iou < worst) worst = iou;
            off += hypot(sx / na - tx / nb, sy / na - ty / nb);
            CHK(hypot(sx / na - tx / nb, sy / na - ty / nb) < 1.2, "case %d: its middle is %.2f pixels off", c, hypot(sx / na - tx / nb, sy / na - ty / nb));
            if (fabs(r[8]) < 0.1 && nb / na < edge) edge = nb / na;
            if (fabs(r[8]) > 0.9) { face++; hole += !b[(int)(cy - y0) * PW + (int)(cx - x0)]; }
        }
    }
    printf("ringflat: %ld rings over 12 pixels: middle %.2f pixels off, in both %.3f of either (worst %.2f), area %.3f of the mesh's, seen from the side at least %.2f; hole open %ld of %ld\n", cnt, off / cnt, sumi / cnt, worst, sumb / suma, edge, hole, face);
    CHK(off / cnt < 0.25 && sumi / cnt > 0.80 && worst > 0.35 && fabs(sumb / suma - 1) < 0.12 && edge > 0.6 && hole == face, "the picture is another");
}
static void looks(void) {
    uint32_t e[8 * RF_NRM]; float *f = (float *)e; rf_look_t l; memset(e, 0, sizeof e);
    for (int i = 0; i < RF_NRM; i++) { f[8 * i + 4] = i; f[8 * i + 5] = 2 * i; e[8 * i + 6] = 0xFF000000u | 0x10101u * (uint32_t)(20 * i); }
    rf_look(&l, e);
    for (int k = 0; k < 8; k++) for (int i = 0; i < 2; i++) { const int j = (k + 4 * i) & 7;
        CHK(l.u[2 * k + i] == 0.5f * (j + 8) && l.v[2 * k + i] == j + 8 && l.c[2 * k + i] == (0xFF000000u | 0x10101u * (uint32_t)(10 * j + 80)), "corner %d %d: another colour or place in the map", k, i); }
    for (int k = 0; k < 8; k++) CHK(fabs(rf_dir[k][0] - 4096 * cos(k * M_PI / 4)) < 1 && fabs(rf_dir[k][1] - 4096 * sin(k * M_PI / 4)) < 1 && rf_dir[k][2] == 0, "normal %d", k);
}
/* ---- dc_gp_rings ---- */
#define GP_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define GP_CTX 0x50000000u
static uint32_t gp_at, gp_tags;
static uint32_t gp_chan(uint32_t g) { return g + 0x100; }
static uint32_t gp_open(uint32_t g, uint32_t kind) { CHK(kind == 1, "packet of another kind"); GP_W(gp_chan(g) + 0x44) = 1; return gp_at; }
static uint32_t __wrap_func_00537B60(uint32_t g, uint32_t end) { CHK(GP_W(gp_chan(g) + 0x44) == 0 && GP_W(gp_chan(g) + 0x48) == 0x11000000u, "the packet is not closed"); gp_at = end; gp_tags++; return 0; }
#include "gp_rings.inc"
static void places(const int cases) {
    if (mmap((void *)0x50000000, 0x20000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { perror("mmap"); exit(1); }
    double worst = 0;
    for (int c = 0; c < cases; c++) {
        const uint32_t a = 0x50001000u, s = 0x50001100u, L = 0x50001200u, MT = 0x50002000u, n = 1 + rnd() % 70;
        GP_W(a + 4) = s; GP_W(s + 4) = 9; GP_W(s + 8) = 0x01234560u; gp_at = 0x50010000u; gp_tags = 0;
        double r[9]; turn(r); const float size = (float)(1 + 6 * fabs(un()));
        for (uint32_t i = 0; i <= n; i++) { float *const m = (float *)(uintptr_t)(MT + 64 * i); for (int j = 0; j < 16; j++) m[j] = j == 15 ? 1 : j > 11 ? (float)(300 * un()) : j % 4 == 3 ? 0 : (float)(r[j / 4 * 3 + j % 4] * size); GP_W(L + 4 * i) = MT + 64 * i; }
        dc_gp_rings(a, MT, L + 4, n);
        CHK(gp_tags == (n + DC_RINGS_MAX - 1) / DC_RINGS_MAX, "%u tags for %u rings", gp_tags, n);
        const float *const m = (const float *)(uintptr_t)MT; uint32_t at = 0x50010000u, done = 0;
        while (done < n) {
            const uint32_t k = GP_W(at + 4); CHK(GP_W(at) == DC_QUADS && GP_W(at + 8) == DC_RINGS && GP_W(at + 12) == 0x01234560u && k && k <= DC_RINGS_MAX && k <= n - done, "tag's head"); if (bad) return;
            for (uint32_t i = 0; i < k; i++) { const float *const d = (const float *)(uintptr_t)(at + 16 + 16 * i), *const p = (const float *)(uintptr_t)(MT + 64 * (1 + done + i));
                for (int j = 0; j < 3; j++) { const double e = fabs(d[0] * m[j] + d[1] * m[4 + j] + d[2] * m[8 + j] + m[12 + j] - p[12 + j]); if (e > worst) worst = e; } }
            at += 16 + 16 * k; done += k;
        }
        CHK(at == gp_at, "tag's end");
    }
    printf("ringflat: places within %.5f units\n", worst); CHK(worst < 0.002, "places");
}
/* ---- rings() ---- */
dc_strip_s_t dc_strip_s; dc_vu1_ta_t dc_vu1n_fb_k; uint32_t dc_vu1_kgen, dc_vu1n_fb_gen, dc_vu1n_fb_last[12], dc_vu1n_fb_n; const uint32_t *dc_vu1n_fb_g; volatile uint32_t dc_vu1_ta_sopen; int dc_vu1_ta_on = 1;
#define S dc_strip_s
#define NI static __attribute__((noinline))
#define AI static inline __attribute__((always_inline))
#define ST(x) ((void)0)
#define FMT_KEY(h) ((h)->fmt)
#define STALE(v, k) stale
#define PVR_CULLING_NONE 0
#define PVR_CULLING_SMALL 1
#define CH 128
static int stale, room = 1, fuse = 1, cancels, ends, opens, farto; static uint32_t lessv; static struct { uint32_t on; } LK; static struct { uint32_t a; } SL; static const dc_rows_t *SLr; static uint32_t NE[8 * DC_NM1_VMAX] __attribute__((aligned(32)));
typedef float __attribute__((may_alias)) f32a;
static uint32_t pool[80 * CH * 8] __attribute__((aligned(32))), nextc, first_;
static uint32_t fu(const float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float dot3(float a, float b, float c, float x, float y, float z) { return a * x + b * y + c * z; }
static float len3(float a, float b, float c) { return sqrtf(a * a + b * b + c * c); }
static int rows(const dc_vu1_t *v, uint32_t k) { (void)v; (void)k; return 0; }
int gs_pvr_vu_run(uint32_t p, dc_strip_s_t *s, int need) { CHK(p == 0x1C && need >= 1, "run"); s->qlo = 1e-5f; s->qhi = 1e-1f; return room ? need : 0; }
void gs_pvr_vu_run_open(dc_vu1_ta_t *k, dc_strip_s_t *s) { CHK(s->r->cull == PVR_CULLING_NONE, "its header culls"); opens++; k->d = pool + 8 * (CH - first_); k->dend = pool + 8 * CH; nextc = 0; k->less = &lessv; k->vs = 28; k->nput = k->ntri = 0; k->zf = 1; s->zi = s->zf = 1; s->av = 1; s->k.fa = 100.0f * 16777216.0f; s->k.fb = 0; s->k.fogmask = 0xFF000000u;
    for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) s->M[4 * j + i] = s->r->R[i][j]; }
static void lit_k(const dc_vu1_ta_t *k) { (void)k; LK.on = 1; }
static uint32_t beyond_q(dc_vu1_ta_t *k, float w0, float w1) { if (w1 * S.qlo < 1 && w0 * S.qhi > 1) return 0; k->qlo = 1 / w1; k->qhi = 1 / w0; return 1; }
static void near_q(float w) { (void)w; }
static void light(const uint32_t *rec, uint32_t *d, uint32_t n) { CHK(!LK.on && n == RF_NRM, "light"); for (uint32_t i = 0; i < n; i++) { ((float *)d)[8 * i + 4] = (float)(int16_t)rec[6 * i + 4]; ((float *)d)[8 * i + 5] = (float)(int16_t)(rec[6 * i + 4] >> 16); d[8 * i + 6] = 0xFF000000u | ((int16_t)rec[6 * i + 5] > 0 ? 0x800000u : (int16_t)rec[6 * i + 5] < 0 ? 0x80u : 0); } }
static void far_to(const uint32_t *d, uint32_t ne, uint32_t a) { (void)d; (void)a; farto = (int)ne; }
static uint32_t less(uint32_t ss, uint32_t n, uint32_t vs) { (void)vs; CHK(ss == 1u << n, "less"); return n; }
int gs_pvr_vu_fuse_done(dc_vu1_ta_t *k, uint32_t n) { CHK(k->npos == n, "fuse"); return fuse; }
void gs_pvr_vu_cancel(void) { cancels++; } void gs_pvr_vu_cull_end(void) { ends++; CHK(S.r->cull == 2, "the culling is not put back"); }
uint32_t *gs_pvr_vu_grow(dc_vu1_ta_t *k) { CHK(k->d == k->dend, "grow before the chunk's end"); nextc += 2; k->d = pool + 8 * CH * nextc; k->dend = k->d + 8 * CH; return k->d; }
#include "strip_rings.inc"
static void runs_(const int cases) {
    static pk_t k; ring(&k, 12, 0.245f, 0.0535f, 1, 12);
    static dc_rows_t r; S.r = &r; SLr = &r; r.cull = 2; r.lo = 1; r.hi = 5000; SL.a = 128;
    const uint32_t fam = DC_STRIP_LIT | DC_STRIP_ENV | DC_STRIP_ITOF | DC_STRIP_CLIP;
    static float d[4 * DC_RINGS_MAX]; static uint32_t ref[8 * RF_ENT * DC_RINGS_MAX], got[8 * RF_ENT * DC_RINGS_MAX];
    for (int c = 0; c < cases; c++) {
        double q[9]; turn(q); const uint32_t n = 1 + rnd() % DC_RINGS_MAX; const float t[3] = { 0, 0, 300 };
        for (int j = 0; j < 4; j++) { const double a[3] = { j < 3 ? q[3 * j] * 5 : t[0], j < 3 ? q[3 * j + 1] * 5 : t[1], j < 3 ? q[3 * j + 2] * 5 : t[2] };
            r.R[0][j] = (float)(a[0] * 512 + 320 * a[2]); r.R[1][j] = (float)(a[1] * 512 + 240 * a[2]); r.R[2][j] = 0; r.R[3][j] = (float)a[2]; }
        for (uint32_t i = 0; i < 4 * n; i++) d[i] = i % 4 == 3 ? 0 : (float)(20 * un());
        for (int pass = 0; pass < 2; pass++) {
            first_ = pass ? rnd() % (CH + 1) : CH; memset(pool, 0xEE, sizeof pool); opens = ends = cancels = farto = 0; lessv = 0;
            CHK(rings(NULL, fam, &k.h, d, n) == 1, "case %d: refused", c);
            CHK(opens == 1 && ends == 1 && !cancels && dc_vu1n_fb_k.nput == RF_ENT * n && dc_vu1n_fb_k.ntri == 16 * n && farto == (int)(RF_ENT * n) && lessv == RF_ENT * n && !LK.on && dc_vu1n_fb_k.last == dc_vu1n_fb_k.d - 8, "case %d: the run's end", c);
            uint32_t *const o = pass ? got : ref; const uint32_t *p = pool + 8 * (CH - first_), *e = pool + 8 * CH; uint32_t ch = 0;
            for (uint32_t i = 0; i < RF_ENT * n; i++, p += 8) { if (p == e) { ch += 2; p = pool + 8 * CH * ch; e = p + 8 * CH; } memcpy(o + 8 * i, p, 32); }
            CHK(p == dc_vu1n_fb_k.d, "case %d: entries past the end", c);
        }
        CHK(!memcmp(ref, got, 32 * RF_ENT * n), "case %d: others across a chunk's end", c);
        const uint32_t i = rnd() % n; const float *const e = (const float *)ref + 8 * RF_ENT * i, *const x = d + 4 * i;
        double w[4], mx = 0, my = 0; for (int j = 0; j < 4; j++) w[j] = r.R[j][0] * x[0] + r.R[j][1] * x[1] + r.R[j][2] * x[2] + r.R[j][3];
        for (int j = 0; j < 16; j++) { mx += e[8 * j + 1] / 16; my += e[8 * j + 2] / 16; }
        CHK(fabs(mx - w[0] / w[3]) < 0.05 && fabs(my - w[1] / w[3]) < 0.05 && fabs(e[3] * w[3] - 1) < 1e-4, "case %d ring %u: not at its place (%f %f, %f %f)", c, i, mx, my, w[0] / w[3], w[1] / w[3]);
        CHK((((const uint32_t *)e)[6] & 0xFFFFFF) == (r.R[3][2] > 0 ? 0x40u : 0x400000u), "case %d: the side away from the eye is lit", c);
        CHK(((const uint32_t *)e)[7] == 0xE4000000u, "case %d: fog %08x", c, ((const uint32_t *)e)[7]);
        /* what it does not draw */
        opens = ends = cancels = 0;
        const float lo = r.lo, hi = r.hi;
        r.lo = 299; d[0] = d[1] = d[2] = 0; CHK(!rings(NULL, fam, &k.h, d, 1) && !opens, "near limit"); r.lo = lo;
        r.hi = 301; CHK(!rings(NULL, fam, &k.h, d, 1) && !opens, "far limit"); r.hi = hi;
        room = 0; CHK(!rings(NULL, fam, &k.h, d, 1) && !opens, "no room"); room = 1;
        CHK(!rings(NULL, fam & ~DC_STRIP_ENV, &k.h, d, 1) && !rings(NULL, fam | DC_STRIP_TWO, &k.h, d, 1) && !opens, "another program");
        stale = 1; CHK(!rings(NULL, fam, &k.h, d, 1) && !opens, "no constants"); stale = 0;
        fuse = 0; const float s3 = r.R[3][3]; r.R[3][3] = 4; for (int j = 0; j < 3; j++) d[j] = 0;
        CHK(!rings(NULL, fam, &k.h, d, 1) && opens == 1 && cancels == 1 && ends == 1 && !dc_vu1_ta_sopen, "a depth refused"); r.R[3][3] = s3; fuse = 1;
        if (bad) return;
    }
}
int main(void) {
    models(); looks(); shapes(3000); places(2000); runs_(3000);
    printf("ringflat: %s\n", bad ? "FAIL" : "OK"); return bad != 0;
}
