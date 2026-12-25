/* func_00630DD0 (query, +0x64, tree, ray, +0x60, result) -- (bin2asm, no decomp source): fills a long-ray query on a bounding tree (+0x1C scale, +0x20
 * root, +0x10 origin) and starts the walk (mopp_ray_0062F5E0.cpp) with the ray (two points) in the tree's units.
 * Verification: tests/asm_c/test_phys.sh (translation of the original against this, host). */
#include "mopp_ray.h"
extern "C" u32 func_00630DD0(u32 q, u32 a1, u32 tree, u32 ray, u32 t0, u32 t1) {   /* argmask: 6 0 0 - */
    U32(q + 0x64) = a1; U32(q + 0x58) = 0; U32(q + 0x60) = t0; U32(q + 0x5C) = t1;
    U32(q + 0x54) = U32(t1 + 4); U32(q + 0x10) = tree;
    const u32 root = U32(tree + 0x20);
    const f32 s = *FP(tree + 0x1C), k = s * (1.0f / 65536.0f);
    *FP(q + 0x14) = 1.0f / s;
    mopp_scale c; c.off[0] = c.off[1] = c.off[2] = 0.0f; c.f = k; c.prim = 0; mopp_line l; l.chunk = 0;
    const f32 *o = FP(tree + 0x10), *a = FP(ray), *b = FP(ray + 0x10); f32 *da = FP(q + 0x20), *db = FP(q + 0x30);
    for (int i = 0; i < 3; i++) { const f32 v = ld(o), x = ld(a), y = ld(b); l.a[i] = (x - v) * k; l.b[i] = (y - v) * k; st(da, x); st(db, y); }
    *da = *a; *db = *b;
    U32(q + 0x40) = U32(ray + 0x20); U32(q + 0x44) = U32(ray + 0x24);
    U8(q + 0x50) = 0;
    U32(q + 0x68) = U8(root) == 0xD ? 0xFFFFFFFFu : 0;
    return mopp_ray(q, &c, root, &l);
}
