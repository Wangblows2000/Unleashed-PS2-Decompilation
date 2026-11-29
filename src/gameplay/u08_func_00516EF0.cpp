/* ASM FALLBACK: rsqrt.s with mula/madda accumulation has no C equivalent in MW */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00516EF0(void) {
    lwc1 f1, 0x4(a1)
    lwc1 f3, 0x0(a1)
    lwc1 f0, 0x8(a1)
    mula.s f1, f1
    madda.s f3, f3
    madda.s f0, f0
    lwc1 f0, 0xC(a1)
    mtc1 zero, f2
    madd.s f1, f0, f0
    lui v1, 0x3F80
    mtc1 v1, f0
    nop
    rsqrt.s f4, f0, f1
    nop
    nop
    c.eq.s f2, f1
    bc1fl L_00516F50
    mul.s f0, f3, f4
    sw zero, 0x0(a0)
    daddu v0, zero, zero
    sw zero, 0x4(a0)
    sw zero, 0x8(a0)
    b L_00516F7C
    sw zero, 0xC(a0)
L_00516F50:
    addiu v0, zero, 0x1
    swc1 f0, 0x0(a0)
    lwc1 f0, 0x4(a1)
    mul.s f0, f0, f4
    swc1 f0, 0x4(a0)
    lwc1 f0, 0x8(a1)
    mul.s f0, f0, f4
    swc1 f0, 0x8(a0)
    lwc1 f0, 0xC(a1)
    mul.s f0, f0, f4
    swc1 f0, 0xC(a0)
L_00516F7C:
    jr ra
    nop
}
