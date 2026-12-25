/* func_005D9080 (phantom, from, input {to, +0x10, +0x14}, collector, start collector) -- (bin2asm, no decomp source): linear cast of a shape phantom:
 * its box over the way goes to func_005DA130, then every overlapping pair's agent (+0x150, last first) casts with a copy of the world's
 * collision input.
 * Verification: tests/asm_c/test_phys3.sh (translation of the original against this, host). */
#include "ee_root.h"
#include "ic.h"
typedef uint32_t u32; typedef float f32;
#define P(a) ((u32)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
extern "C" u32 func_005DA130(u32, u32);
extern "C" void func_005D9080(u32 p, u32 from_, u32 in, u32 col, u32 start) {   /* argmask: 5 0 0 - */
    static dc_ic_t ic[2];
    struct { f32 box[8]; union { u32 u[27]; f32 f[27]; } i; } w __attribute__((aligned(16)));
    const f32 *from = (const f32 *)(uintptr_t)from_, *to = (const f32 *)(uintptr_t)in; f32 d[4];
    for (int i = 0; i < 4; i++) W(p + 0xD0 + 4 * i) = ((const u32 *)from)[i];
    const f32 g = 0.5f * F(W(W(p + 8) + 0x6C) + 4) + F(in + 0x14); const u32 s = W(p + 0x10);
    ((u32 (*)(u32, u32, u32, u32, u32, u32, u32, u32, f32))mips_ic(&ic[0], W(W(s) + 0x24)))(s, p + 0xA0, P(w.box), 0, 0, 0, 0, 0, g);
    for (int i = 0; i < 4; i++) {
        const f32 e = d[i] = to[i] - from[i];
        f32 lo = 0.0f, hi = 0.0f;
        if (!(0.0f < e)) lo = e;
        if (0.0f <= e) hi = e;
        w.box[i] += lo; w.box[4 + i] += hi;
    }
    func_005DA130(p, P(w.box));
    const u32 *c = (const u32 *)(uintptr_t)W(W(p + 8) + 0x6C);
    w.i.u[0] = c[0]; w.i.f[1] = F(in + 0x14); w.i.u[2] = c[2]; w.i.u[3] = c[3]; w.i.u[4] = c[4];
    for (int i = 8; i < 20; i++) w.i.u[i] = c[i];
    w.i.f[20] = d[0]; w.i.f[21] = d[1]; w.i.f[22] = d[2]; w.i.f[23] = d[3];
    w.i.f[24] = F(in + 0x10); w.i.f[25] = ee_root(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]); w.i.u[26] = c[27];
    for (int i = (int)W(p + 0x154) - 1; i >= 0; i--) {
        const u32 e = W(p + 0x150) + 8 * i, a = W(e);
        ((u32 (*)(u32, u32, u32, u32, u32, u32))mips_ic(&ic[1], W(W(a) + 0x1C)))(a, p + 0x10, W(e + 4), P(w.i.u), col, start);
    }
}
