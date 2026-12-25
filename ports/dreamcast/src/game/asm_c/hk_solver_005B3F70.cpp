/* func_005B3F70 (info, schemas, accumulators, elements) -- Havok's constraint solver: Gauss-Seidel over the solver schemas, then the
 * accumulated velocities of each step. The original keeps the two accumulators of a constraint in vf26-vf31 and gives six of its
 * schema types to VU0 micro code (vcallms 0x0, 0xA8, 0x160, 0x3C8, 0x430, 0x5B0, 0x6E8, 0x788: the program at 0x7534E8); translated,
 * every start copied the whole VU0 register file three times. Here both parts are one loop that works on the accumulators in place.
 * Same operations in the same order: every sum and product rounded alone, 0 + x kept where it makes +0 of -0. The impulse a micro
 * program leaves in vf15 goes to its element at the next micro start (func_005B6DE8), the first one of a step to 0x8A4B08: kept.
 * VU0 registers: vf15 and vf17 are written back, the others are scratch (no function reads what an unrelated one leaves in them).
 * Verification: tests/asm_c/test_hksolver.sh (translated original with its translated micro program against this, host). */
#pragma GCC optimize("O2", "no-ivopts", "no-move-loop-invariants")
#include <math.h>
#include <stdint.h>
#include <string.h>
typedef uint32_t u32; typedef int32_t s32; typedef float f32;
#define P(a) ((u32)(uintptr_t)(a))
#define FP(a) ((f32 *)(uintptr_t)(u32)(a))
#define U32(p) (*(const u32 *)(uintptr_t)(p))
extern "C" {
extern f32 dc_vu0_vf[32][4];
u32 func_005B6E50(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_005B2000(u32, u32, u32, u32, u32), func_005B2278(u32, u32, u32, u32, u32), func_005B2748(u32, u32, u32, u32, u32);
}
#define IN static inline __attribute__((always_inline))
union fu { f32 f; u32 u; };
IN u32 bits(f32 f) { fu x; x.f = f; return x.u; }
IN f32 fl(u32 u) { fu x; x.u = u; return x.f; }
IN bool neg(f32 f) { return (s32)bits(f) < 0; }
IN bool zero(f32 f) { return !(bits(f) & 0x7F800000u); }
IN bool le0(f32 f) { return f < 1.17549435e-38f; }   /* sign or zero flag; a denormal counts as zero */
/* EE and VU division: a zero divisor gives the largest number, an overflow too */
IN f32 sat(f32 q) { const u32 u = bits(q); return __builtin_expect((u & 0x7F800000u) == 0x7F800000u, 0) ? fl((u & 0x80000000u) | 0x7F7FFFFFu) : q; }
IN f32 divf(f32 a, f32 b) {
    if (__builtin_expect(zero(b), 0)) return fl(((bits(a) ^ bits(b)) & 0x80000000u) | 0x7F7FFFFFu);
    return sat(a / b);
}
IN void cp4(f32 *d, const f32 *s) {
    u32 *x = (u32 *)d; const u32 *y = (const u32 *)s; const u32 a = y[0], b = y[1], c = y[2], e = y[3]; x[0] = a; x[1] = b; x[2] = c; x[3] = e;
}

/* accumulator (0x80 bytes, as f32): type byte, material +1, linear velocity +4, angular +8, inverse inertia +12 with the inverse mass
 * at +15, summed velocities +16, +20 */
enum { LIN = 4, ANG = 8, INV = 12, IMASS = 15, SLIN = 16, SANG = 20 };
struct v3 { f32 x, y, z; };
/* reads and writes that step a pointer: SH-4 has no float access with a displacement, and GCC, seeing constant offsets, kept a
 * pointer to every field on the stack */
#define HOLD(p) __asm__("" : "+r"(p))
template <class T> IN T *at(T *p, int n) { HOLD(p); p += n; HOLD(p); return p; }
IN f32 ld(const f32 *&p) { const f32 v = *p++; HOLD(p); return v; }
IN void skip(const f32 *&p, int n) { p += n; HOLD(p); }
IN void add(f32 *&p, f32 d) { *p = *p + d; p++; HOLD(p); }
IN void sub(f32 *&p, f32 d) { *p = *p - d; p++; HOLD(p); }
IN void next(f32 *&p) { p++; HOLD(p); }

/* velocity along a row (l, a, b of four each): l . (linear A - linear B), a . angular A, b . angular B, lane by lane */
IN v3 row(const f32 *A, const f32 *B, const f32 *s) {
    const f32 *a = at(A, LIN), *b = at(B, LIN); v3 r;
    const f32 lx = ld(s), ly = ld(s), lz = ld(s); skip(s, 1);
    r.x = ld(a) * lx; r.y = ld(a) * ly; r.z = ld(a) * lz; skip(a, 1);
    r.x = r.x - ld(b) * lx; r.y = r.y - ld(b) * ly; r.z = r.z - ld(b) * lz; skip(b, 1);
    r.x = r.x + ld(a) * ld(s); r.y = r.y + ld(a) * ld(s); r.z = r.z + ld(a) * ld(s); skip(s, 1);
    r.x = r.x + ld(b) * ld(s); r.y = r.y + ld(b) * ld(s); r.z = r.z + ld(b) * ld(s);
    return r;
}
IN v3 rowa(const f32 *A, const f32 *B, const f32 *s) {   /* the angular part of a row that has no other: a, b */
    const f32 *a = at(A, ANG), *b = at(B, ANG); v3 r;
    r.x = ld(a) * ld(s); r.y = ld(a) * ld(s); r.z = ld(a) * ld(s); skip(s, 1);
    r.x = r.x + ld(b) * ld(s); r.y = r.y + ld(b) * ld(s); r.z = r.z + ld(b) * ld(s);
    return r;
}
/* the same of the velocity that this step has made: against the summed ones */
IN v3 rowd(const f32 *__restrict A, const f32 *__restrict B, const f32 *__restrict l, const f32 *__restrict a, const f32 *__restrict b) {
    v3 r;
    r.x = (((A[LIN] - A[SLIN]) * l[0] - l[0] * (B[LIN] - B[SLIN])) + (A[ANG] - A[SANG]) * a[0]) + (B[ANG] - B[SANG]) * b[0];
    r.y = (((A[LIN + 1] - A[SLIN + 1]) * l[1] - l[1] * (B[LIN + 1] - B[SLIN + 1])) + (A[ANG + 1] - A[SANG + 1]) * a[1]) + (B[ANG + 1] - B[SANG + 1]) * b[1];
    r.z = (((A[LIN + 2] - A[SLIN + 2]) * l[2] - l[2] * (B[LIN + 2] - B[SLIN + 2])) + (A[ANG + 2] - A[SANG + 2]) * a[2]) + (B[ANG + 2] - B[SANG + 2]) * b[2];
    return r;
}
IN v3 rowad(const f32 *__restrict A, const f32 *__restrict B, const f32 *__restrict a, const f32 *__restrict b) {
    v3 r;
    r.x = (A[ANG] - A[SANG]) * a[0] + (B[ANG] - B[SANG]) * b[0];
    r.y = (A[ANG + 1] - A[SANG + 1]) * a[1] + (B[ANG + 1] - B[SANG + 1]) * b[1];
    r.z = (A[ANG + 2] - A[SANG + 2]) * a[2] + (B[ANG + 2] - B[SANG + 2]) * b[2];
    return r;
}
IN v3 rows(const f32 *__restrict A, const f32 *__restrict B, const f32 *__restrict l, const f32 *__restrict a, const f32 *__restrict b) {   /* the summed ones */
    v3 r;
    r.x = ((A[SLIN] * l[0] - l[0] * B[SLIN]) + A[SANG] * a[0]) + B[SANG] * b[0];
    r.y = ((A[SLIN + 1] * l[1] - l[1] * B[SLIN + 1]) + A[SANG + 1] * a[1]) + B[SANG + 1] * b[1];
    r.z = ((A[SLIN + 2] * l[2] - l[2] * B[SLIN + 2]) + A[SANG + 2] * a[2]) + B[SANG + 2] * b[2];
    return r;
}
IN v3 rowas(const f32 *__restrict A, const f32 *__restrict B, const f32 *__restrict a, const f32 *__restrict b) {
    v3 r;
    r.x = A[SANG] * a[0] + B[SANG] * b[0]; r.y = A[SANG + 1] * a[1] + B[SANG + 1] * b[1]; r.z = A[SANG + 2] * a[2] + B[SANG + 2] * b[2];
    return r;
}
IN f32 sum(v3 v) { return (v.x + v.y) + v.z; }
IN f32 left(f32 rhs, v3 v) { return ((rhs - v.x) - v.y) - v.z; }
/* an impulse along a row, macro code's order: inverse masses * impulse first, then the row (m: the row's own linear part for B) */
IN void turn(f32 *A, f32 *B, const f32 *s, f32 i) {   /* its angular part: a, b */
    f32 *w = at(A, ANG); const f32 *v = at(A, INV);
    add(w, ld(s) * (ld(v) * i)); add(w, ld(s) * (ld(v) * i)); add(w, ld(s) * (ld(v) * i)); skip(s, 1);
    w = at(B, ANG); v = at(B, INV);
    add(w, ld(s) * (ld(v) * i)); add(w, ld(s) * (ld(v) * i)); add(w, ld(s) * (ld(v) * i));
}
IN void push2(f32 *A, f32 *B, const f32 *l, const f32 *m, const f32 *s, f32 i) {
    const f32 ma = *at(A, IMASS) * i, mb = *at(B, IMASS) * i; f32 *a = at(A, LIN), *b = at(B, LIN);
    add(a, ld(l) * ma); add(a, ld(l) * ma); add(a, ld(l) * ma);
    sub(b, ld(m) * mb); sub(b, ld(m) * mb); sub(b, ld(m) * mb);
    turn(A, B, s, i);
}
IN void push(f32 *A, f32 *B, const f32 *s, f32 i) { push2(A, B, s, s, s + 4, i); }
/* the micro code's order for one row: the row * inverse masses first */
IN void turnm(f32 *A, f32 *B, const f32 *s, f32 i) {
    f32 *w = at(A, ANG); const f32 *v = at(A, INV);
    add(w, (ld(v) * ld(s)) * i); add(w, (ld(v) * ld(s)) * i); add(w, (ld(v) * ld(s)) * i); skip(s, 1);
    w = at(B, ANG); v = at(B, INV);
    add(w, (ld(v) * ld(s)) * i); add(w, (ld(v) * ld(s)) * i); add(w, (ld(v) * ld(s)) * i);
}
IN void pushm(f32 *A, f32 *B, const f32 *s, f32 i) {
    const f32 ma = *at(A, IMASS), mb = *at(B, IMASS); f32 *a = at(A, LIN), *b = at(B, LIN);
    const f32 lx = ld(s), ly = ld(s), lz = ld(s); skip(s, 1);
    add(a, (lx * ma) * i); add(a, (ly * ma) * i); add(a, (lz * ma) * i);
    sub(b, (lx * mb) * i); sub(b, (ly * mb) * i); sub(b, (lz * mb) * i);
    turnm(A, B, s, i);
}
/* impulses x, y along two rows (s: l, a, b, l', a', b' of four each); z along a third, angular one (c: a, b) */
IN void turn2(f32 *A, const f32 *s, const f32 *c, f32 x, f32 y, f32 z) {
    f32 *w = at(A, ANG); const f32 *v = at(A, INV), *r = at(s, 12); s = at(s, 0); if (c) c = at(c, 0);
    #pragma GCC unroll 3
    for (int k = 0; k < 3; k++) { const f32 i = ld(v); f32 d = ld(s) * (i * x) + ld(r) * (i * y); if (c) d = d + ld(c) * (i * z); add(w, d); }
}
IN void push22(f32 *A, f32 *B, const f32 *s, const f32 *c, f32 x, f32 y, f32 z) {
    f32 m = *at(B, IMASS), mx = m * x, my = m * y, *w = at(B, LIN); const f32 *l = at(s, 0), *r = at(s, 12);
    sub(w, ld(l) * mx + ld(r) * my); sub(w, ld(l) * mx + ld(r) * my); sub(w, ld(l) * mx + ld(r) * my);
    turn2(B, s + 8, c ? c + 4 : 0, x, y, z);
    mx = A[IMASS] * x; my = A[IMASS] * y; w = at(A, LIN); l = s; r = at(s, 12);
    add(w, ld(l) * mx + ld(r) * my); add(w, ld(l) * mx + ld(r) * my); add(w, ld(l) * mx + ld(r) * my);
    turn2(A, s + 4, c, x, y, z);
}
/* the effective mass matrix (diagonal s[0x0B], s[0x17] in the b rows' fourth lanes, off-diagonal o) on the two rows' rests p, q */
IN f32 solve_x(const f32 *s, f32 o, f32 p, f32 q) { return (0.0f + p * s[11]) + o * q; }
IN f32 solve_y(const f32 *s, f32 o, f32 p, f32 q) { return (0.0f + p * o) + s[23] * q; }

struct pend { f32 *at; f32 r[4]; };   /* vf15 and the element it goes to at the next micro start */
IN void flush(pend &p) { f32 *t = p.at; t[0] = t[0] + p.r[0]; t[1] = t[1] + p.r[1]; t[2] = t[2] + p.r[2]; }

struct step { s32 i; f32 first; u32 pad[2]; u32 acc[2]; };   /* what the schema types 0x1A-0x1C are given: step number, 1 in the first pass */

/* type 0x18: a velocity change that only counts for the summed velocities */
IN void surface(const f32 *s, f32 *v, f32 k) {
    for (int j = 0; j < 4; j++) {
        const f32 d = s[j], l = v[LIN + j] + d, e = d * k;
        v[SLIN + j] = v[SLIN + j] + e; v[LIN + j] = l + e;
    }
}

IN void ones(void) { f32 *v = dc_vu0_vf[17]; v[0] = v[1] = v[2] = v[3] = 1.0f; }
/* the two types most calls are made of; out of line for the registers */
static __attribute__((noinline)) f32 *contacts(const f32 *&sp, f32 *e, f32 *A, f32 *B, pend &pd) {
    const f32 *s = sp; f32 *t = pd.at, r0 = pd.r[0], r1 = pd.r[1], r2 = pd.r[2]; int ty;
    do {
        __builtin_prefetch(s + 16);
        t[0] = t[0] + r0; t[1] = t[1] + r1; t[2] = t[2] + r2; t = e; r1 = r2 = 0.0f;
        const f32 w = *at(s, 7), d = *at(s, 3); const v3 v = row(A, B, s);
        r0 = ((d * w - w * v.x) - w * v.y) - w * v.z;
        if (!neg(r0)) pushm(A, B, s, r0); else r0 = 0.0f;
        s += 12; e += 1; ty = *(const signed char *)s;
    } while (ty == 0xF);
    pd.at = t; pd.r[0] = r0; pd.r[1] = 0.0f; pd.r[2] = 0.0f; pd.r[3] = 1.0f;
    sp = s; return e;
}
static __attribute__((noinline)) void circle(const f32 *s, f32 *e, f32 *A, f32 *B, pend &pd) {
    __builtin_prefetch(s + 8); __builtin_prefetch(s + 16);
    e[2] = 1.0f;
    flush(pd); pd.at = e;
    const f32 o = s[24], p = left(s[3], row(A, B, s)), q = left(s[15], row(A, B, s + 12));
    f32 x = solve_x(s, o, p, q), y = solve_y(s, o, p, q), m = s[25];
    const f32 l = x * x + y * y;
    if (!neg(l - m * m)) { const f32 k = divf(m, __builtin_sqrtf(l)); x = x * k; y = y * k; m = k; }
    e[0] = m;
    pd.r[0] = x; pd.r[1] = y; pd.r[2] = 0.0f; pd.r[3] = 0.0f + 0.0f * q;
    push22(A, B, s, 0, x, y, 0.0f);
}

static void schemas(const u32 info, step &st, const u32 acc, const f32 *s, f32 *e, pend &pd) {
    f32 *A, *B; f32 one[24] __attribute__((aligned(16)));   /* one: body A's copy when both are the same (B's stores come last) */
#define BODIES(q) do { const uint16_t *h_ = (const uint16_t *)(q); A = FP(acc + h_[2] * 0x80u); B = FP(acc + h_[3] * 0x80u); \
        if (__builtin_expect(A == B, 0)) { memcpy(one, A, sizeof one); A = one; } } while (0)
#define SAME() do { if (__builtin_expect(A == one, 0)) memcpy(one, B, sizeof one); } while (0)
    BODIES(s); s += 4;   /* the first schema is a pair of bodies, whatever its type byte */
    for (;;) {
        switch (*(const signed char *)s) {
        case 0:   /* end */
            flush(pd); return;
        case 1: BODIES(s); s += 4; break;
        case 2: s = FP(P(s) + U32(s + 1)); break;
        case 3: s += 4; break;
        case 5: {   /* bilateral row, micro 0 */
            flush(pd); pd.at = e;
            const f32 w = s[7]; const v3 v = row(A, B, s);
            const f32 i = ((s[3] * w - w * v.x) - w * v.y) - w * v.z;
            pushm(A, B, s, i);
            pd.r[0] = i; pd.r[1] = 0.0f; pd.r[2] = 0.0f; pd.r[3] = 1.0f;
            s += 12; e += 1; break;
        }
        case 6: {   /* row with its own softness */
            const f32 tau = s[12], damp = s[13]; const v3 d = rowd(A, B, s, s + 4, s + 8), o = rows(A, B, s, s + 4, s + 8);
            const f32 r = s[3] * tau - ((FP(info)[16] * tau) * sum(o) + sum(d) * damp), i = r * (0.0f + s[7]);
            e[0] = e[0] + i; push(A, B, s, i);
            s += 16; e += 1; break;
        }
        case 7: {   /* row with limits */
            const f32 v = left(s[3], row(A, B, s)); f32 d = v - s[12];
            if (0.0f < d) { const f32 i = d * s[7]; e[0] = e[0] + i; push(A, B, s, i); }
            d = v - s[13];
            if (d < 0.0f) { const f32 i = d * s[7]; e[0] = e[0] + i; push(A, B, s, i); }
            s += 16; e += 1; break;
        }
        case 8: {   /* friction row: impulse up to s[12]; the part kept goes to e[1] */
            f32 i = left(s[3], row(A, B, s)) * s[7]; const f32 m = fabsf(i);
            if (s[12] < m) { const f32 q = divf(s[12], m); e[1] = q; i = i * q; } else e[1] = 1.0f;
            e[0] = e[0] + i; push(A, B, s, i);
            s += 16; e += 2; break;
        }
        case 9: {   /* motor row: limits s[12] (max), s[13] (min) */
            const f32 *t = s + 12; const f32 c = e[2] + t[2] * st.first; e[2] = c;
            const v3 d = rowd(A, B, s, s + 4, s + 8), o = rows(A, B, s, s + 4, s + 8);
            f32 i = ((s[3] + c) * t[3] - ((FP(info)[16] * t[3]) * sum(o) + sum(d) * t[4])) * s[7];
            if (t[0] < i) { e[1] = divf(t[0], i); i = t[0]; }
            else if (i < t[1]) { e[1] = divf(t[1], i); i = t[1]; }
            else e[1] = 1.0f;
            e[0] = e[0] + i; push(A, B, s, i);
            s += 20; e += 3; break;
        }
        case 0xA: {   /* two linear rows of a pulley */
            v3 r;
            r.x = ((A[LIN] * s[0] - s[4] * B[LIN]) + A[ANG] * s[8]) + B[ANG] * s[12];
            r.y = ((A[LIN + 1] * s[1] - s[5] * B[LIN + 1]) + A[ANG + 1] * s[9]) + B[ANG + 1] * s[13];
            r.z = ((A[LIN + 2] * s[2] - s[6] * B[LIN + 2]) + A[ANG + 2] * s[10]) + B[ANG + 2] * s[14];
            const f32 i = left(s[3], r) * (0.0f + s[11]);
            e[0] = e[0] + i; push2(A, B, s, s + 4, s + 8, i);
            s += 16; e += 1; break;
        }
        case 0xB: {   /* angular row, micro 0x3C8 */
            flush(pd); pd.at = e;
            const f32 w = s[3]; const v3 v = rowa(A, B, s);
            const f32 i = ((s[7] * w - w * v.x) - w * v.y) - w * v.z;
            turnm(A, B, s, i);
            pd.r[1] = pd.r[3]; pd.r[0] = i; pd.r[2] = v.x; pd.r[3] = v.y;
            s += 8; e += 1; break;
        }
        case 0xC: {   /* angular limits */
            const f32 tau = s[10], r = s[7] * tau;
            const v3 d = rowad(A, B, s, s + 4), o = rowas(A, B, s, s + 4);
            const f32 v = r - ((FP(info)[16] * tau) * sum(o) + sum(d) * FP(info)[2]);
            f32 i = v - s[8];
            if (0.0f < i || (i = v - s[9]) < 0.0f) { i = i * s[3]; e[0] = e[0] + i; turn(A, B, s, i); }
            s += 12; e += 1; break;
        }
        case 0xD: {   /* angular friction */
            f32 i = left(s[7], rowa(A, B, s)) * s[3]; const f32 m = fabsf(i);
            if (s[8] < m) { const f32 q = divf(s[8], m); e[1] = q; i = i * q; } else e[1] = 1.0f;
            e[0] = e[0] + i; turn(A, B, s, i);
            s += 12; e += 2; break;
        }
        case 0xE: {   /* angular motor */
            const f32 *t = s + 8; const f32 c = e[2] + t[2] * st.first; e[2] = c;
            const v3 d = rowad(A, B, s, s + 4), o = rowas(A, B, s, s + 4);
            f32 i = ((s[7] + c) * t[3] - ((FP(info)[16] * t[3]) * sum(o) + sum(d) * t[4])) * s[3];
            if (t[0] < i) { e[1] = divf(t[0], i); i = t[0]; }
            else if (i < t[1]) { e[1] = divf(t[1], i); i = t[1]; }
            else e[1] = 1.0f;
            e[0] = e[0] + i; turn(A, B, s, i);
            s += 16; e += 3; break;
        }
        case 0xF: case 0x10: e = contacts(s, e, A, B, pd); break;   /* contact, micro 0xA8: only a push */
        case 0x11: case 0x12: {   /* contact with a largest impulse */
            const f32 v = left(s[3], row(A, B, s));
            if (!(v < 0.0f)) {
                const f32 h = e[0], m = 0.0f + s[11]; f32 i = v * (0.0f + s[7]);
                if (m < h + i) i = m - h;
                e[0] = h + i; push(A, B, s, i);
            }
            s += 12; e += 1; break;
        }
        case 0x13: case 0x14: {   /* two contacts at once, micro 0x160: both, or the first, or the second, or none */
            flush(pd); pd.at = e;
            const f32 o = s[24], p = left(s[3], row(A, B, s)), q = left(s[15], row(A, B, s + 12));
            const f32 x = solve_x(s, o, p, q), y = solve_y(s, o, p, q);
            if (!neg(x) && !neg(y)) { push22(A, B, s, 0, x, y, 0.0f); pd.r[0] = x; pd.r[1] = y; pd.r[2] = 0.0f; pd.r[3] = (0.0f + s[7] * p) + 0.0f * q; }
            else {
                const f32 p1 = (0.0f + s[7] * p) + 0.0f * q, q1 = 0.0f + s[19] * q;
                pd.r[2] = 0.0f; pd.r[3] = 1.0f;
                if (!neg(x) && !neg(p1)) { push(A, B, s, p1); pd.r[0] = p1; pd.r[1] = 0.0f; }
                else if (!neg(q1)) { push(A, B, s + 12, q1); pd.r[0] = 0.0f; pd.r[1] = q1; }
                else if (!neg(p1)) { push(A, B, s, p1); pd.r[0] = p1; pd.r[1] = 0.0f; }
                else { pd.r[0] = 0.0f; pd.r[1] = 0.0f; }
            }
            s += 28; e += 2; break;
        }
        case 0x15: circle(s, e, A, B, pd); s += 28; e += 3; break;   /* friction of two rows inside a circle, micro 0x5B0 and 0x788 */
        case 0x16: {   /* friction of two rows and a turning one, micro 0x430 and 0x6E8 */
            e[3] = 1.0f;
            flush(pd); pd.at = e;
            const f32 o = s[32], p = left(s[3], row(A, B, s)), q = left(s[15], row(A, B, s + 12));
            const f32 r = left(s[31], rowa(A, B, s + 24));
            f32 x = solve_x(s, o, p, q), y = solve_y(s, o, p, q), z = (0.0f + r * s[27]) + 0.0f * q, m = s[33];
            const f32 l = x * x + y * y, zz = z * z;
            z = z * s[34];
            const f32 g = (l - m * m) + zz;
            if (neg(g)) m = 1.0f;
            else { const f32 k = divf(m, __builtin_sqrtf(l + zz)); x = x * k; y = y * k; z = z * k; m = k; }
            push22(A, B, s, s + 24, x, y, z);
            e[3] = m;
            pd.r[0] = x; pd.r[1] = y; pd.r[2] = z; pd.r[3] = 0.0f + 0.0f * q;
            s += 36; e += 4; break;
        }
        case 0x17:   /* other inverse masses for the pair */
            if (A == one) A = B;
            cp4(A + INV, s); cp4(B + INV, s + 4); s += 8;
            if (A == B) { memcpy(one, B, sizeof one); A = one; }
            break;
        case 0x18: {
            const u32 n = U32(s + 4); st.acc[0] = P(A == one ? B : A); st.acc[1] = P(B);
            surface(s, FP(st.acc[n]), FP(info)[12] * (f32)st.i);
            SAME(); s += 8; break;
        }
        case 0x1A: case 0x1B: case 0x1C: {
            const int t = *(const signed char *)s;
            flush(pd); pd.at = FP(0x8A4B08);
            cp4(dc_vu0_vf[15], pd.r); ones();
            if (t == 0x1A) { func_005B2000(info, P(&st), acc, P(s), P(e)); e += ((const uint16_t *)s)[1]; s = FP(P(s) + U32(s + 1)); }
            else if (t == 0x1B) { func_005B2278(info, P(&st), acc, P(s), P(e)); e += ((const uint16_t *)s)[1] * 3; s = FP(P(s) + U32(s + 1)); }
            else { func_005B2748(info, P(&st), acc, P(s), P(e)); e += ((const uint16_t *)s)[2] * 6; s = FP(P(s) + U32(s + 4)); }
            memcpy(pd.r, dc_vu0_vf[15], 16); ones();
            SAME(); break;
        }
        default: return;   /* the original stores to address 0 */
        }
    }
}

/* the end of a step: damping and rest by the body's material, then the velocities into the summed ones */
static void sum_up(const u32 info, f32 *a, const bool last, const f32 *grav, const f32 *scale) {
    for (;; a += 32) {
        const u32 t = *(const uint8_t *)a;
        if (t == 3) return;
        f32 *l = a + LIN, *w = a + ANG;
        if (t != 1) {
            const f32 *m = FP(info + 0x64 + U32(a + 1) * 28), *lim = FP(0x820380);   /* 1e6 each */
            const f32 lx = l[0], ly = l[1], lz = l[2], wx = w[0], wy = w[1], wz = w[2];
            const bool ok = fabsf(wx) < lim[0] && fabsf(wy) < lim[1] && fabsf(wz) < lim[2]
                && fabsf(lx) < lim[0] && fabsf(ly) < lim[1] && fabsf(lz) < lim[2];
            if (__builtin_expect(!ok, 0)) { cp4(l, FP(0x76D680)); cp4(w, FP(0x76D680)); }
            const f32 kl = m[0], kw = m[1];
            const f32 ex = fabsf(lx) * kl + fabsf(wx) * kw, ey = fabsf(ly) * kl + fabsf(wy) * kw, ez = fabsf(lz) * kl + fabsf(wz) * kw;
            const f32 dt = 0.0f + *FP(info);
            if (le0(ex - dt) && le0(ey - dt) && le0(ez - dt)) {
                const f32 r = 0.0f + m[3];
                if (le0(ex - r) && le0(ey - r) && le0(ez - r))
                    for (int k = 0; k < 4; k++) l[k] = w[k] = 0.0f;
                else { const f32 k_ = m[2]; for (int k = 0; k < 4; k++) { w[k] = w[k] * k_; l[k] = l[k] * k_; } }
            }
        }
        const f32 tau = *FP(info + 0x30); f32 *sl = a + SLIN, *sw = a + SANG;
        const f32 *g = t == 0 ? grav : FP(0x8198A0);
        for (int k = 0; k < 4; k++) {
            const f32 dl = l[k] - sl[k], nl = sl[k] + dl * tau, dw = w[k] - sw[k], nw = sw[k] + dw * tau;
            if (last) { sl[k] = nl * scale[k]; sw[k] = nw * scale[k]; l[k] = dl; w[k] = dw; }
            else { sl[k] = nl; sw[k] = nw; l[k] = (dl + nl) + g[k]; w[k] = dw + nw; }
        }
    }
}

extern "C" u32 func_005B3F70(u32 info, u32 sch, u32 acc, u32 el, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19) {
    volatile signed char *guard = (volatile signed char *)(uintptr_t)0x8A4B00;
    if (!*guard) {
        const signed char r = (signed char)func_005B6E50(0, sch, acc, el, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
        *guard = r; if (!r) return 0;
    }
    f32 grav[4] __attribute__((aligned(16))), scale[4]; cp4(grav, FP(info + 0x10));
    for (f32 *a = FP(acc);; a += 32) {
        const u32 t = *(const uint8_t *)a;
        if (t >= 3) break;
        for (int k = 0; k < 4; k++) a[SLIN + k] = a[SANG + k] = 0.0f;
        if (t == 0) for (int k = 0; k < 4; k++) a[LIN + k] = a[LIN + k] + grav[k];
    }
    const f32 sc = *FP(info + 0x120) * *FP(info + 0x40);
    scale[0] = scale[1] = scale[2] = 0.0f + sc; scale[3] = 1.0f + sc;
    ones();
    pend pd; memcpy(pd.r, dc_vu0_vf[15], 16);
    step st; st.pad[0] = st.pad[1] = st.acc[0] = st.acc[1] = 0;
    const s32 n = (s32)U32(info + 0x114);
    for (s32 i = 0; i < n; i++) {
        st.i = i; st.first = 1.0f;
        s32 k = (s32)U32(info + 0x118);
        do {
            k--;
            pd.at = FP(0x8A4B08);
            schemas(info, st, acc, FP(sch), FP(el), pd);
            st.first = 0.0f;
        } while (k > 0);
        sum_up(info, FP(acc), i == n - 1, grav, scale);
    }
    memcpy(dc_vu0_vf[15], pd.r, 16);
    return 1;
}
