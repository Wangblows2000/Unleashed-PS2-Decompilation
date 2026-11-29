/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void func_005189D0(void);
extern "C" void func_00526ED0(void);
extern "C" void func_00526EE0(void);
extern "C" asm void func_00527240(void) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, zero, zero
    lui s1, 0x8A
    sq s0, 0x0(sp)
    addiu s1, s1, -0x32D0
L_00527260:
    mtc1 s2, $f2
    lui v0, 0x43B4
    cvt.s.w $f2, $f2
    lui v1, 0x4080
    addiu a1, sp, 0x44
    mtc1 v0, $f3
    nop
    mul.s $f2, $f3, $f2
    lui v0, 0x4336
    ori v0, v0, 0xB60
    mtc1 v1, $f1
    nop
    div.s $f1, $f2, $f1
    cvt.w.s $f1, $f1
    cvt.s.w $f1, $f1
    mtc1 v0, $f0
    nop
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    jal func_005189D0
    addiu a2, sp, 0x40
    daddu a0, zero, zero
    addiu a1, sp, 0x4C
    jal func_005189D0
    addiu a2, sp, 0x48
    daddu s0, zero, zero
    nop
L_005272D0:
    lui v0, 0x4336
    lwc1 $f1, 0x4C(sp)
    addiu a3, s0, 0x1
    mtc1 zero, $f3
    lui a0, 0x43B4
    lwc1 $f4, 0x48(sp)
    lui v1, 0x41A0
    lwc1 $f2, 0x40(sp)
    ori v0, v0, 0xB60
    adda.s $f3, $f3
    addiu a1, sp, 0x4C
    add.s $f1, $f1, $f3
    madd.s $f2, $f4, $f2
    swc1 $f2, 0x0(s1)
    lwc1 $f0, 0x44(sp)
    adda.s $f3, $f3
    swc1 $f1, 0x4(s1)
    madd.s $f0, $f4, $f0
    swc1 $f0, 0x8(s1)
    mtc1 a3, $f0
    nop
    cvt.s.w $f1, $f0
    mtc1 a0, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v1, $f0
    nop
    div.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    cvt.s.w $f1, $f0
    mtc1 v0, $f0
    nop
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    jal func_005189D0
    addiu a2, sp, 0x48
    lwc1 $f1, 0x4C(sp)
    addiu s0, s0, 0x1
    mtc1 zero, $f3
    slti v0, s0, 0x14
    lwc1 $f4, 0x48(sp)
    lwc1 $f2, 0x40(sp)
    adda.s $f3, $f3
    add.s $f1, $f1, $f3
    madd.s $f2, $f4, $f2
    swc1 $f2, 0xC(s1)
    lwc1 $f0, 0x44(sp)
    adda.s $f3, $f3
    swc1 $f1, 0x10(s1)
    madd.s $f0, $f4, $f0
    swc1 $f0, 0x14(s1)
    bnez v0, L_005272D0
    addiu s1, s1, 0x18
    addiu s2, s2, 0x1
    slti v0, s2, 0x2
    bnez v0, L_00527260
    nop
    addiu a0, zero, 0x7FFF
    addiu a1, sp, 0x44
    jal func_005189D0
    addiu a2, sp, 0x40
    daddu a0, zero, zero
    addiu a1, sp, 0x4C
    jal func_005189D0
    addiu a2, sp, 0x48
    daddu s0, zero, zero
L_005273DC:
    lwc1 $f2, 0x44(sp)
    addiu v0, s0, 0x1
    mtc1 zero, $f4
    lui a0, 0x43B4
    lwc1 $f5, 0x40(sp)
    lui v1, 0x41A0
    lwc1 $f3, 0x48(sp)
    addiu a1, sp, 0x4C
    adda.s $f4, $f4
    add.s $f2, $f2, $f4
    madd.s $f3, $f5, $f3
    swc1 $f3, 0x0(s1)
    mtc1 v0, $f0
    lwc1 $f1, 0x4C(sp)
    lui v0, 0x4336
    adda.s $f4, $f4
    ori v0, v0, 0xB60
    swc1 $f2, 0x4(s1)
    madd.s $f1, $f5, $f1
    swc1 $f1, 0x8(s1)
    cvt.s.w $f1, $f0
    mtc1 a0, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v1, $f0
    nop
    div.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    cvt.s.w $f1, $f0
    mtc1 v0, $f0
    nop
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    jal func_005189D0
    addiu a2, sp, 0x48
    lwc1 $f1, 0x44(sp)
    addiu s0, s0, 0x1
    mtc1 zero, $f3
    slti v0, s0, 0x14
    lwc1 $f4, 0x40(sp)
    lwc1 $f2, 0x48(sp)
    adda.s $f3, $f3
    add.s $f1, $f1, $f3
    madd.s $f2, $f4, $f2
    swc1 $f2, 0xC(s1)
    lwc1 $f0, 0x4C(sp)
    adda.s $f3, $f3
    swc1 $f1, 0x10(s1)
    madd.s $f0, $f4, $f0
    swc1 $f0, 0x14(s1)
    bnez v0, L_005273DC
    addiu s1, s1, 0x18
    lui a0, 0x8A
    addiu a1, zero, 0x17C0
    jal func_00526ED0
    addiu a0, a0, -0x2D30
    lui a2, 0x8A
    sw v0, -0x4158(gp)
    daddu a0, v0, zero
    daddu a1, zero, zero
    addiu a2, a2, -0x32D0
    jal func_00526EE0
    addiu a3, zero, 0x78
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
