/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FA590(void);
extern "C" void func_001FA620(void);
extern "C" void func_004363B0(void);
extern "C" void func_00436400(void);
extern "C" void func_004364D0(void);
extern "C" void func_00436520(void);
extern "C" void func_00436590(void);
extern "C" void CTextureSwap_Construct(void);
extern "C" void func_00509500(void);
extern "C" void func_005096A0(void);
extern "C" void func_00525660(void);
extern "C" void func_005256E0(void);
extern "C" void func_00525710(void);
extern "C" void func_00525760(void);
extern "C" void func_00525A30(void);
extern "C" void func_00525EC0(void);
extern "C" void func_00527EB0(void);
extern "C" void func_00527F50(void);
extern "C" void func_00528130(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067B178(void);
#pragma schedule off
extern "C" asm void func_00406400(void) {
    addiu sp, sp, -0x1E0
    lui v1, 0x81
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a0, 0x20(a0)
    lw v1, 0x5CA0(v1)
    beql a0, v1, L00406AF0
    ld ra, 0x90(sp)
    lbu v0, 0x94(s4)
    beql v0, zero, L00406960
    lw v0, -0x4368(gp)
    sb zero, 0x94(s4)
    b L0040694C
    daddu s3, zero, zero
L0040645C:
    sll v1, s3, 3
    addu v0, v0, s3
    daddu s2, zero, zero
    sll a0, v0, 4
    lui v0, 0x76
    addu fp, s4, a0
    addiu v0, v0, 0x37B0
    addu v0, v0, v1
    sq v0, 0xB0(sp)
L00406480:
    lw v1, 0x1D8(s4)
    addiu v0, zero, 0x1
    bnel v1, v0, L004064E4
    sll v1, s2, 2
    sll v1, s2, 2
    lui v0, 0x76
    addu v1, v1, s2
    addiu v0, v0, 0x3820
    sll s1, v1, 2
    addu a0, v0, s1
    addu v1, fp, s1
    lwc1 $f1, 0x0(a0)
    addiu v0, v1, 0xA0
    lwc1 $f0, 0x4(a0)
    sw v0, 0xC0(sp)
    addiu s7, v1, 0x98
    swc1 $f1, 0x98(v1)
    swc1 $f0, 0x9C(v1)
    lw v0, 0x8(a0)
    sw v0, 0xA0(v1)
    lwc1 $f1, 0xC(a0)
    lwc1 $f0, 0x10(a0)
    swc1 $f1, 0xA4(v1)
    b L00406530
    swc1 $f0, 0xA8(v1)
L004064E4:
    lui v0, 0x76
    addu v1, v1, s2
    addiu v0, v0, 0x37D0
    sll s1, v1, 2
    addu a0, v0, s1
    addu v1, fp, s1
    lwc1 $f1, 0x0(a0)
    addiu v0, v1, 0xA0
    lwc1 $f0, 0x4(a0)
    sw v0, 0xC0(sp)
    addiu s7, v1, 0x98
    swc1 $f1, 0x98(v1)
    swc1 $f0, 0x9C(v1)
    lw v0, 0x8(a0)
    sw v0, 0xA0(v1)
    lwc1 $f1, 0xC(a0)
    lwc1 $f0, 0x10(a0)
    swc1 $f1, 0xA4(v1)
    swc1 $f0, 0xA8(v1)
L00406530:
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x50
    sw v0, 0x19C(sp)
    addiu a2, sp, 0x190
    sw zero, 0x190(sp)
    sw zero, 0x194(sp)
    jal func_001FA590
    sw zero, 0x198(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    sw v0, 0x19C(sp)
    jal func_001F94C0
    sw v0, 0x1BC(sp)
    lw v1, 0x1D8(s4)
    addiu v0, zero, 0x1
    bnel v1, v0, L004065E4
    lui v0, 0x85
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x50
    sw v0, 0x18C(sp)
    addiu a2, sp, 0x180
    lui v0, 0x76
    sw zero, 0x188(sp)
    addiu v0, v0, 0x3820
    addu v0, v0, s1
    lwc1 $f1, 0x0(v0)
    lwc1 $f0, 0x4(v0)
    swc1 $f1, 0x180(sp)
    jal func_001FA620
    swc1 $f0, 0x184(sp)
    addiu a0, sp, 0x160
    addiu a1, sp, 0x1B0
    jal func_000DB420
    addiu a2, sp, 0x170
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x16C(sp)
    sw v0, 0x17C(sp)
    b L00406640
    sw v0, 0x18C(sp)
L004065E4:
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x50
    sw v0, 0x15C(sp)
    addiu a2, sp, 0x150
    lui v0, 0x76
    sw zero, 0x158(sp)
    addiu v0, v0, 0x37D0
    addu v0, v0, s1
    lwc1 $f1, 0x0(v0)
    lwc1 $f0, 0x4(v0)
    swc1 $f1, 0x150(sp)
    jal func_001FA620
    swc1 $f0, 0x154(sp)
    addiu a0, sp, 0x130
    addiu a1, sp, 0x1B0
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
L00406640:
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1AC(sp)
    lw v1, 0x1D8(s4)
    addiu v0, zero, 0x1
    bnel v1, v0, L004066B4
    lui v0, 0x85
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x50
    sw v0, 0x12C(sp)
    addiu a2, sp, 0x120
    sw zero, 0x120(sp)
    sw zero, 0x124(sp)
    jal func_001FA620
    sw zero, 0x128(sp)
    addiu a0, sp, 0x100
    addiu a1, sp, 0x1A0
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    b L00406708
    sw v0, 0x12C(sp)
L004066B4:
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x50
    sw v0, 0xFC(sp)
    addiu a2, sp, 0xF0
    lq v0, 0xB0(sp)
    sw zero, 0xF8(sp)
    lwc1 $f1, 0x0(v0)
    lwc1 $f0, 0x4(v0)
    swc1 $f1, 0xF0(sp)
    jal func_001FA620
    swc1 $f0, 0xF4(sp)
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x1A0
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
L00406708:
    lwc1 $f12, 0x1C0(sp)
    jal func_004364D0
    addiu a0, zero, 0x1
    swc1 $f0, 0x1C0(sp)
    lwc1 $f8, 0x40(s4)
    lwc1 $f5, 0x1B0(sp)
    lwc1 $f2, 0x1A0(sp)
    mul.s $f9, $f0, $f8
    mul.s $f5, $f5, $f8
    mul.s $f2, $f2, $f8
    swc1 $f9, 0x1C0(sp)
    lwc1 $f6, 0x1C4(sp)
    lwc1 $f8, 0x44(s4)
    lwc1 $f4, 0x1B4(sp)
    lwc1 $f1, 0x1A4(sp)
    mul.s $f6, $f6, $f8
    swc1 $f6, 0x1C4(sp)
    lwc1 $f6, 0x48(s4)
    mul.s $f4, $f4, $f8
    mul.s $f1, $f1, $f8
    lwc1 $f0, 0x1A8(sp)
    lwc1 $f7, 0x1C8(sp)
    swc1 $f4, 0x1B4(sp)
    mul.s $f0, $f0, $f6
    mul.s $f4, $f7, $f6
    lwc1 $f3, 0x1B8(sp)
    swc1 $f1, 0x1A4(sp)
    swc1 $f5, 0x1B0(sp)
    mul.s $f1, $f3, $f6
    swc1 $f2, 0x1A0(sp)
    swc1 $f4, 0x1C8(sp)
    swc1 $f1, 0x1B8(sp)
    swc1 $f0, 0x1A8(sp)
    lbu v0, 0x24(s4)
    bnel v0, zero, L004067D8
    lwc1 $f0, 0x30(s4)
    lwc1 $f0, 0x30(s4)
    addu s0, fp, s1
    addiu s5, s0, 0x9C
    add.s $f0, $f0, $f9
    add.s $f0, $f5, $f0
    add.s $f0, $f2, $f0
    swc1 $f0, 0x0(s7)
    lwc1 $f3, 0x34(s4)
    lwc1 $f2, 0x1C4(sp)
    lwc1 $f1, 0x1B4(sp)
    lwc1 $f0, 0x1A4(sp)
    add.s $f2, $f3, $f2
    add.s $f1, $f1, $f2
    add.s $f0, $f0, $f1
    b L00406810
    swc1 $f0, 0x9C(s0)
L004067D8:
    addu s0, fp, s1
    addiu s5, s0, 0x9C
    sub.s $f0, $f0, $f9
    sub.s $f0, $f0, $f5
    sub.s $f0, $f0, $f2
    swc1 $f0, 0x0(s7)
    lwc1 $f3, 0x34(s4)
    lwc1 $f2, 0x1C4(sp)
    lwc1 $f1, 0x1B4(sp)
    lwc1 $f0, 0x1A4(sp)
    add.s $f2, $f3, $f2
    add.s $f1, $f1, $f2
    add.s $f0, $f0, $f1
    swc1 $f0, 0x9C(s0)
L00406810:
    lwc1 $f12, 0x98(s0)
    addiu a0, zero, 0x1
    jal func_00436520
    addiu s6, s0, 0x98
    swc1 $f0, 0x0(s6)
    addiu v0, s0, 0x9C
    lwc1 $f12, 0x9C(s0)
    sq v0, 0xA0(sp)
    jal func_00436590
    addiu a0, zero, 0x1
    lq v0, 0xA0(sp)
    swc1 $f0, 0x0(v0)
    lwc1 $f12, 0x0(s6)
    jal func_004363B0
    addiu a0, zero, -0x1
    lq v0, 0xA0(sp)
    swc1 $f0, 0x0(s6)
    lwc1 $f12, 0x0(v0)
    jal func_00436400
    addiu a0, zero, -0x1
    lq v0, 0xA0(sp)
    swc1 $f0, 0x0(v0)
    lwc1 $f12, 0x0(s6)
    jal func_0067B178
    addiu a0, sp, 0x1DC
    lui v0, 0x3F00
    mtc1 v0, $f1
    lwc1 $f2, 0x0(s6)
    c.le.s $f1, $f0
    sub.s $f0, $f2, $f0
    bc1f L004068A8
    swc1 $f0, 0x0(s6)
    lwc1 $f1, 0x0(s7)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    add.s $f0, $f1, $f0
    swc1 $f0, 0x0(s7)
L004068A8:
    lwc1 $f12, 0x0(s5)
    jal func_0067B178
    addiu a0, sp, 0x1D8
    lui v0, 0x3F00
    mtc1 v0, $f1
    lwc1 $f2, 0x0(s5)
    c.le.s $f1, $f0
    sub.s $f0, $f2, $f0
    bc1f L004068E8
    swc1 $f0, 0x0(s5)
    lwc1 $f1, 0x0(s5)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    add.s $f0, $f1, $f0
    swc1 $f0, 0x0(s5)
L004068E8:
    lwc1 $f0, 0x90(s4)
    lui a0, 0x437F
    mtc1 a0, $f1
    lui v0, 0x76
    addiu v0, v0, 0x37D0
    lui a0, 0x85
    mul.s $f0, $f1, $f0
    addu v1, v0, s1
    lw v1, 0x8(v1)
    addiu v0, zero, -0x100
    addiu s2, s2, 0x1
    addiu a0, a0, -0x5D40
    and v0, v1, v0
    cvt.w.s $f0, $f0
    slti v1, s2, 0x4
    mfc1 a1, $f0
    nop
    or a1, a1, v0
    lw v0, 0xC0(sp)
    sw a1, 0x0(v0)
    sw a0, 0x1AC(sp)
    sw a0, 0x1BC(sp)
    bnez v1, L00406480
    sw a0, 0x1CC(sp)
    addiu s3, s3, 0x1
L0040694C:
    lw v0, 0x1D8(s4)
    slt v0, s3, v0
    bnel v0, zero, L0040645C
    sll v0, s3, 2
    lw v0, -0x4368(gp)
L00406960:
    bnel v0, zero, L004069B4
    lw a0, -0x4368(gp)
    lb v0, -0x5310(gp)
    bnez v0, L004069A4
    nop
    lui a0, 0x87
    jal CTextureSwap_Construct
    addiu a0, a0, 0x7240
    lui a0, 0x87
    lui a1, 0x51
    lui a2, 0x89
    addiu a0, a0, 0x7240
    addiu a1, a1, -0x6E40
    jal func_00539F80
    addiu a2, a2, 0x1FD0
    addiu v0, zero, 0x1
    sb v0, -0x5310(gp)
L004069A4:
    lui v0, 0x87
    addiu v0, v0, 0x7240
    sw v0, -0x4368(gp)
    lw a0, -0x4368(gp)
L004069B4:
    jal func_005096A0
    addiu a1, s4, 0x20
    daddu s2, v0, zero
    b L00406ADC
    daddu s1, zero, zero
L004069C8:
    addu v1, s4, v1
    addiu s0, v1, 0x10
    lw v1, 0x10(v1)
    bltzl v1, L00406ADC
    addiu s1, s1, 0x1
    jal func_00528130
    addiu a0, zero, 0x1
    jal func_00527EB0
    daddu a0, zero, zero
    addiu a0, zero, 0x1
    addiu a1, zero, 0x6
    daddu a2, zero, zero
    jal func_00527F50
    daddu a3, zero, zero
    lw v0, -0x4368(gp)
    bnel v0, zero, L00406A58
    lw a2, 0x0(s0)
    lb v0, -0x5310(gp)
    bnez v0, L00406A48
    nop
    lui a0, 0x87
    jal CTextureSwap_Construct
    addiu a0, a0, 0x7240
    lui a0, 0x87
    lui a1, 0x51
    lui a2, 0x89
    addiu a0, a0, 0x7240
    addiu a1, a1, -0x6E40
    jal func_00539F80
    addiu a2, a2, 0x1FD0
    addiu v0, zero, 0x1
    sb v0, -0x5310(gp)
L00406A48:
    lui v0, 0x87
    addiu v0, v0, 0x7240
    sw v0, -0x4368(gp)
    lw a2, 0x0(s0)
L00406A58:
    lw a0, -0x4368(gp)
    jal func_00509500
    addiu a1, s4, 0x20
    jal func_00525660
    addiu a0, zero, 0x1
    lw a1, 0x0(s0)
    jal func_005256E0
    daddu a0, s2, zero
    addiu a2, zero, 0x1
    daddu a0, zero, zero
    daddu a1, zero, zero
    jal func_00525710
    daddu a3, a2, zero
    addiu a0, zero, 0x2
    jal func_00525760
    addiu a1, zero, 0x1
    sll v1, s1, 2
    lui v0, 0xBF80
    addu v1, v1, s1
    addiu a0, zero, 0x1
    sll v1, v1, 4
    addiu a2, zero, 0x4
    addu v1, s4, v1
    mtc1 v0, $f12
    jal func_00525A30
    addiu a1, v1, 0x98
    jal func_00525EC0
    nop
    jal func_00528130
    addiu a0, zero, 0x2
    jal func_00527EB0
    addiu a0, zero, 0x1
    addiu s1, s1, 0x1
L00406ADC:
    lw v1, 0x1D8(s4)
    slt v1, s1, v1
    bnel v1, zero, L004069C8
    sll v1, s1, 2
    ld ra, 0x90(sp)
L00406AF0:
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1E0
}
#pragma schedule on

