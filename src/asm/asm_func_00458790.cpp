/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_00217920(void);
extern "C" void func_00218A70(void);
extern "C" void func_00219030(void);
extern "C" void func_002194A0(void);
extern "C" void func_00219E90(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C5C30(void);
extern "C" void CVectorSq_Destruct(void);
extern "C" void func_00317400(void);
extern "C" void func_00348710(void);
extern "C" void func_00348BB0(void);
extern "C" void func_00348E40(void);
extern "C" void func_00458190(void);
extern "C" void func_004583B0(void);
extern "C" void func_004585A0(void);
extern "C" void MoveUpDownScenes_PlayIdle(void);
extern "C" void func_0045A610(void);
extern "C" void func_0045C280(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_00458790(void) {
    addiu sp, sp, -0x130
    lbu v1, -0x4848(gp)
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    daddu s0, a0, zero
    bnez v1, L0045919C
    swc1 $f20, 0x0(sp)
    sltiu at, s2, 0x12
    beql at, zero, L004591A0
    ld ra, 0x50(sp)
    jal MoveUpDownScenes_PlayIdle
    sb zero, -0x475C(gp)
    lbu a1, 0x4(s0)
    andi v0, zero, 0x1
    addiu v1, zero, -0x5
    sll t1, v0, 3
    sll v0, s2, 2
    daddiu a0, zero, 0x4
    and v1, a1, v1
    addu v0, v0, s2
    or v1, v1, a0
    sll t0, v0, 2
    sb v1, 0x4(s0)
    lui v0, 0x76
    lbu t2, 0x4(s0)
    addiu v0, v0, 0x5780
    addu a2, v0, t0
    addiu a3, zero, -0x9
    addiu a0, sp, 0xE0
    addiu v1, zero, 0x5
    and v0, t2, a3
    daddu a1, a2, zero
    or v0, v0, t1
    sb v0, 0x4(s0)
    sw zero, 0x5C(s0)
L00458830:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L00458830
    nop
    lw a0, 0x0(a2)
    lui v0, 0x76
    addiu v0, v0, 0x5784
    lw a1, 0xE8(sp)
    addu v1, v0, t0
    lw s1, 0xE4(sp)
    sw a0, 0x48(s0)
    lui v0, 0x76
    lw a3, 0x0(v1)
    addiu v0, v0, 0x5788
    addu a2, v0, t0
    lui v0, 0x76
    sw a3, 0x4C(s0)
    addiu v0, v0, 0x578C
    lw a2, 0x0(a2)
    addu a0, v0, t0
    lui v0, 0x76
    addiu v0, v0, 0x5790
    sw a2, 0x50(s0)
    addu v1, v0, t0
    lh a2, 0x0(a0)
    addiu v0, zero, 0x3
    lh a0, 0x2(a0)
    sh a2, 0x54(s0)
    sh a0, 0x56(s0)
    lh a0, 0x0(v1)
    lh v1, 0x2(v1)
    sh a0, 0x58(s0)
    sh v1, 0x5A(s0)
    sw a1, 0x60(s0)
    sw s1, 0x64(s0)
    beq s1, v0, L00458A28
    sw s2, 0x68(s0)
    addiu v0, zero, 0x2
    beql s1, v0, L00458918
    lw v0, 0x108(s0)
    addiu v0, zero, 0x1
    beql s1, v0, L00458908
    daddu a0, s0, zero
    beql s1, zero, L004588F8
    daddu a0, s0, zero
    b L00458A38
    daddu a0, s0, zero
L004588F8:
    jal func_004583B0
    nop
    b L00458A44
    sltiu v0, s1, 0x3
L00458908:
    jal func_004585A0
    nop
    b L00458A40
    nop
L00458918:
    lui a1, 0x80
    lw a0, 0xF0(v0)
    jal func_00217920
    addiu a1, a1, -0x4350
    lw v0, 0x108(s0)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x108
    addiu a2, a2, -0x4350
    addiu a3, a3, -0x43C0
    lw a1, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x108
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x108(sp)
    lw v0, 0x108(s0)
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x4350
    addiu a2, a2, -0x4320
    lw a0, 0xF0(v0)
    jal func_00218A70
    addiu a3, zero, 0x2
    lw v0, 0x108(s0)
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x4350
    addiu a2, a2, -0x4310
    lw a0, 0xF0(v0)
    jal func_00218A70
    addiu a3, zero, 0x2
    lw v0, 0x108(s0)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x100
    addiu a2, a2, -0x4340
    addiu a3, a3, -0x43C0
    lw a1, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x100(sp)
    lw v0, 0x108(s0)
    lui a1, 0x80
    lw a0, 0xF0(v0)
    jal func_00217920
    addiu a1, a1, -0x4340
    lwc1 $f1, -0x5D70(gp)
    lui v1, 0x43A0
    lwc1 $f0, -0x5D6C(gp)
    lw v0, 0x108(s0)
    mtc1 v1, $f2
    lui a1, 0x80
    mul.s $f12, $f2, $f1
    addiu a1, a1, -0x4340
    lw a0, 0xF0(v0)
    jal func_00219030
    mul.s $f13, $f0, $f2
    b L00458A40
    nop
L00458A28:
    jal func_00458190
    daddu a0, s0, zero
    b L00458A40
    nop
L00458A38:
    jal func_00458190
    nop
L00458A40:
    sltiu v0, s1, 0x3
L00458A44:
    bnel v0, zero, L00458B40
    lw v0, 0x108(s0)
    lw v0, 0x108(s0)
    jal func_000FD610
    addiu a0, v0, 0x2C
    beql v0, zero, L00458A80
    daddu v0, zero, zero
    lw v0, 0x108(s0)
    jal func_000FD720
    addiu a0, v0, 0x2C
    beqz v0, L00458A7C
    nop
    b L00458A80
    daddiu v0, zero, 0x1
L00458A7C:
    daddu v0, zero, zero
L00458A80:
    beqz v0, L00458B3C
    nop
    lui v0, 0x4380
    lw v1, 0x108(s0)
    mtc1 v0, $f12
    addiu a1, zero, 0x1
    lui v0, 0x43E0
    lw a2, 0x60(s0)
    lwc1 $f0, -0x5D2C(gp)
    lw a0, 0xF8(v1)
    mtc1 v0, $f1
    daddu a3, a1, zero
    jal func_00348710
    mul.s $f13, $f1, $f0
    jal func_0047D8A0
    nop
    jal func_0047DAA0
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L00458B10
    lw v0, 0x108(s0)
    lw v0, 0x108(s0)
    lwc1 $f12, -0x5D80(gp)
    lw a2, 0x60(s0)
    lw a0, 0xF8(v0)
    jal func_00348E40
    addiu a1, zero, 0x1
    lw v0, 0x108(s0)
    lwc1 $f12, -0x5D7C(gp)
    lw a2, 0x60(s0)
    lw a0, 0xF8(v0)
    jal func_00348BB0
    addiu a1, zero, 0x1
    b L00458B3C
    nop
L00458B10:
    lwc1 $f12, -0x5D78(gp)
    lw a2, 0x60(s0)
    lw a0, 0xF8(v0)
    jal func_00348E40
    addiu a1, zero, 0x1
    lw v0, 0x108(s0)
    lwc1 $f12, -0x5D74(gp)
    lw a2, 0x60(s0)
    lw a0, 0xF8(v0)
    jal func_00348BB0
    addiu a1, zero, 0x1
L00458B3C:
    lw v0, 0x108(s0)
L00458B40:
    jal func_000FD610
    addiu a0, v0, 0x2C
    beql v0, zero, L00458B70
    daddu v0, zero, zero
    lw v0, 0x108(s0)
    jal func_000FD720
    addiu a0, v0, 0x2C
    beqz v0, L00458B6C
    nop
    b L00458B70
    daddiu v0, zero, 0x1
L00458B6C:
    daddu v0, zero, zero
L00458B70:
    beql v0, zero, L00458CC4
    sltiu at, s1, 0x2
    lw v0, 0x64(s0)
    slti v0, v0, 0x3
    bnel v0, zero, L00458C10
    lui v0, 0x4380
    lwc1 $f2, -0x5D3C(gp)
    lui v0, 0x4400
    lui v1, 0x43E0
    mtc1 v0, $f3
    lwc1 $f0, -0x5D38(gp)
    lbu v0, -0x5D34(gp)
    mtc1 v1, $f1
    mul.s $f21, $f3, $f2
    beqz v0, L00458BE8
    mul.s $f20, $f1, $f0
    lw v0, 0x108(s0)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xF8
    addiu a2, a2, -0x4360
    lw a1, 0xF0(v0)
    jal func_00219E90
    addiu a3, a3, -0x4328
    jal func_00317400
    addiu a0, sp, 0xF8
    mov.s $f21, $f0
    addiu a0, sp, 0xF8
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
L00458BE8:
    lw v0, 0x108(s0)
    mov.s $f12, $f21
    lw a2, 0x68(s0)
    mov.s $f13, $f20
    daddu a1, zero, zero
    lw a0, 0xF8(v0)
    jal func_00348710
    daddu a3, zero, zero
    b L00458C3C
    nop
L00458C10:
    lw v1, 0x108(s0)
    mtc1 v0, $f12
    lw a2, 0x68(s0)
    lui v0, 0x43E0
    daddu a1, zero, zero
    lwc1 $f0, -0x5D30(gp)
    lw a0, 0xF8(v1)
    mtc1 v0, $f1
    addiu a3, zero, 0x1
    jal func_00348710
    mul.s $f13, $f1, $f0
L00458C3C:
    jal func_0047D8A0
    nop
    jal func_0047DAA0
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L00458C94
    lw v0, 0x108(s0)
    lw v0, 0x108(s0)
    lwc1 $f12, -0x5D80(gp)
    lw a2, 0x68(s0)
    lw a0, 0xF8(v0)
    jal func_00348E40
    daddu a1, zero, zero
    lw v0, 0x108(s0)
    lwc1 $f12, -0x5D7C(gp)
    lw a2, 0x68(s0)
    lw a0, 0xF8(v0)
    jal func_00348BB0
    daddu a1, zero, zero
    b L00458CC0
    nop
L00458C94:
    lwc1 $f12, -0x5D78(gp)
    lw a2, 0x68(s0)
    lw a0, 0xF8(v0)
    jal func_00348E40
    daddu a1, zero, zero
    lw v0, 0x108(s0)
    lwc1 $f12, -0x5D74(gp)
    lw a2, 0x68(s0)
    lw a0, 0xF8(v0)
    jal func_00348BB0
    daddu a1, zero, zero
L00458CC0:
    sltiu at, s1, 0x2
L00458CC4:
    beql at, zero, L00459118
    lw v0, 0x108(s0)
    lw v0, 0x108(s0)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x128
    addiu a2, a2, -0x42E0
    addiu a3, a3, -0x4420
    lw a1, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x128
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x128(sp)
    lw v0, 0x108(s0)
    lui a1, 0x80
    lw a0, 0xF0(v0)
    jal func_00217920
    addiu a1, a1, -0x42E0
    bnel s1, zero, L00458D68
    lw v0, 0x108(s0)
    lw v0, 0x108(s0)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x120
    addiu a2, a2, -0x42D0
    addiu a3, a3, -0x42C0
    lw a1, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x120(sp)
    b L00458DA4
    lw v0, 0x108(s0)
L00458D68:
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x118
    addiu a2, a2, -0x42D0
    addiu a3, a3, -0x42B0
    lw a1, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x118(sp)
    lw v0, 0x108(s0)
L00458DA4:
    lui a1, 0x80
    lw a0, 0xF0(v0)
    jal func_00217920
    addiu a1, a1, -0x42D0
    lui a1, 0x80
    addiu a0, sp, 0xC0
    jal func_00681230
    addiu a1, a1, -0x42E0
    jal func_0045A610
    daddu a0, s0, zero
    lw a3, 0xE0(sp)
    lui t4, 0x76
    daddu s2, zero, zero
    daddu v1, zero, zero
    addiu t4, t4, 0x5780
    addiu t1, sp, 0x80
    addiu t0, zero, 0x5
    mtc1 a3, $f1
    b L00458E98
    andi a2, a3, 0x1
L00458DF4:
    daddu a1, t0, zero
    addu a0, a0, v1
    daddu t2, t1, zero
    sll a0, a0, 2
    addu t3, t4, a0
L00458E08:
    lw a0, 0x0(t3)
    addiu a1, a1, -0x1
    sw a0, 0x0(t2)
    addiu t3, t3, 0x4
    addiu t2, t2, 0x4
    bgtz a1, L00458E08
    nop
    lw a0, 0x84(sp)
    bnel a0, zero, L00458E98
    addiu v1, v1, 0x1
    bltzl a3, L00458E40
    srl a0, a3, 1
    b L00458E54
    cvt.s.w $f2, $f1
L00458E40:
    or a0, a0, a2
    mtc1 a0, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L00458E54:
    lw a0, 0x80(sp)
    bltzl a0, L00458E6C
    srl a1, a0, 1
    mtc1 a0, $f0
    b L00458E84
    cvt.s.w $f0, $f0
L00458E6C:
    andi a0, a0, 0x1
    or a1, a1, a0
    mtc1 a1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00458E84:
    c.le.s $f2, $f0
    bc1t L00458E94
    nop
    addiu s2, s2, 0x1
L00458E94:
    addiu v1, v1, 0x1
L00458E98:
    sltu a0, v1, v0
    bnel a0, zero, L00458DF4
    sll a0, v1, 2
    lbu v0, -0x5D24(gp)
    beql v0, zero, L00458EBC
    daddu s3, zero, zero
    lw v0, -0x5D20(gp)
    addu s2, s2, v0
    daddu s3, zero, zero
L00458EBC:
    lui a1, 0x80
    addiu a2, s3, 0x1
    addiu a0, sp, 0xA0
    jal func_00681230
    addiu a1, a1, -0x42A0
    lw v0, 0x108(s0)
    addiu a1, sp, 0xC0
    addiu a2, sp, 0xA0
    lw a0, 0xF0(v0)
    jal func_00218A70
    daddu a3, zero, zero
    addiu s3, s3, 0x1
    sltiu v0, s3, 0x5
    bnez v0, L00458EBC
    nop
    b L00458F5C
    daddu s3, zero, zero
L00458F00:
    addiu a2, s3, 0x1
    addiu a0, sp, 0xA0
    jal func_00681230
    addiu a1, a1, -0x42A0
    addiu v0, s3, 0x1
    bnel s2, v0, L00458F44
    lw v0, 0x108(s0)
    beql s1, zero, L00458F5C
    addiu s3, s3, 0x1
    lw v0, 0x108(s0)
    addiu a1, sp, 0xC0
    addiu a2, sp, 0xA0
    lw a0, 0xF0(v0)
    jal func_00218A70
    addiu a3, zero, 0x2
    b L00458F58
    nop
L00458F44:
    addiu a1, sp, 0xC0
    addiu a2, sp, 0xA0
    lw a0, 0xF0(v0)
    jal func_00218A70
    addiu a3, zero, 0x1
L00458F58:
    addiu s3, s3, 0x1
L00458F5C:
    sltu v0, s3, s2
    bnel v0, zero, L00458F00
    lui a1, 0x80
    jal func_0045A610
    daddu a0, s0, zero
    lw a3, 0xE0(sp)
    lui t5, 0x76
    daddu s2, zero, zero
    daddu v1, zero, zero
    addiu t5, t5, 0x5780
    addiu t2, sp, 0x60
    addiu t1, zero, 0x5
    addiu t0, zero, 0x1
    mtc1 a3, $f1
    b L00459040
    andi a2, a3, 0x1
L00458F9C:
    daddu a1, t1, zero
    addu a0, a0, v1
    daddu t3, t2, zero
    sll a0, a0, 2
    addu t4, t5, a0
L00458FB0:
    lw a0, 0x0(t4)
    addiu a1, a1, -0x1
    sw a0, 0x0(t3)
    addiu t4, t4, 0x4
    addiu t3, t3, 0x4
    bgtz a1, L00458FB0
    nop
    lw a0, 0x64(sp)
    bnel a0, t0, L00459040
    addiu v1, v1, 0x1
    bltzl a3, L00458FE8
    srl a0, a3, 1
    b L00458FFC
    cvt.s.w $f2, $f1
L00458FE8:
    or a0, a0, a2
    mtc1 a0, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L00458FFC:
    lw a0, 0x60(sp)
    bltzl a0, L00459014
    srl a1, a0, 1
    mtc1 a0, $f0
    b L0045902C
    cvt.s.w $f0, $f0
L00459014:
    andi a0, a0, 0x1
    or a1, a1, a0
    mtc1 a1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L0045902C:
    c.le.s $f2, $f0
    bc1t L0045903C
    nop
    addiu s2, s2, 0x1
L0045903C:
    addiu v1, v1, 0x1
L00459040:
    sltu a0, v1, v0
    bnel a0, zero, L00458F9C
    sll a0, v1, 2
    lbu v0, -0x5D24(gp)
    beql v0, zero, L00459064
    daddu s3, zero, zero
    lw v0, -0x5D20(gp)
    addu s2, s2, v0
    daddu s3, zero, zero
L00459064:
    lui a1, 0x80
    addiu a2, s3, 0x1
    addiu a0, sp, 0xA0
    jal func_00681230
    addiu a1, a1, -0x4290
    lw v0, 0x108(s0)
    addiu a1, sp, 0xC0
    addiu a2, sp, 0xA0
    lw a0, 0xF0(v0)
    jal func_00218A70
    daddu a3, zero, zero
    addiu s3, s3, 0x1
    sltiu v0, s3, 0x6
    bnez v0, L00459064
    nop
    b L00459108
    daddu s3, zero, zero
L004590A8:
    addiu a2, s3, 0x1
    addiu a0, sp, 0xA0
    jal func_00681230
    addiu a1, a1, -0x4290
    addiu v0, s3, 0x1
    bnel s2, v0, L004590F0
    lw v0, 0x108(s0)
    addiu v0, zero, 0x1
    beql s1, v0, L00459108
    addiu s3, s3, 0x1
    lw v0, 0x108(s0)
    addiu a1, sp, 0xC0
    addiu a2, sp, 0xA0
    lw a0, 0xF0(v0)
    jal func_00218A70
    addiu a3, zero, 0x2
    b L00459104
    nop
L004590F0:
    addiu a1, sp, 0xC0
    addiu a2, sp, 0xA0
    lw a0, 0xF0(v0)
    jal func_00218A70
    addiu a3, zero, 0x1
L00459104:
    addiu s3, s3, 0x1
L00459108:
    sltu v0, s3, s2
    bnel v0, zero, L004590A8
    lui a1, 0x80
    lw v0, 0x108(s0)
L00459118:
    lui a1, 0x80
    lw a0, 0xF0(v0)
    jal func_00217920
    addiu a1, a1, -0x4288
    lw v0, 0x108(s0)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x110
    addiu a2, a2, -0x4288
    addiu a3, a3, -0x43C0
    lw a1, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x110(sp)
    lui v0, 0x22
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    lui v0, 0x24
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    jal func_0045C280
    daddu a0, s0, zero
L0045919C:
    ld ra, 0x50(sp)
L004591A0:
    lwc1 $f21, 0x4(sp)
    lq s3, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x130
}
#pragma schedule on

