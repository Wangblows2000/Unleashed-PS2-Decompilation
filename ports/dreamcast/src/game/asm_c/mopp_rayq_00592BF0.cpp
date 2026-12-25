/* func_00592BF0 (shape, ray, collector, -) -- Havok, MOPP shape: ray into the tree (0x630DD0). The profiling stream is left out (never on).
 * Verification: tests/asm_c/test_hkepa.sh (translated original against this, host). */
#include "hk_vu.h"
extern "C" u32 func_00630DD0(u32, u32, u32, u32, u32, u32);
extern "C" u32 func_00592BF0(u32 s, u32 ray, u32 c, u32 res) {   /* argmask: 4 0 0 - */
#ifdef __sh__
    u32 q[32] __attribute__((aligned(16))), in[4];
#else
    static u32 q[32] __attribute__((aligned(16))), in[4];   /* host test: below 4 GB */
#endif
    const u32 kids = U32(s + 0x34);
    q[16] = q[17] = 0; in[0] = kids; in[1] = 0; in[2] = U32(c + 8); in[3] = c;
    return func_00630DD0(P(q), kids ? kids + 0x10 : 0, U32(s + 0x10), ray, P(in), res);
}
