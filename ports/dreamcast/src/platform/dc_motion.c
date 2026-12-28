/* Native, exact replacement of the NN motion sampling (ld --wrap, Makefile GAME_WRAPS): the pose of every node of an object from its
 * key frames, before the matrix walk 0x51D6D0 (dc_drawsub.c). Same memory, same operations in the same order, separately rounded.
 * Host test tests/asm_c/test_motion.sh against bin2asm + mips2c of the originals.
 *   func_0051D590 (out, object, motion, frame): all nodes: out 0x30 bytes a node {position, quaternion +0x10, scale +0x20}. Nothing for a
 *     motion without flag 1; the rest pose (func_0051CF00) when the frame is outside the motion. func_0051D470 (out, object, n, motion,
 *     frame): node n alone.
 *   Inlined, one node: func_0051D070: the node's own values, then its tracks (0x28 bytes: {type, interpolation, node +8, range +0xC / +0x10,
 *     key range +0x14 / +0x18, keys +0x1C, +0x24}, sorted by node): position 0x700, rotation 0x7800, scale 0x38000, others 0xC0000 to the
 *     hook *0x873E98 (func_0051A310). The quaternion of the three angles is made once, after the tracks: the original also made the one of
 *     the rest pose first, which nobody saw. Constant (4) and linear (2) keys are read here (0x519600, 0x519F50, 0x51A130, 0x51A4F0,
 *     0x51A560, 0x51A5E0, 0x51A650, 0x51A6D0, 0x51A750, 0x51A7E0, 0x51A890, 0x51A980, 0x51AA40, 0x51AB90, 0x51AC90); curves and quaternion
 *     keys by the originals 0x519600 / 0x519F50 / 0x51A130.
 *   func_00518EE0 (&f, mode, a, b, frame): the frame in the range a..b by the mode (once, held, repeated, there and back); 0: not played.
 *   func_00517A20 / 0x517B50 / 0x517C80 (q, x, y, z): the quaternion of three angles, in three orders. */
#include <stdint.h>
#include <string.h>
#include "dc_sincos.h"

#define MO_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define MO_F(a) (*(volatile float *)(uintptr_t)(a))
#define MO_INLINE static inline __attribute__((always_inline))
#define MO_OBJ  0x00873C50u   /* gp - 0x4320 */
#define MO_HOOK 0x00873E98u   /* gp - 0x40D8 */
#define MO_EPS  0x008728D8u   /* gp - 0x5698 */

#ifdef __sh__
#define MO_LOCAL
#else
#define MO_LOCAL static   /* host test: an address below 4 GB */
#endif

void *mips_resolve(uint32_t);
#define MO_X uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float
uint32_t func_00519600(MO_X);
uint32_t func_00519F50(MO_X);
uint32_t func_0051A130(MO_X);
uint32_t func_0051A310(uint32_t, uint32_t, float);
uint32_t func_0051CF00(uint32_t, uint32_t);
uint32_t func_0051CDC0(uint32_t, uint32_t, uint32_t);

MO_INLINE uint32_t mo_bits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
MO_INLINE float mo_div(float a, float b) {   /* mips2c dc_ee_divf */
    const uint32_t ub = mo_bits(b);
    float q;
    uint32_t u;
    if (__builtin_expect(!(ub & 0x7F800000u), 0)) { u = ((mo_bits(a) ^ ub) & 0x80000000u) | 0x7F7FFFFFu; memcpy(&q, &u, 4); return q; }
    q = a / b; u = mo_bits(q);
    if (__builtin_expect((u & 0x7F800000u) == 0x7F800000u, 0)) { u = (u & 0x80000000u) | 0x7F7FFFFFu; memcpy(&q, &u, 4); }
    return q;
}

static __attribute__((noinline)) void mo_quat(volatile float *q, int32_t x, int32_t y, int32_t z, uint32_t order) {
    const ds_sc X = ds_sincos(x >> 1), Y = ds_sincos(y >> 1), Z = ds_sincos(z >> 1);
    const float ss = Z.s * Y.s, cc = Z.c * Y.c, cs = Z.c * Y.s, sc = Z.s * Y.c;   /* z first, then y */
    if (order == 0x400) {
        const float a = Y.s * X.c, b = Y.c * X.s, c = Y.c * X.c, d = Y.s * X.s;
        q[0] = Z.s * a + Z.c * b; q[1] = Z.c * a - Z.s * b; q[2] = Z.s * c - Z.c * d; q[3] = Z.s * d + Z.c * c;
    } else if (order == 0x100) {
        q[0] = ss * X.c + cc * X.s; q[1] = sc * X.s + cs * X.c; q[2] = sc * X.c - cs * X.s; q[3] = cc * X.c - ss * X.s;
    } else {
        q[0] = cc * X.s - ss * X.c; q[1] = sc * X.s + cs * X.c; q[2] = sc * X.c - cs * X.s; q[3] = ss * X.s + cc * X.c;
    }
}
uint32_t __wrap_func_00517A20(uint32_t q, int32_t x, int32_t y, int32_t z) { mo_quat((volatile float *)(uintptr_t)q, x, y, z, 0); return 0; }
uint32_t __wrap_func_00517B50(uint32_t q, int32_t x, int32_t y, int32_t z) { mo_quat((volatile float *)(uintptr_t)q, x, y, z, 0x100); return 0; }
uint32_t __wrap_func_00517C80(uint32_t q, int32_t x, int32_t y, int32_t z) { mo_quat((volatile float *)(uintptr_t)q, x, y, z, 0x400); return 0; }

static uint32_t mo_range(float *f, uint32_t mode, float a, float b, float t) {
    if (mode & 0x40) return a <= t && t < b + MO_F(MO_EPS);
    mode &= 0x1F0000u;
    if (mode == 0x20000u) { *f = !(a <= t) ? a : b <= t ? b : t; return 1; }
    if (mode == 0x40000u || mode == 0x80000u) {
        if (mode == 0x40000u && a <= t && t < b) { *f = t; return 1; }
        const float d = b - a, u = t - a, k = mo_div(u, d);
        int32_t n = (int32_t)k;
        if (k < 0.0f) n--;
        if (mode == 0x80000u && (n & 1)) *f = (0.0f + (a - u)) + d * (1.0f + (float)n);
        else *f = (0.0f + t) - d * (float)n;
        return 1;
    }
    *f = t;
    return mode == 0x10000u && a <= t && t < b;
}
uint32_t __wrap_func_00518EE0(uint32_t pf, uint32_t mode, float a, float b, float t) {
    float f = 0.0f;
    const uint32_t r = mo_range(&f, mode, a, b, t);
    if (!(mode & 0x40)) MO_F(pf) = f;
    return r;
}

/* The game's memory, read without volatile: nothing here is written behind the compiler's back but by the calls */
typedef union { uint32_t u; int32_t i; float f; int16_t h[2]; } __attribute__((may_alias)) mo_w;
typedef struct { uint32_t ty, mode; int32_t node; float lo, hi, a, b; uint32_t nk, r20, keys; } __attribute__((may_alias)) mo_track;
_Static_assert(sizeof(mo_track) == 0x28, "mo_track");
#define MO_P(a) ((mo_w *)(uintptr_t)(a))

/* the last key at or before the frame (the first one when there is none), the original's probes: keys of w words that start with a float */
MO_INLINE const mo_w *mo_find(const mo_track *tr, uint32_t w, float f, uint32_t *left) {
    const mo_w *k = MO_P(tr->keys);
    uint32_t n = tr->nk, below = 0;
    while (n >= 2) { const uint32_t h = n >> 1; const mo_w *const m = k + h * w; if (f < m->f) { below += n - h; n = h; } else { k = m; n -= h; } }
    *left = below;                                                /* 0: it is the last key */
    return k;
}
/* a track of floats: all three (n 3, 16 byte keys) or one (8 byte keys) */
static __attribute__((noinline, optimize("O2"))) void mo_float(mo_w *o, const mo_track *tr, uint32_t ip, float f, uint32_t n) {
    uint32_t left;
    const mo_w *const k = n == 3 ? mo_find(tr, 4, f, &left) : mo_find(tr, 2, f, &left);
    if (n == 3) {
        if (ip == 4 || !left) { o[0].u = k[1].u; o[1].u = k[2].u; o[2].u = k[3].u; return; }
        const float t1 = k[4].f, a = mo_div(f - t1, k[0].f - t1), b = 1.0f - a;
        const float x = k[5].f * b + k[1].f * a, y = k[6].f * b + k[2].f * a, z = k[7].f * b + k[3].f * a;
        o[0].f = x; o[1].f = y; o[2].f = z;
    } else {
        if (ip == 4 || !left) { o[0].u = k[1].u; return; }
        const float t1 = k[2].f, a = mo_div(f - t1, k[0].f - t1), b = 1.0f - a;
        o[0].f = k[3].f * b + k[1].f * a;
    }
}
/* a track of angles, whole numbers in 32 bits */
static __attribute__((noinline)) void mo_angle(int32_t *o, const mo_track *tr, uint32_t ip, float f, uint32_t n) {
    uint32_t left;
    const mo_w *const k = mo_find(tr, n + 1, f, &left), *const k1 = k + n + 1;
    if (ip == 4 || !left) { for (uint32_t c = 0; c < n; c++) o[c] = k[1 + c].i; return; }
    const float t1 = k1->f, a = mo_div(f - t1, k->f - t1);
    if (n == 1) { const float b = 1.0f - a; o[0] = (int32_t)((float)k1[1].i * b + (float)k[1].i * a); return; }
    for (uint32_t c = 0; c < 3; c++) {
        const int32_t v1 = k1[1 + c].i, dv = (int32_t)(k[1 + c].u - (uint32_t)v1);
        o[c] = (int32_t)((float)v1 + a * (float)dv);
    }
}
/* the same in 16 bits, keys of 8 / 4 bytes */
static __attribute__((noinline, optimize("O2"))) void mo_angleh(int32_t *o, const mo_track *tr, uint32_t ip, float f, uint32_t n) {
    const int32_t t = (int16_t)(int32_t)f;
    const uint32_t w = (n + 1) >> 1;                              /* words a key */
    const mo_w *k = MO_P(tr->keys);
    uint32_t m = tr->nk, left = 0;
    while (m >= 2) { const uint32_t h = m >> 1; const mo_w *const p = k + h * w; if (t < p->h[0]) { left += m - h; m = h; } else { k = p; m -= h; } }
    const int16_t *const v = k->h, *const v1 = k[w].h;
    if (ip == 4 || !left) { for (uint32_t c = 1; c <= n; c++) *o++ = v[c]; return; }
    const int32_t t1 = v1[0], a = (int32_t)mo_div(65536.0f * (f - (float)t1), (float)(v[0] - t1));
    for (uint32_t c = 1; c <= n; c++) {
        const int32_t e = v1[c], dv = (int16_t)(v[c] - e);
        *o++ = (int16_t)(e + ((int32_t)((uint32_t)a * (uint32_t)dv) >> 16));
    }
}

/* one node from track k on; the first track of a later node, or the number of tracks when there is none (then none of a later node is left either) */
static __attribute__((optimize("O2"))) uint32_t mo_node(uint32_t out, uint32_t node, uint32_t n, uint32_t mo, uint32_t k, float frame) {
    const mo_w *const nd = MO_P(node);
    mo_w *const op = MO_P(out);
    const uint32_t fl = nd[0].u, order = fl & 0xF00, cnt = MO_W(mo + 0xC);
    const mo_track *tr = (const mo_track *)(uintptr_t)(MO_W(mo + 0x10) + k * 0x28u);
    uint32_t ret = cnt, rot = 0, made = 0;
    MO_LOCAL int32_t r[3];
    r[0] = r[1] = r[2] = 0;
    float f = 0.0f;
    { const uint32_t x = nd[3].u, y = nd[4].u, z = nd[5].u; op[0].u = x; op[1].u = y; op[2].u = z; }
    { const uint32_t x = nd[9].u, y = nd[10].u, z = nd[11].u; op[8].u = x; op[9].u = y; op[10].u = z; }
    if (!(fl & 2)) {
        r[0] = nd[6].i;
        if (!(fl & 0x1C000u)) { r[1] = nd[7].i; r[2] = nd[8].i; }
    }
    for (; (int32_t)k < (int32_t)cnt; k++, tr++) {
        if ((int32_t)n < tr->node) { ret = k; break; }
        const uint32_t ty = tr->ty;
        if (tr->node != (int32_t)n || !ty || !(tr->lo <= frame) || !(frame <= tr->hi)) continue;
        const uint32_t mode = tr->mode, ip = mode & 0xE77, held = mode & 0x1F0040u;
        if (held == 0x10000u) {                                   /* once: the frame itself */
            f = frame;
            if (!(tr->a <= f) || !(f < tr->b)) continue;
        } else {
            float g = f;
            const uint32_t on = mo_range(&g, mode, tr->a, tr->b, frame);
            f = g;
            if (!on) continue;
        }
        const uint32_t plain = ip == 2 || ip == 4;
        if (ty & 0x7800) {
            const uint32_t w = ty & 0x7800, one = w == 0x800 || w == 0x1000 || w == 0x2000, h = (ty & 0x1C) == 0x10;
            if (plain && (one || w == 0x3800)) {
                int32_t *const o = one ? r + (w >> 12) : r;
                if (h) mo_angleh(o, tr, ip, f, one ? 1 : 3); else mo_angle(o, tr, ip, f, one ? 1 : 3);
                rot |= 1;
            } else {
                if (!made) {   /* the quaternion of the rest pose, for a track that writes only a part of it */
                    const uint32_t s = fl & 2;
                    made = 1;
                    mo_quat((volatile float *)(uintptr_t)(out + 0x10), s ? 0 : nd[6].i, s || (fl & 0x1C000u) ? 0 : nd[7].i,
                            s || (fl & 0x1C000u) ? 0 : nd[8].i, order);
                }
                __asm__ __volatile__("" : : "r"(r) : "memory");
                rot |= func_00519600((uint32_t)(uintptr_t)tr, (uint32_t)(uintptr_t)r, out + 0x10, order, 0, 0, 0, 0, f);
                __asm__ __volatile__("" : : "r"(r) : "memory");
            }
        } else if (ty & 0x700) {
            const uint32_t w = ty & 0x700;
            if (plain && w == 0x700) mo_float(op, tr, ip, f, 3);
            else if (plain && (w == 0x100 || w == 0x200 || w == 0x400)) mo_float(op + (w >> 9), tr, ip, f, 1);
            else func_00519F50((uint32_t)(uintptr_t)tr, out, 0, 0, 0, 0, 0, 0, f);
        } else if (ty & 0x38000u) {
            const uint32_t w = ty & 0x38000u;
            if (plain && w == 0x38000u) mo_float(op + 8, tr, ip, f, 3);
            else if (plain && (w == 0x8000 || w == 0x10000u || w == 0x20000u)) mo_float(op + 8 + (w >> 16), tr, ip, f, 1);
            else func_0051A130((uint32_t)(uintptr_t)tr, out + 0x20, 0, 0, 0, 0, 0, 0, f);
        } else if (ty & 0xC0000u) {
            MO_LOCAL uint32_t e[8];
            __asm__ __volatile__("" : : "r"(e) : "memory");
            if (!func_0051A310((uint32_t)(uintptr_t)e, (uint32_t)(uintptr_t)tr, f)) continue;
            e[0] = n; memcpy(e + 1, &frame, 4); e[3] = mo; e[4] = k; e[5] = tr->ty; e[6] = tr->mode; e[7] = MO_W(MO_OBJ);
            __asm__ __volatile__("" : : "r"(e) : "memory");
            ((uint32_t (*)(uint32_t))mips_resolve(MO_W(MO_HOOK)))((uint32_t)(uintptr_t)e);
            __asm__ __volatile__("" : : : "memory");
        }
    }
    if (rot == 1 || !made) mo_quat((volatile float *)(uintptr_t)(out + 0x10), r[0], r[1], r[2], order);
    return ret;
}

uint32_t __wrap_func_0051D590(uint32_t out, uint32_t obj, uint32_t mo, float frame) {
    const uint32_t fl = MO_W(mo);
    float f = frame;
    if (!(fl & 1)) return 0;
    if (!mo_range(&f, fl, MO_F(mo + 4), MO_F(mo + 8), frame)) { func_0051CF00(out, obj); return 0; }
    MO_W(MO_OBJ) = obj;
    uint32_t k = 0;
    for (uint32_t n = 0; (int32_t)n < (int32_t)MO_W(obj + 0x28); n++, out += 0x30) k = mo_node(out, MO_W(obj + 0x30) + n * 0x90u, n, mo, k, f);
    return 0;
}
uint32_t __wrap_func_0051D470(uint32_t out, uint32_t obj, uint32_t n, uint32_t mo, float frame) {
    const uint32_t fl = MO_W(mo);
    float f = frame;
    if (!(fl & 1)) return 0;
    MO_W(MO_OBJ) = obj;
    if (!mo_range(&f, fl, MO_F(mo + 4), MO_F(mo + 8), frame)) { func_0051CDC0(out, obj, n); return 0; }
    mo_node(out, MO_W(obj + 0x30) + n * 0x90u, n, mo, 0, f);
    return 0;
}
