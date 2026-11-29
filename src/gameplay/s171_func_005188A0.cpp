#include "common.h"
#pragma schedule off
extern "C" asm void func_005188A0(void) {
    mfc1 t0, $f12
    mfc1 t1, $f13
    mfc1 t2, $f14
    qmtc2.ni t0, vf5
    qmtc2.ni t1, vf6
    qmtc2.ni t2, vf7
    vaddx.xyzw vf8, vf0, vf0x
    lqc2 vf1, 0x0(a1)
    lqc2 vf2, 0x10(a1)
    lqc2 vf3, 0x20(a1)
    lqc2 vf4, 0x30(a1)
    vmulax.xyz ACC, vf1, vf5x
    vmaddax.xyz ACC, vf2, vf6x
    vmaddax.xyz ACC, vf3, vf7x
    vmaddw.xyz vf8, vf4, vf0w
    sqc2 vf1, 0x0(a0)
    sqc2 vf2, 0x10(a0)
    sqc2 vf3, 0x20(a0)
    jr ra
    sqc2 vf8, 0x30(a0)
}
