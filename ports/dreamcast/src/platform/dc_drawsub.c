/* Native, exact replacements of the NN library's node-matrix walk and its VU0 macro helpers (draw submission; ld --wrap,
 * Makefile GAME_WRAPS; same contract as src/platform/dc_gamefast.c: each returns what the translated original returns and
 * writes the same memory, with every float operation of the translation in the same order, separately rounded
 * (fp-contract off)). The VU0 register file is not kept: no result depends on what the originals leave there
 * (dc_mat4.c, tools/vu0_live.py). Host test tests/asm_c/test_drawsub.sh against bin2asm + mips2c of the originals.
 *
 * VU0 helpers (src/gameplay/s171_*.cpp, t65_func_00518590.cpp; lqc2 / sqc2 ignore address bits 0-3):
 *   func_005182E0 (d, s): 64-byte copy, all four lq before the four sq (GPRs only).
 *   func_005188A0 (d, s, x, y, z): d = s with row 3 = (s0 x + s1 y + s2 z + s3 w).xyz, w = vf0 terms (translate).
 *   func_00518850 (d, s, x, y, z): rows 0-2 .xyz scaled by x / y / z, row 3 copied (scale).
 *   func_00518590 (d, m, q): d = R(q) * m, R the rotation matrix of the quaternion at q (unaligned ldl / ldr load).
 * Matrix stack (decomp s53_func_0051CD20 / s15_func_0051CD90, 0051CD00 = lw v0, 0xC(a0)): {cap, count, -, top}.
 * func_0051D6D0 (node): one object's node tree (asm m07 fallback): per sibling, push; flags 0x4000 / 0x8000 delegate
 *   the node to func_0051DE70 / func_0051E0E0 and end the walk; else translate (TRS +0), the 0x1000 billboard copy
 *   (func_00518AB0) or the 0x40000 / 0x80000 / 0x100000 row normalisations (func_0051A470), rotate (+0x10), scale
 *   (+0x20), the palette slot (node +4, s16; -1 none) = top (flag 8) or top * node matrix (+0x30), the optional
 *   per-node callback func_005165D0 (and func_00516C70's scale for node 0), the child (+8), pop, next sibling (+0xA).
 *   Its v0 is the last callee's (no caller reads it): 0 here.
 * func_005189D0 (angle, &sin, &cos): from the quarter sine table 0x816C10 (1025 values, 16 steps between two), 65536 a turn.
 * func_00518650 / 0x5186D0 / 0x518750 (d, m, angle): d = m turned about x / y / z. func_00518450, func_00518310: inverses.
 * func_00518B00 (node): the node tree of an object without motion: as
 *   0051D6D0, but translate, three angles (+0x18, their order from flags & 0xF00) and scale stand in the node; flags 1 / 2 / 4 leave
 *   them out, 0x2000 takes the position from the base matrix. Inlined: 0x51A0B0, 0x518040, 0x5188F0, 0x519A10, 0x519BD0, 0x519D90, 0x51A290.
 * func_00527500 (m, object, node, trs): one node's matrix through the nodes above it (called by 0x527A30, which sets the base matrix).
 * b105 DR PROF (windows 10-12): 0051D6D0 0.14 ms/frame self, 00518590 0.08, 0051CD20 0.07, 005182E0 0.03. */
#include <stdint.h>
#include <string.h>
#include "dc_xfpoint.h"
#include "dc_sincos.h"
#include "dc_mat4.h"

#define DS_W32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define DS_S16(a) (*(volatile int16_t *)(uintptr_t)(a))
#define DS_F32(a) (*(volatile float *)(uintptr_t)(a))

#define NN_NODES  0x00873C7Cu   /* gp - 0x42F4: node table, 0x90 B per node {flags, s16 palette, s16 child +8, s16 next +0xA, matrix +0x30} */
#define NN_TRS    0x00873C80u   /* gp - 0x42F0: 0x30 B per node {translate, quaternion +0x10, scale +0x20} */
#define NN_STACK  0x00873C84u   /* gp - 0x42EC: matrix stack */
#define NN_BBOARD 0x00873C60u   /* gp - 0x4310: billboard rotation for func_00518AB0 */
#define NN_PAL    0x00873C70u   /* gp - 0x4300: palette, 64 B per slot */
#define NN_CBOBJ  0x00873C74u   /* gp - 0x42FC: per-node callback object (0: none) */
#define NN_CBARG  0x00873C78u   /* gp - 0x42F8 */
#define NN_SCALE  0x00872880u   /* gp - 0x56F0: float */

uint32_t func_0051DE70(uint32_t);
uint32_t func_0051E0E0(uint32_t);
uint32_t func_00518AB0(uint32_t, uint32_t);
uint32_t func_0051A470(uint32_t, uint32_t);
float func_00516C70(uint32_t);
uint32_t func_005165D0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float);
uint32_t Matrix4_Multiply(uint32_t, uint32_t, uint32_t);

static inline int ds_apart(uint32_t a, uint32_t b) { return (a & ~15u) - (b & ~15u) + 63u > 126u; }

/* func_005182E0: the four lq read all 64 source bytes before the first sq. Ranges apart (nearly always): in pairs of floats,
 * moved as bits; the same range: nothing changes; ranges that overlap: through a buffer.  A destination on a line's start:
 * its two lines are taken without a read (all 64 bytes are written; no source byte lies in them). */
static inline void ds_copy(uint32_t d, uint32_t s) {
    d &= ~15u; s &= ~15u;
    if (__builtin_expect(ds_apart(d, s), 1)) {
#ifdef __sh__
        register uint32_t l __asm__("r0") = d;
        __asm__ __volatile__(
            "tst #16,%2\n bf 1f\n movca.l %2,@%0\n add #32,%2\n movca.l %2,@%2\n1:\n"
            "fschg\n fmov @%1+,dr0\n fmov @%1+,dr2\n fmov @%1+,dr4\n fmov @%1+,dr6\n add #32,%0\n"
            "fmov dr6,@-%0\n fmov dr4,@-%0\n fmov dr2,@-%0\n fmov dr0,@-%0\n"
            "fmov @%1+,dr0\n fmov @%1+,dr2\n fmov @%1+,dr4\n fmov @%1+,dr6\n add #64,%0\n"
            "fmov dr6,@-%0\n fmov dr4,@-%0\n fmov dr2,@-%0\n fmov dr0,@-%0\n fschg"
            : "+r"(d), "+r"(s), "+z"(l) : : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "t", "memory");
#else
        for (int k = 0; k < 64; k += 4) DS_W32(d + k) = DS_W32(s + k);
#endif
        return;
    }
    if (d == s) return;
    uint32_t w[16];
    for (int k = 0; k < 16; k++) w[k] = DS_W32(s + 4 * k);
    for (int k = 0; k < 16; k++) DS_W32(d + 4 * k) = w[k];
}

/* The three steps below take d == s or ranges apart in place; other overlaps (none seen) work on a copy of s. vf0 = {0, 0, 0, 1}: sums and
 * products with its lanes are written out (0 + x keeps the sign rule of a zero, x * 1 is x). */
#define DS_IN(d, s) uint32_t room_[20]; if (__builtin_expect((d) != (s) && !ds_apart(d, s), 0)) { \
        const uint32_t c_ = ((uint32_t)(uintptr_t)room_ + 15) & ~15u; ds_copy(c_, s); s = c_; }
#ifndef __sh__
#undef DS_IN
#define DS_IN(d, s) static uint32_t room_[16] __attribute__((aligned(16))); if ((d) != (s) && !ds_apart(d, s)) { \
        const uint32_t c_ = (uint32_t)(uintptr_t)room_; ds_copy(c_, s); s = c_; }   /* host test: an address below 4 GB */
#endif
typedef float __attribute__((may_alias)) ds_f;
#define DS_P(a) ((ds_f *)(uintptr_t)(a))

__attribute__((optimize("fp-contract=off")))
static __attribute__((noinline)) void ds_trans(uint32_t d, uint32_t s, float x, float y, float z) {   /* func_005188A0 */
    d &= ~15u; s &= ~15u;
    DS_IN(d, s)
    float a, b, c;
    dc_xfpoint((const float *)(uintptr_t)s, x, y, z, &a, &b, &c);
    if (d != s) ds_copy(d, s);
    ds_f *D = DS_P(d) + 12;
    D[0] = a; D[1] = b; D[2] = c; D[3] = 1.0f;
}

__attribute__((optimize("fp-contract=off")))
static __attribute__((noinline)) void ds_scale(uint32_t d, uint32_t s, float x, float y, float z) {   /* func_00518850 */
    d &= ~15u; s &= ~15u;
    if (d != s) { ds_copy(d, s); }
#ifdef __sh__
    uint32_t p = d;   /* ~20 cycles */
    __asm__ __volatile__(
        "fmov.s @%[p]+,fr0\n fmov.s @%[p]+,fr1\n"
        "fmov.s @%[p]+,fr2\n  fmul %[x],fr0\n"
        "add #4,%[p]\n        fmul %[x],fr1\n"
        "fmov.s @%[p]+,fr3\n  fmul %[x],fr2\n"
        "fmov.s @%[p]+,fr8\n"
        "fmov.s @%[p]+,fr9\n  fmul %[y],fr3\n"
        "add #-16,%[p]\n      fmul %[y],fr8\n"
        "fmov.s fr2,@-%[p]\n  fmul %[y],fr9\n"
        "fmov.s fr1,@-%[p]\n fmov.s fr0,@-%[p]\n add #32,%[p]\n"
        "fmov.s @%[p]+,fr0\n fmov.s @%[p]+,fr1\n"
        "fmov.s @%[p]+,fr2\n  fmul %[z],fr0\n"
        "add #-16,%[p]\n      fmul %[z],fr1\n"
        "fmov.s fr9,@-%[p]\n  fmul %[z],fr2\n"
        "fmov.s fr8,@-%[p]\n fmov.s fr3,@-%[p]\n add #28,%[p]\n"
        "fmov.s fr2,@-%[p]\n fmov.s fr1,@-%[p]\n fmov.s fr0,@-%[p]"
        : [p] "+r"(p) : [x] "f"(x), [y] "f"(y), [z] "f"(z) : "fr0", "fr1", "fr2", "fr3", "fr8", "fr9", "memory");
#else
    ds_f *D = DS_P(d);
    D[0] = D[0] * x; D[1] = D[1] * x; D[2] = D[2] * x;
    D[4] = D[4] * y; D[5] = D[5] * y; D[6] = D[6] * y;
    D[8] = D[8] * z; D[9] = D[9] * z; D[10] = D[10] * z;
#endif
}

/* the rotation of the quaternion at q, as the original's nine sums: r[0..2], r[3..5], r[6..8] its rows */
__attribute__((optimize("fp-contract=off")))
static inline __attribute__((always_inline)) void ds_rot(float *r, float x, float y, float z, float w) {
    const float o = 0.0f, one = 1.0f;
    const float pw = o + w, pz = o + z, nz = o - z, py = o + y, ny = o - y, px = o + x, nx = o - x;
    float t;
    t = nz * z - py * y; r[0] = (t + t) + one;
    t = pw * z - nx * y; r[1] = t + t;
    t = px * z - pw * y; r[2] = t + t;
    t = py * x - pw * z; r[3] = t + t;
    t = nx * x - pz * z; r[4] = (t + t) + one;
    t = pw * x - ny * z; r[5] = t + t;
    t = pw * y - nz * x; r[6] = t + t;
    t = pz * y - pw * x; r[7] = t + t;
    t = ny * y - px * x; r[8] = (t + t) + one;
}
__attribute__((optimize("fp-contract=off")))
static __attribute__((noinline)) void ds_quat(uint32_t d, uint32_t m, uint32_t q) {   /* func_00518590 */
    union { uint32_t u[4]; float f[4]; } w;
    float r[9];
    if (!(q & 3)) for (int k = 0; k < 4; k++) w.u[k] = DS_W32(q + 4 * k);
    else for (int k = 0; k < 16; k++) ((uint8_t *)w.u)[k] = *(volatile uint8_t *)(uintptr_t)(q + k);
    ds_rot(r, w.f[0], w.f[1], w.f[2], w.f[3]);
    d &= ~15u; m &= ~15u;
    DS_IN(d, m)
    const ds_f *S = DS_P(m); ds_f *D = DS_P(d);
    for (int l = 0; l < 4; l++) {
        const float a = S[l], b = S[4 + l], c = S[8 + l], e = S[12 + l];
        const float r0 = (a * r[0] + b * r[1]) + c * r[2];
        D[l] = r0;
        D[4 + l] = (a * r[3] + b * r[4]) + c * r[5];
        D[8 + l] = (a * r[6] + b * r[7]) + c * r[8];
        D[12 + l] = e;
    }
}

static inline void ds_push(uint32_t s, uint32_t src) {   /* func_0051CD20 */
    if (DS_W32(s + 4) < DS_W32(s)) {
        const uint32_t top = DS_W32(s + 0xC);
        ds_copy(top + 0x40, src ? src : top);
        DS_W32(s + 0xC) = DS_W32(s + 0xC) + 0x40;
        DS_W32(s + 4) = DS_W32(s + 4) + 1;
    }
}
static inline void ds_pop(uint32_t s) {   /* func_0051CD90 */
    if (DS_W32(s + 4)) {
        DS_W32(s + 0xC) = DS_W32(s + 0xC) - 0x40;
        DS_W32(s + 4) = DS_W32(s + 4) - 1;
    }
}

uint32_t __wrap_func_005182E0(uint32_t a0, uint32_t a1) { ds_copy(a0, a1); return 0; }
uint32_t __wrap_func_005188A0(uint32_t a0, uint32_t a1, float f12, float f13, float f14) { ds_trans(a0, a1, f12, f13, f14); return 0; }
uint32_t __wrap_func_00518850(uint32_t a0, uint32_t a1, float f12, float f13, float f14) { ds_scale(a0, a1, f12, f13, f14); return 0; }
uint32_t __wrap_func_00518590(uint32_t a0, uint32_t a1, uint32_t a2) { ds_quat(a0, a1, a2); return 0; }
uint32_t __wrap_func_0051CD00(uint32_t a0) { return DS_W32(a0 + 0xC); }
uint32_t __wrap_func_0051CD20(uint32_t a0, uint32_t a1) { ds_push(a0, a1); return 0; }
uint32_t __wrap_func_0051CD90(uint32_t a0) { ds_pop(a0); return 0; }

/* ds_trans + ds_quat + ds_scale of one node in one pass (the same products and sums in the same order; vf0 = {0,0,0,1},
 * so the sums with its lanes are written out): d = the pushed matrix, s = the parent's (d == s allowed: a column is read
 * before it is written). */
__attribute__((optimize("fp-contract=off")))
static void ds_node(uint32_t d, uint32_t s, uint32_t trs) {
    const float *T = (const float *)(uintptr_t)trs, *S = (const float *)(uintptr_t)(s & ~15u);
    float *D = (float *)(uintptr_t)(d & ~15u);
    float k[15];   /* the rotation's columns with the translation below, then the scale: the order the kernel reads */
    {   const float x = T[4], y = T[5], z = T[6], w = T[7], o = 0.0f, one = 1.0f;
        const float pw = o + w, pz = o + z, nz = o - z, py = o + y, ny = o - y, px = o + x, nx = o - x;
        float t;
        t = nz * z - py * y; k[0] = (t + t) + one;
        t = pw * z - nx * y; k[4] = t + t;
        t = px * z - pw * y; k[8] = t + t;
        t = py * x - pw * z; k[1] = t + t;
        t = nx * x - pz * z; k[5] = (t + t) + one;
        t = pw * x - ny * z; k[9] = t + t;
        t = pw * y - nz * x; k[2] = t + t;
        t = pz * y - pw * x; k[6] = t + t;
        t = ny * y - px * x; k[10] = (t + t) + one;
        k[3] = T[0]; k[7] = T[1]; k[11] = T[2]; k[12] = T[8]; k[13] = T[9]; k[14] = T[10];
    }
    for (int l = 0; l < 4; l++) {
        const float a = S[l], b = S[4 + l], c = S[8 + l], e = S[12 + l];
        float r0 = (a * k[0] + b * k[4]) + c * k[8], r1 = (a * k[1] + b * k[5]) + c * k[9], r2 = (a * k[2] + b * k[6]) + c * k[10], r3 = 1.0f;
        if (l < 3) { r0 *= k[12]; r1 *= k[13]; r2 *= k[14]; r3 = ((a * k[3] + b * k[7]) + c * k[11]) + e; }
        D[l] = r0; D[4 + l] = r1; D[8 + l] = r2; D[12 + l] = r3;
    }
}
/* One node: d = s (translate, rotate, scale) and, unless p is 0, the palette's p = d m.  Only the picture reads them (and the visibility test behind). */
#ifdef __sh__
static __attribute__((noinline)) void ds_node2(uint32_t d, uint32_t s, uint32_t trs, uint32_t p, uint32_t m) {
    const float *const T = (const float *)(uintptr_t)trs;
    float room[17], *const l = (float *)(((uintptr_t)room + 7) & ~(uintptr_t)7);
    const float x = T[4], y = T[5], z = T[6], w = T[7], sx = T[8], sy = T[9], sz = T[10], one = 1.0f, o = 0.0f;
    const float x2 = x + x, y2 = y + y, z2 = z + z;
    const float xx = x * x2, yy = y * y2, zz = z * z2, xy = x * y2, xz = x * z2, yz = y * z2, wx = w * x2, wy = w * y2, wz = w * z2;
    l[0] = (one - (yy + zz)) * sx; l[1] = (xy + wz) * sx; l[2] = (xz - wy) * sx; l[3] = o;
    l[4] = (xy - wz) * sy; l[5] = (one - (xx + zz)) * sy; l[6] = (yz + wx) * sy; l[7] = o;
    l[8] = (xz + wy) * sz; l[9] = (yz - wx) * sz; l[10] = (one - (xx + yy)) * sz; l[11] = o;
    l[12] = T[0]; l[13] = T[1]; l[14] = T[2]; l[15] = one;
    __asm__ __volatile__("" : : "r"(l) : "memory");
    dc_node_x(d, s, l, p, m);
    __asm__ __volatile__("" : : : "memory");
}
#else
static __attribute__((noinline)) void ds_node2(uint32_t d, uint32_t s, uint32_t trs, uint32_t p, uint32_t m) {
    ds_node(d, s, trs);
    if (p) Matrix4_Multiply(p, d, m);
}
#endif
static void ds_tree(uint32_t n) {
    for (;;) {
        const uint32_t nd = DS_W32(NN_NODES) + n * 0x90u, trs = DS_W32(NN_TRS) + n * 0x30u;
        const uint32_t fl = DS_W32(nd);
        if (fl & 0x4000) { ds_push(DS_W32(NN_STACK), 0); func_0051DE70(n); ds_pop(DS_W32(NN_STACK)); return; }
        if (fl & 0x8000) { ds_push(DS_W32(NN_STACK), 0); func_0051E0E0(n); ds_pop(DS_W32(NN_STACK)); return; }
        const int32_t child = DS_S16(nd + 8), next = DS_S16(nd + 0xA);
        const int32_t pal = DS_S16(nd + 4);
        uint32_t top;
        if (fl & 0x1C1000u) {
            ds_push(DS_W32(NN_STACK), 0);
            top = DS_W32(DS_W32(NN_STACK) + 0xC);
            ds_trans(top, top, DS_F32(trs), DS_F32(trs + 4), DS_F32(trs + 8));
            const uint32_t f2 = DS_W32(nd);
            if (f2 & 0x1000) func_00518AB0(top, DS_W32(NN_BBOARD));
            else if (f2 & 0x1C0000u) {
                if (f2 & 0x40000u) func_0051A470(top, 0);
                if (DS_W32(nd) & 0x80000u) func_0051A470(top, 1);
                if (DS_W32(nd) & 0x100000u) func_0051A470(top, 2);
            }
            ds_quat(top, top, trs + 0x10);
            ds_scale(top, top, DS_F32(trs + 0x20), DS_F32(trs + 0x24), DS_F32(trs + 0x28));
        } else {   /* the push's copy goes straight into the product */
            const uint32_t s = DS_W32(NN_STACK), par = DS_W32(s + 0xC);
            top = par;
            if (DS_W32(s + 4) < DS_W32(s)) {
                DS_W32(s + 0xC) = top = par + 0x40;
                DS_W32(s + 4) = DS_W32(s + 4) + 1;
            }
            const uint32_t p = pal != -1 ? DS_W32(NN_PAL) + ((uint32_t)pal << 6) : 0;
            ds_node2(top, par, trs, fl & 8 ? 0 : p, nd + 0x30);
            if (p && (fl & 8)) ds_copy(p, top);
            goto placed;
        }
        if (pal != -1) {
            const uint32_t d = DS_W32(NN_PAL) + ((uint32_t)pal << 6), m = nd + 0x30;
            if (DS_W32(nd) & 8) ds_copy(d, top);
            else dc_mat4_x(d, top, m);
        }
    placed:
        if (DS_W32(NN_CBOBJ)) {
            if (!n && DS_W32(NN_CBARG)) DS_F32(NN_SCALE) = func_00516C70(top);
            func_005165D0(DS_W32(NN_CBOBJ), DS_W32(NN_NODES), n, top, DS_W32(NN_CBARG), DS_F32(NN_SCALE));
        }
        if (child != -1) ds_tree((uint32_t)child);
        ds_pop(DS_W32(NN_STACK));
        if (next == -1) return;
        n = (uint32_t)next;
    }
}
uint32_t __wrap_func_0051D6D0(uint32_t a0) { ds_tree(a0); return 0; }

/* func_0051D960 (palette, status, object, TRS, base matrix, stack, opts): sets the walk's globals and poses the tree from node 0.
 * Kept pose: an object drawn in several passes of one picture (Chip in the talk box, 0x4D5F00: opaque, 0x304, translucent) is posed again for
 * each pass from the same numbers.  When everything the walk reads is as it was at the last pose into this palette in this picture, and the
 * palette still holds what that pose left, only the status words, the globals and the stack's top are written.  Read by the walk: base
 * matrix, TRS, node flags (a delegated subtree, 0xC000, is never kept), status words, view planes, near / far, projection kind; the
 * remaining node data is the model's.  Compared by a 64-bit sum, and only within one picture.  A pose is only summed when the picture
 * before (or this one) posed its palette more than once, so other trees pay a table look-up.  Not rewritten: the stack above its top,
 * which every push fills before it is read. */
extern uint32_t dc_nncull_pic;   /* counts pictures (dc_nncull.c) */
#define DK_NODES 96u   /* bosses and large stage models have 60-90 (Raybird, first Gaia, 0x2E: one of them drawn in two passes every update) */
typedef struct { uint32_t a, b; } dk_sum;
static struct { uint32_t pal, pic, n, before; } dk_seen[16];   /* poses into a palette in this picture and the one before */
static struct { uint32_t pal, st, obj, trs, opts, pic, n, scale; dk_sum in, out; uint32_t w[DK_NODES]; } dk_kept[4];
static uint32_t dk_next;
static __attribute__((noinline)) dk_sum dk_add(dk_sum s, uint32_t p, uint32_t n) {
    const uint32_t *w = (const uint32_t *)(uintptr_t)p;
    __asm__ __volatile__("" : : : "memory");
#define DK_1 s.a = (s.a << 1 | s.a >> 31) + *w++; s.b += s.a;
    for (; n >= 8; n -= 8) { __builtin_prefetch(w + 16); DK_1 DK_1 DK_1 DK_1 DK_1 DK_1 DK_1 DK_1 }
    while (n--) { DK_1 }
#undef DK_1
    return s;
}
/* everything the walk reads; *slots: palette slots up to the last one used, 0: this tree is not kept */
static dk_sum dk_input(uint32_t st, uint32_t nodes, uint32_t trs, uint32_t base, uint32_t n, uint32_t *slots) {
    dk_sum s = {0, 0};
    int32_t top = -1;
    for (uint32_t i = 0; i < n; i++, nodes += 0x90) {
        const uint32_t f = DS_W32(nodes);
        const int32_t p = DS_S16(nodes + 4);
        if (f & 0xC000u) { *slots = 0; return s; }
        if (p > top) top = p;
        s.a = (s.a << 1 | s.a >> 31) + f; s.b += s.a;
    }
    *slots = (uint32_t)(top + 1);
    s = dk_add(s, trs, n * 12);
    s = dk_add(s, base & ~15u, 16);
    if (st) {
        s = dk_add(s, st, n);
        s = dk_add(s, 0x0089C0A0u, 16);   /* view planes */
        s = dk_add(s, 0x0089C790u, 2);    /* far, near */
        s = dk_add(s, 0x00873CD0u, 1);    /* projection kind */
    }
    return s;
}
void dc_pose_read(uint32_t);
uint32_t __wrap_func_0051D960(uint32_t pal, uint32_t st, uint32_t obj, uint32_t trs, uint32_t base, uint32_t stack, uint32_t opts) {
    dc_pose_read(trs);   /* a pose left for later is made now (dc_gamefast.c) */
    const uint32_t nodes = DS_W32(obj + 0x30), n = DS_W32(obj + 0x28), pic = dc_nncull_pic;
    if (!base) base = 0x00816B60u;   /* unit matrix */
    DS_W32(NN_BBOARD) = base;
    ds_copy(DS_W32(stack + 0xC), base);   /* func_0051CD10 */
    DS_W32(NN_PAL) = pal; DS_W32(NN_CBOBJ) = st; DS_W32(NN_CBARG) = opts;
    DS_W32(NN_TRS) = trs; DS_W32(NN_NODES) = nodes; DS_W32(NN_STACK) = stack;

    uint32_t k = pal * 2654435761u >> 28;
    if (dk_seen[k].pal != pal) { dk_seen[k].pal = pal; dk_seen[k].before = 0; dk_seen[k].n = 0; dk_seen[k].pic = pic; }
    else if (dk_seen[k].pic != pic) { dk_seen[k].before = pic - dk_seen[k].pic == 1 ? dk_seen[k].n : 0; dk_seen[k].n = 0; dk_seen[k].pic = pic; }
    if ((++dk_seen[k].n < 2 && dk_seen[k].before < 2) || n - 1u >= DK_NODES || ((trs | st) & 3)) { ds_tree(0); return 0; }

    uint32_t slots;
    const dk_sum in = dk_input(st, nodes, trs, base, n, &slots);
    if (!slots) { ds_tree(0); return 0; }
    for (k = 0; k < 4 && dk_kept[k].pal != pal; k++) ;
    if (k < 4 && dk_kept[k].pic == pic && dk_kept[k].in.a == in.a && dk_kept[k].in.b == in.b && dk_kept[k].st == st && dk_kept[k].obj == obj
        && dk_kept[k].trs == trs && dk_kept[k].opts == opts && dk_kept[k].n == n) {
        const dk_sum z = {0, 0}, out = dk_add(z, pal & ~15u, slots * 16);
        if (dk_kept[k].out.a == out.a && dk_kept[k].out.b == out.b) {
            if (st) {
                for (uint32_t i = 0; i < n; i++) DS_W32(st + 4 * i) = dk_kept[k].w[i];
                if (opts) DS_W32(NN_SCALE) = dk_kept[k].scale;
                DS_W32(0x00873C10u) = st; DS_W32(0x00873C14u) = nodes;   /* func_005165D0's own */
            }
            return 0;
        }
    }
    ds_tree(0);
    if (k == 4) k = dk_next++ & 3;
    dk_kept[k].pal = pal; dk_kept[k].st = st; dk_kept[k].obj = obj; dk_kept[k].trs = trs; dk_kept[k].opts = opts; dk_kept[k].pic = pic;
    dk_kept[k].n = n; dk_kept[k].in = in; dk_kept[k].scale = DS_W32(NN_SCALE);
    {   const dk_sum z = {0, 0}; dk_kept[k].out = dk_add(z, pal & ~15u, slots * 16); }
    if (st) for (uint32_t i = 0; i < n; i++) dk_kept[k].w[i] = DS_W32(st + 4 * i);
    return 0;
}

/* func_00527500 (m, object, n, trs): the matrix of one node: those above it (node +6, s16; -1: the base matrix) from the top down, each as in the
 * walk above.  A node of an arm or leg that is bent to a target (flags 0x1E000): the original, for it and what is above it.
 * Objects ask for node after node of one pose (Moray: 42 a update, 233 steps for 40 nodes), so the last way down is kept with a matrix per level.  A matrix is made of
 * the base matrix and of the pose's words on the way to it, nothing else: as far as these are, bit for bit, those of the last way, its matrices are the answer.  All of
 * them are read and compared each time, so a new pose, another object or memory used again needs no word from anybody. */
#define NM_BASE 0x00873E20u    /* gp - 0x4150: base matrix */
static struct { uint32_t b[16]; struct { float m[16]; uint32_t t[12]; } l[16]; uint32_t n; } nm_way __attribute__((aligned(16)));   /* (the matrix steps want 16) */
/* the ten words ds_node reads: position, turn, scale */
static inline __attribute__((always_inline)) uint32_t nm_other(const uint32_t *k, const uint32_t *t) {
    return (k[0] ^ t[0]) | (k[1] ^ t[1]) | (k[2] ^ t[2]) | (k[3] ^ t[4]) | (k[4] ^ t[5]) | (k[5] ^ t[6]) | (k[6] ^ t[7]) | (k[7] ^ t[8]) | (k[8] ^ t[9]) | (k[9] ^ t[10]);
}
uint32_t __real_func_00527500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __wrap_func_00527500(uint32_t m, uint32_t obj, uint32_t n, uint32_t trs) {   /* argmask: 4 0 0 - */
    dc_pose_read(trs);   /* hits and attached effects ask for nodes of what is not drawn, too */
    const uint32_t tab = DS_W32(obj + 0x30), d = m & ~15u;
    uint32_t up[16], k = 0, s = d, any = 0;
    for (;;) {
        const uint32_t nd = tab + n * 0x90u, f = DS_W32(nd);
        if (f & 0x1E000u) { __real_func_00527500(m, obj, n, trs); break; }
        up[k++] = n; any |= f;
        n = (uint32_t)(int32_t)DS_S16(nd + 6);
        if (n == ~0u) {
            s = DS_W32(NM_BASE) & ~15u;             /* (it may overlap m: every step reads its source before it writes) */
            if (any & 0x1C1000u) break;
            const uint32_t *const b = (const uint32_t *)(uintptr_t)s;
            uint32_t i = 0, x = 0;
            for (uint32_t j = 0; j < 16; j += 4) x |= (nm_way.b[j] ^ b[j]) | (nm_way.b[j + 1] ^ b[j + 1]) | (nm_way.b[j + 2] ^ b[j + 2]) | (nm_way.b[j + 3] ^ b[j + 3]);
            if (x) for (uint32_t j = 0; j < 16; j++) nm_way.b[j] = b[j];
            else while (i < k && i < nm_way.n && !nm_other(nm_way.l[i].t, (const uint32_t *)(uintptr_t)(trs + up[k - 1 - i] * 0x30u))) i++;
            if (i < k) {
                for (; i < k; i++) {
                    const uint32_t *const t = (const uint32_t *)(uintptr_t)(trs + up[k - 1 - i] * 0x30u);
                    uint32_t *const q = nm_way.l[i].t;
                    q[0] = t[0]; q[1] = t[1]; q[2] = t[2]; q[3] = t[4]; q[4] = t[5]; q[5] = t[6]; q[6] = t[7]; q[7] = t[8]; q[8] = t[9]; q[9] = t[10];
                    ds_node((uint32_t)(uintptr_t)nm_way.l[i].m, i ? (uint32_t)(uintptr_t)nm_way.l[i - 1].m : (uint32_t)(uintptr_t)nm_way.b, (uint32_t)(uintptr_t)t);
                }
                nm_way.n = k;
            }
            ds_copy(d, (uint32_t)(uintptr_t)nm_way.l[k - 1].m);
            return 0;
        }
        if (k == 16) { __wrap_func_00527500(m, obj, n, trs); break; }
    }
    while (k) {
        const uint32_t i = up[--k], nd = tab + i * 0x90u, t = trs + i * 0x30u, f = DS_W32(nd);
        if (f & 0x1C1000u) {
            ds_trans(d, s, DS_F32(t), DS_F32(t + 4), DS_F32(t + 8));
            if (f & 0x1000) func_00518AB0(m, DS_W32(NM_BASE));
            else {
                if (f & 0x40000u) func_0051A470(m, 0);
                if (DS_W32(nd) & 0x80000u) func_0051A470(m, 1);
                if (DS_W32(nd) & 0x100000u) func_0051A470(m, 2);
            }
            ds_quat(d, d, t + 0x10);
            ds_scale(d, d, DS_F32(t + 0x20), DS_F32(t + 0x24), DS_F32(t + 0x28));
        } else ds_node(d, s, t);
        s = d;
    }
    return 0;
}

/* ---- objects without motion: func_00518B00 with the angles' sine and cosine ---- */
#define NB_BASE  0x00873C20u   /* gp - 0x4350: base matrix */
#define NB_PAL   0x00873C30u   /* gp - 0x4340 */
#define NB_CBOBJ 0x00873C34u   /* gp - 0x433C */
#define NB_CBARG 0x00873C38u   /* gp - 0x4338 */
#define NB_NODES 0x00873C3Cu   /* gp - 0x4334 */
#define NB_STACK 0x00873C40u   /* gp - 0x4330 */
#define NB_SCALE 0x0087287Cu   /* gp - 0x56F4: float */
uint32_t __wrap_func_005189D0(int32_t a, uint32_t ps, uint32_t pc) {
    const ds_sc r = ds_sincos(a);
    DS_F32(ps) = r.s; DS_F32(pc) = r.c;
    return 0;
}
/* rows a and b (xyz) turned by the angle: a = b s + a c, b = b c - a s */
__attribute__((optimize("fp-contract=off")))
static __attribute__((noinline)) void ds_turn(ds_f *a, ds_f *b, int32_t ang) {
    const ds_sc r = ds_sincos(ang);
    const float s = r.s, c = r.c;
    const float a0 = a[0], b0 = b[0], a1 = a[1], b1 = b[1], a2 = a[2], b2 = b[2];
    a[0] = b0 * s + a0 * c; b[0] = b0 * c - a0 * s;
    a[1] = b1 * s + a1 * c; b[1] = b1 * c - a1 * s;
    a[2] = b2 * s + a2 * c; b[2] = b2 * c - a2 * s;
}
uint32_t __wrap_func_00518750(uint32_t d, uint32_t m, int32_t ang) {
    d &= ~15u; m &= ~15u;
    if (d != m) ds_copy(d, m);
    ds_turn(DS_P(d), DS_P(d) + 4, ang);
    return 0;
}
uint32_t __wrap_func_00518650(uint32_t d, uint32_t m, int32_t ang) {   /* about x */
    d &= ~15u; m &= ~15u;
    if (d != m) ds_copy(d, m);
    ds_turn(DS_P(d) + 4, DS_P(d) + 8, ang);
    return 0;
}
uint32_t __wrap_func_005186D0(uint32_t d, uint32_t m, int32_t ang) {   /* about y */
    d &= ~15u; m &= ~15u;
    if (d != m) ds_copy(d, m);
    ds_turn(DS_P(d) + 8, DS_P(d), ang);
    return 0;
}
/* func_00518450 (d, m): the inverse of a rotation with a position. func_00518310 (d, m): the inverse by cofactors; 0 and a zero matrix when
 * the determinant is 0 (or too small to be a normal number). */
__attribute__((optimize("fp-contract=off")))
uint32_t __wrap_func_00518450(uint32_t d, uint32_t m) {
    const ds_f *S = DS_P(m & ~15u); ds_f *D = DS_P(d & ~15u);
    const float a = S[0], b = S[1], c = S[2], e = S[4], f = S[5], g = S[6], h = S[8], i = S[9], j = S[10], x = S[12], y = S[13], z = S[14];
    const uint32_t w = DS_W32((m & ~15u) + 60);
    const float ox = x - x, oy = y - y, oz = z - z;
    D[0] = a; D[1] = e; D[2] = h; D[3] = ox;
    D[4] = b; D[5] = f; D[6] = i; D[7] = oy;
    D[8] = c; D[9] = g; D[10] = j; D[11] = oz;
    D[12] = ox - ((a * x + b * y) + c * z);
    D[13] = oy - ((e * x + f * y) + g * z);
    D[14] = oz - ((h * x + i * y) + j * z);
    __asm__ __volatile__("" : : : "memory");
    DS_W32((d & ~15u) + 60) = w;
    return 0;
}
__attribute__((optimize("fp-contract=off")))
uint32_t __wrap_func_00518310(uint32_t d, uint32_t m) {
    const ds_f *S = DS_P(m & ~15u); ds_f *D = DS_P(d & ~15u);
    const float o = 0.0f;
    float r[9];
    {   const float b = S[1], c = S[2], f = S[5], g = S[6], i = S[9], j = S[10];
        r[0] = f * j - g * i; r[1] = o - (b * j - c * i); r[2] = b * g - c * f;
        const float a = S[0], e = S[4], h = S[8];
        r[3] = o - (e * j - g * h); r[4] = a * j - c * h; r[5] = o - (a * g - c * e);
        r[6] = e * i - f * h; r[7] = o - (a * i - b * h); r[8] = a * f - b * e;
        const float det = (a * r[0] + e * r[1]) + h * r[2];
        union { float f; uint32_t u; } q = { det };
        if (!(q.u & 0x7F800000u)) {
            for (int k = 0; k < 16; k++) DS_W32((d & ~15u) + 4 * k) = 0;
            return 0;
        }
        q.f = 1.0f / det;
        if (q.f != q.f) q.u = (q.u & 0x80000000u) | 0x7F7FFFFFu;
        for (int k = 0; k < 9; k++) r[k] = r[k] * q.f;
    }
    const float x = o - S[12], y = o - S[13], z = o - S[14];
    for (int k = 0; k < 3; k++) {
        const float a = r[k], b = r[3 + k], c = r[6 + k];
        D[k] = a; D[4 + k] = b; D[8 + k] = c; D[12 + k] = (a * x + b * y) + c * z;
    }
    D[3] = 0.0f; D[7] = 0.0f; D[11] = 0.0f; D[15] = 1.0f;
    return 1;
}
uint32_t __wrap_func_00518B00(uint32_t n) {
    for (;;) {
        const uint32_t nd = DS_W32(NB_NODES) + n * 0x90u;
        ds_push(DS_W32(NB_STACK), 0);
        const uint32_t top = DS_W32(DS_W32(NB_STACK) + 0xC);
        ds_f *const M = DS_P(top);
        uint32_t f = DS_W32(nd);
        if (!(f & 1)) {
            float x, y, z;
            dc_xfpoint(f & 0x2000 ? (const float *)(uintptr_t)DS_W32(NB_BASE) : (const float *)(uintptr_t)top, DS_F32(nd + 0xC), DS_F32(nd + 0x10), DS_F32(nd + 0x14), &x, &y, &z);
            M[12] = x; M[13] = y; M[14] = z;
            if (!(f & 0x2000)) M[15] = 1.0f;
        }
        if (f & 0x1000) {
            const uint32_t b = DS_W32(NB_BASE);
            for (uint32_t k = 0; k < 0x30; k += 16) { DS_W32(top + k) = DS_W32(b + k); DS_W32(top + k + 4) = DS_W32(b + k + 4); DS_W32(top + k + 8) = DS_W32(b + k + 8); }
        } else if (f & 0x1C0000u) {
            if (f & 0x40000u) func_0051A470(top, 0);
            if (DS_W32(nd) & 0x80000u) func_0051A470(top, 1);
            if (DS_W32(nd) & 0x100000u) func_0051A470(top, 2);
            f = DS_W32(nd);
        }
        if (!(f & 2)) {
            const int32_t x = (int32_t)DS_W32(nd + 0x18), y = (int32_t)DS_W32(nd + 0x1C), z = (int32_t)DS_W32(nd + 0x20);
            const uint32_t o = f & 0xF00;
            ds_f *const Y = M + 4, *const Z = M + 8;
            if (o == 0x400) {
                if (y) ds_turn(Z, M, y);
                if (x) ds_turn(Y, Z, x);
                if (z) ds_turn(M, Y, z);
            } else if (o == 0x100) {
                if (y) ds_turn(Z, M, y);
                if (z) ds_turn(M, Y, z);
                if (x) ds_turn(Y, Z, x);
            } else {
                if (z) ds_turn(M, Y, z);
                if (y) ds_turn(Z, M, y);
                if (x) ds_turn(Y, Z, x);
            }
        }
        if (!(f & 4)) {
            const float x = DS_F32(nd + 0x24), y = DS_F32(nd + 0x28), z = DS_F32(nd + 0x2C);
            M[0] = M[0] * x; M[1] = M[1] * x; M[2] = M[2] * x; M[3] = 0.0f;
            M[4] = M[4] * y; M[5] = M[5] * y; M[6] = M[6] * y; M[7] = 0.0f;
            M[8] = M[8] * z; M[9] = M[9] * z; M[10] = M[10] * z; M[11] = 0.0f;
        }
        __asm__ __volatile__("" : : : "memory");
        const int32_t pal = DS_S16(nd + 4);
        if (pal != -1) {
            const uint32_t d = DS_W32(NB_PAL) + ((uint32_t)pal << 6);
            if (f & 8) ds_copy(d, top);
            else dc_mat4_x(d, top, nd + 0x30);
        }
        if (DS_W32(NB_CBOBJ)) {
            if (!n && DS_W32(NB_CBARG)) DS_F32(NB_SCALE) = func_00516C70(top);
            func_005165D0(DS_W32(NB_CBOBJ), DS_W32(NB_NODES), n, top, DS_W32(NB_CBARG), DS_F32(NB_SCALE));
        }
        const int32_t child = DS_S16(nd + 8);
        if (child != -1) __wrap_func_00518B00((uint32_t)child);
        ds_pop(DS_W32(NB_STACK));
        const int32_t next = DS_S16(nd + 0xA);
        if (next == -1) return 0;
        n = (uint32_t)next;
    }
}
