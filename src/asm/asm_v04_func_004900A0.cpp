/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0016F6D0(void);
extern "C" void func_001EC4E0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9C80(void);
extern "C" void func_001F9E20(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA500(void);
extern "C" void func_0048FB20(void);
extern "C" void func_00490520(void);
#pragma schedule off
extern "C" asm void func_004900A0(void) {
    addiu sp, sp, -0x210
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    sw zero, 0x24(a0)
    lw v1, 0x20(a0)
    bnez v1, L00490368
    mov.s $f20, $f12
    lwc1 $f0, 0x74(s4)
    mtc1 zero, $f2
    nop
    c.le.s $f0, $f2
    bc1tl L00490110
    lw a0, 0x2C(s4)
    jal func_001EC4E0
    nop
    lwc1 $f1, 0x74(s4)
    sub.s $f0, $f1, $f0
    b L00490368
    swc1 $f0, 0x74(s4)
L00490110:
    lwc1 $f1, 0x78(s4)
    lw v0, 0x18(s4)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 3
    addu s1, v0, v1
    lwc1 $f0, 0x0(s1)
    c.lt.s $f1, $f0
    bc1tl L00490348
    lwc1 $f1, 0x8(s1)
    lwc1 $f0, 0x70(s4)
    lw s6, 0x14(s1)
    lwc1 $f1, 0x4(s1)
    daddu s3, zero, zero
    adda.s $f2, $f0
    div.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    cvt.s.w $f0, $f0
    andi v1, v0, 0x1
    bgez v0, L00490174
    msub.s $f21, $f1, $f0
    beql v1, zero, L00490178
    addiu v0, zero, 0x1
    addiu v1, v1, -0x2
L00490174:
    addiu v0, zero, 0x1
L00490178:
    bnel v1, v0, L00490188
    lui v0, 0x4000
    sub.s $f21, $f1, $f21
    lui v0, 0x4000
L00490188:
    daddu s2, zero, zero
    mtc1 v0, $f0
    nop
    div.s $f0, $f1, $f0
    nop
    nop
    b L00490310
    sub.s $f21, $f21, $f0
L004901A8:
    sll s0, s2, 2
    mtc1 zero, $f0
    addu v0, v0, s0
    lw v0, 0x0(v0)
    lwc1 $f1, 0x280(v0)
    c.le.s $f1, $f0
    bc1f L004901CC
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L004901CC:
    andi v0, v1, 0xFF
    bnel v0, zero, L00490310
    addiu s2, s2, 0x1
    lw a3, 0x2C(s4)
    lui a1, 0x7C
    lw v0, 0x18(s4)
    sll v1, s3, 3
    addiu a0, sp, 0x1D0
    addiu a1, a1, 0x2DE0
    sll a2, a3, 1
    addu a2, a2, a3
    sll a2, a2, 3
    addu v0, v0, a2
    lw v0, 0x10(v0)
    jal func_001FA490
    addu s5, v0, v1
    lwc1 $f1, 0x4(s5)
    lwc1 $f0, -0x7ACC(gp)
    add.s $f1, $f1, $f21
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x1D0
    addiu a0, sp, 0x1B0
    jal func_001F9C80
    addiu a1, sp, 0x1D0
    addiu a0, sp, 0x1A0
    jal func_001F93C0
    addiu a1, sp, 0x1B0
    lwc1 $f12, 0x0(s5)
    addiu a0, sp, 0x1C0
    jal func_0016F6D0
    addiu a1, sp, 0x1A0
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
    sw v0, 0x1BC(sp)
    lw v0, 0x10(s4)
    addu v0, v0, s0
    lw v0, 0x0(v0)
    jal func_001FA490
    addiu a1, v0, 0x1E0
    addiu a0, sp, 0x120
    jal func_001F9E20
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x160
    addiu a1, sp, 0x120
    jal func_001FA500
    addiu a2, s4, 0x30
    addiu a0, sp, 0x1D0
    jal func_001FA490
    addiu a1, sp, 0x160
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1C0
    jal func_001F9760
    sw v0, 0x9C(sp)
    addiu a0, sp, 0xA0
    jal func_001FA490
    addiu a1, sp, 0x1D0
    lw v0, 0x10(s4)
    lwc1 $f12, 0xC(s1)
    addiu a1, sp, 0xA0
    addiu a2, sp, 0x90
    addu v0, v0, s0
    lw a0, 0x0(v0)
    jal func_0048FB20
    daddu a3, zero, zero
    lui v1, 0x85
    addiu s3, s3, 0x1
    addiu v1, v1, -0x5D40
    slt v0, s3, s6
    bnez v0, L00490308
    sw v1, 0x9C(sp)
    b L00490320
    sw v1, 0x1CC(sp)
L00490308:
    sw v1, 0x1CC(sp)
    addiu s2, s2, 0x1
L00490310:
    lw v0, 0x14(s4)
    sltu v0, s2, v0
    bnel v0, zero, L004901A8
    lw v0, 0x10(s4)
L00490320:
    lwc1 $f1, 0x78(s4)
    addiu v0, zero, 0x1
    lwc1 $f0, 0x0(s1)
    sub.s $f0, $f1, $f0
    swc1 $f0, 0x78(s4)
    sw v0, 0x24(s4)
    lw a1, 0x80(s4)
    jal func_00490520
    daddu a0, s4, zero
    lwc1 $f1, 0x8(s1)
L00490348:
    lwc1 $f0, 0x70(s4)
    mov.s $f12, $f20
    add.s $f0, $f0, $f1
    jal func_001EC4E0
    swc1 $f0, 0x70(s4)
    lwc1 $f1, 0x78(s4)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x78(s4)
L00490368:
    ld ra, 0x80(sp)
    lwc1 $f21, 0x4(sp)
    lq s6, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x210
}
#pragma schedule on

