/* func_0061A8C0 (pair, direction, vertex) -- Havok, closest points: support vertex of A - B. Matrix of B in A at +0, shapes at +0x54 / +0x58.
 * Verification: tests/asm_c/test_hkepa.sh (translated original against this, host). */
#pragma GCC optimize("Os", "no-ivopts")
#include "hk_call.h"
extern "C" void func_0061A8C0(u32 c, u32 dir, u32 v) {   /* argmask: 3 0 0 - */
#ifdef __sh__
    f32 n[4] __attribute__((aligned(16)));
#else
    static f32 n[4] __attribute__((aligned(16)));   /* host test: below 4 GB */
#endif
    u32 o = U32(c + 0x54); ((fn3)VSLOT(o, 0x38))(o, dir, v + 0x10);
    const f32 *d = FP(dir); const f32 x = -ld(d), y = -ld(d), z = -ld(d);
    const f32 *m = FP(c); f32 *q = n;
    for (int k = 3; k; k--) { f32 r = x * ld(m); r = r + y * ld(m); r = r + z * ld(m); skip(m, 1); st(q, r); }
    st(q, 0.0f);
    o = U32(c + 0x58); ((fn3)VSLOT(o, 0x38))(o, P(n), v + 0x20);
    const f32 *b = FP(v + 0x20), *a = at(b, -4); q = at(FP(v), 0); const f32 X = ld(b), Y = ld(b), Z = ld(b);
    const f32 *m0 = FP(c), *m1 = at(m0, 4), *m2 = at(m0, 8), *m3 = at(m0, 12);
    for (int k = 3; k; k--) { f32 r = X * ld(m0) + Y * ld(m1); r = r + Z * ld(m2); r = ld(m3) + r; st(q, ld(a) - r); }
    st(q, ld(a) - 0.0f);
}
