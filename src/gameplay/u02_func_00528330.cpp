/* ASM FALLBACK: unfolded constant adds and branch layout not reproducible in C after 6 attempts */
#include "common.h"
extern "C" s32 D_00873E48;
#pragma schedule off
extern "C" asm s32 func_00528330(char* p) {
    lw v1, D_00873E48
    addiu v0, zero, 0x1
    bne v1, v0, @else
    addiu a1, zero, 0x10
    addiu v0, zero, 0x40
    b @join
    addiu v0, v0, 0x20
@else:
    addiu v0, a1, 0x4
@join:
    addiu a1, v0, 0x3F
    addiu v1, zero, -0x40
    lw v0, 0x3C(a0)
    and v1, a1, v1
    jr ra
    addu v0, v1, v0
}
