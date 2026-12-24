/* func_001788D0 -- decomp src/gameplay/s11_func_001788D0.cpp: is bit i of the bit set t (words at t + 8) set?
 * The original asks 0x00178A50 for the word size (always 32) three times and divides by it three times (0x001789B0 word, 0x001789E0
 * bit, 0x00178A10 mask), about 100 times an update in day play. Same answer from shifts.
 * Verification: tests/asm_c/test_hot.sh (translation of the original against this, host). */
#include <stdint.h>
extern "C" int32_t func_001788D0(uint32_t t, uint32_t i) {   /* argmask: 2 0 0 - */
    const uint32_t *w = (const uint32_t *)(uintptr_t)*(const uint32_t *)(uintptr_t)(t + 8);
    return (int32_t)(w[i >> 5] >> (i & 31) & 1u);
}
