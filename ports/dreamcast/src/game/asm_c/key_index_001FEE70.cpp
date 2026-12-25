/* func_001FEE70 (sets a, b) -> index of the filter key { a, b }, added when it is new. The original's tree search 0x1FF760 compares
 * bit by bit through calls. Test: tests/asm_c/test_filterkey.sh. */
#include "bits_key.h"
extern "C" u32 func_001FEE70(u32 a, u32 b) {
    const u32 *p = (const u32 *)(uintptr_t)a, *q = (const u32 *)(uintptr_t)b;
    const Key k = { { p[0], p[1], p[2], p[3], q[0], q[1], q[2], q[3] } };
    return key_index(&k);
}
