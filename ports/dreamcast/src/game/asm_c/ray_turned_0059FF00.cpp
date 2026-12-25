/* func_0059FF00 (shape, ray, body, collector): Havok, a ray against one convex shape for a collector: the shape's own ray test
 * (vtable + 0x28), its normal turned with the body's matrix (+8), the hit given to the collector (vtable + 8).
 * Test: tests/asm_c/test_gsktri.sh. */
#include "hk_call.h"
#ifdef __sh__
#define LOC
#else
#define LOC static   /* host test: below 4 GB */
#endif
extern "C" void func_0059FF00(u32 shape, u32 ray, u32 body, u32 col) {   /* argmask: 4 0 0 - */
    LOC struct { f32 n[4], frac; u32 key, p18[2], sub, p24[7], more, p44[6]; u32 hit; u32 pad[4]; } r __attribute__((aligned(16)));
    r.more = 0; r.key = r.sub = 0xFFFFFFFFu; r.frac = *FP(col + 4);
    ((fn4)VSLOT(shape, 0x28))(P(&r.hit), shape, ray, P(&r)); if (!*(const signed char *)&r.hit) return;
    const f32 x = r.n[0], y = r.n[1], z = r.n[2], *m = FP(U32(body + 8));
    r.n[0] = (x * m[0] + y * m[4]) + z * m[8]; r.n[1] = (x * m[1] + y * m[5]) + z * m[9]; r.n[2] = (x * m[2] + y * m[6]) + z * m[10]; r.n[3] = 0.0f;
    ((fn3)VSLOT(col, 8))(col, body, P(&r));
}
