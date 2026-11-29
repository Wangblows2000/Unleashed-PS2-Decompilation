/* ASM FALLBACK: lq/sq 32-byte copy with base address kept in a1 */
#include "common.h"
extern "C" u8 D_008A4330[];
#pragma schedule off
extern "C" asm void func_00536A40(void) {
    la a1, D_008A4330
    lq v1, 0x0(a1)
    sq v1, 0x0(a0)
    lq v1, 0x10(a1)
    jr ra
    sq v1, 0x10(a0)
}
