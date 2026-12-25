/* func_00399D50 (d, s): four half floats to floats (exponent 0 gives +0), func_00399DB0 inside. In the order of the original.
 * Test: tests/ee_ref/run.sh calls 00399D50 -- 00399DB0. */
#include <stdint.h>
typedef uint32_t u32;
static inline __attribute__((always_inline)) u32 half(u32 h) {
    const u32 m = (h & 0x7FFF) << 13;
    if (!(m >> 23)) return 0;
    return (m + 0x30000000u) | (h & 0x8000) << 16;
}
extern "C" void func_00399D50(u32 *d, const uint16_t *s) {   /* argmask: 2 0 0 - */
    d[0] = half(s[0]); d[1] = half(s[1]); d[2] = half(s[2]); d[3] = half(s[3]);
}
