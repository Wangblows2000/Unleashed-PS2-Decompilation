/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00217A50(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_004224B0(void);
extern "C" void func_004B44B0(void);
extern "C" void func_004B4700(void);
extern "C" void func_004B4E10(void);
extern "C" void func_004B5820(void);
extern "C" void func_004BA140(void);
extern "C" void func_004BD210(void);
extern "C" void func_00539F80(void);
extern "C" void func_0053A030(void);
#pragma schedule off
extern "C" asm void func_004B2CE0(void) {
    addiu sp, sp, -0x140
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v0, 0x60E(a0)
    bnez v0, L004B2E28
    daddu s3, a0, zero
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x128
    addiu a1, s3, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x128
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x128(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x120
    addiu a1, s3, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x120(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x118
    addiu a1, s3, 0x1CC
    addiu a2, a2, 0x3000
    addiu a3, a3, 0x2DA0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x118(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x110
    addiu a1, s3, 0x1CC
    addiu a2, a2, 0x3010
    addiu a3, a3, 0x2DA0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x110(sp)
    lui a1, 0x80
    addiu a0, s3, 0x1CC
    jal func_002178B0
    addiu a1, a1, 0x3000
    lui a1, 0x80
    addiu a0, s3, 0x1CC
    jal func_002178B0
    addiu a1, a1, 0x3010
    addiu v1, zero, -0x1
    addiu v0, zero, 0x1
    sh v1, 0x676(s3)
    sh v1, 0x674(s3)
    lh v1, 0x678(s3)
    sb v0, 0x60E(s3)
    xori v0, v1, 0x1
    sltiu v0, v0, 0x1
    sb v0, -0x46A8(gp)
L004B2E28:
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f2, 0x6F90(v0)
    lwc1 $f1, 0x6F94(v1)
    lui v0, 0x76
    lw v1, -0x52B0(gp)
    lwc1 $f0, 0x6F98(v0)
    swc1 $f2, 0x130(sp)
    swc1 $f1, 0x134(sp)
    bnez v1, L004B2E9C
    swc1 $f0, 0x138(sp)
    lb v0, -0x533C(gp)
    bnez v0, L004B2E90
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x8A
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, -0x7BC0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L004B2E90:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L004B2E9C:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    daddu s1, v0, zero
    addiu v1, sp, 0x50
    addiu s2, zero, -0x1
    beqz v1, L004B2ED4
    addiu v0, zero, 0x30
L004B2EB8:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L004B2EB8
    nop
L004B2ED4:
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f0, 0x6FA8(v0)
    ld a0, 0x6FA0(v1)
    lui v0, 0x76
    sd a0, 0x50(sp)
    lwc1 $f2, 0x6FB0(v0)
    lui v1, 0x76
    swc1 $f0, 0x58(sp)
    daddu a0, s3, zero
    lwc1 $f1, 0x6FB4(v1)
    lui v0, 0x76
    lwc1 $f0, 0x6FB8(v0)
    swc1 $f2, 0x5C(sp)
    lui v1, 0x76
    swc1 $f1, 0x60(sp)
    lui v0, 0x76
    lwc1 $f1, 0x6FC0(v0)
    swc1 $f0, 0x64(sp)
    lui v0, 0x76
    lwc1 $f0, 0x6FC4(v0)
    swc1 $f1, 0x68(sp)
    lui v0, 0x76
    lwc1 $f1, 0x6FC8(v0)
    swc1 $f0, 0x6C(sp)
    lwc1 $f0, 0x6FD0(v1)
    swc1 $f1, 0x70(sp)
    lui v0, 0x76
    lwc1 $f1, 0x6FD4(v0)
    swc1 $f0, 0x74(sp)
    lui v0, 0x76
    lwc1 $f0, 0x6FD8(v0)
    swc1 $f1, 0x78(sp)
    swc1 $f0, 0x7C(sp)
    lh v1, 0x678(s3)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x50
    bnel v0, zero, L004B31E0
    lh v0, 0x674(s3)
    jal func_004BD210
    addiu a0, s3, 0x2FC
    beqz v0, L004B31DC
    nop
    lh v1, 0x66E(s3)
    addiu v0, zero, -0x1
    bne v1, v0, L004B31DC
    nop
    lwc1 $f1, 0x654(s3)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B31DC
    nop
    jal func_004B5820
    daddu a0, s3, zero
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    slti v0, v0, 0x2
    bnez v0, L004B31DC
    nop
    lw v1, 0x8(s1)
    lui v0, 0x1
    and v0, v1, v0
    beql v0, zero, L004B30A8
    andi v0, v1, 0x8000
    lbu v0, 0x618(s3)
    bnel v0, zero, L004B3024
    daddu v0, zero, zero
    lbu v0, 0x619(s3)
    bnez v0, L004B3020
    nop
    lwc1 $f1, 0x654(s3)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B3020
    nop
    b L004B3024
    daddiu v0, zero, 0x1
L004B3020:
    daddu v0, zero, zero
L004B3024:
    beqz v0, L004B30A4
    nop
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_00217920
    addiu a1, a1, 0x2EA0
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x108
    addiu a1, s3, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2FE8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x108
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x108(sp)
    jal func_004B4700
    daddu a0, s3, zero
    sw zero, 0x65C(s3)
    addiu v1, zero, 0x1
    lh v0, 0x678(s3)
    bne v0, v1, L004B3168
    sb v1, -0x46A4(gp)
    lbu v0, -0x46A8(gp)
    bnel v0, zero, L004B316C
    lbu v0, -0x46A4(gp)
    b L004B3168
    sb v1, -0x46A8(gp)
L004B30A4:
    andi v0, v1, 0x8000
L004B30A8:
    beqz v0, L004B3168
    nop
    lbu v0, 0x618(s3)
    bnel v0, zero, L004B30EC
    daddu v0, zero, zero
    lbu v0, 0x619(s3)
    bnez v0, L004B30E8
    nop
    lwc1 $f1, 0x654(s3)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B30E8
    nop
    b L004B30EC
    daddiu v0, zero, 0x1
L004B30E8:
    daddu v0, zero, zero
L004B30EC:
    beqz v0, L004B3168
    nop
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_00217920
    addiu a1, a1, 0x2EB8
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x100
    addiu a1, s3, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2FE8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x100(sp)
    jal func_004B4E10
    daddu a0, s3, zero
    sw zero, 0x65C(s3)
    addiu v1, zero, 0x1
    lh v0, 0x678(s3)
    bne v0, v1, L004B3168
    sb v1, -0x46A4(gp)
    lbu v0, -0x46A8(gp)
    bnez v0, L004B3168
    nop
    sb v1, -0x46A8(gp)
L004B3168:
    lbu v0, -0x46A4(gp)
L004B316C:
    beqz v0, L004B31DC
    nop
    jal func_004BA140
    daddu a0, s3, zero
    lh v0, 0x5CC(s3)
    bnez v0, L004B31DC
    nop
    sw zero, 0x654(s3)
    lui v0, 0x3F00
    sw v0, 0x658(s3)
    addiu v1, zero, 0x1
    sb v1, 0x618(s3)
    lh v0, 0x5CC(s3)
    bnel v0, zero, L004B31B4
    addiu v0, v0, 0x1
    b L004B31B8
    sh v1, 0x5CC(s3)
    addiu v0, v0, 0x1
L004B31B4:
    sh v0, 0x5CC(s3)
L004B31B8:
    lh v0, 0x678(s3)
    beql v0, zero, L004B31D0
    lbu v0, -0x46A8(gp)
    addiu v0, zero, 0x1
    sh v0, 0x67E(s3)
    lbu v0, -0x46A8(gp)
L004B31D0:
    beqz v0, L004B31DC
    nop
    sb zero, -0x46A4(gp)
L004B31DC:
    lh v0, 0x674(s3)
L004B31E0:
    sh v0, 0x676(s3)
    lh v0, 0x670(s3)
    bgez v0, L004B328C
    daddu s0, zero, zero
    lw v0, 0x8(s1)
    andi v0, v0, 0x1
    beql v0, zero, L004B3290
    lbu v0, -0x46A8(gp)
    lbu v0, 0x618(s3)
    bnel v0, zero, L004B323C
    daddu v0, zero, zero
    lbu v0, 0x619(s3)
    bnez v0, L004B3238
    nop
    lwc1 $f1, 0x654(s3)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B3238
    nop
    b L004B323C
    daddiu v0, zero, 0x1
L004B3238:
    daddu v0, zero, zero
L004B323C:
    beqz v0, L004B328C
    nop
    lh v1, 0x678(s3)
    daddu a0, s3, zero
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x50
    bnez v0, L004B328C
    nop
    addiu v0, zero, -0x1
    addiu s2, zero, 0x1
    sh v0, 0x674(s3)
    daddiu s0, zero, 0x1
    addiu v0, zero, 0x2
    sb s2, -0x46A8(gp)
    sh v0, 0x676(s3)
    sw zero, 0x65C(s3)
L004B328C:
    lbu v0, -0x46A8(gp)
L004B3290:
    beqz v0, L004B33FC
    nop
    lwc1 $f1, 0x65C(s3)
    lui v0, 0x40A0
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1t L004B33FC
    nop
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s3, 0x1CC
    addiu a1, a1, 0x3000
    jal func_00217440
    addiu a2, a2, 0x2DA0
    bnez v0, L004B3394
    nop
    lui a1, 0x80
    addiu a0, s3, 0x1CC
    jal func_00217A50
    addiu a1, a1, 0x3010
    bnez v0, L004B3394
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xF8
    addiu a1, s3, 0x1CC
    addiu a2, a2, 0x3000
    addiu a3, a3, 0x2DA0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF8(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xF0
    addiu a1, s3, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2DA0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF0(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xE8
    addiu a1, s3, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2DA0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
L004B3394:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s3, 0x1CC
    addiu a1, a1, 0x3000
    jal func_00217530
    addiu a2, a2, 0x2DA0
    beqz v0, L004B33FC
    nop
    lui a1, 0x80
    addiu a0, s3, 0x1CC
    jal func_002178B0
    addiu a1, a1, 0x3000
    lui a1, 0x80
    addiu a0, s3, 0x1CC
    jal func_002178B0
    addiu a1, a1, 0x3010
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EA0
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EB8
    sw zero, 0x65C(s3)
    sb zero, -0x46A8(gp)
L004B33FC:
    bnel s2, zero, L004B35F4
    lh v0, 0x676(s3)
    lh v0, 0x676(s3)
    beq s2, v0, L004B34B8
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xE0
    addiu a1, s3, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2DA0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE0(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xD8
    addiu a1, s3, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2DA0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD8(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xD0
    addiu a1, s3, 0x1CC
    addiu a2, a2, 0x3000
    addiu a3, a3, 0x2DA0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD0(sp)
L004B34B8:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s3, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217530
    addiu a2, a2, 0x2DA0
    beqz v0, L004B3548
    nop
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s3, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217530
    addiu a2, a2, 0x2DA0
    beqz v0, L004B3548
    nop
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_00217A50
    addiu a1, a1, 0x2EB8
    bnez v0, L004B3520
    nop
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EB8
L004B3520:
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_00217A50
    addiu a1, a1, 0x2EA0
    bnez v0, L004B3548
    nop
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EA0
L004B3548:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s3, 0x1CC
    addiu a1, a1, 0x3000
    jal func_00217530
    addiu a2, a2, 0x2DA0
    beqz v0, L004B3588
    nop
    lui a1, 0x80
    addiu a0, s3, 0x1CC
    jal func_002178B0
    addiu a1, a1, 0x3000
    lui a1, 0x80
    addiu a0, s3, 0x1CC
    jal func_002178B0
    addiu a1, a1, 0x3010
L004B3588:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s3, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217530
    addiu a2, a2, 0x2FE8
    beqz v0, L004B35B8
    nop
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EB8
L004B35B8:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s3, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217530
    addiu a2, a2, 0x2FE8
    beql v0, zero, L004B3C1C
    ld ra, 0x40(sp)
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EA0
    b L004B3C18
    nop
    lh v0, 0x676(s3)
L004B35F4:
    beq s2, v0, L004B374C
    nop
    jal func_004B5820
    daddu a0, s3, zero
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    slti v0, v0, 0x2
    bnez v0, L004B36B0
    nop
    beqz s0, L004B36B0
    nop
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_00217920
    addiu a1, a1, 0x2EA0
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xC8
    addiu a1, s3, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2D70
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_00217920
    addiu a1, a1, 0x2EB8
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xC0
    addiu a1, s3, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2D70
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC0(sp)
L004B36B0:
    lui a1, 0x80
    addiu a0, s3, 0x1CC
    jal func_00217920
    addiu a1, a1, 0x3000
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xB8
    addiu a1, s3, 0x1CC
    addiu a2, a2, 0x3000
    addiu a3, a3, 0x2D70
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB8(sp)
    lui a1, 0x80
    addiu a0, s3, 0x1CC
    jal func_00217920
    addiu a1, a1, 0x3010
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xB0
    addiu a1, s3, 0x1CC
    addiu a2, a2, 0x3010
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
    addiu v1, zero, -0x1
    b L004B3C18
    sh v1, 0x676(s3)
L004B374C:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s3, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217530
    addiu a2, a2, 0x2FE8
    bnez v0, L004B378C
    nop
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s3, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217530
    addiu a2, a2, 0x2FE8
    beql v0, zero, L004B3840
    daddu a0, s3, zero
L004B378C:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s3, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217440
    addiu a2, a2, 0x2DA0
    bnez v0, L004B37E4
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xA8
    addiu a1, s3, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
L004B37E4:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s3, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217440
    addiu a2, a2, 0x2DA0
    bnez v0, L004B383C
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xA0
    addiu a1, s3, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
L004B383C:
    daddu a0, s3, zero
L004B3840:
    jal func_004B44B0
    nop
    lbu v1, 0x619(s3)
    beql v1, zero, L004B38D8
    lh v1, 0x670(s3)
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s3, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217440
    addiu a2, a2, 0x2EC8
    bnez v0, L004B3894
    nop
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s3, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217440
    addiu a2, a2, 0x2EC8
    beqz v0, L004B38D4
    nop
L004B3894:
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EB8
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EA0
    lui a1, 0x80
    addiu a0, s3, 0x1CC
    jal func_002178B0
    addiu a1, a1, 0x3000
    lui a1, 0x80
    addiu a0, s3, 0x1CC
    jal func_002178B0
    addiu a1, a1, 0x3010
L004B38D4:
    lh v1, 0x670(s3)
L004B38D8:
    sh v1, 0x672(s3)
    lw v1, 0x624(s3)
    bnel v1, zero, L004B391C
    lbu v1, -0x46A8(gp)
    lbu v1, 0x618(s3)
    bnel v1, zero, L004B3918
    sh s2, 0x670(s3)
    daddu v0, zero, zero
    addiu a0, s3, 0x12C
    dsll32 a3, v0, 24
    addiu a1, s3, 0x240
    dsra32 a3, a3, 24
    jal func_004224B0
    addiu a2, sp, 0x130
    daddu s2, v0, zero
    sh s2, 0x670(s3)
L004B3918:
    lbu v1, -0x46A8(gp)
L004B391C:
    bnez v1, L004B3960
    nop
    lbu v1, -0x46A4(gp)
    beqz v1, L004B3960
    nop
    lbu v1, 0x619(s3)
    beqz v1, L004B3960
    nop
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EB8
    lui a1, 0x80
    addiu a0, s3, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EA0
    sb zero, -0x46A4(gp)
L004B3960:
    bgezl s2, L004B3990
    lh v0, 0x672(s3)
    lh v1, 0x672(s3)
    beq s2, v1, L004B3C18
    nop
    jal func_004B44B0
    daddu a0, s3, zero
    addiu v1, zero, -0x1
    sh v1, 0x670(s3)
    b L004B3C18
    nop
    lh v0, 0x672(s3)
L004B3990:
    beql s2, v0, L004B39E0
    sll v0, s2, 2
    sll v0, s2, 2
    lui a3, 0x80
    addu v0, v0, sp
    addiu a1, s3, 0x240
    lw a2, 0x130(v0)
    addiu a0, sp, 0x98
    addiu a3, a3, 0x2EB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    b L004B3C18
    nop
    sll v0, s2, 2
L004B39E0:
    lui a2, 0x80
    addu v0, v0, sp
    addiu a0, s3, 0x240
    addiu s0, v0, 0x130
    lw a1, 0x0(s0)
    jal func_00217530
    addiu a2, a2, 0x2EB0
    bnel v0, zero, L004B3A40
    lw a2, 0x0(s0)
    lw a1, 0x0(s0)
    lui a2, 0x80
    addiu a0, s3, 0x240
    jal func_00217530
    addiu a2, a2, 0x2FE8
    bnez v0, L004B3A3C
    nop
    lw a1, 0x0(s0)
    lui a2, 0x80
    addiu a0, s3, 0x240
    jal func_00217440
    addiu a2, a2, 0x2EC8
    beql v0, zero, L004B3A74
    lw a1, 0x0(s0)
L004B3A3C:
    lw a2, 0x0(s0)
L004B3A40:
    lui a3, 0x80
    addiu a0, sp, 0x90
    addiu a1, s3, 0x240
    addiu a3, a3, 0x2FF0
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
    lw a1, 0x0(s0)
L004B3A74:
    lui a2, 0x80
    addiu a0, s3, 0x240
    jal func_00217440
    addiu a2, a2, 0x2FE8
    bnez v0, L004B3C18
    nop
    lw a1, 0x0(s0)
    lui a2, 0x80
    addiu a0, s3, 0x240
    jal func_00217440
    addiu a2, a2, 0x2DA0
    beql v0, zero, L004B3AB4
    lw v1, 0x8(s1)
    b L004B3C18
    nop
    lw v1, 0x8(s1)
L004B3AB4:
    andi v1, v1, 0x1
    beqz v1, L004B3C18
    nop
    lbu v1, 0x5C0(s3)
    beqz v1, L004B3C18
    nop
    lbu v1, 0x618(s3)
    bnel v1, zero, L004B3B08
    daddu v1, zero, zero
    lbu v1, 0x619(s3)
    bnez v1, L004B3B04
    nop
    lwc1 $f1, 0x654(s3)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B3B04
    nop
    b L004B3B08
    daddiu v1, zero, 0x1
L004B3B04:
    daddu v1, zero, zero
L004B3B08:
    beqz v1, L004B3C18
    nop
    lh v1, 0x678(s3)
    daddu a0, s3, zero
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x50
    bnez v0, L004B3C18
    nop
    lw a2, 0x0(s0)
    lui a3, 0x80
    addiu a0, sp, 0x88
    addiu a1, s3, 0x240
    addiu a3, a3, 0x2FE8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    lh v1, 0x5CC(s3)
    bnez v1, L004B3C18
    nop
    jal func_004BA140
    daddu a0, s3, zero
    bnel s2, zero, L004B3B9C
    daddu a0, s3, zero
    jal func_004B4E10
    daddu a0, s3, zero
    b L004B3BA8
    lh a0, 0x678(s3)
    daddu a0, s3, zero
L004B3B9C:
    jal func_004B4700
    nop
    lh a0, 0x678(s3)
L004B3BA8:
    addiu v1, zero, 0x1
    bnel a0, v1, L004B3BD8
    sw zero, 0x654(s3)
    lbu v1, -0x46A8(gp)
    bnez v1, L004B3BD4
    nop
    addiu a0, zero, -0x1
    addiu v1, zero, 0x2
    sh a0, 0x674(s3)
    sh v1, 0x676(s3)
    sw zero, 0x65C(s3)
L004B3BD4:
    sw zero, 0x654(s3)
L004B3BD8:
    lui v1, 0x3F00
    sw v1, 0x658(s3)
    addiu a0, zero, 0x1
    sb a0, 0x618(s3)
    lh v1, 0x5CC(s3)
    bnel v1, zero, L004B3C00
    addiu v1, v1, 0x1
    b L004B3C04
    sh a0, 0x5CC(s3)
    addiu v1, v1, 0x1
L004B3C00:
    sh v1, 0x5CC(s3)
L004B3C04:
    lh v1, 0x678(s3)
    beqz v1, L004B3C18
    nop
    addiu v1, zero, 0x1
    sh v1, 0x67E(s3)
L004B3C18:
    ld ra, 0x40(sp)
L004B3C1C:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x140
}
#pragma schedule on

