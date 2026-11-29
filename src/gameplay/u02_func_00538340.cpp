/* ASM FALLBACK: outer test beqz (not beql) and unrotated loop entry not reproducible in C (4 attempts) */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00538340(void* s, u32* p) {
    andi v1, a1, 0xF
    beqz v1, @done
    nop
    beqz v1, @done
    nop
@loop:
    sw zero, 0x0(a1)
    addiu a1, a1, 0x4
    andi v1, a1, 0xF
    nop
    nop
    bnez v1, @loop
    nop
@done:
    lw v1, 0x10(a0)
    subu a2, a1, v1
    bgez a2, @pos
    sra v1, a2, 4
    addiu v1, a2, 0xF
    sra v1, v1, 4
@pos:
    sw v1, 0x14(a0)
    jr ra
    sw a1, 0x18(a0)
}
