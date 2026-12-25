/* func_001F2890 (&world, out, from, to, filter) -> 1 or 0 -- (bin2asm, no decomp source): the closest hit of a ray in the physics world (0x5F37A0
 * with a closest-hit collector): out +0 normal, +0x10 point, +0x20 the body (0x1F12D0), +0x24 fraction. The world's two access checks
 * (0x54A410 / 0x54A4D0) are off while their word is -0x2F, then neither is called; 0x5F38B0 / 0x5F38C0 are empty.
 * Verification: tests/asm_c/test_other.sh. */
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
extern "C" { u32 func_005F37A0(u32, u32, u32); u32 func_0054A410(u32); u32 func_0054A4D0(u32); }
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define P(p) ((u32)(uintptr_t)(p))
#define OFF 0xFFFFFFD1u
struct In { f32 a[4], b[4]; uint8_t on, pad[3]; u32 filter; u32 rest[2]; };
struct Hit { u32 vt; f32 early; u32 p0[2]; f32 n[4]; f32 k; u32 key; u32 p1[2]; u32 k0, p2[7]; u32 depth, p3[3], root, p4[7]; };
static_assert(__builtin_offsetof(Hit, k) == 0x20 && __builtin_offsetof(Hit, k0) == 0x30 && __builtin_offsetof(Hit, depth) == 0x50 && __builtin_offsetof(Hit, root) == 0x60, "layout");
extern "C" u32 func_001F2890(u32 w_, u32 o_, u32 a_, u32 b_, u32 filter) {   /* argmask: 5 8 0 - */
    In in __attribute__((aligned(16))); Hit h __attribute__((aligned(16)));
    const f32 *a = (const f32 *)(uintptr_t)a_, *b = (const f32 *)(uintptr_t)b_;
    in.a[0] = a[0]; in.a[1] = a[1]; in.a[2] = a[2]; in.a[3] = 0.0f;
    in.b[0] = b[0]; in.b[1] = b[1]; in.b[2] = b[2]; in.b[3] = 0.0f;
    in.on = 1; in.filter = filter;
    h.vt = 0x0085F100u; h.early = 1.0f; h.k = 1.0f; h.key = 0xFFFFFFFFu; h.k0 = 0xFFFFFFFFu; h.depth = 0; h.root = 0;
    const u32 w = W(w_), l0 = w ? w + 0x98 : 0, l1 = w ? W(w + 0x54) + 8 : 0;
    if (w) { if (W(l0) != OFF) func_0054A410(l0); if (W(l1) != OFF) func_0054A410(l1); }
    func_005F37A0(w, P(&in), P(&h));
    if (w) { if (W(l1) != OFF) func_0054A4D0(l1); if (W(l0) != OFF) func_0054A4D0(l0); }
    if (!h.root) return 0;
    f32 *o = (f32 *)(uintptr_t)o_;
    const f32 k = h.k, j = 1.0f - k;
    const f32 x = k * in.b[0] + j * in.a[0], y = k * in.b[1] + j * in.a[1], z = k * in.b[2] + j * in.a[2];
    W(o_ + 0x20) = W(h.root + (u32)*(volatile int8_t *)(uintptr_t)(h.root + 0x10) + 0xC);
    o[0] = h.n[0]; o[1] = h.n[1]; o[2] = h.n[2];
    o[4] = x; o[5] = y; o[6] = z; o[9] = k;
    return 1;
}
