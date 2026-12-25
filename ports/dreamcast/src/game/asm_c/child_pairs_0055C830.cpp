/* func_0055C830 (body a, body b, input, collector, last) -- (bin2asm, no decomp source): a shape against a container of shapes: a's box in b's space, grown
 * by the sweep (input +0x50) turned into it, gives the container's child keys; every key the filter (input +8) lets through goes to the
 * dispatcher's function (table in *input) for the two types. The three debug timer entries (0x872F68, never with room) are left out.
 * Fourth lane of the box: the original adds what its stack holds there; here nothing.
 * Verification: tests/asm_c/test_phys2.sh (translation of the original against this, host). */
#include "ic.h"
typedef uint32_t u32; typedef float f32;
#define P(a) ((u32)(uintptr_t)(a))
#define W(a) (*(const u32 *)(uintptr_t)(a))
extern "C" { void func_0054D210(u32, u32, u32), func_00552AF0(u32, u32, u32, u32); }
typedef u32 (*fn3)(u32, u32, u32); typedef u32 (*fn3f)(u32, u32, u32, u32, u32, u32, u32, u32, f32); typedef u32 (*fn7)(u32, u32, u32, u32, u32, u32, u32); typedef u32 (*fn5)(u32, u32, u32, u32, u32);
#define V(o, slot) W(W(o) + (slot))
extern "C" void func_0055C830(u32 a, u32 b, u32 in, u32 col, u32 last) {   /* argmask: 5 0 0 - */
    static dc_ic_t ic[6];
    struct { f32 m[16], box[8]; u32 body[4]; struct { u32 p, n, cap, k[0x81]; } keys; u32 buf[0x80]; uint8_t ok; } w __attribute__((aligned(16)));
    func_0054D210(P(w.m), W(b + 8), W(a + 8));
    const u32 sa = W(a), sb = W(b);
    ((fn3f)mips_ic(&ic[0], V(sa, 0x24)))(sa, P(w.m), P(w.box), 0, 0, 0, 0, 0, *(const f32 *)(uintptr_t)(in + 4));
    {   /* 0x54F7E0: the sweep under the transposed rotation of b */
        const f32 *m = (const f32 *)(uintptr_t)W(b + 8), *v = (const f32 *)(uintptr_t)(in + 0x50);
        const f32 x = v[0], y = v[1], z = v[2];
        for (int i = 0; i < 3; i++, m += 4) {
            const f32 d = x * m[0] + y * m[1] + z * m[2];
            f32 lo = 0.0f, hi = 0.0f;
            if (!(0.0f < d)) lo = d;
            if (0.0f <= d) hi = d;
            w.box[i] += lo; w.box[4 + i] += hi;
        }
    }
    w.keys.p = P(w.keys.k); w.keys.n = 0; w.keys.cap = 0x80000080u;
    ((fn3)mips_ic(&ic[1], V(sb, 0x30)))(sb, P(w.box), P(&w.keys));
    const u32 *k = (const u32 *)(uintptr_t)w.keys.p, *const e = k + w.keys.n;
    const u32 row = W(W(a) + 0xC) << 5;
    w.body[3] = b; w.body[2] = W(b + 8);
    const u32 c = ((fn3)mips_ic(&ic[2], V(sb, 0x1C)))(sb, 0, 0);
    for (; k != e; k++) {
        const u32 f = W(in + 8);
        ((fn7)mips_ic(&ic[3], V(f, 8)))(P(&w.ok), f, in, a, b, c, *k);
        if (!w.ok) continue;
        const u32 s = ((fn3)mips_ic(&ic[4], V(c, 0x1C)))(c, *k, P(w.buf));
        w.body[1] = *k; w.body[0] = s;
        const u32 d = W(in), t = *(const uint8_t *)(uintptr_t)(W(s + 0xC) + row + d + 0x1A0);
        ((fn5)mips_ic(&ic[5], W(d + t * 20 + 0x9AC)))(a, P(w.body), in, col, last);
    }
    if (!(w.keys.cap & 0x80000000u)) func_00552AF0(W(0x872F58), w.keys.p, (w.keys.cap & 0x3FFFFFFFu) << 2, 0x16);
}
