/* func_00601490 (ctx, agent, cache, plane, result) -- Havok, two convex shapes: contacts of the pair in this step. Moving apart fast enough:
 * continuous test 0x6169B0; further away than the kept distance: only the old points; else the full manifold 0x615610.
 * Verification: tests/asm_c/test_hkcontact.sh (translated original against this, host). */
#pragma GCC optimize("Os", "no-ivopts")
#include "hk_manifold.h"
extern "C" u32 func_006169B0(u32, u32, u32, u32, f32, f32, f32);
static __attribute__((noinline)) void corners(f32 *p, u32 n, const f32 *m) {
    do { const f32 x = p[0], y = p[1], z = p[2]; xpoint(p, x, y, z, m); p = at(p, 4); } while (--n);
}
extern "C" void hk_world_points(u32 ctx, u32 man, const f32 *plane, hk_pts *g) {
    const u32 a = U32(ctx), b = U32(ctx + 4), sa = U32(a), sb = U32(b), v = man + 4 + 8 * U8(man + 2);
    { const f32 t = *FP(U32(ctx + 8) + 4), ra = *FP(sa + 0x10), rb = *FP(sb + 0x10), s = rb + (t + ra); f32 *q = &g->ra; cp4(g->plane, plane); st(q, ra); st(q, rb); st(q, t); *q = s * s; }
    ((fn4)VSLOT(sa, 0x3C))(sa, v, U8(man), P(g->v)); u32 n = U8(man); corners(g->v[0], n, FP(U32(a + 8)));
    n = U8(man); f32 *w = g->v[n]; ((fn4)VSLOT(sb, 0x3C))(sb, v + 2 * n, U8(man + 1), P(w)); corners(w, U8(man + 1), FP(U32(b + 8)));
}
IN f32 speed(u32 body) { u32 up; while ((up = U32(body + 12))) body = up; return *FP(body + 0x48); }   /* of the outermost body */
extern "C" u32 func_00601490(u32 ctx, u32 agent, u32 cache, u32 plane, u32 res) {   /* argmask: 5 0 0 - */
    const u32 man = cache + 12, set = U32(U32(ctx + 8) + 0x60); const f32 d = *FP(ctx + 0x50);
    if (U32(set + 0x10)) {
        const f32 sa = speed(U32(ctx)), sb = speed(U32(ctx + 4)), s = sa < sb ? sa : sb, h = *FP(plane + 12); const f32 *q = FP(set + 0x14);
        f32 m = ld(q) * s, e = h + *q * s; if (!(m < e)) m = e;
        if (d < m) { q = at(q, 3); f32 k = ld(q) * s; e = h + *q * s; if (!(k < e)) k = e; func_006169B0(ctx, cache, plane, res, s, m, k); goto full; }
    }
    if (d <= *FP(set + 12) || (U8(cache + 11) & 0x10)) goto full;
    *FP(plane + 12) = d;
    if (U8(man + 2)) {
#ifdef __sh__
        hk_pts g;
#else
        static hk_pts g;
#endif
        hk_world_points(ctx, man, FP(plane), &g); func_00618610(man, P(&g), 0, res, U32(ctx + 12));
        const u32 n = U8(man + 2), l = U32(res + 0x3080);
        if (n && l) { const u32 r = U32(res), p = U32(l + 4); U32(l + 4) = p + 4; U32(p) = r - 48 * n; }
    }
    goto out;
full:
    func_00615610(ctx, agent, cache, cache, man, plane, res);
out:
    { const u32 n = U8(man + 2); U8(agent + 2) = n; return cache + ((8 * n + 4 + 2 * (U8(man) + U8(man + 1)) + 0x1B) & ~15u); }
}
