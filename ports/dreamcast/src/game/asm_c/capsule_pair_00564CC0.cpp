/* func_00564CC0 (-, body a, body b, input, collector) -- (bin2asm, no decomp source): the contact of two capsules (func_00632E60) within the
 * input's +4 goes to the collector as {point, normal, distance, a, b}. The two debug timer entries (0x872F68, never with room) are left out.
 * Verification: tests/asm_c/test_capsule.sh (translation of the original against this, host). */
#include "capsule.h"
extern "C" u32 func_00632E60(u32, u32, u32, f32, f32, f32);
extern "C" void func_00564CC0(u32, u32 a, u32 b, u32 in, u32 out) {   /* argmask: 5 0 0 - */
    static dc_ic_t ic;
    CAP_BUF struct { f32 c[8]; u32 ab[4]; f32 p[8], q[8]; } w __attribute__((aligned(16)));
    const u32 sa = W(a), sb = W(b);
    cap_xform(w.p, FP(sa + 0x20), FP(W(a + 8)), 2);
    cap_xform(w.q, FP(sb + 0x20), FP(W(b + 8)), 2);
    if (func_00632E60(P(w.p), P(w.q), P(w.c), F(sa + 0x10), F(sb + 0x10), F(in + 4))) return;
    w.ab[0] = a; w.ab[1] = b;
    ((u32 (*)(u32, u32))mips_ic(&ic, W(W(out) + 0xC)))(out, P(w.c));
}
