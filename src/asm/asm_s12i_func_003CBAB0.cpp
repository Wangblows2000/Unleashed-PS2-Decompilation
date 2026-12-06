/* ASM FALLBACK: 4 C attempts did not reproduce the original (loop branch layout) */
#include "common.h"
extern "C" void func_00219E90(void);
extern "C" void CVectorSq_Destruct(void);
extern "C" void func_00317400(void);
extern "C" void func_00317410(void);
extern "C" void func_003CAD30(void);
extern "C" void func_003CC0A0(void);
extern "C" void func_003CC130(void);
extern "C" void func_003CC160(void);
extern "C" void func_0042D1F0(void);
extern "C" void func_0042D970(void);
#pragma schedule off
extern "C" asm void func_003CBAB0(void) {
    addiu sp, sp, -0x90
    lui a2, 0x7F
    sd ra, 0x60(sp)
    lui a3, 0x7F
    sq s3, 0x50(sp)
    lui v1, 0x76
    sq s2, 0x40(sp)
    daddu s3, a0, zero
    sq s1, 0x30(sp)
    lui v0, 0x76
    sq s0, 0x20(sp)
    addiu a0, sp, 0x88
    swc1 $f25, 0x14(sp)
    addiu a2, a2, 0x29D8
    swc1 $f24, 0x10(sp)
    addiu a3, a3, 0x29F0
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f0, 0x1D90(v1)
    lw a1, 0x87C(s3)
    lwc1 $f2, 0x1D94(v0)
    lui v1, 0x76
    swc1 $f0, 0x70(sp)
    lui v0, 0x76
    lwc1 $f1, 0x1D98(v1)
    swc1 $f2, 0x74(sp)
    lwc1 $f0, 0x1D9C(v0)
    swc1 $f1, 0x78(sp)
    jal func_00219E90
    swc1 $f0, 0x7C(sp)
    lw a1, 0x87C(s3)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x80
    addiu a2, a2, 0x29D8
    jal func_00219E90
    addiu a3, a3, 0x29F8
    jal func_00317400
    addiu a0, sp, 0x88
    lwc1 $f1, -0x6170(gp)
    addiu a0, sp, 0x80
    jal func_00317410
    sub.s $f24, $f0, $f1
    lwc1 $f1, -0x616C(gp)
    lui v0, 0x4000
    lwc1 $f20, -0x6170(gp)
    addiu a0, sp, 0x80
    mtc1 v0, $f21
    jal func_00317400
    sub.s $f23, $f0, $f1
    sub.s $f1, $f0, $f24
    lbu v0, -0x4A60(gp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    beqz v0, L003CBBA4
    madd.s $f22, $f21, $f20
    add.s $f24, $f24, $f22
    neg.s $f22, $f22
L003CBBA4:
    jal func_003CC0A0
    daddu a0, s3, zero
    lwc1 $f20, 0x12C8(s3)
    jal func_003CC160
    daddu a0, s3, zero
    bnel v0, zero, L003CBBC8
    daddu a0, s3, zero
    lwc1 $f20, 0x12C4(s3)
    daddu a0, s3, zero
L003CBBC8:
    jal func_003CC130
    nop
    beql v0, zero, L003CBC0C
    lui v0, 0x4F00
    lbu v0, -0x4A5C(gp)
    beqz v0, L003CBC08
    nop
    lwc1 $f1, 0x12C0(s3)
    lui v0, 0x4040
    mtc1 v0, $f0
    nop
    add.s $f20, $f20, $f1
    c.le.s $f20, $f0
    bc1t L003CBC08
    nop
    mov.s $f20, $f0
L003CBC08:
    lui v0, 0x4F00
L003CBC0C:
    addiu s1, zero, 0x80
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f20
    bc1t L003CBC34
    addiu s2, zero, -0x1
    cvt.w.s $f0, $f20
    mfc1 a0, $f0
    b L003CBC50
    addiu s0, a0, 0x1
L003CBC34:
    sub.s $f0, $f20, $f0
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
    addiu s0, a0, 0x1
L003CBC50:
    bltzl a0, L003CBC64
    srl v1, a0, 1
    mtc1 a0, $f0
    b L003CBC7C
    cvt.s.w $f0, $f0
L003CBC64:
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L003CBC7C:
    jal func_0042D1F0
    sub.s $f21, $f20, $f0
    jal func_0042D970
    daddu a0, v0, zero
    beql v0, zero, L003CBCEC
    lui v0, 0x3F80
    lwc1 $f1, -0x4A58(gp)
    lui v1, 0x4300
    mtc1 v1, $f2
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f2, $f1
    c.le.s $f0, $f1
    bc1tl L003CBCCC
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 s1, $f0
    b L003CBCE4
    addiu v0, zero, -0x100
L003CBCCC:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 s1, $f0
    nop
    or s1, s1, v0
    addiu v0, zero, -0x100
L003CBCE4:
    or s2, s1, v0
    lui v0, 0x3F80
L003CBCEC:
    daddu a2, s1, zero
    mtc1 v0, $f18
    daddu a0, s3, zero
    mtc1 zero, $f16
    addiu a1, s3, 0x1090
    lwc1 $f15, -0x6168(gp)
    mov.s $f12, $f24
    mov.s $f13, $f23
    mov.s $f14, $f22
    mov.s $f17, $f16
    jal func_003CAD30
    mov.s $f19, $f18
    mul.s $f25, $f22, $f21
    daddu s1, zero, zero
    b L003CBDB4
    mov.s $f20, $f22
L003CBD2C:
    bnel s1, v0, L003CBD3C
    sll v0, s1, 2
    mov.s $f20, $f25
    sll v0, s1, 2
L003CBD3C:
    addu v0, v0, sp
    lw v0, 0x70(v0)
    bltz v0, L003CBD58
    lwc1 $f19, -0x6164(gp)
    mtc1 v0, $f0
    b L003CBD74
    cvt.s.w $f0, $f0
L003CBD58:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L003CBD74:
    beqz s1, L003CBD84
    mul.s $f17, $f19, $f0
    b L003CBDB4
    addiu s1, s1, 0x1
L003CBD84:
    lwc1 $f15, -0x6168(gp)
    lui v0, 0x3F80
    mtc1 zero, $f16
    daddu a0, s3, zero
    mtc1 v0, $f18
    addiu a1, s3, 0x1130
    mov.s $f12, $f24
    daddu a2, s2, zero
    mov.s $f13, $f23
    jal func_003CAD30
    mov.s $f14, $f20
    addiu s1, s1, 0x1
L003CBDB4:
    sltu v0, s1, s0
    bnel v0, zero, L003CBD2C
    addiu v0, s0, -0x1
    lbu v0, -0x4A54(gp)
    beql v0, zero, L003CBDEC
    daddu a0, s3, zero
    addiu a0, sp, 0x80
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x88
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    b L003CBEBC
    ld ra, 0x60(sp)
L003CBDEC:
    jal func_003CC130
    nop
    beql v0, zero, L003CBEA4
    addiu a0, sp, 0x80
    lw v0, 0x7C(sp)
    bltz v0, L003CBE14
    lwc1 $f19, -0x6164(gp)
    mtc1 v0, $f0
    b L003CBE30
    cvt.s.w $f0, $f0
L003CBE14:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L003CBE30:
    mul.s $f17, $f19, $f0
    lui v0, 0x3F80
    lwc1 $f1, 0x12C0(s3)
    mtc1 v0, $f18
    add.s $f0, $f21, $f1
    c.le.s $f0, $f18
    bc1tl L003CBE80
    mul.s $f14, $f22, $f1
    sub.s $f0, $f18, $f21
    daddu a0, s3, zero
    addiu a1, s3, 0x1220
    addiu a2, zero, 0xFF
    mul.s $f14, $f22, $f0
    add.s $f12, $f24, $f20
    lwc1 $f15, -0x6168(gp)
    mtc1 zero, $f16
    jal func_003CAD30
    mov.s $f13, $f23
    b L003CBEA0
    nop
L003CBE80:
    daddu a0, s3, zero
    addiu a1, s3, 0x1220
    addiu a2, zero, 0xFF
    add.s $f12, $f24, $f20
    lwc1 $f15, -0x6168(gp)
    mtc1 zero, $f16
    jal func_003CAD30
    mov.s $f13, $f23
L003CBEA0:
    addiu a0, sp, 0x80
L003CBEA4:
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x88
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x60(sp)
L003CBEBC:
    lwc1 $f25, 0x14(sp)
    lq s3, 0x50(sp)
    lwc1 $f24, 0x10(sp)
    lq s2, 0x40(sp)
    lwc1 $f23, 0xC(sp)
    lq s1, 0x30(sp)
    lwc1 $f22, 0x8(sp)
    lq s0, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

