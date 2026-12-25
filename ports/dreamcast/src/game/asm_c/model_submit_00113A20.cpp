/* func_00113A20 (model, flags, bits) -- draw by kind (+0x24 & 3): 0xD9B00, 0xD9720, 0xD9650, or the plain model 0xD9580, here inlined: matrix =
 * view (0x87C1E0) * model, cull (0x5169E0 = 1), its visibility words cleared (0x51E430), 0x5325B0, then 0x532F30 / 0x532A40.
 * Verification: tests/asm_c/test_other.sh. */
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
extern "C" {
u32 func_000D9B00(u32, u32, u32, u32, u32); u32 func_000D9720(u32, u32, u32, u32, u32); u32 func_000D9650(u32, u32, u32, u32, u32);
u32 Matrix4_Multiply(u32, u32, u32); u32 func_005169E0(u32, u32); u32 func_005325B0(u32, u32, u32, u32);
u32 func_00532F30(u32, u32, u32, u32, u32); u32 func_00532A40(u32, u32, u32, u32, u32);
}
extern "C" u32 func_00113A20(u32 s, u32 fl, u32 x) {   /* argmask: 3 0 0 - */
    const u32 k = W(s + 0x24) & 3, m = s + 0x120;
    if (k == 3) return func_000D9B00(m, W(s + 0x70), s + 0x110, fl, x);
    if (k == 2) return func_000D9720(m, W(s + 0x70), fl, x, 1);
    const u32 o = W(s + 0x68);
    if (k == 1) return func_000D9650(m, o, s + 0x110, fl, x);
    f32 mv[16] __attribute__((aligned(32)));
    const u32 v = (u32)(uintptr_t)mv;
    Matrix4_Multiply(v, 0x0087C1E0u, m);
    if (func_005169E0(W(o + 4), v) == 1) return 0;
    volatile u32 *p = (volatile u32 *)(uintptr_t)W(o + 0x14);
    for (int n = (int)W(W(o + 4) + 0x28); n > 0; n--) *p++ = 0;
    func_005325B0(W(o + 0x14), W(o + 4), v, 1);
    const u32 a = W(o + 4), b = W(o + 0x14);
    return (x & ~2u) ? func_00532F30(a, v, b, fl, x) : func_00532A40(a, v, b, fl, x);
}
