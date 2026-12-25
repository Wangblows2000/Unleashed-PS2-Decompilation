/* func_001F1450 (to, from): 4 x 4 matrix copy with the last column set to 0 0 0 1. The original transposes it twice through
 * about 60 one-line accessor calls. Test: tests/asm_c/test_filterkey.sh. */
#include <stdint.h>
typedef uint32_t u32;
extern "C" u32 func_001F1450(u32 to, u32 from) {
    const u32 *s = (const u32 *)(uintptr_t)from; u32 *d = (u32 *)(uintptr_t)to;
    u32 m[12];
    for (int i = 0; i < 4; i++) { m[3 * i] = s[4 * i]; m[3 * i + 1] = s[4 * i + 1]; m[3 * i + 2] = s[4 * i + 2]; }
    for (int i = 0; i < 4; i++) { d[4 * i] = m[3 * i]; d[4 * i + 1] = m[3 * i + 1]; d[4 * i + 2] = m[3 * i + 2]; d[4 * i + 3] = i == 3 ? 0x3F800000u : 0; }
    return to;
}
