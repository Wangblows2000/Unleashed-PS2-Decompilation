/* func_002003A0 -- decomp family w19_bit_test_u64 (src/families/w19_bit_test_u64.cpp instance 1):
 *     return (((u64 *)self)[i >> 6] & ((u64)1 << (i & 0x3F))) != 0;
 * Replacement: the same bit read from its 32-bit word. The EE and the SH-4 are both little-endian, so bit i & 63 of
 * the u64 at self + 8 * (i >> 6) is bit i & 31 of the u32 at self + 4 * (i >> 5): no 64-bit variable shift (GCC SH-4
 * calls libgcc __lshrdi3 for it; b52 PROF: 176 samples with its caller loop 0x1FF820, build-xlate/REVIEW.md B56-F).
 * Prototype as the decomp's (pointer, u32) -> s32: decomp and translated callers pass a0 / a1 in r4 / r5 alike.
 * Verification: tests/asm_c/test_bit_test_u64.sh (the template vs this, host). */
#include <stdint.h>
extern "C" int32_t func_002003A0(const uint32_t *self, uint32_t i) { return (int32_t)((self[i >> 5] >> (i & 31)) & 1u); }
