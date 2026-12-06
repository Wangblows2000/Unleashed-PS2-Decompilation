/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001F94F0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_00286520(void);
extern "C" void func_00287DA0(void);
extern "C" void func_002B88E0(void);
extern "C" void CVectorSq_Destruct(void);
extern "C" void CVectorSq_Construct3(void);
extern "C" void func_00317400(void);
extern "C" void func_00317410(void);
extern "C" void func_00317830(void);
extern "C" void func_0031B620(void);
extern "C" void func_00420FA0(void);
extern "C" void func_00422210(void);
extern "C" void func_00422220(void);
extern "C" void func_00422310(void);
extern "C" void func_0053A030(void);
extern "C" void func_0053A0B0(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_00421110(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x70(sp)
    sq s4, 0x60(sp)
    sq s3, 0x50(sp)
    daddu s4, a0, zero
    sq s2, 0x40(sp)
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw a1, 0x10(a0)
    beqz a1, L004215E4
    mov.s $f23, $f12
    lw v0, 0x14(s4)
    andi v0, v0, 0x1
    beql v0, zero, L00421168
    addiu a2, s4, 0x15
    lw a2, 0x1C(s4)
L00421168:
    jal func_002B88E0
    addiu a0, sp, 0xA8
    jal func_00286520
    addiu a0, sp, 0xA8
    daddu s0, v0, zero
    addiu a0, sp, 0xA8
    lui v0, 0x85
    daddu a1, zero, zero
    addiu v0, v0, 0x390
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    beql s0, zero, L004215E8
    ld ra, 0x70(sp)
    jal func_00420FA0
    daddu a0, s4, zero
    lw v0, 0xC(s4)
    beql v0, zero, L00421534
    addiu a0, s4, 0x30
    lw v0, 0x54(s4)
    beql v0, zero, L00421428
    lbu v0, 0x3C(s4)
    sb zero, 0x3C(s4)
    mtc1 zero, $f12
    lw s3, 0x40(s4)
    jal func_0067B4B8
    mov.s $f13, $f12
    mov.s $f22, $f0
    addiu v0, zero, 0x2710
    mtc1 v0, $f0
    lw a1, 0x0(s4)
    cvt.s.w $f20, $f0
    lwc1 $f21, -0x767C(gp)
    jal func_00422220
    addiu a0, sp, 0xC8
    b L004213CC
    daddu s2, zero, zero
L004211F8:
    sll s1, s2, 3
    mtc1 zero, $f14
    addu v0, v0, s1
    lwc1 $f12, 0x0(v0)
    lwc1 $f13, 0x4(v0)
    jal CVectorSq_Construct3
    addiu a0, sp, 0xC0
    jal func_00317830
    addiu a0, sp, 0xC0
    daddu s0, v0, zero
    jal func_00317830
    addiu a0, sp, 0xC8
    lwc1 $f1, 0x0(v0)
    lwc1 $f0, 0x0(s0)
    c.eq.s $f1, $f0
    bc1t L00421240
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L00421240:
    beqz v1, L00421260
    nop
    lwc1 $f1, 0x4(v0)
    lwc1 $f0, 0x4(s0)
    c.eq.s $f1, $f0
    bc1t L00421260
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L00421260:
    beqz v1, L00421280
    nop
    lwc1 $f1, 0x8(v0)
    lwc1 $f0, 0x8(s0)
    c.eq.s $f1, $f0
    bc1t L00421280
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L00421280:
    beql v1, zero, L0042129C
    addiu a0, sp, 0xC0
    addiu a0, sp, 0xC0
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    b L004213CC
    addiu s2, s2, 0x1
L0042129C:
    jal func_00317410
    nop
    mov.s $f24, $f0
    jal func_00317410
    addiu a0, sp, 0xC8
    sub.s $f25, $f24, $f0
    jal func_00317400
    addiu a0, sp, 0xC0
    mov.s $f24, $f0
    jal func_00317400
    addiu a0, sp, 0xC8
    sub.s $f13, $f24, $f0
    jal func_0067B4B8
    mov.s $f12, $f25
    sub.s $f0, $f22, $f0
    abs.s $f2, $f0
    lwc1 $f0, -0x767C(gp)
    b L004212EC
    lwc1 $f1, -0x7678(gp)
L004212E8:
    add.s $f2, $f2, $f1
L004212EC:
    c.lt.s $f2, $f0
    nop
    nop
    nop
    bc1f L004212E8
    nop
    lwc1 $f1, -0x7678(gp)
    b L00421314
    lwc1 $f0, -0x767C(gp)
L00421310:
    add.s $f2, $f2, $f0
L00421314:
    c.le.s $f2, $f1
    nop
    nop
    nop
    bc1t L00421310
    nop
    lwc1 $f0, -0x7674(gp)
    c.le.s $f2, $f0
    bc1tl L00421344
    lw v1, 0x58(s4)
    add.s $f2, $f2, $f1
    lw v1, 0x58(s4)
L00421344:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xC8
    abs.s $f24, $f2
    addu v1, v1, s1
    lwc1 $f1, 0x4(v1)
    lwc1 $f0, 0x0(v1)
    sw v0, 0x8C(sp)
    swc1 $f0, 0x80(sp)
    swc1 $f1, 0x84(sp)
    jal func_00317830
    sw zero, 0x88(sp)
    daddu a1, v0, zero
    jal func_001F94F0
    addiu a0, sp, 0x80
    lwc1 $f1, -0x7E64(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    c.lt.s $f24, $f1
    bc1f L004213BC
    sw v0, 0x8C(sp)
    c.lt.s $f21, $f24
    bc1tl L004213C0
    addiu a0, sp, 0xC0
    c.le.s $f20, $f0
    bc1t L004213BC
    nop
    mov.s $f21, $f24
    daddu s3, s2, zero
    mov.s $f20, $f0
L004213BC:
    addiu a0, sp, 0xC0
L004213C0:
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L004213CC:
    lw v0, 0x54(s4)
    sltu v0, s2, v0
    bnel v0, zero, L004211F8
    lw v0, 0x58(s4)
    sw s3, 0x40(s4)
    sll v1, s3, 3
    lw v0, 0x58(s4)
    mtc1 zero, $f14
    addu v0, v0, v1
    lwc1 $f12, 0x0(v0)
    lwc1 $f13, 0x4(v0)
    jal CVectorSq_Construct3
    addiu a0, sp, 0xA0
    lw a0, 0x0(s4)
    jal func_00422310
    addiu a1, sp, 0xA0
    addiu a0, sp, 0xA0
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xC8
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    lbu v0, 0x3C(s4)
L00421428:
    beql v0, zero, L0042145C
    lw a1, 0xC(s4)
    lw a1, 0xC(s4)
    jal func_0031B620
    addiu a0, sp, 0xB8
    lw a0, 0x0(s4)
    jal func_00422210
    addiu a1, sp, 0xB8
    addiu a0, sp, 0xB8
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    b L00421530
    nop
L0042145C:
    jal func_0031B620
    addiu a0, sp, 0xB0
    lbu v0, 0x3E(s4)
    sb v0, 0x3D(s4)
    lwc1 $f20, 0x4(s4)
    jal func_00317400
    addiu a0, sp, 0xB0
    mul.s $f1, $f20, $f0
    lui v0, 0x4000
    addiu a0, sp, 0xB0
    mtc1 v0, $f0
    nop
    div.s $f1, $f1, $f0
    div.s $f0, $f20, $f0
    nop
    lwc1 $f20, 0x8(s4)
    jal func_00317410
    add.s $f21, $f0, $f1
    mul.s $f1, $f20, $f0
    lui v0, 0x4000
    mtc1 v0, $f0
    nop
    div.s $f1, $f1, $f0
    div.s $f0, $f20, $f0
    add.s $f2, $f0, $f1
    mtc1 zero, $f1
    nop
    c.lt.s $f21, $f1
    bc1tl L00421500
    addiu v0, zero, 0x1
    lwc1 $f0, 0x4(s4)
    c.le.s $f21, $f0
    bc1f L004214FC
    nop
    c.lt.s $f2, $f1
    bc1t L004214FC
    nop
    c.le.s $f2, $f20
    bc1tl L00421504
    sb zero, 0x3E(s4)
L004214FC:
    addiu v0, zero, 0x1
L00421500:
    sb v0, 0x3E(s4)
L00421504:
    lbu v0, 0x3D(s4)
    bnel v0, zero, L00421528
    addiu a0, sp, 0xB0
    lbu v0, 0x3E(s4)
    beqz v0, L00421524
    nop
    addiu v0, zero, 0x1
    sb v0, 0x3C(s4)
L00421524:
    addiu a0, sp, 0xB0
L00421528:
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
L00421530:
    addiu a0, s4, 0x30
L00421534:
    jal func_0053A0B0
    nop
    beqz v0, L004215E4
    nop
    mov.s $f12, $f23
    daddu a0, s4, zero
    jal func_0053A030
    addiu t9, s4, 0x30
    dsll32 v1, v0, 24
    dsra32 v1, v1, 24
    slti at, v1, 0x2
    beql at, zero, L004215D8
    lw a0, 0x0(s4)
    lbu v0, 0x2D(s4)
    bnez v0, L00421584
    daddiu s0, zero, 0x1
    lbu v0, 0x2E(s4)
    bnel v0, zero, L00421588
    lw v0, 0x14(s4)
    daddu s0, zero, zero
L00421584:
    lw v0, 0x14(s4)
L00421588:
    andi v0, v0, 0x1
    beql v0, zero, L00421598
    addiu a2, s4, 0x15
    lw a2, 0x1C(s4)
L00421598:
    lw a1, 0x10(s4)
    jal func_002B88E0
    addiu a0, sp, 0x98
    jal func_002864C0
    addiu a0, sp, 0x98
    andi a1, s0, 0xFF
    jal func_00287DA0
    daddu a0, v0, zero
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    b L004215E4
    nop
L004215D8:
    lhu v1, 0x4(a0)
    ori v1, v1, 0x4
    sh v1, 0x4(a0)
L004215E4:
    ld ra, 0x70(sp)
L004215E8:
    lwc1 $f25, 0x14(sp)
    lq s4, 0x60(sp)
    lwc1 $f24, 0x10(sp)
    lq s3, 0x50(sp)
    lwc1 $f23, 0xC(sp)
    lq s2, 0x40(sp)
    lwc1 $f22, 0x8(sp)
    lq s1, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

