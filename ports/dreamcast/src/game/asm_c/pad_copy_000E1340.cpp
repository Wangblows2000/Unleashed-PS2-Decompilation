/* func_000E1340 (pad analysis state d, s): the halves 0x94 .. 0xE7 and 0xF8 .. 0xFF; the original copies nine pieces with a call each, 4 times an
 * update. Test: tests/asm_c/test_padclear.sh. */
#include <stdint.h>
extern "C" uint32_t func_000E1340(uint32_t d, uint32_t s) {
    volatile uint32_t *const o = (volatile uint32_t *)(uintptr_t)d;   /* volatile: no call of memcpy */
    const uint32_t *const w = (const uint32_t *)(uintptr_t)s;
    for (int i = 0x94 / 4; i < 0xE8 / 4; i++) o[i] = w[i];
    o[0xF8 / 4] = w[0xF8 / 4]; o[0xFC / 4] = w[0xFC / 4];
    return 0;
}
