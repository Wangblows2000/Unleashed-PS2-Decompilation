/* func_00630DD0 (query, +0x64, tree, ray, +0x60, result) -- (bin2asm, no decomp source): fills a long-ray query on a bounding tree (+0x1C scale, +0x20
 * root, +0x10 origin) and starts it in func_0062F5E0 with the ray (two points) in the tree's units. The original keeps the ray, a zero offset and
 * a scale on its stack and works on them there.
 * Verification: tests/asm_c/test_phys.sh (translation of the original against this, host). */
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
#define F(a) (*(f32 *)(uintptr_t)(a))
#define W(a) (*(u32 *)(uintptr_t)(a))
extern "C" u32 func_0062F5E0(u32, u32, u32, u32, u32);
extern "C" u32 func_00630DD0(u32 q, u32 a1, u32 tree, u32 ray, u32 t0, u32 t1) {   /* argmask: 6 0 0 - */
    struct { u32 off[4]; f32 zero, scale; u32 z2, z3; f32 b[8]; } w __attribute__((aligned(16)));
    W(q + 0x64) = a1; W(q + 0x58) = 0; W(q + 0x60) = t0; W(q + 0x5C) = t1;
    W(q + 0x54) = W(t1 + 4); W(q + 0x10) = tree;
    const u32 root = W(tree + 0x20);
    const f32 s = F(tree + 0x1C), k = s * (1.0f / 65536.0f);
    F(q + 0x14) = 1.0f / s;
    w.off[0] = w.off[1] = w.off[2] = w.off[3] = 0; w.zero = 0.0f; w.scale = k; w.z2 = w.z3 = 0;
    for (int i = 0; i < 4; i++) {
        const f32 o = F(tree + 0x10 + 4 * i), lo = F(ray + 4 * i), hi = F(ray + 0x10 + 4 * i);
        w.b[i] = (lo - o) * k; w.b[4 + i] = (hi - o) * k;
        F(q + 0x20 + 4 * i) = lo; F(q + 0x30 + 4 * i) = hi;
    }
    W(q + 0x40) = W(ray + 0x20); W(q + 0x44) = W(ray + 0x24);
    *(uint8_t *)(uintptr_t)(q + 0x50) = 0;
    W(q + 0x68) = *(const uint8_t *)(uintptr_t)root == 0xD ? 0xFFFFFFFFu : 0;
    return func_0062F5E0(q, (u32)(uintptr_t)w.off, root, (u32)(uintptr_t)w.b, 0);
}
