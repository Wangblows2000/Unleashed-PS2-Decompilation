/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000ED2F0(void);
extern "C" void func_0010BD30(void);
extern "C" void func_001EF220(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA620(void);
extern "C" void func_002495B0(void);
extern "C" void func_00249620(void);
extern "C" void func_0024BE20(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C2F0(void);
extern "C" void func_0024C300(void);
extern "C" void func_0024C400(void);
extern "C" void func_00253AC0(void);
extern "C" void func_00253D50(void);
extern "C" void func_002600C0(void);
extern "C" void func_00260100(void);
extern "C" void func_002676B0(void);
extern "C" void func_00272480(void);
extern "C" void func_002745C0(void);
extern "C" void Message_MsgForReadyEvilAction_MakeSharedPtr(void);
extern "C" void func_003EB6D0(void);
extern "C" void func_003EC830(void);
extern "C" void func_003EC8E0(void);
extern "C" void func_003ECB00(void);
extern "C" void func_003ED6F0(void);
extern "C" void func_003ED860(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_00271C00(void) {
    addiu sp, sp, -0x110
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, zero, zero
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, zero, zero
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    sb zero, 0x399(a1)
    lw v1, 0x8(a0)
    bnez v1, L00271C90
    daddu s1, zero, zero
    addiu v0, v1, 0x1
    daddu a0, s3, zero
    sw v0, 0x8(s4)
    addiu a1, zero, 0x2
    jal func_0024BF30
    daddu a2, zero, zero
    sw zero, 0x24(s4)
    addiu a0, s4, 0x7E0
    sb zero, 0x39A(s3)
    addiu s2, zero, 0x1
    jal func_003ECB00
    sw zero, 0x580(s3)
    lb v0, 0x39C(s3)
    bgtz v0, L00271C88
    sw v0, 0x1C(s4)
    daddu v0, s2, zero
    sw v0, 0x1C(s4)
L00271C88:
    b L002721E4
    addiu s1, zero, 0x1
L00271C90:
    addiu a2, zero, 0x1
    bnel v1, a2, L00271CAC
    addiu a0, zero, 0x2
    daddu s2, a2, zero
    daddu s1, a2, zero
    b L002721E4
    daddu s5, a2, zero
L00271CAC:
    bnel v1, a0, L00271D00
    addiu v0, zero, 0x3
    sb zero, 0x738(s4)
    addiu v1, zero, 0x3
    sw zero, 0x73C(s4)
    sw v1, 0x8(s4)
    lw v0, 0x734(s4)
    beq v0, v1, L00271CE8
    addiu a1, zero, 0x2A
    beql v0, a0, L00271CEC
    addiu a1, zero, 0x29
    beql v0, a2, L00271CEC
    addiu a1, zero, 0x96
    b L00271CF0
    daddu a0, s3, zero
L00271CE8:
    addiu a1, zero, 0x9D
L00271CEC:
    daddu a0, s3, zero
L00271CF0:
    jal func_0024BF30
    daddu a2, zero, zero
    b L002721E4
    addiu s1, zero, 0x2
L00271D00:
    bnel v1, v0, L00271E7C
    addiu v0, zero, 0xA
    jal func_0024C300
    daddu a0, s3, zero
    beql v0, zero, L002721E4
    addiu s1, zero, 0x2
    lw v1, 0x734(s4)
    addiu v0, zero, 0x1
    beql v1, v0, L00271D68
    daddu a0, s3, zero
    addiu v0, zero, 0x2
    beql v1, v0, L00271D50
    daddu a0, s3, zero
    addiu v0, zero, 0x3
    beql v1, v0, L00271D48
    addiu v0, zero, 0x14
    b L00271D80
    addiu v0, zero, 0xA
L00271D48:
    b L00271D84
    sw v0, 0x8(s4)
L00271D50:
    addiu a1, zero, 0x2C
    jal func_0024BF30
    daddu a2, zero, zero
    addiu v0, zero, 0xA
    b L00271D84
    sw v0, 0x8(s4)
L00271D68:
    addiu a1, zero, 0x99
    jal func_0024BF30
    daddu a2, zero, zero
    addiu v0, zero, 0xA
    b L00271D84
    sw v0, 0x8(s4)
L00271D80:
    sw v0, 0x8(s4)
L00271D84:
    jal Message_MsgForReadyEvilAction_MakeSharedPtr
    addiu a0, sp, 0x108
    lw v1, 0x108(sp)
    lw v0, 0x10C(sp)
    sw v1, 0x100(sp)
    beqz v0, L00271DB0
    sw v0, 0x104(sp)
    lw v1, 0x104(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00271DB0:
    lw a3, 0x730(s4)
    lui a1, 0x7D
    mtc1 zero, $f12
    addiu a0, s3, 0x20
    addiu a1, a1, -0x57D0
    addiu a2, zero, 0x18FD
    jal func_0010BD30
    addiu t0, sp, 0x100
    lw s0, 0x104(sp)
    beql s0, zero, L00271E20
    lw s0, 0x10C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00271E1C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00271E1C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00271E1C:
    lw s0, 0x10C(sp)
L00271E20:
    beql s0, zero, L00271E6C
    addiu v0, zero, 0x1
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00271E68
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00271E68
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00271E68:
    addiu v0, zero, 0x1
L00271E6C:
    sb v0, 0x738(s4)
    addiu s1, zero, 0x2
    b L002721E4
    nop
L00271E7C:
    bnel v1, v0, L00272020
    addiu v0, zero, 0x14
    jal func_0024C400
    daddu a0, s3, zero
    addiu v1, zero, 0x2C
    bnel v0, v1, L00271F14
    daddu a0, s3, zero
    lwc1 $f1, 0x73C(s4)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L00271EC8
    addiu a0, s3, 0x860
    daddu a0, s3, zero
    addiu a1, zero, 0x2A
    jal func_0024BF30
    daddu a2, zero, zero
    b L00271FA8
    lbu v0, 0x738(s4)
L00271EC8:
    jal func_002600C0
    nop
    mov.s $f20, $f0
    jal func_00260100
    addiu a0, s3, 0x860
    sub.s $f1, $f0, $f20
    lui v0, 0x3F00
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L00271F04
    daddu a0, s3, zero
    addiu v0, zero, 0x1
    sb v0, 0x399(s3)
    daddu a0, s3, zero
L00271F04:
    jal func_0024C2F0
    nop
    b L00271FA4
    sb v0, 0x39A(s3)
L00271F14:
    jal func_0024C400
    nop
    addiu v1, zero, 0x99
    bnel v0, v1, L00271FA0
    addiu v0, zero, 0x1
    lwc1 $f1, 0x73C(s4)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L00271F5C
    addiu a0, s3, 0x860
    swc1 $f0, 0x24(s4)
    daddu a0, s3, zero
    addiu a1, zero, 0x97
    jal func_0024BF30
    daddu a2, zero, zero
    b L00271FA4
    nop
L00271F5C:
    jal func_002600C0
    nop
    mov.s $f20, $f0
    jal func_00260100
    addiu a0, s3, 0x860
    sub.s $f1, $f0, $f20
    lwc1 $f0, -0x7C9C(gp)
    c.lt.s $f1, $f0
    bc1fl L00271F90
    daddu a0, s3, zero
    addiu v0, zero, 0x1
    sb v0, 0x399(s3)
    daddu a0, s3, zero
L00271F90:
    jal func_0024C2F0
    nop
    b L00271FA4
    sb v0, 0x39A(s3)
L00271FA0:
    sb v0, 0x38C(s3)
L00271FA4:
    lbu v0, 0x738(s4)
L00271FA8:
    bnel v0, zero, L00272000
    lw a0, 0x734(s4)
    lbu v0, 0x739(s4)
    beql v0, zero, L00271FE0
    addiu v0, zero, 0x64
    lw v1, 0x734(s4)
    addiu v0, zero, 0x2
    beql v1, v0, L00271FD4
    addiu a1, zero, 0x2B
    addiu v0, zero, 0x1
    addiu a1, zero, 0x98
L00271FD4:
    addiu v0, zero, 0x64
    b L00271FE8
    sw v0, 0x8(s4)
L00271FE0:
    daddu a1, zero, zero
    sw v0, 0x8(s4)
L00271FE8:
    daddu a0, s3, zero
    daddu a2, zero, zero
    jal func_0024BF30
    sw zero, 0x24(s4)
    b L002721E4
    sb zero, 0x38C(s3)
L00272000:
    addiu v1, zero, 0x2
    beql a0, v1, L002721E4
    addiu s1, zero, 0x7
    addiu v0, zero, 0x1
    beql a0, v0, L002721E4
    daddu s1, v1, zero
    b L002721E4
    nop
L00272020:
    bnel v1, v0, L00272168
    addiu v0, zero, 0x64
    lbu v0, 0x7B8(s4)
    bnel v0, zero, L0027203C
    lbu v0, 0x738(s4)
    b L00272150
    addiu s0, zero, 0x9E
L0027203C:
    bnel v0, zero, L00272058
    lw v0, 0x7B0(s4)
    addiu v0, zero, 0x64
    addiu s0, zero, 0x9F
    sw v0, 0x8(s4)
    b L00272150
    sw zero, 0x24(s4)
L00272058:
    bnez v0, L00272068
    nop
    b L0027209C
    addiu s0, zero, 0x9E
L00272068:
    bnel v0, a2, L00272070
    daddu a2, zero, zero
L00272070:
    lwc1 $f1, 0x7B4(s4)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L00272090
    addiu v0, zero, 0x1
    xori a2, a2, 0x1
    addiu v0, zero, 0x1
L00272090:
    bnel a2, v0, L0027209C
    addiu s0, zero, 0xA1
    addiu s0, zero, 0xA0
L0027209C:
    addiu a0, s3, 0x1E00
    addiu a1, zero, 0x27
    jal func_00253AC0
    addiu a2, s4, 0x7C0
    addiu a0, sp, 0xF0
    addiu a1, s4, 0x7C0
    jal func_000ED2F0
    addiu a2, s4, 0x7D0
    addiu a0, sp, 0xE0
    addiu a1, sp, 0xF0
    jal func_001F93C0
    sw zero, 0xF4(sp)
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xE0
    sw v0, 0x9C(sp)
    addiu a2, sp, 0x90
    lui v0, 0x3F80
    sw zero, 0x90(sp)
    sw v0, 0x94(sp)
    jal func_001F9310
    sw zero, 0x98(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_00272480
    sw v0, 0x9C(sp)
    bnel v0, zero, L00272124
    addiu a0, s3, 0x1E00
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, sp, 0xD0
    addiu a0, s3, 0x1E00
L00272124:
    jal func_00253D50
    addiu a1, sp, 0xD0
    addiu a0, s4, 0x750
    jal func_001FA490
    addiu a1, s3, 0x80
    lui v0, 0x85
    addiu s1, zero, 0x5
    addiu v0, v0, -0x5D40
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
L00272150:
    daddu a1, s0, zero
    daddu a0, s3, zero
    jal func_0024BF30
    daddu a2, zero, zero
    b L002721E4
    nop
L00272168:
    bne v1, v0, L002721E4
    nop
    lwc1 $f1, 0x3E0(s3)
    daddu a0, s3, zero
    lwc1 $f0, 0x24(s4)
    add.s $f0, $f0, $f1
    jal func_0024C300
    swc1 $f0, 0x24(s4)
    bnel v0, zero, L002721C0
    addiu a0, s4, 0x7B0
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_002495B0
    daddu a0, s3, zero
    bnez v0, L002721BC
    nop
    lwc1 $f1, 0x24(s4)
    lwc1 $f0, -0x7DE0(gp)
    c.le.s $f1, $f0
    bc1t L002721E4
    nop
L002721BC:
    addiu a0, s4, 0x7B0
L002721C0:
    jal func_003EC830
    nop
    daddu a2, s3, zero
    daddu a0, s4, zero
    daddu a1, zero, zero
    jal func_002676B0
    sw zero, 0x730(s4)
    b L00272454
    ld ra, 0x70(sp)
L002721E4:
    lw v1, 0x734(s4)
    addiu v0, zero, 0x3
    bnel v1, v0, L00272210
    lwc1 $f12, -0x7C48(gp)
    lwc1 $f12, 0x3E0(s3)
    lw a3, 0x2C(s4)
    addiu a0, s4, 0x7E0
    daddu a1, s3, zero
    jal func_003EC8E0
    addiu a2, s4, 0x7D0
    lwc1 $f12, -0x7BF8(gp)
L00272210:
    jal func_002745C0
    daddu a0, s4, zero
    jal func_00249620
    daddu a0, s3, zero
    beqz s1, L00272234
    nop
    daddu a1, s1, zero
    jal func_003EB6D0
    addiu a0, s3, 0x2820
L00272234:
    beqz s5, L00272268
    nop
    lwc1 $f12, 0x3E0(s3)
    jal func_003ED6F0
    addiu a0, s3, 0x34B0
    beqz v0, L00272268
    nop
    daddu a0, s4, zero
    daddu a2, s3, zero
    jal func_002676B0
    daddu a1, zero, zero
    b L00272450
    nop
L00272268:
    beql s2, zero, L002723CC
    sw zero, 0x140(s4)
    addiu a0, sp, 0x80
    jal func_001F9D00
    addiu a1, s4, 0x750
    jal func_001EF220
    daddu a0, s3, zero
    daddu a2, v0, zero
    addiu a0, sp, 0xC0
    jal func_000ED2F0
    addiu a1, sp, 0x80
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    sw zero, 0xC4(sp)
    jal func_001F93A0
    sw v0, 0x8C(sp)
    lwc1 $f1, 0x3E0(s3)
    lui v0, 0x4000
    mtc1 v0, $f3
    nop
    mul.s $f1, $f3, $f1
    c.le.s $f0, $f1
    bc1fl L002722FC
    lwc1 $f2, 0xC0(sp)
    sw zero, 0x140(s4)
    daddu a0, s3, zero
    addiu a1, s4, 0x750
    jal func_0024BE20
    sw zero, 0x148(s4)
    lw a0, 0x8(s4)
    addiu v1, zero, 0x1
    bne a0, v1, L002723BC
    nop
    addiu v1, zero, 0x2
    b L002723BC
    sw v1, 0x8(s4)
L002722FC:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lui a2, 0x88
    lwc1 $f1, 0xC8(sp)
    sw v0, 0xBC(sp)
    div.s $f2, $f2, $f0
    addiu a0, sp, 0xA0
    addiu a1, s4, 0x750
    addiu a2, a2, 0xF30
    sw zero, 0xB4(sp)
    div.s $f0, $f1, $f0
    mul.s $f1, $f3, $f2
    swc1 $f0, 0xB8(sp)
    mul.s $f0, $f3, $f0
    swc1 $f1, 0x140(s4)
    swc1 $f2, 0xB0(sp)
    jal func_001FA620
    swc1 $f0, 0x148(s4)
    lwc1 $f0, 0xA8(sp)
    lwc1 $f13, 0xA0(sp)
    jal func_0067B4B8
    neg.s $f12, $f0
    lwc1 $f1, -0x7C50(gp)
    lw v1, 0x3CC(s3)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    addiu a0, a0, 0x4000
    subu v1, a0, v1
    andi a0, v1, 0xFFFF
    andi v1, a0, 0x8000
    beql v1, zero, L00272390
    sra a1, a0, 2
    addiu v1, a0, -0x8000
    addiu a0, v1, -0x8000
    sra a1, a0, 2
L00272390:
    bgezl a0, L002723A4
    lw a0, 0x3CC(s3)
    addiu v1, a0, 0x3
    sra a1, v1, 2
    lw a0, 0x3CC(s3)
L002723A4:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xBC(sp)
    addu a0, a0, a1
    sw a0, 0x3CC(s3)
    sw v1, 0xAC(sp)
L002723BC:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L00272450
    sw v1, 0xCC(sp)
L002723CC:
    daddu a0, s3, zero
    addiu a1, s4, 0x750
    jal func_0024BE20
    sw zero, 0x148(s4)
    lui v1, 0x88
    addiu a0, zero, 0x54
    lw v1, -0x850(v1)
    bne v1, a0, L00272450
    nop
    lui v1, 0x88
    addiu a0, zero, 0x2
    lw v1, -0x844(v1)
    bne v1, a0, L00272450
    nop
    addiu a0, s3, 0x3500
    jal func_003ED860
    daddu a1, s3, zero
    beqz v0, L00272450
    nop
    jal func_003EC830
    addiu a0, s4, 0x7B0
    daddu a0, s4, zero
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s3, zero
    mtc1 zero, $f12
    jal func_002745C0
    daddu a0, s4, zero
    daddu a0, s3, zero
    daddu a1, zero, zero
    jal func_0024BF30
    addiu a2, zero, 0x1
    sb zero, 0x399(s3)
L00272450:
    ld ra, 0x70(sp)
L00272454:
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

