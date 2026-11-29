#include "common.h"
#pragma schedule off
extern "C" asm void func_005364D0(void) {
    pref 0, 0x0(a1)
    lq t0, 0x0(a2)
    lq t1, 0x10(a2)
    lq t2, 0x20(a2)
    qmfc2.ni t3, vf10
    pref 0, 0x0(a0)
    pextlw t4, t1, t0
    pextuw t5, t1, t0
    pextlw t6, t3, t2
    pextuw t7, t3, t2
    pcpyld t0, t6, t4
    pcpyud t1, t4, t6
    pcpyld t2, t7, t5
    pcpyud t3, t5, t7
    qmtc2.ni t0, vf1
    qmtc2.ni t1, vf2
    qmtc2.ni t2, vf3
    qmtc2.ni t3, vf4
    lqc2 vf5, 0x0(a1)
    lqc2 vf6, 0x10(a1)
    lqc2 vf7, 0x20(a1)
    lqc2 vf8, 0x30(a1)
    vmulax.xyzw ACC, vf1, vf5x
    vmadday.xyzw ACC, vf2, vf5y
    vmaddaz.xyzw ACC, vf3, vf5z
    vmaddw.xyzw vf10, vf4, vf5w
    vmulax.xyzw ACC, vf1, vf6x
    vmadday.xyzw ACC, vf2, vf6y
    vmaddaz.xyzw ACC, vf3, vf6z
    vmaddw.xyzw vf11, vf4, vf6w
    vmulax.xyzw ACC, vf1, vf7x
    vmadday.xyzw ACC, vf2, vf7y
    vmaddaz.xyzw ACC, vf3, vf7z
    vmaddw.xyzw vf12, vf4, vf7w
    vmulax.xyzw ACC, vf1, vf8x
    vmadday.xyzw ACC, vf2, vf8y
    vmaddaz.xyzw ACC, vf3, vf8z
    vmaddw.xyzw vf13, vf4, vf8w
    qmfc2.ni t0, vf10
    qmfc2.ni t1, vf11
    qmfc2.ni t2, vf12
    qmfc2.ni t3, vf13
    pextlw t4, t1, t0
    pextuw t5, t1, t0
    pextlw t6, t3, t2
    pextuw t7, t3, t2
    pcpyld t0, t6, t4
    pcpyud t1, t4, t6
    pcpyld t2, t7, t5
    pcpyud t3, t5, t7
    sq t0, 0x0(a0)
    sq t1, 0x10(a0)
    sq t2, 0x20(a0)
    jr ra
    sqc2 vf0, 0x30(a0)
}
