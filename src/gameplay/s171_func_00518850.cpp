#include "common.h"
#pragma schedule off
extern "C" asm void func_00518850(void) {
    mfc1 t0, $f12
    mfc1 t1, $f13
    mfc1 t2, $f14
    qmtc2.ni t0, vf5
    qmtc2.ni t1, vf6
    qmtc2.ni t2, vf7
    lqc2 vf1, 0x0(a1)
    lqc2 vf2, 0x10(a1)
    vmulx.xyz vf1, vf1, vf5x
    vmulx.xyz vf2, vf2, vf6x
    lqc2 vf3, 0x20(a1)
    lqc2 vf4, 0x30(a1)
    vmulx.xyz vf3, vf3, vf7x
    sqc2 vf1, 0x0(a0)
    sqc2 vf2, 0x10(a0)
    sqc2 vf3, 0x20(a0)
    jr ra
    sqc2 vf4, 0x30(a0)
}
