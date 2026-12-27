/* func_00167660 (any) -- (bin2asm, no decomp source): the float in it. For another type the original (the error exit is compiled out) goes on
 * with the word at address 0; the translation of that was abort(), a crash the PS2 does not have. Here: 0.
 * Test: tests/asm_c/test_param.sh. */
#include "param.h"
extern "C" f32 func_00167660(u32 any) {   /* argmask: 1 0 0 - */
    f32 v;
    if (any && any_float(any, &v)) return v;
    const u32 p = func_00167E80(any);
    return p ? *(f32 *)(uintptr_t)p : 0.0f;
}
