/* func_005F4700 (input, agent entry, agent data, -, result) -- Havok, box against box agent: sets up the step (0xB8 bytes) for func_00605750.
 * The original builds matrix and sizes twice on its stack. Its profiling stream is left out (never on).
 * Verification: tests/asm_c/test_hkbox.sh (translated original against this, host). */
#include "hk_call.h"
struct boxes { u32 a, b, env, mgr, res, ma, mb, none; f32 m[16], ha[4], hb[4], tol[4], ta[4], tb[4], tol1, one100, pad[2], work[28]; } __attribute__((aligned(16)));
extern "C" void func_00605750(u32, u32);
extern "C" u32 func_005F4700(u32 in, u32 entry, u32 data, u32, u32 res) {   /* argmask: 5 0 0 - */
#ifdef __sh__
    boxes s;
#else
    static boxes s;   /* host test: below 4 GB */
#endif
    const hk_in *i = (const hk_in *)(uintptr_t)in;
    s.a = i->a; s.b = i->b; s.env = i->env; s.mgr = i->mgr; s.res = res; s.ma = U32(i->a + 8); s.mb = U32(i->b + 8);
    for (int k = 0; k < 16; k += 4) cp4(s.m + k, i->m + k);
    const f32 t = *FP(i->env + 4); s.tol1 = t; s.one100 = 0.01f;
    const f32 *a = FP(U32(i->a)), *b = FP(U32(i->b)); const f32 ra = a[4], rb = b[4]; a = at(a, 8); b = at(b, 8); f32 *o = s.ha;
    for (int k = 4; k; k--) { const f32 x = ld(a) + ra, y = ld(b) + rb; HOLD(o); o[0] = x; o[4] = y; o[8] = t; o[12] = t + x; o[16] = t + y; o++; }
    func_00605750(P(&s), data);
    U8(entry + 2) = U8(data + 0x21);
    return data + 0x40;
}
