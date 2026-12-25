/* func_005FFB40 (pair entry, environment, result) -- Havok: one agent of a pair of bodies: old style (6), without (2) and with (4) a kept
 * separation; a pair that cannot have closed its distance in the step keeps its contacts without looking at the shapes.
 * Verification: tests/asm_c/test_hkagents.sh (translated original against this, host). */
#include "hk_call.h"
extern "C" { u32 func_0054D210(u32, u32, u32); u32 func_0054DD50(u32, u32, f32); }
IN f32 step(const f32 *&p, const f32 *&q, const f32 *&r, const f32 *&s, f32 ka, f32 kb) { const f32 x = ld(p) - ld(q), y = ld(r) - ld(s); return ka * x + kb * y; }
static __attribute__((noinline)) void normal_at(u32 e, u32 env, u32 a, u32 b, u32 mgr) {   /* the separation at the step's start */
    struct { u32 in[4]; f32 m[16]; u32 A[4], B[4]; f32 ma[32], mb[32]; } w __attribute__((aligned(16)));   /* the original's order in memory */
    func_0054DD50(U32(a + 8) + 0x40, P(w.ma), *FP(env + 0x50)); func_0054DD50(U32(b + 8) + 0x40, P(w.mb), *FP(env + 0x50));
    w.in[0] = P(w.A); w.in[1] = P(w.B); w.in[2] = env; w.in[3] = mgr;
    w.A[0] = U32(a); w.A[1] = U32(a + 4); w.A[2] = P(w.ma); w.A[3] = a; w.B[0] = U32(b); w.B[1] = U32(b + 4); w.B[2] = P(w.mb); w.B[3] = b;
    func_0054D210(P(w.m), P(w.ma), P(w.mb));
    ((fn4)target(AGENT(U32(env), U8(e + 1), AG_NORMAL)))(P(w.in), e, e + 0x30, e + 0x20);
}
extern "C" void func_005FFB40(u32 e, u32 env, u32 res) {   /* argmask: 3 0 0 - */
    const u32 kind = U8(e), a = U32(e + 0x10), b = U32(e + 0x14);
    if (kind == 6) { const u32 o = U32(e + 0x20); ((fn5)VSLOT(o, 0x20))(o, a, b, env, res); return; }
    if (kind != 4 && kind != 2) return;
    hk_in in; in.a = a; in.b = b; in.env = env; in.mgr = U32(e + 8); in.pad54[0] = 0;
    const u32 ma = U32(a + 8), mb = U32(b + 8); const f32 dt = *FP(env + 0x58);
    const f32 *p = FP(ma + 0x40), *q = FP(ma + 0x50), *r = FP(mb + 0x50), *s = FP(mb + 0x40); const f32 ka = dt * q[3], kb = dt * r[3];
    in.v[0] = step(p, q, r, s, ka, kb); in.v[1] = step(p, q, r, s, ka, kb); in.v[2] = step(p, q, r, s, ka, kb);
    p = FP(ma + 0x9C); q = FP(mb + 0x9C); const f32 ta = ka * ld(p), tb = kb * ld(q); in.v[3] = *p * ta + *q * tb;
    if (kind == 2) {
        func_0054D210(P(in.m), ma, mb);
        ((fn5)target(AGENT(U32(env), U8(e + 1), AG_COLLIDE)))(P(&in), e, e + 0x20, 0, res); return;
    }
    f32 *k = FP(e + 0x18); f32 d; const f32 now = *FP(env + 0x54);
    if (k[0] != *FP(env + 0x50) && !U32(U32(env + 0x60) + 0x10)) {
        k[0] = now; U32(e + 0x20) = 0; U32(e + 0x24) = 0; U32(e + 0x28) = 0; U32(e + 0x2C) = 0xFF7FFFEEu; d = fl(0xFF7FFFEEu);
    } else {
        if (k[0] != *FP(env + 0x50)) normal_at(e, env, a, b, in.mgr);
        *FP(e + 0x18) = *FP(env + 0x54);
        d = *FP(e + 0x2C) - (in.v[3] + dot3(in.v, FP(e + 0x20)));
        if (!(d < *FP(env + 4))) {
            *FP(e + 0x2C) = d;
            if (U8(e + 2)) ((fn5)target(AGENT(U32(env), U8(e + 1), AG_KEEP)))(e, e + 0x30, in.mgr, U32(res + 4), U32(env));
            return;
        }
    }
    in.sep = d; func_0054D210(P(in.m), ma, mb);
    ((fn5)target(AGENT(U32(env), U8(e + 1), AG_COLLIDE)))(P(&in), e, e + 0x30, e + 0x20, res);
}
