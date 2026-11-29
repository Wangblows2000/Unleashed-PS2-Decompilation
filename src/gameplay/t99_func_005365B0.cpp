#include "common.h"
#pragma schedule off
extern "C" asm void func_005365B0(void) {
    lqc2        vf1, 0x0(a2)
    lqc2        vf2, 0x10(a2)
    lqc2        vf3, 0x20(a2)
    vmulaz.y    ACC, vf2, vf3z
    vmsubz.y    vf4, vf3, vf2z
    vmulaz.x    ACC, vf3, vf2z
    vmsubz.x    vf5, vf2, vf3z
    vmulay.x    ACC, vf2, vf3y
    vmsuby.x    vf6, vf3, vf2y
    vaddy.x     vf4, vf0, vf4y
    vmulaz.y    ACC, vf3, vf1z
    vmsubz.y    vf4, vf1, vf3z
    vmulax.z    ACC, vf3, vf1x
    vmsubx.z    vf5, vf1, vf3x
    vmulax.y    ACC, vf1, vf3x
    vmsubx.y    vf6, vf3, vf1x
    vaddz.y     vf5, vf0, vf5z
    vmulay.z    ACC, vf2, vf1y
    vmsuby.z    vf4, vf1, vf2y
    vmulax.z    ACC, vf1, vf2x
    vmsubx.z    vf5, vf2, vf1x
    vmulax.y    ACC, vf2, vf1x
    vmsubx.y    vf7, vf1, vf2x
    vaddy.z     vf6, vf0, vf7y
    vmulax.x    ACC, vf4, vf1x
    vmadday.x   ACC, vf5, vf1y
    vmaddz.x    vf8, vf6, vf1z
    vmulx.xyz   vf4, vf4, vf8x
    vmulx.xyz   vf5, vf5, vf8x
    vmulx.xyz   vf6, vf6, vf8x
    vmulx.w     vf4, vf0, vf0x
    vmulx.w     vf5, vf0, vf0x
    vmulx.w     vf6, vf0, vf0x
    lqc2        vf8, 0x0(a1)
    lqc2        vf9, 0x10(a1)
    lqc2        vf10, 0x20(a1)
    vmulax.xyzw ACC, vf4, vf8x
    vmadday.xyzw ACC, vf5, vf8y
    vmaddaz.xyzw ACC, vf6, vf8z
    vmaddw.xyzw vf11, vf0, vf8w
    vmulax.xyzw ACC, vf4, vf9x
    vmadday.xyzw ACC, vf5, vf9y
    vmaddaz.xyzw ACC, vf6, vf9z
    vmaddw.xyzw vf12, vf0, vf9w
    vmulax.xyzw ACC, vf4, vf10x
    vmadday.xyzw ACC, vf5, vf10y
    vmaddaz.xyzw ACC, vf6, vf10z
    vmaddw.xyzw vf13, vf0, vf10w
    vmul.xyz    vf14, vf11, vf11
    vaddy.x     vf14, vf14, vf14y
    vaddz.x     vf14, vf14, vf14z
    vsqrt Q, vf14x
    vwaitq
    vaddq.x     vf14, vf0, Q
    vnop
    vnop
    vdiv        Q, vf0w, vf14x
    vwaitq
    vmulq.xyz   vf11, vf11, Q
    vmul.xyz    vf14, vf12, vf12
    vaddy.x     vf14, vf14, vf14y
    vaddz.x     vf14, vf14, vf14z
    vsqrt Q, vf14x
    vwaitq
    vaddq.x     vf14, vf0, Q
    vnop
    vnop
    vdiv        Q, vf0w, vf14x
    vwaitq
    vmulq.xyz   vf12, vf12, Q
    vmul.xyz    vf14, vf13, vf13
    vaddy.x     vf14, vf14, vf14y
    vaddz.x     vf14, vf14, vf14z
    vsqrt Q, vf14x
    vwaitq
    vaddq.x     vf14, vf0, Q
    vnop
    vnop
    vdiv        Q, vf0w, vf14x
    vwaitq
    vmulq.xyz   vf13, vf13, Q
    qmfc2.ni    t0, vf11
    qmfc2.ni    t1, vf12
    qmfc2.ni    t2, vf13
    qmfc2.ni    t3, vf0
    pextlw      t4, t1, t0
    pextuw      t5, t1, t0
    pextlw      t6, t3, t2
    pextuw      t7, t3, t2
    pcpyld      t0, t6, t4
    pcpyud      t1, t4, t6
    pcpyld      t2, t7, t5
    pcpyud      t3, t5, t7
    sq          t0, 0x0(a0)
    sq          t1, 0x10(a0)
    sq          t2, 0x20(a0)
    jr          ra
    sq          t3, 0x30(a0)
}
