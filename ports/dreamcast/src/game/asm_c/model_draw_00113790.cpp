/* func_00113790 (model) -- the model's second draw (flags 0x302), as 0x113570 without the cull, the light's position and the callback.
 * Verification: tests/asm_c/test_other.sh. */
#include "model_draw.h"
extern "C" u32 func_00113790(u32 s) {   /* argmask: 1 0 0 - */
    if (!W(s + 0x194) || !B(s + 0x28)) return 0;
    if (B(s + 0x2E) == 1 && (s32)W(s + 0x40) >= 0) return 0;
    const u32 l = md_begin(), on = md_light_on(s, l);
    md_state(s);
    md_swap(s + 0xF8);
    func_00113A20(s, 0x302, 0);
    md_light_off(s, l, on);
    return 0;
}
