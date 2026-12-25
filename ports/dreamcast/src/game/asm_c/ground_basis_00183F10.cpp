/* func_00183F10 (player movement context c): splits the velocity at + 0x130 into the part along the ground and the part along its
 * normal (matrix at + 0x1B0 into the ground's space, + 0x1F0 back) -> + 0x190, + 0x1A0; clears the two "out of date" marks.
 * Nearly standing: the ground part's direction is the player's own front. Vector callees inlined.
 * Test: tests/asm_c/test_basis.sh. */
#include "vec3.h"
#define F(a) (*(f32 *)(uintptr_t)(a))
extern "C" u32 func_0016DF10(u32 q, u32 c), func_001FA1B0(u32 m, u32 q);
V_INL V3 dir(const f32 *m, const V3 &a) {   /* 0x1FA620 */
    return { m[4] * a.y + m[0] * a.x + m[8] * a.z, m[5] * a.y + m[1] * a.x + m[9] * a.z, m[6] * a.y + m[2] * a.x + m[10] * a.z };
}
V_INL V3 unit_in_place(const V3 &a) {   /* 0x1F9440: component / length; the constant vector at 0x7C2DD0 below 1e-6 */
    const f32 l = v_len(a);
    if (l < 0x1.0c6f7ap-20f) return v_get(0x007C2DD0u);
    return { a.x / l, a.y / l, a.z / l };
}
extern "C" u32 func_00183F10(u32 c) {
    const f32 *in = (const f32 *)(uintptr_t)(c + 0x1B0), *back = (const f32 *)(uintptr_t)(c + 0x1F0);
    V3 a = dir(in, v_get(c + 0x130)), n = { 0.0f, a.y, 0.0f };
    a.y = 0.0f;
    const f32 la = v_len(a), ln = v_len(n);
    a = v_unit(a); n = v_unit(n);
    if (la < 0.01f) {
        f32 q[4] __attribute__((aligned(16))), m[16] __attribute__((aligned(16)));
        func_0016DF10((u32)(uintptr_t)q, c);
        func_001FA1B0((u32)(uintptr_t)m, (u32)(uintptr_t)q);
        a = dir(in, dir(m, { 0.0f, 0.0f, 1.0f }));
        a.y = 0.0f;
        a = unit_in_place(a);
    }
    if (ln < 0.01f) n = { 0.0f, 1.0f, 0.0f };
    const V3 d = v_mul(dir(back, a), la), e = v_mul(dir(back, n), ln);
    F(c + 0x190) = d.x; F(c + 0x194) = d.y; F(c + 0x198) = d.z;
    F(c + 0x1A0) = e.x; F(c + 0x1A4) = e.y; F(c + 0x1A8) = e.z;
    *(volatile uint8_t *)(uintptr_t)(c + 0x464) = 0;
    *(volatile uint8_t *)(uintptr_t)(c + 0x465) = 0;
    return 0;
}
