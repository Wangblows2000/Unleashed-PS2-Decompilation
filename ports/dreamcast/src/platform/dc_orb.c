/* Native, exact replacements of the experience orbs (CExpOrb: ld --wrap, Makefile GAME_WRAPS).  Host test tests/asm_c/test_orb.sh.
 * Up to 32 orbs of 0x1D0 bytes at self+0x50: +0 the trail's 16 points (V4), +0x100 4 corners {x y z colour u v}, +0x160 position, +0x170 speed,
 *   +0x180 16 brightnesses, +0x1C0 age, +0x1C4 homing time, +0x1C8 kind (bits 0-2) | 0x10 bounced, +0x1C9 0 free / 1 new / 2 homing / 3 fading.
 * func_003D32F0 (self): an orb is 1 + 16 quads that face the camera (the body, then its trail in the second texture).  The original sends a matrix, a
 *   program start and a vertex packet for each, after three matrix products.  Here the quads of all orbs of a texture go in one DMA tag (DC_QUADS,
 *   dc_quad.h), and only row 3 of the matrix differs from one to the next: camera * translation * R, R the inverse of the camera's rotation.
 *   No packet for a quad with all corners at or behind the eye's plane, or beyond an edge of the picture.
 *   The trail is light added to light, its points at most 0.0875 apart and 0.315 wide: points that nearly coincide in the picture become one quad at their
 *   weighted middle, with the sum of their light as long as a quad can carry it.  With more than NEAR orbs in the picture the farther ones get a quad for
 *   every two points.  Points of less than SMALL pixels are left out, faded over the pixel before.
 * func_003D2BD0 (self, fields an update): flight, bounce, homing and the trail.  An orb that has bounced uses the ray's answer only while it falls:
 *   the ray is left out otherwise. */
#include <stdint.h>
#include <string.h>
#include "dc_quad.h"

#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define F(a) (*(volatile float *)(uintptr_t)(a))
#define PF(a) ((float *)(uintptr_t)(a))
#define P32(p) ((uint32_t)(uintptr_t)(p))
#define PROJ 0x0089C6E0u
#define CTX 0x00873F48u
#define PENDING 0x00873DCCu
#define LIGHT 0x00873DC0u
#define SENT 0x00873DC8u
#define FULL 0x00873DDCu       /* colours are halved (textured) */
#define FADE 0x00891300u       /* brightness of the trail's points */
#define VEC3 0x0084A2C0u       /* the vector class' table */
#define SELF(i) (self + 0x50 + 0x1D0u * (i))

typedef uint32_t (*orb_fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float, float, float, float, float, float, float, float);
#define REST 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
void *mips_resolve(uint32_t);
uint32_t __real_func_003D32F0(uint32_t), __real_func_003D2BD0(uint32_t, float);
uint32_t __wrap_func_00537B60(uint32_t, uint32_t), func_00518310(uint32_t, uint32_t);
uint32_t Matrix4_Multiply(uint32_t d, uint32_t a, uint32_t b);
uint32_t func_000DAB50(uint32_t), func_00525660(uint32_t), func_00525710(uint32_t, uint32_t, uint32_t, uint32_t), func_00527F50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_00528130(uint32_t), func_00527EB0(uint32_t), func_000DA6D0(uint32_t, uint32_t, uint32_t, uint32_t), func_000DA3B0(uint32_t), func_005256E0(uint32_t, uint32_t);
uint32_t func_00526050(uint32_t, uint32_t, uint32_t, uint32_t), func_005267A0(void);
uint32_t func_0024EFD0(float), func_0024F030(float), func_002C5C30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_001F2790(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

static const uint32_t KIND[4] = { 0, 0x11661100u, 0x1166FF00u, 0xFF000000u };
static const float UVS[8] = { 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f };

static int orb_ours(const uint32_t e) {
    const uint8_t *b = (const uint8_t *)(uintptr_t)e;
    if ((b[0x1C8] & 7) - 1u > 2u) return 0;
    for (uint32_t k = 0; k < 4; k++) if (F(e + 0x110 + 0x18 * k) != UVS[k] || F(e + 0x114 + 0x18 * k) != UVS[4 + k]) return 0;
    return 1;
}
static inline uint32_t orb_colour(const uint32_t c) {   /* func_005265A0: r in the top byte */
    const uint32_t r = c >> 24, g = c >> 16 & 255, b = c >> 8 & 255, a = ((c & 255) + 1) >> 1;
    if (!W(FULL)) return r | g << 8 | b << 16 | a << 24;
    return (r + 1) >> 1 | ((g + 1) >> 1) << 8 | ((b + 1) >> 1) << 16 | a << 24;
}

#define SAME 0.12f             /* of a point's width: two of them are one (small ones: up to a pixel more) */
#define SMALL 1.0f             /* pixels (480 lines) */
#define EDGE 1.25f             /* of the half picture */
#define NEAR 6
typedef struct { pt_many_t many; uint32_t model[8]; const float *f; float q[4], x, y, sum, top, one; uint32_t n, c; } orb_run_t;
static void orb_put(orb_run_t *u, const float *q, uint32_t colour) {
    const uint32_t d = pt_many_slot(&u->many, P32(u->model));
    float *const o = PF(d);
    memcpy(o, u->f, 48);
    o[12] = q[0]; o[13] = q[1]; o[14] = q[2]; o[15] = q[3];
    W(d + 0x40) = colour; W(d + 0x44) = 0; W(d + 0x48) = 0; W(d + 0x4C) = 0;
    pt_many_put(&u->many);
}
static void orb_flush(orb_run_t *u) {   /* the points kept so far, as one quad */
    if (u->n == 1) orb_put(u, u->q, u->c);
    else if (u->n) {
        const float k = 1.0f / u->sum, a = u->sum < 128.0f ? u->sum : 128.0f, more = u->sum / a;
        float q[4];
        uint32_t c = (uint32_t)(int32_t)(a + 0.5f) << 24;
        for (int l = 0; l < 4; l++) q[l] = u->q[l] * k;
        for (int l = 0; l < 24; l += 8) { const float v = (float)(int32_t)(u->c >> l & 255) * more + 0.5f; c |= (uint32_t)(int32_t)(v < u->one ? v : u->one) << l; }
        orb_put(u, q, c);
    }
    u->n = 0;
}
/* a point of the trail: q its middle in clip space, c its colour, wide its width times w in pixels */
static void orb_point(orb_run_t *u, const float *q, uint32_t c, float wide, int far) {
    if (!(q[3] > 0.25f)) { orb_flush(u); if (c >> 24) orb_put(u, q, c); return; }
    const float iw = 1.0f / q[3], size = wide * iw, x = q[0] * iw * 320.0f, y = q[1] * iw * 240.0f;
    if (size < SMALL) return;
    if (size < SMALL + 1.0f) c = (c & 0xFFFFFF) | (uint32_t)(int32_t)((float)(int32_t)(c >> 24) * (size - SMALL)) << 24;
    if (!(c >> 24)) return;
    const float a = (float)(int32_t)(c >> 24);
    if (u->n) {
        const float dx = x - u->x, dy = y - u->y, lim = SAME * size + (size < 4.0f ? 1.0f - 0.25f * size : 0.0f);
        if ((far && u->n == 1) || (dx * dx + dy * dy <= lim * lim && (u->sum + a) * u->top <= 128.0f * u->one)) {
            if (u->n++ == 1) for (int l = 0; l < 4; l++) u->q[l] *= u->sum;
            for (int l = 0; l < 4; l++) u->q[l] += q[l] * a;
            u->sum += a;
            return;
        }
        orb_flush(u);
    }
    const uint32_t r = c & 255, g = c >> 8 & 255, b = c >> 16 & 255, m = r > g ? r : g;
    u->n = 1; u->c = c; u->x = x; u->y = y; u->sum = a; u->top = (float)(int32_t)(m > b ? m : b);
    for (int l = 0; l < 4; l++) u->q[l] = q[l];
}

uint32_t __wrap_func_003D32F0(uint32_t self) {
    uint32_t list[32], n = 0;
    for (uint32_t i = 0; i < 32; i++) {
        const uint8_t *b = (const uint8_t *)(uintptr_t)SELF(i);
        if (!b[0x1C8] || !b[0x1C9]) continue;
        if (!orb_ours(SELF(i))) return __real_func_003D32F0(self);
        list[n++] = SELF(i);
    }
    if (!n) return __real_func_003D32F0(self);
    const uint32_t cam = W(0x00872CACu), at = ((orb_fn)mips_resolve(W(W(cam) + 0x24)))(cam, REST);
    float room[52], *const t = (float *)(((uintptr_t)room + 15) & ~(uintptr_t)15), *const r = t + 16, *const f = t + 32;   /* 16 byte aligned (the SH-4 stack is less) */
    const float *const C = PF(at), *const P = PF(PROJ);
    memcpy(t, C, 64);
    t[12] = t[13] = 0.0f; t[14] = 1.0f;
    func_00518310(P32(r), P32(t));
    /* camera * translation differs from the camera in row 3 only, and R's rows 0-2 have w 0: rows 0-2 of the product are the same for all */
    float base[4];
    memcpy(t, C, 64);
    t[12] = t[13] = t[14] = 0.0f; t[15] = 1.0f;
    for (int l = 0; l < 4; l++) base[l] = (r[12] * C[l] + r[13] * C[4 + l]) + r[14] * C[8 + l];
    Matrix4_Multiply(P32(f), P32(t), P32(r));
    memcpy(t, f, 64);
    Matrix4_Multiply(P32(f), PROJ, P32(t));

    func_000DAB50(self + 0x3AA8);
    func_00525660(0);
    func_00525710(0, 0, 0, 0);
    func_00527F50(1, 6, 0x20, 0);
    func_00528130(2);
    func_00527EB0(0);
    float h = F(0x008701B8u);
    const float tenth = F(0x0087046Cu);
    float depth[32], last = 3.0e38f;                  /* of the bodies in the picture; beyond the last one: far */
    for (uint32_t i = 0; i < n; i++) depth[i] = 3.0e38f;
    for (uint32_t pass = 0; pass < 2; pass++) {
        if (pass && n > NEAR) for (uint32_t k = 0; k < n; k++) {   /* the NEAR-th smallest */
            uint32_t less = 0, same = 0;
            for (uint32_t i = 0; i < n; i++) { less += depth[i] < depth[k]; same += depth[i] == depth[k]; }
            if (less < NEAR && less + same >= NEAR) last = depth[k];
        }
        func_000DA6D0(self + 0x3AA8, 0, 0, pass);
        func_005256E0(func_000DA3B0(self + 0x3AA8), pass);
        if (pass) h *= F(0x00870310u);
        func_00526050(4, 1, 0, 0);
        const float x = h * f[3], y = h * f[7];
        const float wide = __builtin_fabsf(x) + __builtin_fabsf(y);   /* the nearest corner's w - the centre's */
        const float ex = h * (__builtin_fabsf(f[0]) + __builtin_fabsf(f[4])), ey = h * (__builtin_fabsf(f[1]) + __builtin_fabsf(f[5]));
        const float size = 2.0f * h * 240.0f * __builtin_fabsf(P[5]);
        orb_run_t run;
        run.many.n = 0; run.n = 0; run.f = f; run.one = W(FULL) ? 128.0f : 255.0f; run.model[7] = P32(UVS);
        for (uint32_t i = 0; i < n; i++) {
            const uint32_t e = list[i];
            uint8_t *const b = (uint8_t *)(uintptr_t)e;
            const uint32_t fades = b[0x1C9] == 3, kind = KIND[b[0x1C8] & 7];
            uint32_t c = kind;
            if (!b[0x1C9]) continue;                  /* faded out in the first pass */
            for (uint32_t k = 0; k < 4; k++) { const uint32_t v = e + 0x100 + 0x18 * k; F(v) = k < 2 ? -h : h; F(v + 4) = k & 1 ? -h : h; W(v + 8) = 0; }
            run.model[6] = e + 0x100;
            for (uint32_t j = 0; j < (pass ? 16u : 1u); j++) {
                float a;
                c = kind;
                if (fades) {
                    a = F(e + 0x180 + 4 * j);
                    a = a + tenth * -a;
                    if (a < 0.0f) a = 0.0f;
                    F(e + 0x180 + 4 * j) = a;
                    if (F(e + 0x180) < tenth) { b[0x1C9] = 0; b[0x1C8] = 0; break; }
                } else a = F(FADE + 4 * j);
                c |= (uint32_t)(int32_t)(255.0f * a);
                if (W(PENDING)) { __wrap_func_00537B60(W(CTX), W(PENDING)); W(PENDING) = 0; }
                W(SENT) = 0;                          /* no matrix waits for its program start */
                const float *const p = PF(e + 16 * j);
                float m[4], q[4];
                for (int l = 0; l < 4; l++) m[l] = base[l] + r[15] * (((p[0] * C[l] + p[1] * C[4 + l]) + p[2] * C[8 + l]) + C[12 + l]);
                for (int l = 0; l < 4; l++) q[l] = ((P[l] * m[0] + P[4 + l] * m[1]) + P[8 + l] * m[2]) + P[12 + l] * m[3];
                if (wide + q[3] <= 0.0f) continue;
                if (q[3] > 0.0f && (__builtin_fabsf(q[0]) - ex > EDGE * q[3] || __builtin_fabsf(q[1]) - ey > EDGE * q[3])) continue;
                if (pass) orb_point(&run, q, orb_colour(c), size, depth[i] > last); else { depth[i] = q[3]; orb_put(&run, q, orb_colour(c)); }
            }
            orb_flush(&run);
            for (uint32_t k = 0; k < 4; k++) W(e + 0x10C + 0x18 * k) = c;
        }
        pt_many_close(&run.many);
        func_005267A0();
    }
    return 0;
}

/* ---- update ---- */
static inline float orb_sqrt(float v) { return __builtin_sqrtf(__builtin_fabsf(v)); }
static inline float orb_div(float a, float b) {   /* EE: a zero divisor gives the largest number (dc_ee_divf) */
    if (__builtin_expect(b == 0.0f, 0)) return __builtin_signbit(a) != __builtin_signbit(b) ? -__FLT_MAX__ : __FLT_MAX__;
    return a / b;
}
static inline float orb_len2(const float *v) { return (v[1] * v[1] + v[0] * v[0]) + v[2] * v[2]; }
static inline void orb_unit(float *v) {   /* func_001F9440 */
    const float l = orb_sqrt(orb_len2(v));
    if (l < F(0x008700A4u)) { v[0] = F(0x007C2DD0u); v[1] = F(0x007C2DD4u); v[2] = F(0x007C2DD8u); return; }
    v[0] = orb_div(v[0], l); v[1] = orb_div(v[1], l); v[2] = orb_div(v[2], l);
}

uint32_t __wrap_func_003D2BD0(uint32_t self, float fields) {
    if (!*(volatile uint8_t *)(uintptr_t)0x00873544u) {   /* the first call makes the constant "up" vector: the original, when there is an orb */
        return __real_func_003D2BD0(self, fields);
    }
    const uint32_t player = W(0x00872F48u);
    const float *const at = PF(player + 0xF0), *const pull = PF(0x007F32E0u), *const up = PF(0x007F32F0u);
    const float goal[3] = { at[0], at[1], at[2] };
    const float dt = orb_div(fields, 60.0f), dh = 3.0f * dt, least = F(0x008701DCu), slack = F(0x00870474u), near2 = F(0x00870470u), soon = F(0x008702E8u), bounce = F(0x00870478u);
    for (uint32_t i = 0; i < 32; i++) {
        const uint32_t e = SELF(i);
        uint8_t *const b = (uint8_t *)(uintptr_t)e;
        if (!b[0x1C8] || b[0x1C9] == 3) continue;
        float *const pos = PF(e + 0x160), *const v = PF(e + 0x170);
        const float t = F(e + 0x1C0) + dt;
        F(e + 0x1C0) = t;
        float turn = F(e + 0x1C4) - dh;
        if (turn < least) turn = least;
        F(e + 0x1C4) = turn;
        const float d[3] = { goal[0] - pos[0], goal[1] - pos[1], goal[2] - pos[2] };
        const float l2 = orb_len2(d);
        if (l2 < near2 && !(t <= soon)) {             /* reached: counted, sound, fades */
            const uint32_t kind = b[0x1C8] & 7;
            if (kind == 1) func_0024EFD0(1.0f); else if (kind == 2) func_0024F030(1.0f);
            func_002C5C30(0x003D06A9u, 0, 0, 0);
            b[0x1C9] = 3;
            continue;
        }
        if (!(t < orb_div(20.0f, fields))) { b[0x1C9] = 3; return 0; }   /* the original leaves here, too */
        const float l = orb_sqrt(l2), k = orb_div(10.0f, l);
        const float pullto[3] = { orb_div(d[0], l) * k, orb_div(d[1], l) * k, orb_div(d[2], l) * k };
        const uint32_t hit = b[0x1C8] & 16;
        for (int c = 0; c < 3; c++) {
            if (!hit) v[c] = v[c] + pull[c];
            else if (t < 2.0f) v[c] = v[c] + ((pullto[c] * dt) * 2.0f + pull[c]);
            else v[c] = v[c] + ((pullto[c] * dt) * 2.0f + pull[c] * 0.25f);
        }
        const float s2 = orb_len2(v);
        if (!(s2 <= 625.0f)) { const float s = orb_div(25.0f, orb_sqrt(s2)); for (int c = 0; c < 3; c++) v[c] *= s; }
        for (int c = 0; c < 3; c++) pos[c] = pos[c] + v[c] * dt;
        if (hit && !(t < 1.25f)) {
            const float a[3] = { pos[0] - goal[0], pos[1] - goal[1], pos[2] - goal[2] }, s = orb_div(1.0f, orb_sqrt(orb_len2(a)) * turn);
            for (int c = 0; c < 3; c++) pos[c] = pos[c] + d[c] * s;
        }
        /* the trail: every point moves on by one, then is pulled to within the slack of the one before it */
        float *const p = PF(e);
        for (int j = 15; j > 0; j--) { p[4 * j] = p[4 * j - 4]; p[4 * j + 1] = p[4 * j - 3]; p[4 * j + 2] = p[4 * j - 2]; }
        p[0] = pos[0]; p[1] = pos[1]; p[2] = pos[2];
        for (float *q = p; q < p + 60; q += 4) {
            float a[3] = { q[0] - q[4], q[1] - q[5], q[2] - q[6] };
            const float al = orb_sqrt(orb_len2(a)), over = al <= slack ? 0.0f : al - slack;
            orb_unit(a);
            for (int c = 0; c < 3; c++) q[4 + c] = q[4 + c] + a[c] * over;
        }
        if (t <= bounce || hit) {
            if (hit && !(v[1] < 0.0f)) continue;      /* its answer changes nothing */
            const uint32_t world = W(player + 0x170);
            uint32_t vec[15], *const u = (uint32_t *)(((uintptr_t)vec + 15) & ~(uintptr_t)15);
            float *const to = (float *)u;
            for (int c = 0; c < 3; c++) { to[c] = pos[c] + -up[c] * 0.5f; u[4 + c] = u[8 + c] = 0; }
            u[3] = u[7] = u[11] = VEC3;
            if (!func_001F2790(world, P32(u + 4), P32(u + 8), P32(pos), P32(to), W(0x00872FACu))) continue;
        }
        if (!hit) {
            float a[3] = { goal[0] - pos[0], goal[1] - pos[1], goal[2] - pos[2] };
            orb_unit(a);
            v[0] = (0.0f + v[0]) + 2.0f * a[0];
            if (v[1] < 0.0f) v[1] = bounce * -v[1];
            v[2] = (0.0f + v[2]) + 2.0f * a[2];
            b[0x1C9] = 2; b[0x1C8] |= 16;
        } else if (v[1] < 0.0f) v[1] = bounce * -v[1];
    }
    return 0;
}
