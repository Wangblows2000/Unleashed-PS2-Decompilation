/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00217990(void);
extern "C" void func_00217B10(void);
extern "C" void func_00218A70(void);
extern "C" void func_00218D20(void);
extern "C" void func_00219030(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00312420(void);
extern "C" void func_00518920(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_0045AFE0(void) {
    addiu sp, sp, -0x100
    lui v1, 0x43B4
    sd ra, 0x60(sp)
    mtc1 v1, $f2
    sq s4, 0x50(sp)
    addiu v1, zero, 0x2710
    sq s3, 0x40(sp)
    mtc1 v1, $f0
    sq s2, 0x30(sp)
    cvt.s.w $f0, $f0
    sq s1, 0x20(sp)
    addiu v1, zero, 0x1388
    sq s0, 0x10(sp)
    daddu s2, a0, zero
    daddu s1, zero, zero
    daddu s0, zero, zero
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f1, 0x1C(a0)
    div.s $f1, $f1, $f2
    mul.s $f22, $f0, $f1
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f21, $f0, $f22
    sll a0, s0, 2
L0045B050:
    lui v1, 0x76
    addu a0, a0, s0
    addiu v1, v1, 0x5780
    sll a2, a0, 2
    addiu a1, sp, 0x90
    addiu a0, zero, 0x5
    addu a2, v1, a2
L0045B06C:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    sw v1, 0x0(a1)
    addiu a2, a2, 0x4
    addiu a1, a1, 0x4
    bgtz a0, L0045B06C
    nop
    lw v1, 0x90(sp)
    bltzl v1, L0045B0A0
    srl a0, v1, 1
    mtc1 v1, $f0
    b L0045B0B8
    cvt.s.w $f0, $f0
L0045B0A0:
    andi v1, v1, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L0045B0B8:
    c.le.s $f22, $f0
    bc1fl L0045B970
    addiu s0, s0, 0x1
    lw v1, 0x90(sp)
    bltzl v1, L0045B0DC
    srl a0, v1, 1
    mtc1 v1, $f0
    b L0045B0F4
    cvt.s.w $f0, $f0
L0045B0DC:
    andi v1, v1, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L0045B0F4:
    c.le.s $f21, $f0
    bc1t L0045B96C
    nop
    lw v0, 0x90(sp)
    bltzl v0, L0045B118
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0045B130
    cvt.s.w $f0, $f0
L0045B118:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L0045B130:
    sub.s $f1, $f0, $f22
    addiu v1, zero, 0x1388
    lui a1, 0x80
    lui v0, 0x43F0
    addiu a0, sp, 0xF0
    addiu a1, a1, -0x41F0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    div.s $f23, $f1, $f0
    mtc1 v0, $f1
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    jal func_000DCC90
    msub.s $f20, $f1, $f23
    addiu v0, s1, 0x31
    addiu a0, sp, 0xF0
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lui v0, 0x4000
    mtc1 v0, $f2
    lui v0, 0x4334
    lwc1 $f3, -0x5CAC(gp)
    mtc1 v0, $f1
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f2, $f3
    mul.s $f0, $f23, $f0
    sub.s $f1, $f0, $f3
    lwc1 $f0, -0x76B4(gp)
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    jal func_00518920
    nop
    lwc1 $f3, -0x5CB4(gp)
    lw v0, 0xF0(sp)
    lwc1 $f4, -0x5CB0(gp)
    lw v1, 0x108(s2)
    mtc1 zero, $f2
    nop
    adda.s $f2, $f3
    andi v0, v0, 0x1
    lwc1 $f1, -0x5D70(gp)
    msub.s $f0, $f0, $f4
    beqz v0, L0045B200
    mul.s $f12, $f0, $f1
    b L0045B204
    lw a1, 0xF8(sp)
L0045B200:
    addiu a1, sp, 0xF1
L0045B204:
    lwc1 $f0, -0x5D6C(gp)
    lw a0, 0xF0(v1)
    jal func_00219030
    mul.s $f13, $f20, $f0
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B22C
    lw v1, 0x108(s2)
    b L0045B230
    lw a1, 0xF8(sp)
L0045B22C:
    addiu a1, sp, 0xF1
L0045B230:
    jal func_00217920
    lw a0, 0xF0(v1)
    lw v0, 0x90(sp)
    bltzl v0, L0045B250
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0045B268
    cvt.s.w $f1, $f0
L0045B250:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L0045B268:
    lwc1 $f0, 0x18(s2)
    c.le.s $f1, $f0
    bc1fl L0045B808
    lw v0, 0xF0(sp)
    lw v0, 0x7C(s2)
    slti at, v0, 0x7
    beql at, zero, L0045B298
    lw v0, 0xF0(sp)
    slti at, v0, 0x4
    beql at, zero, L0045B398
    lw v0, 0xF0(sp)
    lw v0, 0xF0(sp)
L0045B298:
    andi v0, v0, 0x1
    beqz v0, L0045B2AC
    lw v1, 0x108(s2)
    b L0045B2B0
    lw a1, 0xF8(sp)
L0045B2AC:
    addiu a1, sp, 0xF1
L0045B2B0:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    jal func_00217440
    addiu a2, a2, -0x4200
    beql v0, zero, L0045B348
    lw v0, 0xF0(sp)
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B2E0
    lw v1, 0x108(s2)
    b L0045B2E4
    lw a1, 0xF8(sp)
L0045B2E0:
    addiu a1, sp, 0xF1
L0045B2E4:
    jal func_002173B0
    lw a0, 0xF0(v1)
    beql v0, zero, L0045B494
    lw v0, 0xF0(sp)
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B30C
    lw v1, 0x108(s2)
    b L0045B310
    lw a2, 0xF8(sp)
L0045B30C:
    addiu a2, sp, 0xF1
L0045B310:
    lw a1, 0xF0(v1)
    lui a3, 0x80
    addiu a0, sp, 0xD8
    addiu a3, a3, -0x4200
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD8(sp)
    b L0045B490
    nop
L0045B348:
    andi v0, v0, 0x1
    beqz v0, L0045B35C
    lw v1, 0x108(s2)
    b L0045B360
    lw a2, 0xF8(sp)
L0045B35C:
    addiu a2, sp, 0xF1
L0045B360:
    lw a1, 0xF0(v1)
    lui a3, 0x80
    addiu a0, sp, 0xD0
    addiu a3, a3, -0x4200
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD0(sp)
    b L0045B490
    nop
L0045B398:
    andi v0, v0, 0x1
    beqz v0, L0045B3AC
    lw v1, 0x108(s2)
    b L0045B3B0
    lw a1, 0xF8(sp)
L0045B3AC:
    addiu a1, sp, 0xF1
L0045B3B0:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    jal func_00217440
    addiu a2, a2, -0x4390
    bnel v0, zero, L0045B448
    lw v0, 0xF0(sp)
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B3E0
    lw v1, 0x108(s2)
    b L0045B3E4
    lw a1, 0xF8(sp)
L0045B3E0:
    addiu a1, sp, 0xF1
L0045B3E4:
    jal func_002173B0
    lw a0, 0xF0(v1)
    beqz v0, L0045B490
    nop
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B40C
    lw v1, 0x108(s2)
    b L0045B410
    lw a2, 0xF8(sp)
L0045B40C:
    addiu a2, sp, 0xF1
L0045B410:
    lw a1, 0xF0(v1)
    lui a3, 0x80
    addiu a0, sp, 0xC8
    addiu a3, a3, -0x4200
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
    b L0045B490
    nop
L0045B448:
    andi v0, v0, 0x1
    beqz v0, L0045B45C
    lw v1, 0x108(s2)
    b L0045B460
    lw a2, 0xF8(sp)
L0045B45C:
    addiu a2, sp, 0xF1
L0045B460:
    lw a1, 0xF0(v1)
    lui a3, 0x80
    addiu a0, sp, 0xC0
    addiu a3, a3, -0x4278
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC0(sp)
L0045B490:
    lw v0, 0xF0(sp)
L0045B494:
    andi v0, v0, 0x1
    beqz v0, L0045B4A8
    lw v1, 0x108(s2)
    b L0045B4AC
    lw a1, 0xF8(sp)
L0045B4A8:
    addiu a1, sp, 0xF1
L0045B4AC:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    jal func_00217B10
    addiu a2, a2, -0x41E0
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B4D4
    lw v1, 0x108(s2)
    b L0045B4D8
    lw a1, 0xF8(sp)
L0045B4D4:
    addiu a1, sp, 0xF1
L0045B4D8:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    jal func_00217B10
    addiu a2, a2, -0x41D8
    lw s4, 0x94(sp)
    sltiu v0, s4, 0x3
    bnel v0, zero, L0045B688
    lw v0, 0xF0(sp)
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B510
    lw v1, 0x108(s2)
    b L0045B514
    lw a1, 0xF8(sp)
L0045B510:
    addiu a1, sp, 0xF1
L0045B514:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    addiu a2, a2, -0x41D0
    jal func_00218A70
    addiu a3, zero, 0x1
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B540
    lw v1, 0x108(s2)
    b L0045B544
    lw a1, 0xF8(sp)
L0045B540:
    addiu a1, sp, 0xF1
L0045B544:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    addiu a2, a2, -0x41E0
    jal func_00218A70
    addiu a3, zero, 0x1
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B570
    lw v1, 0x108(s2)
    b L0045B574
    lw a1, 0xF8(sp)
L0045B570:
    addiu a1, sp, 0xF1
L0045B574:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    jal func_00217990
    addiu a2, a2, -0x41C0
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B59C
    lw v1, 0x108(s2)
    b L0045B5A0
    lw a1, 0xF8(sp)
L0045B59C:
    addiu a1, sp, 0xF1
L0045B5A0:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    jal func_00217990
    addiu a2, a2, -0x41B0
    lbu v0, -0x5CA8(gp)
    beql v0, zero, L0045B620
    lw v0, 0xF0(sp)
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0045B5D0
    addiu a1, sp, 0xF1
    lw a1, 0xF8(sp)
L0045B5D0:
    lw v0, 0x108(s2)
    lui a2, 0x80
    addiu a2, a2, -0x41A0
    lw a0, 0xF0(v0)
    jal func_00218A70
    daddu a3, s4, zero
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B600
    lw v1, 0x108(s2)
    b L0045B604
    lw a1, 0xF8(sp)
L0045B600:
    addiu a1, sp, 0xF1
L0045B604:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    daddu a3, s4, zero
    jal func_00218A70
    addiu a2, a2, -0x41D8
    b L0045B960
    addiu a0, sp, 0xF0
L0045B620:
    andi v0, v0, 0x1
    beql v0, zero, L0045B630
    addiu a1, sp, 0xF1
    lw a1, 0xF8(sp)
L0045B630:
    lw v0, 0x108(s2)
    lui a2, 0x80
    lw v1, 0x98(sp)
    addiu a2, a2, -0x41A0
    lw a0, 0xF0(v0)
    addu s3, s4, v1
    jal func_00218A70
    daddu a3, s3, zero
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B668
    lw v1, 0x108(s2)
    b L0045B66C
    lw a1, 0xF8(sp)
L0045B668:
    addiu a1, sp, 0xF1
L0045B66C:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    daddu a3, s3, zero
    jal func_00218A70
    addiu a2, a2, -0x41D8
    b L0045B95C
    nop
L0045B688:
    andi v0, v0, 0x1
    beqz v0, L0045B69C
    lw v1, 0x108(s2)
    b L0045B6A0
    lw a1, 0xF8(sp)
L0045B69C:
    addiu a1, sp, 0xF1
L0045B6A0:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    addiu a2, a2, -0x41D0
    jal func_00218A70
    daddu a3, zero, zero
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B6CC
    lw v1, 0x108(s2)
    b L0045B6D0
    lw a1, 0xF8(sp)
L0045B6CC:
    addiu a1, sp, 0xF1
L0045B6D0:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    addiu a2, a2, -0x41E0
    jal func_00218A70
    daddu a3, zero, zero
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B6FC
    lw v1, 0x108(s2)
    b L0045B700
    lw a1, 0xF8(sp)
L0045B6FC:
    addiu a1, sp, 0xF1
L0045B700:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    jal func_00217B10
    addiu a2, a2, -0x41C0
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B728
    lw v1, 0x108(s2)
    b L0045B72C
    lw a1, 0xF8(sp)
L0045B728:
    addiu a1, sp, 0xF1
L0045B72C:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    jal func_00217B10
    addiu a2, a2, -0x41B0
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0045B750
    addiu a1, sp, 0xF1
    lw a1, 0xF8(sp)
L0045B750:
    lw v1, 0x108(s2)
    lui a2, 0x80
    lw s3, 0x98(sp)
    addiu a2, a2, -0x41C0
    lw v0, -0x5CA4(gp)
    lw a0, 0xF0(v1)
    jal func_00218A70
    addu a3, s3, v0
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B788
    lw v1, 0x108(s2)
    b L0045B78C
    lw a1, 0xF8(sp)
L0045B788:
    addiu a1, sp, 0xF1
L0045B78C:
    lw v0, -0x5CA4(gp)
    lui a2, 0x80
    lw a0, 0xF0(v1)
    addiu a2, a2, -0x41B0
    jal func_00218A70
    addu a3, s3, v0
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0045B7B8
    addiu a1, sp, 0xF1
    lw a1, 0xF8(sp)
L0045B7B8:
    lw v0, 0x108(s2)
    lui a2, 0x80
    addiu a2, a2, -0x41A0
    lw a0, 0xF0(v0)
    jal func_00218A70
    daddu a3, s4, zero
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B7E8
    lw v1, 0x108(s2)
    b L0045B7EC
    lw a1, 0xF8(sp)
L0045B7E8:
    addiu a1, sp, 0xF1
L0045B7EC:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    daddu a3, s4, zero
    jal func_00218A70
    addiu a2, a2, -0x41D8
    b L0045B95C
    nop
L0045B808:
    andi v0, v0, 0x1
    beqz v0, L0045B81C
    lw v1, 0x108(s2)
    b L0045B820
    lw a2, 0xF8(sp)
L0045B81C:
    addiu a2, sp, 0xF1
L0045B820:
    lw a1, 0xF0(v1)
    lui a3, 0x80
    addiu a0, sp, 0xB8
    addiu a3, a3, -0x4390
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB8(sp)
    lw v0, 0x90(sp)
    bltzl v0, L0045B868
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0045B880
    cvt.s.w $f2, $f0
L0045B868:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0045B880:
    lwc1 $f1, 0x18(s2)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    sub.s $f1, $f2, $f1
    c.le.s $f0, $f1
    bc1tl L0045B8B0
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a2, $f0
    b L0045B8C4
    nop
L0045B8B0:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, v0
L0045B8C4:
    lui a1, 0x80
    addiu a0, sp, 0x70
    jal func_00681230
    addiu a1, a1, -0x4228
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B8EC
    lw v1, 0x108(s2)
    b L0045B8F0
    lw a1, 0xF8(sp)
L0045B8EC:
    addiu a1, sp, 0xF1
L0045B8F0:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    addiu a2, a2, -0x4198
    jal func_00218D20
    addiu a3, sp, 0x70
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B91C
    lw v1, 0x108(s2)
    b L0045B920
    lw a1, 0xF8(sp)
L0045B91C:
    addiu a1, sp, 0xF1
L0045B920:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    jal func_00217990
    addiu a2, a2, -0x41E0
    lw v0, 0xF0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B948
    lw v1, 0x108(s2)
    b L0045B94C
    lw a1, 0xF8(sp)
L0045B948:
    addiu a1, sp, 0xF1
L0045B94C:
    lw a0, 0xF0(v1)
    lui a2, 0x80
    jal func_00217990
    addiu a2, a2, -0x41D8
L0045B95C:
    addiu a0, sp, 0xF0
L0045B960:
    addiu a1, zero, -0x1
    jal func_000D2760
    addiu s1, s1, 0x1
L0045B96C:
    addiu s0, s0, 0x1
L0045B970:
    sltiu v1, s0, 0x12
    bnel v1, zero, L0045B050
    sll a0, s0, 2
    b L0045BA24
    daddu s0, s1, zero
L0045B984:
    addiu a0, sp, 0xE0
    jal func_000DCC90
    addiu a1, a1, -0x41F0
    addiu v0, s1, 0x31
    addiu a0, sp, 0xE0
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0xE0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045B9BC
    lw v1, 0x108(s2)
    b L0045B9C0
    lw a2, 0xE8(sp)
L0045B9BC:
    addiu a2, sp, 0xE1
L0045B9C0:
    lw a1, 0xF0(v1)
    lui a3, 0x80
    addiu a0, sp, 0xB0
    addiu a3, a3, -0x4390
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
    lw v0, 0xE0(sp)
    andi v0, v0, 0x1
    beqz v0, L0045BA08
    lw v1, 0x108(s2)
    b L0045BA0C
    lw a1, 0xE8(sp)
L0045BA08:
    addiu a1, sp, 0xE1
L0045BA0C:
    jal func_002178B0
    lw a0, 0xF0(v1)
    addiu a0, sp, 0xE0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s0, s0, 0x1
L0045BA24:
    sltiu v1, s0, 0x12
    bnel v1, zero, L0045B984
    lui a1, 0x80
    ld ra, 0x60(sp)
    lwc1 $f23, 0xC(sp)
    lq s4, 0x50(sp)
    lwc1 $f22, 0x8(sp)
    lq s3, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

