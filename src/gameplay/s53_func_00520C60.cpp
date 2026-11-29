#include "common.h"
#pragma schedule off
extern "C" asm void func_00520C60(void) {
    ldl t0, 0x7(a1)
    ldr t0, 0x0(a1)
    ldl t1, 0xF(a1)
    ldr t1, 0x8(a1)
    pcpyld t0, t1, t0
    qmtc2.ni t0, vf8
    vsub.xyzw vf5, vf0, vf0
    vsub.xyzw vf6, vf0, vf0
    vsub.xyzw vf7, vf0, vf0
    vadd.xyzw vf4, vf0, vf0
    vaddw.x vf5, vf0, vf8w
    vaddw.y vf6, vf0, vf8w
    vaddw.z vf7, vf0, vf8w
    vaddz.y vf5, vf0, vf8z
    vsubz.x vf6, vf0, vf8z
    vaddy.x vf7, vf0, vf8y
    vsuby.z vf5, vf0, vf8y
    vaddx.z vf6, vf0, vf8x
    vsubx.y vf7, vf0, vf8x
    vmulay.xyzw ACC, vf5, vf8y
    vmsubx.xyzw vf3, vf6, vf8x
    vmulax.xyzw ACC, vf7, vf8x
    vmsubz.xyzw vf2, vf5, vf8z
    vmulaz.xyzw ACC, vf6, vf8z
    vmsuby.xyzw vf1, vf7, vf8y
    vmulw.xyzw vf3, vf3, vf4w
    vmulw.xyzw vf2, vf2, vf4w
    vmulw.xyzw vf1, vf1, vf4w
    vaddw.z vf3, vf3, vf0w
    vaddw.y vf2, vf2, vf0w
    vaddw.x vf1, vf1, vf0w
    sqc2 vf0, 0x30(a0)
    sqc2 vf3, 0x20(a0)
    sqc2 vf2, 0x10(a0)
    jr ra
    sqc2 vf1, 0x0(a0)
}
