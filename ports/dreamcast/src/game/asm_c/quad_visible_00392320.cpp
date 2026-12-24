/* func_00392320 -- (bin2asm, no decomp source): the four corners of a flat object (width +0x19C, height +0x1A0) go through its matrix
 * (func_00392A00) and func_003D5460 asks whether the ray from the player's two points meets it; yes: func_00392730. State +0x1B8 == 1: waits
 * for func_00392B20. The original halves the width through three software double calls per corner; 0.5f * f is the same number.
 * Verification: tests/asm_c/test_hot.sh (translation of the original against this, host). */
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define P(p) ((u32)(uintptr_t)(p))
extern "C" u32 func_00392A00(u32 o, u32 m), func_001DA790(u32 d, u32 m, u32 v), func_003D5460(u32, u32, u32, u32, u32, u32, u32), func_00392B20(u32, u32);
extern "C" u32 func_00392730(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32), func_003929D0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
struct V { u32 x, y, z, vt; };
#define VT 0x0084A2C0u   /* the vector class's table */
extern "C" u32 func_00392320(u32 o, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19) {   /* argmask: 8 8 0 - */
    if (W(o + 0x1B8) == 1) {
        if (func_00392B20(o, 0x00890DD8u) == 1) func_003929D0(o, 0, 0, 0, 0, 0, 0, 0, f12, f13, f14, f15, f16, f17, f18, f19);
        return 0;
    }
    struct { u32 m[16]; V a, b, c[4], z, t; } s __attribute__((aligned(16)));
    func_00392A00(o, P(s.m));
    for (int i = 0; i < 2; i++) {
        V *d = i ? &s.b : &s.a; const u32 g = W(0x00872F48u) + (i ? 0xF0 : 0x100);
        d->x = W(g); d->y = W(g + 4); d->z = W(g + 8); d->vt = VT;
    }
    for (int i = 0; i < 4; i++) {
        const f32 w = F(o + 0x19C), h = F(o + 0x1A0);
        F(P(&s.t.x)) = 0.5f * (i < 2 ? -w : w); F(P(&s.t.y)) = 0.5f * (i == 1 || i == 2 ? -h : h);
        s.t.z = 0; s.t.vt = VT;
        func_001DA790(P(&s.c[i]), P(s.m), P(&s.t));
    }
    s.z.x = s.z.y = s.z.z = 0; s.z.vt = VT;
    if (func_003D5460(P(&s.a), P(&s.b), P(&s.c[0]), P(&s.c[1]), P(&s.c[2]), P(&s.c[3]), P(&s.z)))
        func_00392730(o, 0, 0, 0, 0, 0, 0, 0, f12, f13, f14, f15, f16, f17, f18, f19);
    return 0;
}
