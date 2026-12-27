/* Sine and cosine of the game's angles (65536 a turn) from its quarter sine table 0x816C10: func_005189D0, exact. */
#ifndef DC_SINCOS_H
#define DC_SINCOS_H
#include <stdint.h>
typedef struct { float s, c; } ds_sc;
__attribute__((optimize("fp-contract=off")))
static inline __attribute__((always_inline)) ds_sc ds_sincos(int32_t a) {   /* func_005189D0; the table has no -0 */
    const float *const T = (const float *)(uintptr_t)0x00816C10u;
    const uint32_t i = (uint32_t)a >> 4 & 0x3FF, k = (uint32_t)a & 15;
    const float *p = T + i, *q = T + 1024 - i;
    float s = *p, c = *q;
    if (k) { const float f = (float)(int32_t)k * 0.0625f; s = s + f * (p[1] - s); c = c + f * (q[-1] - c); }
    const uint32_t h = (uint32_t)a >> 14 & 3;
    if (h & 1) { const float t = s; s = c; c = -t; }
    if (h & 2) { s = -s; c = -c; }
    return (ds_sc){ s, c };
}
#endif
