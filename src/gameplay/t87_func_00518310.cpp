#include "common.h"
#pragma schedule off
extern "C" asm void func_00518310(void) {
    lq t0, 0x0(a1)
    lq t3, 0x10(a1)
    lq t6, 0x20(a1)
    lqc2 vf24, 0x30(a1)
    qmtc2.ni t0, vf30
    qmtc2.ni t3, vf29
    qmtc2.ni t6, vf28
    dsrl32 t1, t0, 0
    dsrl32 t4, t3, 0
    dsrl32 t7, t6, 0
    pcpyud t2, t0, zero
    pcpyud t5, t3, zero
    pcpyud t8, t6, zero
    pextlw t9, t0, t0
    pextlw a2, t1, t1
    pextlw a3, t2, t2
    pcpyld t9, t3, t9
    pcpyld a2, t4, a2
    pcpyld a3, t5, a3
    pexew t9, t9
    pexew a2, a2
    pexew a3, a3
    pextlw t6, t6, t6
    pextlw t7, t7, t7
    pextlw t8, t8, t8
    pcpyld t6, t3, t6
    pcpyld t7, t4, t7
    pcpyld t8, t5, t8
    qmtc2.ni a2, vf2
    qmtc2.ni t8, vf6
    qmtc2.ni a3, vf3
    qmtc2.ni t7, vf5
    qmtc2.ni t9, vf1
    qmtc2.ni t6, vf4
    vmula.xyz ACC, vf2, vf6
    vmsub.xyz vf10, vf3, vf5
    vmula.xyz ACC, vf1, vf6
    vmsub.xyz vf11, vf3, vf4
    vmula.xyz ACC, vf1, vf5
    vsub.y vf10, vf0, vf10
    vmsub.xyz vf12, vf2, vf4
    vsub.xz vf11, vf0, vf11
    vsub.y vf12, vf0, vf12
    vmulax.x ACC, vf30, vf10x
    vmadday.x ACC, vf29, vf10y
    vmaddz.x vf31, vf28, vf10z
    vdiv Q, vf0w, vf31x
    vmove.xyzw vf13, vf0
    vnop
    vnop
    cfc2.ni t0, vi17
    vsub.w vf10, vf0, vf0
    vsub.w vf11, vf0, vf0
    vsub.w vf12, vf0, vf0
    andi t0, t0, 0x8
    beqz t0, ok
    addi v0, zero, 0x0
    sq zero, 0x0(a0)
    sq zero, 0x10(a0)
    sq zero, 0x20(a0)
    b done
    sq zero, 0x30(a0)
ok:
    vsub.xyz vf24, vf0, vf24
    vwaitq
    vmulq.xyz vf10, vf10, Q
    vmulq.xyz vf11, vf11, Q
    vmulq.xyz vf12, vf12, Q
    vmulax.xyz ACC, vf10, vf24x
    vmadday.xyz ACC, vf11, vf24y
    vmaddz.xyz vf13, vf12, vf24z
    sqc2 vf10, 0x0(a0)
    sqc2 vf11, 0x10(a0)
    sqc2 vf12, 0x20(a0)
    sqc2 vf13, 0x30(a0)
    addi v0, zero, 0x1
done:
    jr ra
    nop
}
