#include "common.h"
extern "C" void func_005189D0(f32, f32*, f32*);
#pragma schedule off
extern "C" asm void func_00518650(void) {
    addiu sp, sp, -0x40
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    daddu s0, a1, zero
    daddu a0, a2, zero
    addiu a1, sp, 0x38
    jal func_005189D0
    addiu a2, sp, 0x3C
    lw a0, 0x38(sp)
    lw v1, 0x3C(sp)
    pextlw t1, v1, a0
    qmtc2.ni t1, vf5
    lqc2 vf1, 0x0(s0)
    lqc2 vf2, 0x10(s0)
    lqc2 vf3, 0x20(s0)
    lqc2 vf4, 0x30(s0)
    vmove.xyzw vf6, vf2
    vmulay.xyz ACC, vf2, vf5y
    vmaddx.xyz vf6, vf3, vf5x
    vmulay.xyz ACC, vf3, vf5y
    vmsubx.xyz vf3, vf2, vf5x
    sqc2 vf1, 0x0(s1)
    sqc2 vf6, 0x10(s1)
    sqc2 vf3, 0x20(s1)
    sqc2 vf4, 0x30(s1)
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
