#include "common.h"
extern "C" void func_005189D0(f32, f32*, f32*);
#pragma schedule off
extern "C" asm void func_00520DD0(void) {
    addiu sp, sp, -0x30
    sd ra, 0x10(sp)
    addiu a2, sp, 0x28
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    daddu a0, a1, zero
    jal func_005189D0
    addiu a1, sp, 0x2C
    lw a0, 0x2C(sp)
    lw v1, 0x28(sp)
    pextlw t0, a0, v1
    qmtc2.ni t0, vf4
    vsub.xyzw vf6, vf0, vf0
    vsub.xyzw vf7, vf0, vf0
    vmr32.xyzw vf8, vf0
    vadd.xy vf6, vf0, vf4
    vsuby.x vf7, vf0, vf4y
    vaddx.y vf7, vf0, vf4x
    sqc2 vf0, 0x30(s0)
    sqc2 vf7, 0x10(s0)
    sqc2 vf6, 0x0(s0)
    sqc2 vf8, 0x20(s0)
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
