#include "common.h"
extern "C" void func_005189D0(void*, void*, void*);
#pragma schedule off
extern "C" asm void func_00521020(void) {
    addiu sp, sp, -0x60
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    daddu s1, a3, zero
    daddu s0, a0, zero
    addiu a2, sp, 0x58
    daddu a0, a1, zero
    jal func_005189D0
    addiu a1, sp, 0x5C
    daddu a0, s2, zero
    addiu a1, sp, 0x54
    jal func_005189D0
    addiu a2, sp, 0x50
    daddu a0, s1, zero
    addiu a1, sp, 0x4C
    jal func_005189D0
    addiu a2, sp, 0x48
    lw a2, 0x54(sp)
    lw a1, 0x50(sp)
    lw t1, 0x5C(sp)
    lw a3, 0x58(sp)
    lw a0, 0x4C(sp)
    lw v1, 0x48(sp)
    pextlw t0, a1, a2
    qmtc2.ni t0, vf4
    vsub.yw vf1, vf0, vf0
    vaddy.x vf1, vf0, vf4y
    vsubx.z vf1, vf0, vf4x
    vsub.xzw vf2, vf0, vf0
    vaddw.y vf2, vf0, vf0w
    vsub.yw vf3, vf0, vf0
    vaddx.x vf3, vf0, vf4x
    vaddy.z vf3, vf0, vf4y
    pextlw t0, a3, t1
    qmtc2.ni t0, vf4
    vsub.w vf6, vf0, vf0
    vmulay.xyz ACC, vf2, vf4y
    vmaddx.xyz vf6, vf3, vf4x
    vmulay.xyz ACC, vf3, vf4y
    vmsubx.xyz vf3, vf2, vf4x
    pextlw t0, v1, a0
    qmtc2.ni t0, vf4
    vsub.w vf5, vf0, vf0
    vmulay.xyz ACC, vf1, vf4y
    vmaddx.xyz vf5, vf6, vf4x
    vmulay.xyz ACC, vf6, vf4y
    vmsubx.xyz vf6, vf1, vf4x
    sqc2 vf5, 0x0(s0)
    sqc2 vf6, 0x10(s0)
    sqc2 vf3, 0x20(s0)
    sqc2 vf0, 0x30(s0)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
