/* func_00631CE0 (query, code, box, hits) -- Havok MOPP: the box in the tree's integer steps (origin +0x10, steps a metre +0x1C), then the walk 0x630FE0.
 * Verification: tests/asm_c/test_hkepa.sh (translated original against this, host). */
#pragma GCC optimize("Os", "no-ivopts")
#include "hk_vu.h"
extern "C" u32 func_00630FE0(u32, u32, u32, u32);
extern "C" u32 func_00631CE0(u32 q, u32 code, u32 box, u32 hits) {   /* argmask: 4 0 0 - */
#ifdef __sh__
    u32 b[14];
#else
    static u32 b[14];   /* host test: below 4 GB */
#endif
    U32(q + 0x30) = code; U32(q) = hits;
    const f32 scale = *FP(code + 0x1C); const f32 *o = FP(code + 0x10), *lo = FP(box), *hi = at(lo, 4); u32 *w = b; HOLD(w); q += 0x10;
    for (int k = 3; k; k--) {
        const f32 at_ = ld(o); const s32 a = (s32)(scale * (ld(lo) - at_)) - 1, e = (s32)(scale * (ld(hi) - at_)) + 1;
        U32(q + 0x10) = a; U32(q) = e; q += 4; w[4] = a >> 16; w[0] = (e >> 16) + 1; w++; HOLD(w);
    }
    for (int k = 6; k; k--) { w[5] = 0; w++; HOLD(w); }
    const u32 c = U32(code + 0x20); U32(q + 0x18) = U8(c) == 13 ? 0xFFFFFFFFu : 0;
    return func_00630FE0(q - 0x1C, P(b), c, 0);
}
