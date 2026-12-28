/* func_003B8EF0 (menu m): the parts of the pause picture whose closing motion is over are taken out: the ground, the frame, the three lines. The
 * original asks two states before the first, both ways do the same. Test: tests/asm_c/test_hudname.sh. */
#include "hud_name.h"
static __attribute__((noinline)) void over(u32 m, u32 k, u32 a, u32 b) {
    if (!func_002173B0(W(m + 0x874), k)) return;
    if (func_00217440(W(m + 0x874), k, a) || (b && func_00217440(W(m + 0x874), k, b))) func_002178B0(W(m + 0x874), k);
}
extern "C" u32 func_003B8EF0(u32 m) {   /* argmask: 1 0 0 - */
    over(m, 0x007F18B0, 0x007F1938, 0);
    over(m, 0x007F1870, 0x007F1888, 0);
    numbered name(0x007F18F0);
    for (int i = 0; i < 3; i++) over(m, name.at(i), 0x007F1948, 0x007F1958);
    return 0;
}
