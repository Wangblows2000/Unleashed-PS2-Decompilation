/* ASM FALLBACK: bool-to-int branches after sltu/call fold to sltu in C (4 attempts) */
#include "common.h"
extern "C" s32 func_003ECE50(void*);
#pragma schedule off
extern "C" asm bool func_00274450(char** s, s32 flag) {
    addiu sp, sp, -0x10
    beqz a1, @call
    sd ra, 0x0(sp)
    lbu v0, 0x35(a0)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, @out
    daddu v0, zero, zero
    b @out
    addiu v0, zero, 0x1
@call:
    lw v0, 0x0(a0)
    jal func_003ECE50
    addiu a0, v0, 0x33C0
    beqz v0, @zero
    nop
    b @out
    addiu v0, zero, 0x1
@zero:
    daddu v0, zero, zero
@out:
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
}
