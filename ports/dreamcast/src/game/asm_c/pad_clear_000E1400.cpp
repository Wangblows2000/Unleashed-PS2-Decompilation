/* func_000E1400 (pad analysis state): everything 0, + 4 and + 0xF8 to -1 (byte 0xFF stays). 16 of them are cleared every update; the original does
 * each with three functions and four calls of memset. Test: tests/asm_c/test_padclear.sh. */
#include <stdint.h>
extern "C" uint32_t func_000E1400(uint32_t s) {
    volatile uint32_t *const w = (volatile uint32_t *)(uintptr_t)s;   /* volatile: no call of memset */
    for (int i = 0xF4 / 4; i >= 0; i--) w[i] = 0;
    w[1] = w[0xF8 / 4] = 0xFFFFFFFFu;
    *(volatile uint16_t *)(uintptr_t)(s + 0xFC) = 0;
    *(volatile uint8_t *)(uintptr_t)(s + 0xFE) = 0;
    return 0;
}
