/* func_006209F0 ({matrix, motion of a, shapes a, b, tolerance}, corners, plane, point) -- Havok: nearest features of two convex shapes from the
 * corners of the last step (0x61EFE0): normal and distance in the world, the new corners (0x6207A0 inside) and the point on b. 1: too far.
 * Verification: tests/asm_c/test_hkmanifold.sh (translated original against this, host). */
#pragma GCC optimize("Os", "no-ivopts")
#include "hk_manifold.h"
#include <stddef.h>
extern "C" u32 func_0061EFE0(u32, u32, u32, u32, u32);
struct gsk { u32 na, nb, x, y, z, moved, pad[2]; f32 a[8][4], p[4][4], b[10][4], n[4]; } __attribute__((aligned(16)));   /* +0x20 corners of a, +0xA0 point, +0xE0 corners of b, +0x180 result */
static_assert(offsetof(gsk, p) == 0xA0 && offsetof(gsk, b) == 0xE0 && offsetof(gsk, n) == 0x180, "layout");
/* corner numbers of one side, the largest first (0x6207A0) */
IN void order(u32 o, u32 n, const f32 *v) {
    u32 x = U16(P(v) + 12);
    if (n >= 2) {
        u32 y = U16(P(v) + 28), k = 0; if (x < y) { const u32 t = x; x = y; y = t; k = 1; }
        if (n >= 3) { u32 z = U16(P(v) + 44); if (x < z) { const u32 t = x; x = z; z = t; k++; } if (k == 1) { const u32 t = z; z = y; y = t; } U16(o + 4) = z; }
        U16(o + 2) = y;
    }
    U16(o) = x;
}
extern "C" u32 func_006209F0(u32 q, u32 c, u32 plane, u32 pt) {   /* argmask: 4 0 0 - */
#ifdef __sh__
    gsk g;
#else
    static gsk g;
#endif
    const u32 sa = U32(q + 8), sb = U32(q + 12), k = U8(c + 10); g.z = 0; g.na = U8(c + 8); g.nb = U8(c + 9); g.x = k & 15; g.y = k >> 4; g.moved = 0;
    ((fn4)VSLOT(sa, 0x3C))(sa, c, g.na, P(g.a)); ((fn4)VSLOT(sb, 0x3C))(sb, c + 2 * g.na, g.nb, P(g.b));
    func_0061EFE0(P(&g), sa, sb, U32(q), P(g.n));
    if (g.moved) { U8(c + 8) = g.na; U8(c + 9) = g.nb; order(c, g.na, g.a[0]); order(c + 2 * g.na, g.nb, g.b[0]); }
    const f32 *n = at((const f32 *)g.n, 0), *m = FP(U32(q + 4)); const f32 nx = ld(n), ny = ld(n), nz = ld(n), l = *n, ra = *FP(sa + 0x10), rb = *FP(sb + 0x10), d = (l - ra) - rb;
    { f32 *o = FP(plane); const f32 *r = at(m, 0); f32 x = nx * ld(r), y = nx * ld(r), z = nx * ld(r); skip(r, 1); x = x + ny * ld(r); y = y + ny * ld(r); z = z + ny * ld(r); skip(r, 1);
      x = x + nz * ld(r); y = y + nz * ld(r); z = z + nz * *r; st(o, x); st(o, y); st(o, z); *o = d; }
    if (!(d < *FP(q + 16))) return 1;
    f32 r = rb - l; const f32 *p = g.a[0]; if (g.na != 1) { p = g.b[5]; if (g.nb == 1) { p = g.p[0]; r = rb; } }
    p = at(p, 0); const f32 x = ld(p) + r * nx, y = ld(p) + r * ny, z = *p + r * nz;
    xpoint(FP(pt), x, y, z, m); return 0;
}
