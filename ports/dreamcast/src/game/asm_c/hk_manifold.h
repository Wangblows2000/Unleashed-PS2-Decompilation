/* contact manifold of two convex shapes, shared by the native parts 0x601490 and 0x615610 */
#ifndef HK_MANIFOLD_H
#define HK_MANIFOLD_H
#include "hk_call.h"
/* ctx: bodies a, b {shape, key, motion}, environment, dispatcher, matrix at +0x10, distance at +0x50
 * manifold: corners of a, corners of b, points n; n entries {corners of a, of b, id, 4 corner offsets * 8}; the corner numbers (16 bit)
 * result: next contact (0x30 bytes each) at +0, +4 for the dispatcher, potential list at +0x3080 */
struct hk_pts { f32 v[16][4]; f32 plane[4]; f32 ra, rb, tol, sum2; } __attribute__((aligned(16)));   /* corners in the world */
/* p = m * {x, y, z, 1}, fourth lane 0 */
IN void xpoint(f32 *p, f32 x, f32 y, f32 z, const f32 *m) {
    m = at(m, 0); f32 a = x * ld(m), b = x * ld(m), c = x * ld(m); skip(m, 1);
    a = a + y * ld(m); b = b + y * ld(m); c = c + y * ld(m); skip(m, 1);
    a = a + z * ld(m); b = b + z * ld(m); c = c + z * ld(m); skip(m, 1);
    a = ld(m) + a; b = ld(m) + b; c = *m + c; st(p, a); st(p, b); st(p, c); *p = 0.0f;
}
extern "C" void hk_world_points(u32 ctx, u32 man, const f32 *plane, hk_pts *g);   /* hk_manifold_00601490.cpp */
extern "C" { u32 func_00618610(u32, u32, u32, u32, u32); void func_00615610(u32, u32, u32, u32, u32, u32, u32); }
#endif
