/* ASM FALLBACK: movz sign select not produced by C (no matched C function emits movz) */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00399E10(void) {
    addiu sp, sp, -0x10
    andi v1, a0, 0xFFFF
    sll a2, v1, 13
    lui v0, 0xF80
    and a1, a2, v0
    bnel a1, zero, L_00399E38
    andi v0, v1, 0x8000
    mtc1 zero, f0
    b L_00399E68
    addiu sp, sp, 0x10
L_00399E38:
    lui v1, 0x7F
    ori a0, v1, 0xE000
    lui v1, 0x8000
    and a0, a2, a0
    movz v1, zero, v0
    lui v0, 0x3780
    addu v0, a1, v0
    or v0, v1, v0
    or v0, a0, v0
    sw v0, 0xC(sp)
    lwc1 f0, 0xC(sp)
    addiu sp, sp, 0x10
L_00399E68:
    jr ra
    nop 
}
