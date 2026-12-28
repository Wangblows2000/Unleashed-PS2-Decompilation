/* Small rings as flat strips (dc_strip.c dc_strip_rings, docs/VU1.md "Small rings").
 * A ring is a tube of four sides about a circle in the model's x y plane: its outline on the screen is the circle's ellipse, half the tube's width further
 * out and further in.  A ring too small for its tube to be seen gets that outline alone: eight corners of the ellipse, two entries each, one strip with
 * the hole left open.  All rings of a tag have one rotation, so the ellipse's four corner vectors (the other four are their negatives), the lights and the
 * environment map's u v are made once; a ring costs one division, and it is seen from its own place (the corners' part along w is taken off by its x y).
 * Colour and u v of a corner: the mean of what the tube's side towards the eye and its outer (inner) side have there.  Plain C: tests/vu1/ringflat.c */
#ifndef DC_RINGFLAT_H
#define DC_RINGFLAT_H
#include <stdint.h>
#include "dc_nnmesh.h"
enum { RF_CORNERS = 8, RF_ENT = 2 * RF_CORNERS + 2, RF_NRM = RF_CORNERS + 1 };
/* the eight corners as good as the model's twelve: the same area */
#define RF_AREA 1.030f
#define RF_TUBE 0.9f                    /* the mean of a square tube's half width over its turn */
#define RF_WIDE 0.5f                    /* half the strip's width at least, pixels: no gaps in the ring */
typedef struct { const dc_nm1_t *h; uint32_t nv; float grid[4]; uint32_t ok; float c[3], rc, rt; } rf_model_t;   /* the model asked last; its middle, the circle's radius, the tube's */
typedef struct { float ex[4], ey[4], ew[4], sx, sy, ix, iy; } rf_shape_t;
typedef struct { float u[2 * RF_CORNERS], v[2 * RF_CORNERS]; uint32_t c[2 * RF_CORNERS]; } rf_look_t;   /* outer, inner of each corner */
/* unit normals of the outer side at the corners (the inner side's at a corner is the outer one's opposite), then towards +z and -z: DC_NM1_LIT records, x 4096 */
static const int16_t rf_dir[RF_CORNERS + 2][3] = { { 4096, 0, 0 }, { 2896, 2896, 0 }, { 0, 4096, 0 }, { -2896, 2896, 0 }, { -4096, 0, 0 }, { -2896, -2896, 0 }, { 0, -4096, 0 }, { 2896, -2896, 0 },
                                                   { 0, 0, 4096 }, { 0, 0, -4096 } };
static inline float rf_abs(const float x) { return __builtin_fabsf(x); }
/* is this mesh such a ring?  Asked once a model: where it lies, how many vertices and its grid tell another one */
static __attribute__((noinline)) uint32_t rf_model(rf_model_t *const m, const dc_nm1_t *const h) {
    if (m->h == h && m->nv == h->nv && m->grid[0] == h->grid[0] && m->grid[1] == h->grid[1] && m->grid[2] == h->grid[2] && m->grid[3] == h->grid[3]) return m->ok;
    m->h = h; m->nv = h->nv; m->ok = 0;
    for (int i = 0; i < 4; i++) m->grid[i] = h->grid[i];
    if ((h->fmt & (DC_NM1_LIT | DC_SD_N16 | DC_NM1_SKIN)) != (DC_NM1_LIT | DC_SD_N16) || h->nv < 24) return 0;
    const float *const r0 = (const float *)(const void *)(dc_nm1_batches(h) + h->nb) + 1;
    float lo[3], hi[3], in = 3.0e38f, out = 0.0f;
    for (int i = 0; i < 3; i++) lo[i] = hi[i] = r0[i];
    const float *r = r0;
    for (uint32_t n = h->nv; n; n--, r += 6) for (int i = 0; i < 3; i++) { if (r[i] < lo[i]) lo[i] = r[i]; if (r[i] > hi[i]) hi[i] = r[i]; }
    for (int i = 0; i < 3; i++) m->c[i] = 0.5f * (lo[i] + hi[i]);
    const float ex = hi[0] - lo[0], ey = hi[1] - lo[1], t = 0.5f * (hi[2] - lo[2]);
    if (!(rf_abs(ex - ey) < 0.02f * ex)) return 0;
    r = r0;
    for (uint32_t n = h->nv; n; n--, r += 6) {
        const float x = r[0] - m->c[0], y = r[1] - m->c[1], d = __builtin_sqrtf(x * x + y * y);
        if (d < in) in = d;
        if (d > out) out = d;
    }
    const float rc = 0.5f * (out + in), rt = 0.5f * (out - in);
    if (!(in > 0.4f * out) || !(rf_abs(t - rt) < 0.35f * rt)) return 0;
    uint32_t all = 0;                                             /* (every vertex on the tube, and all the way round) */
    r = r0;
    for (uint32_t n = h->nv; n; n--, r += 6) {
        const float x = r[0] - m->c[0], y = r[1] - m->c[1], z = r[2] - m->c[2], d = __builtin_sqrtf(x * x + y * y) - rc, q = __builtin_sqrtf(d * d + z * z);
        if (!(rf_abs(q - rt) < 0.35f * rt)) return 0;
        all |= 1u << ((x > 0.0f) | (y > 0.0f) << 1 | (rf_abs(x) > rf_abs(y)) << 2);
    }
    if (all != 255) return 0;
    m->rc = rc; m->rt = 0.5f * (rt + t);
    return m->ok = 1;
}
/* M: columns of x y - w (dc_strip_s_t M): the corners' vectors and the tube's half width in pixels times w */
static inline void rf_shape(rf_shape_t *const s, const rf_model_t *const m, const float *const M) {
    static const float dir[4][2] = { { 1.0f, 0.0f }, { 0.70710678f, 0.70710678f }, { 0.0f, 1.0f }, { -0.70710678f, 0.70710678f } };
    const float rc = RF_AREA * m->rc, w0 = M[3], w1 = M[7], w2 = M[11], ww = w0 * w0 + w1 * w1 + w2 * w2, iw = ww > 0.0f ? 1.0f / ww : 0.0f;
    for (int k = 0; k < 4; k++) {
        const float a = dir[k][0] * rc, b = dir[k][1] * rc;
        s->ex[k] = M[0] * a + M[4] * b; s->ey[k] = M[1] * a + M[5] * b; s->ew[k] = w0 * a + w1 * b;
    }
    const float xw = M[0] * w0 + M[4] * w1 + M[8] * w2, yw = M[1] * w0 + M[5] * w1 + M[9] * w2;   /* (the parts across w's) */
    const float sx = __builtin_sqrtf(M[0] * M[0] + M[4] * M[4] + M[8] * M[8] - xw * xw * iw), sy = __builtin_sqrtf(M[1] * M[1] + M[5] * M[5] + M[9] * M[9] - yw * yw * iw);
    s->sx = RF_TUBE * m->rt * sx; s->sy = RF_TUBE * m->rt * sy; s->ix = 1.0f / sx; s->iy = 1.0f / sy;
}
static inline uint32_t rf_mean(const uint32_t a, const uint32_t b) { return (a >> 1 & 0x7F7F7F7Fu) + (b >> 1 & 0x7F7F7F7Fu) + (a & b & 0x01010101u); }
/* e: RF_NRM entries with u v colour of the normals 0 .. 7 and of the side towards the eye */
static inline void rf_look(rf_look_t *const l, const uint32_t *const e) {
    const float *const f = (const float *)(const void *)e, fu = f[8 * RF_CORNERS + 4], fv = f[8 * RF_CORNERS + 5];
    const uint32_t fc = e[8 * RF_CORNERS + 6];
    for (int k = 0; k < RF_CORNERS; k++) for (int i = 0; i < 2; i++) {
        const int j = 8 * ((k + 4 * i) & 7);
        l->u[2 * k + i] = 0.5f * (f[j + 4] + fu); l->v[2 * k + i] = 0.5f * (f[j + 5] + fv); l->c[2 * k + i] = rf_mean(e[j + 6], fc);
    }
}
/* one ring: its middle X Y W; fog: the entries' last word.  RF_ENT entries at o */
#ifdef __sh__
static inline __attribute__((always_inline)) float rf_iroot(float x) { __asm__("fsrra %0" : "+f"(x)); return x; }
static inline __attribute__((always_inline)) void rf_line(uint32_t *const o, const uint32_t v) { register uint32_t a __asm__("r0") = v; __asm__ __volatile__("movca.l %1,@%2" : "=m"(*o) : "z"(a), "r"(o)); }
#else
static inline float rf_iroot(const float x) { return 1.0f / __builtin_sqrtf(x); }
static inline void rf_line(uint32_t *const o, const uint32_t v) { *o = v; }
#endif
static __attribute__((noinline)) void rf_put(uint32_t *o, const rf_shape_t *const s, const rf_look_t *const l, const float X, const float Y, const float q, const uint32_t fog) {
    const float cx = X * q, cy = Y * q, hx = s->sx * q, hy = s->sy * q, wx = hx > RF_WIDE ? hx : RF_WIDE, wy = hy > RF_WIDE ? hy : RF_WIDE;
    float px[4], py[4], ox[4], oy[4];
    for (int k = 0; k < 4; k++) { px[k] = (s->ex[k] - cx * s->ew[k]) * q; py[k] = (s->ey[k] - cy * s->ew[k]) * q; }
    const float turn = px[0] * py[2] - py[0] * px[2] < 0.0f ? -1.0f : 1.0f;    /* seen from behind: the way round is the other one */
    for (int k = 0; k < 4; k++) {                                  /* the ellipse's normal: across its tangent, which is the corner a quarter further */
        const float g = k < 2 ? turn : -turn;
        const float nx = g * py[(k + 2) & 3] * s->iy, ny = -g * px[(k + 2) & 3] * s->ix, i = rf_iroot(nx * nx + ny * ny + 1.0e-20f);
        ox[k] = nx * i * wx; oy[k] = ny * i * wy;
    }
    for (int k = 0; k <= RF_CORNERS; k++) {
        const int j = k & 3, a = 2 * (k & 7);
        const float g = k & 4 ? -1.0f : 1.0f, x = g * px[j], y = g * py[j], dx = g * ox[j], dy = g * oy[j];
        float *f = (float *)(void *)o;
        rf_line(o, 0xE0000000u);
        f[1] = cx + (x + dx); f[2] = cy + (y + dy); f[3] = q; f[4] = l->u[a]; f[5] = l->v[a]; o[6] = l->c[a]; o[7] = fog;
        o += 8; f += 8;
        rf_line(o, k == RF_CORNERS ? 0xF0000000u : 0xE0000000u);
        f[1] = cx + (x - dx); f[2] = cy + (y - dy); f[3] = q; f[4] = l->u[a + 1]; f[5] = l->v[a + 1]; o[6] = l->c[a + 1]; o[7] = fog;
        o += 8;
    }
}
#endif
