/* func_00620D10 (simplex, shape a, shape b, b's matrix in a) -- Havok: deep contact from the last simplex: its points filled up to a
 * tetrahedron, func_0061C050 on it, then the points without the doubles (by their fourth lane, the id).
 * Simplex: +0 points of a, +4 of b, +0x20 a's points, +0xA0 b's in a, +0xE0 b's own, +0x120 plane, +0x130 result of the edge test.
 * Verification: tests/asm_c/test_hkagents.sh (translated original against this, host). */
#include "hk_call.h"
extern "C" {
u32 func_0061C050(u32, u32, u32, u32, u32, u32, u32, u32, f32); u32 func_00621450(u32); u32 func_00634760(u32, u32, u32, u32, u32);
}
IN void set(u32 d, u32 s) { cp4(FP(d), FP(s)); }
/* three points without doubles: their number */
static __attribute__((noinline)) s32 single(u32 p) {
    const u32 a = U32(p + 0xC), b = U32(p + 0x1C), c = U32(p + 0x2C); s32 n = b == c || a == c ? 2 : 3;
    if (a == b) { n--; set(p, p + 16 * (u32)n); }
    return n;
}
extern "C" void func_00620D10(u32 s, u32 sa, u32 sb, u32 mat) {   /* argmask: 4 0 0 - */
    struct { f32 e[2][4]; f32 plane[12]; f32 d[4][4]; } w __attribute__((aligned(16)));
    const s32 na = (s32)U32(s), nb = (s32)U32(s + 4); const u32 A = s + 0x20, B = s + 0xA0, E = s + 0xE0; u32 n = 4;
    if (nb >= 3) {
        if (nb >= 4) set(A + 0x30, A);
        else if (na >= 2) { set(A + 0x30, A + 0x10); set(E + 0x30, E); set(B + 0x30, B); }
        else n = 3;
        set(A + 0x10, A); set(A + 0x20, A);
    } else if (na >= 3) {
        if (na >= 4) { set(E + 0x30, E); set(B + 0x30, B); }
        else if (nb >= 2) { set(A + 0x30, A); set(E + 0x30, E + 0x10); set(B + 0x30, B + 0x10); }
        else n = 3;
        set(E + 0x10, E); set(B + 0x10, B); set(E + 0x20, E); set(B + 0x20, B);
    } else n = 1;
    const f32 *p = FP(A), *q = FP(B); f32 *d = w.d[0];
    for (u32 i = 4 * n; i; i--) st(d, ld(p) - ld(q));
    const u32 r = func_0061C050(sa, sb, mat, A, E, P(w.d), n, P(w.plane), 9.9999997473787516e-5f);
    if (n == 1 || r == 1) { U32(s) = 1; U32(s + 4) = 1; }
    else {
        const s32 ka = single(A), kb = single(E); U32(s) = (u32)ka; U32(s + 4) = (u32)kb;
        for (s32 i = kb - 1; i >= 0; i--) {
            const f32 *v = FP(E + 16 * (u32)i), *m = FP(mat); f32 *o = FP(B + 16 * (u32)i); const f32 x = ld(v), y = ld(v), z = *v;
            for (int k = 0; k < 3; k++) { const f32 t = (x * m[0] + y * m[4]) + z * m[8]; st(o, m[12] + t); m++; }
            *(u32 *)o = 0;
        }
        if (ka + kb >= 5) func_00621450(s);
        if (U32(s) == 2 && U32(s + 4) == 2) {
            for (int k = 0; k < 4; k++) { w.e[0][k] = FP(A)[4 + k] - FP(A)[k]; w.e[1][k] = FP(B)[4 + k] - FP(B)[k]; }
            func_00634760(A, P(w.e[0]), B, P(w.e[1]), s + 0x130);
        }
    }
    set(s + 0x120, P(w.plane)); U32(s + 0x14) = 1;
}
