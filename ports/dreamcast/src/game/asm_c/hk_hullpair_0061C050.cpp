/* func_0061C050 (shape a, shape b, matrix, points a, points b, points, count, plane, tolerance) -- Havok: nearest points of two overlapping
 * shapes: search and hull (0x61BD00), and the way over the side planes (0x61CB70) if that fails.
 * Verification: tests/asm_c/test_hkmanifold.sh (translated original against this, host). */
#pragma GCC optimize("Os", "no-ivopts")
#include "hk_call.h"
extern "C" { u32 func_0061BD00(u32, u32); u32 func_0061CB70(u32, u32, u32, u32, u32, u32); }
struct query { f32 m[16], tol[4]; f32 tol2; u32 a, b, n, pa, pb, d, cnt; } __attribute__((aligned(16)));
extern "C" u32 func_0061C050(u32 a, u32 b, u32 m, u32 pa, u32 pb, u32 d, u32 cnt, u32 plane, f32 tol) {   /* argmask: 8 1 0 - */
#ifdef __sh__
    query q;
#else
    static query q;
#endif
    for (u32 i = 0; i < 4; i++) cp4(q.m + 4 * i, FP(m + 16 * i));
    f32 *t = q.tol; for (int i = 4; i; i--) st(t, tol);
    *t = tol * tol; q.a = a; q.b = b; q.n = 0; q.pa = pa; q.pb = pb; q.d = d; q.cnt = cnt;
    const u32 r = func_0061BD00(P(&q), plane); if (r != 3) return r;
    func_0061CB70(a, b, m, pa, pb, plane); return 1;
}
