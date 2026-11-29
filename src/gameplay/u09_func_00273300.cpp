/* ASM FALLBACK: nested bool-materialising conditions (bc1f/addiu/daddu, xori/sltiu/andi) not reproduced by C forms tried */
#include "common.h"
extern "C" f32 D_008700D0;
extern "C" void func_002676B0(void*, s32);
#pragma schedule off
extern "C" asm bool func_00273300(void* s, void* o) {
    addiu sp, sp, -0x10
    daddu a2, a1, zero
    sd ra, 0x0(sp)
    mtc1 zero, f0
    lwc1 f1, 0x64(a0)
    c.le.s f1, f0
    bc1f @L24
    addiu v0, zero, 0x1
    daddu v0, zero, zero
@L24:
    bnel v0, zero, @L3C
    andi v0, v0, 0xFF
    lbu v0, 0x47(a0)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    andi v0, v0, 0xFF
@L3C:
    beql v0, zero, @L4C
    lbu v1, 0x37C(a2)
    b @L94
    daddu v0, zero, zero
@L4C:
    addiu v0, zero, 0x1
    beql v1, v0, @L70
    lbu v0, 0x36(a0)
    lwc1 f1, 0x14B0(a2)
    lwc1 f0, D_008700D0
    c.lt.s f1, f0
    bc1fl @L94
    daddu v0, zero, zero
    lbu v0, 0x36(a0)
@L70:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beqz v0, @L90
    nop
    jal func_002676B0
    addiu a1, zero, 0x17
    b @L94
    addiu v0, zero, 0x1
@L90:
    daddu v0, zero, zero
@L94:
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
}
