/* func_001F75C0 -- decomp family w19_bit_test_u64 (src/families/w19_bit_test_u64.cpp instance 0): the same
 * replacement as bit_test_u64_002003A0.cpp (32-bit word read, no __lshrdi3 call; build-xlate/REVIEW.md B56-F).
 * Verification: tests/asm_c/test_bit_test_u64.sh (the template vs this, host). */
#include <stdint.h>
extern "C" int32_t func_001F75C0(const uint32_t *self, uint32_t i) { return (int32_t)((self[i >> 5] >> (i & 31)) & 1u); }
