/* func_001FEF90 (index i, sets a, b) -> index of filter key i with a and b added to its two sets.
 * Test: tests/asm_c/test_filterkey.sh. */
#include "bits_key.h"
extern "C" u32 func_001FEF90(u32 i, u32 a, u32 b) {
    const u32 *p = (const u32 *)(uintptr_t)a, *q = (const u32 *)(uintptr_t)b;
    const u32 vec = KEY_VEC;
    const u32 *o = (const u32 *)(uintptr_t)(i < W(vec + 4) ? W(vec + 8) + 32 * i : func_001FF6F0(vec, i));   /* out of range: the original's abort */
    const Key k = { { o[0] | p[0], o[1] | p[1], o[2] | p[2], o[3] | p[3], o[4] | q[0], o[5] | q[1], o[6] | q[2], o[7] | q[3] } };
    return key_index(&k);
}
