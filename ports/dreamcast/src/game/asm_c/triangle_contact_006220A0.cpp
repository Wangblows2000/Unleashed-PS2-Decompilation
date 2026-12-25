/* func_006220A0 (contact, shape, triangle, matrix) -- (bin2asm, no decomp source): first contact feature of a shape against a triangle (corners
 * +0x20, +0x30, +0x40): the corners under the matrix, their normal turned towards the shape's vertex 1, the shape's support vertex along
 * it. Flag +0x17: func_00622470 does it. The original copies the matrix twice on its stack.
 * Verification: tests/asm_c/test_phys.sh (translation of the original against this, host). */
#include "ic.h"
typedef uint32_t u32; typedef float f32;
#define P(a) ((u32)(uintptr_t)(a))
extern "C" { u32 func_00622470(u32, u32, u32, u32); }
static dc_ic_t ic[3];
static inline u32 vcall(int k, u32 o, u32 slot, u32 a1, u32 a2, u32 a3) {
    return ((u32 (*)(u32, u32, u32, u32))mips_ic(&ic[k], *(const u32 *)(uintptr_t)(*(const u32 *)(uintptr_t)o + slot)))(o, a1, a2, a3);
}
extern "C" u32 func_006220A0(u32 c, u32 b, u32 t_, u32 m_) {   /* argmask: 4 0 0 - */
    if (*(const uint8_t *)(uintptr_t)(t_ + 0x17)) return func_00622470(c, b, t_, m_);
    const f32 *t = (const f32 *)(uintptr_t)(t_ + 0x20), *m = (const f32 *)(uintptr_t)m_;
    uint16_t *ch = (uint16_t *)(uintptr_t)c; uint8_t *cb = (uint8_t *)(uintptr_t)c;
    struct { union { f32 f[4]; u32 u[4]; } n; f32 v[4]; union { f32 f[4]; u32 u[4]; } s; } w __attribute__((aligned(16)));
    f32 p[3][3];
    ch[1] = 0; ch[2] = 1; ch[3] = 2;
    for (int i = 0; i < 3; i++, t += 4) {
        const f32 x = t[0], y = t[1], z = t[2];
        p[i][0] = m[12] + (x * m[0] + y * m[4] + z * m[8]);
        p[i][1] = m[13] + (x * m[1] + y * m[5] + z * m[9]);
        p[i][2] = m[14] + (x * m[2] + y * m[6] + z * m[10]);
    }
    const f32 ax = p[1][0] - p[0][0], ay = p[1][1] - p[0][1], az = p[1][2] - p[0][2];
    const f32 bx = p[2][0] - p[1][0], by = p[2][1] - p[1][1], bz = p[2][2] - p[1][2];
    w.n.f[0] = ay * bz - az * by; w.n.f[1] = az * bx - ax * bz; w.n.f[2] = ax * by - ay * bx; w.n.f[3] = 0.0f;
    vcall(0, b, 0x3C, c + 2, 1, P(w.v));
    const union { f32 f; u32 u; } d = { (w.v[0] - p[0][0]) * w.n.f[0] + (w.v[1] - p[0][1]) * w.n.f[1] + (w.v[2] - p[0][2]) * w.n.f[2] };
    const u32 sg = d.u & 0x80000000u;
    for (int i = 0; i < 4; i++) w.n.u[i] ^= sg;
    vcall(1, b, 0x38, P(w.n.f), P(w.s.f), 0);
    ch[0] = (uint16_t)w.s.u[3]; cb[8] = 1; cb[9] = 3;
    const int n = (int)vcall(2, b, 0x2C, 0, 0, 0);
    cb[0xA] = 0x30 | (n < 4 ? n & 15 : 15); cb[0xB] = 0;
    return n;
}
