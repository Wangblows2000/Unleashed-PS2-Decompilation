/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_00217600(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_003432D0(void);
extern "C" void func_00343A90(void);
extern "C" void func_0041FDC0(void);
extern "C" void func_0041FE80(void);
extern "C" void func_00420340(void);
extern "C" void func_00420540(void);
extern "C" void func_004224E0(void);
extern "C" void func_004AFA00(void);
extern "C" void func_004B00A0(void);
extern "C" void func_004B1680(void);
extern "C" void MediaViewer_GetOpenMotionName(void);
extern "C" void MediaViewer_GetSelectMotionName(void);
extern "C" void func_004BA140(void);
extern "C" void func_004BA2E0(void);
extern "C" void func_004BA3B0(void);
extern "C" void func_00539F80(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_004B6000(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, -0x52B0(gp)
    bnez v0, L004B606C
    daddu s0, a0, zero
    lb v0, -0x533C(gp)
    bnez v0, L004B6060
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
L004B6060:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L004B606C:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    lbu v1, 0x60E(s0)
    bnez v1, L004B6220
    daddu s1, v0, zero
    daddu s1, zero, zero
L004B6084:
    lui a1, 0x80
    addiu a2, s1, 0x1
    addiu a0, sp, 0x50
    jal func_00681230
    addiu a1, a1, 0x3060
    jal func_00420340
    nop
    jal func_00420540
    daddu a0, v0, zero
    lh a1, 0x678(s0)
    lui a0, 0x80
    addiu a0, a0, 0x2D20
    lh v1, 0x664(s0)
    sll a2, a1, 1
    addu a0, a0, a2
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004B60E8
    dsll32 v1, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 v1, v1, 16
L004B60E8:
    daddu a0, v0, zero
    dsra32 v1, v1, 16
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, s1, v0
    jal func_0041FE80
    andi a2, v0, 0xFFFF
    daddu s2, v0, zero
    daddu a0, s0, zero
    jal MediaViewer_GetOpenMotionName
    daddu a1, s2, zero
    addiu a0, s0, 0x1CC
    addiu a1, sp, 0x50
    jal func_00217530
    daddu a2, v0, zero
    beql v0, zero, L004B61C0
    addiu s1, s1, 0x1
    addiu t0, zero, 0x1
    addu v1, s0, s1
    bnez s2, L004B617C
    sb t0, 0x600(v1)
    lui a3, 0x80
    addiu a0, sp, 0xB0
    addiu a1, s0, 0x1CC
    addiu a2, sp, 0x50
    addiu a3, a3, 0x3090
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
    b L004B61BC
    nop
L004B617C:
    bne s2, t0, L004B61BC
    nop
    lui a3, 0x80
    addiu a0, sp, 0xA8
    addiu a1, s0, 0x1CC
    addiu a2, sp, 0x50
    jal func_002194A0
    addiu a3, a3, 0x3098
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    jal func_004BA3B0
    daddu a0, s0, zero
L004B61BC:
    addiu s1, s1, 0x1
L004B61C0:
    slti v1, s1, 0xC
    bnez v1, L004B6084
    nop
    sh zero, 0x682(s0)
    daddu a0, zero, zero
    addu v1, s0, a0
L004B61D8:
    lbu v1, 0x600(v1)
    beql v1, zero, L004B61F4
    addiu a0, a0, 0x1
    lh v1, 0x682(s0)
    addiu v1, v1, 0x1
    sh v1, 0x682(s0)
    addiu a0, a0, 0x1
L004B61F4:
    slti v1, a0, 0xC
    bnel v1, zero, L004B61D8
    addu v1, s0, a0
    lh a0, 0x682(s0)
    addiu v1, zero, 0xC
    bnel a0, v1, L004B6BF8
    ld ra, 0x40(sp)
    addiu v1, zero, 0x1
    sb v1, 0x60E(s0)
    b L004B6BF4
    sb v1, 0x610(s0)
L004B6220:
    b L004B63F4
    daddu s2, zero, zero
L004B6228:
    lui a1, 0x80
    addiu a2, s2, 0x1
    addiu a0, sp, 0x50
    jal func_00681230
    addiu a1, a1, 0x3060
    jal func_00420340
    nop
    jal func_00420540
    daddu a0, v0, zero
    lh a1, 0x678(s0)
    lui a0, 0x80
    addiu a0, a0, 0x2D20
    lh v1, 0x664(s0)
    sll a2, a1, 1
    addu a0, a0, a2
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004B628C
    dsll32 v1, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 v1, v1, 16
L004B628C:
    daddu a0, v0, zero
    dsra32 v1, v1, 16
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, s2, v0
    jal func_0041FE80
    andi a2, v0, 0xFFFF
    addiu v1, zero, 0x1
    bne v0, v1, L004B638C
    nop
    lui a2, 0x80
    addiu a0, s0, 0x1CC
    addiu a1, sp, 0x50
    jal func_00217530
    addiu a2, a2, 0x3098
    beqz v0, L004B6BF4
    nop
    jal func_00420340
    nop
    jal func_00420540
    daddu a0, v0, zero
    lh a1, 0x678(s0)
    lui a0, 0x80
    addiu a0, a0, 0x2D20
    lh v1, 0x664(s0)
    sll a2, a1, 1
    addu a0, a0, a2
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004B6324
    dsll32 v1, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 v1, v1, 16
L004B6324:
    daddu a0, v0, zero
    dsra32 v1, v1, 16
    addiu a3, zero, 0x2
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, s2, v0
    jal func_0041FDC0
    andi a2, v0, 0xFFFF
    lui a3, 0x80
    addiu a0, sp, 0xA0
    addiu a1, s0, 0x1CC
    addiu a2, sp, 0x50
    addiu a3, a3, 0x30A0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
    mtc1 zero, $f12
    addiu a0, s0, 0x1CC
    jal func_00217600
    addiu a1, sp, 0x50
L004B638C:
    lui a1, 0x80
    addiu a2, s2, 0x1
    addiu a0, sp, 0xB8
    jal func_00681230
    addiu a1, a1, 0x30A8
    lui a2, 0x80
    addiu a0, s0, 0x1CC
    addiu a1, sp, 0xB8
    jal func_00217530
    addiu a2, a2, 0x30B8
    beql v0, zero, L004B63F4
    addiu s2, s2, 0x1
    lui a3, 0x80
    addiu a0, sp, 0x98
    addiu a1, s0, 0x1CC
    addiu a2, sp, 0xB8
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    addiu s2, s2, 0x1
L004B63F4:
    slti v1, s2, 0xC
    bnez v1, L004B6228
    nop
    lh v1, 0x66E(s0)
    bgez v1, L004B6BF4
    nop
    lh a0, 0x66A(s0)
    addiu v1, zero, 0x1
    sh a0, 0x66C(s0)
    sb v1, 0x621(s0)
    lw v1, 0x624(s0)
    bnez v1, L004B6480
    addiu s3, zero, -0x2
    lui a2, 0x80
    addiu a0, s0, 0x12C
    addiu a1, s0, 0x1CC
    addiu a2, a2, 0x3060
    jal func_004224E0
    addiu a3, zero, 0xC
    daddu s3, v0, zero
    bgezl s3, L004B645C
    sb zero, 0x621(s0)
    addiu v1, zero, 0x1
    b L004B6480
    sb v1, 0x621(s0)
    sb zero, 0x621(s0)
L004B645C:
    addiu a0, zero, -0x1
    sh s3, 0x66A(s0)
    addiu v1, zero, -0x2
    sh a0, 0x666(s0)
    sh zero, 0x668(s0)
    sb zero, 0x612(s0)
    sh a0, 0x670(s0)
    sh v1, 0x672(s0)
    sb zero, 0x614(s0)
L004B6480:
    lbu v1, 0x621(s0)
    beql v1, zero, L004B6500
    lbu v1, 0x613(s0)
    lbu v1, 0x610(s0)
    bnel v1, zero, L004B64AC
    lbu v1, 0x612(s0)
    jal func_004B1680
    daddu a0, s0, zero
    b L004B64FC
    daddu s3, v0, zero
    lbu v1, 0x612(s0)
L004B64AC:
    bnel v1, zero, L004B64E4
    lw v1, 0x624(s0)
    lbu v1, 0x614(s0)
    bnez v1, L004B64FC
    nop
    jal func_004AFA00
    daddu a0, s0, zero
    dsll32 s3, v0, 16
    sh v0, 0x66A(s0)
    addiu v1, zero, -0x3
    dsra32 s3, s3, 16
    b L004B64FC
    sh v1, 0x66C(s0)
    lw v1, 0x624(s0)
L004B64E4:
    beqz v1, L004B64FC
    nop
    sh zero, 0x66C(s0)
    dsll32 s3, zero, 16
    dsra32 s3, s3, 16
    sh zero, 0x66A(s0)
L004B64FC:
    lbu v1, 0x613(s0)
L004B6500:
    bnel v1, zero, L004B6534
    lw a0, 0x284(s0)
    lbu v1, 0x611(s0)
    bnez v1, L004B6530
    nop
    lbu v1, 0x612(s0)
    bnez v1, L004B6530
    nop
    jal func_004B00A0
    daddu a0, s0, zero
    b L004B6554
    lbu v1, 0x611(s0)
L004B6530:
    lw a0, 0x284(s0)
L004B6534:
    beqz a0, L004B6550
    nop
    jal func_00343A90
    daddu a1, zero, zero
    sb zero, 0x615(s0)
    jal func_003432D0
    lw a0, 0x284(s0)
L004B6550:
    lbu v1, 0x611(s0)
L004B6554:
    bnez v1, L004B6BF4
    nop
    bgezl s3, L004B66CC
    lh v1, 0x66C(s0)
    addiu v0, zero, -0x1
    daddu s2, zero, zero
    sh v0, 0x66E(s0)
L004B6570:
    lui a1, 0x80
    addiu a2, s2, 0x1
    addiu a0, sp, 0x50
    jal func_00681230
    addiu a1, a1, 0x3060
    jal func_00420340
    nop
    jal func_00420540
    daddu a0, v0, zero
    lh a1, 0x678(s0)
    lui a0, 0x80
    addiu a0, a0, 0x2D20
    lh v1, 0x664(s0)
    sll a2, a1, 1
    addu a0, a0, a2
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004B65D4
    dsll32 v1, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 v1, v1, 16
L004B65D4:
    daddu a0, v0, zero
    dsra32 v1, v1, 16
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, s2, v0
    jal func_0041FE80
    andi a2, v0, 0xFFFF
    bnez v0, L004B664C
    nop
    lui a2, 0x80
    addiu a0, s0, 0x1CC
    addiu a1, sp, 0x50
    jal func_00217440
    addiu a2, a2, 0x3090
    bnez v0, L004B664C
    nop
    lui a3, 0x80
    addiu a0, sp, 0x90
    addiu a1, s0, 0x1CC
    addiu a2, sp, 0x50
    addiu a3, a3, 0x3090
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
L004B664C:
    lui a2, 0x80
    addiu a0, s0, 0x1CC
    addiu a1, sp, 0x50
    jal func_00217440
    addiu a2, a2, 0x30C0
    beql v0, zero, L004B66B0
    addiu s2, s2, 0x1
    lui a3, 0x80
    addiu a0, sp, 0x88
    addiu a1, s0, 0x1CC
    addiu a2, sp, 0x50
    addiu a3, a3, 0x30A0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    mtc1 zero, $f12
    addiu a0, s0, 0x1CC
    jal func_00217600
    addiu a1, sp, 0x50
    addiu s2, s2, 0x1
L004B66B0:
    slti v1, s2, 0xC
    bnez v1, L004B6570
    nop
    lbu v1, 0x610(s0)
    beqz v1, L004B6BF4
    nop
    lh v1, 0x66C(s0)
L004B66CC:
    beql v1, s3, L004B6918
    lbu v1, 0x610(s0)
    daddu s1, zero, zero
L004B66D8:
    lui a1, 0x80
    addiu a2, s1, 0x1
    addiu a0, sp, 0x50
    jal func_00681230
    addiu a1, a1, 0x3060
    lh v0, 0x66A(s0)
    bne s1, v0, L004B67C0
    nop
    jal func_00420340
    nop
    jal func_00420540
    daddu a0, v0, zero
    lh a1, 0x678(s0)
    lui a0, 0x80
    addiu a0, a0, 0x2D20
    lh v1, 0x664(s0)
    sll a2, a1, 1
    addu a0, a0, a2
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004B6748
    dsll32 v1, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 v1, v1, 16
L004B6748:
    daddu a0, v0, zero
    dsra32 v1, v1, 16
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, s1, v0
    jal func_0041FE80
    andi a2, v0, 0xFFFF
    daddu a0, s0, zero
    jal MediaViewer_GetSelectMotionName
    daddu a1, v0, zero
    daddu a3, v0, zero
    addiu a0, sp, 0x80
    addiu a1, s0, 0x1CC
    addiu a2, sp, 0x50
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    lbu v1, 0x621(s0)
    beql v1, zero, L004B68F4
    addiu s1, s1, 0x1
    jal func_004BA2E0
    daddu a0, s0, zero
    b L004B68F0
    nop
L004B67C0:
    jal func_00420340
    nop
    jal func_00420540
    daddu a0, v0, zero
    lh a1, 0x678(s0)
    lui a0, 0x80
    addiu a0, a0, 0x2D20
    lh v1, 0x664(s0)
    sll a2, a1, 1
    addu a0, a0, a2
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004B6810
    dsll32 v1, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 v1, v1, 16
L004B6810:
    daddu a0, v0, zero
    dsra32 v1, v1, 16
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, s1, v0
    jal func_0041FE80
    andi a2, v0, 0xFFFF
    bnez v0, L004B6890
    nop
    lui a2, 0x80
    addiu a0, s0, 0x1CC
    addiu a1, sp, 0x50
    jal func_00217440
    addiu a2, a2, 0x3090
    bnez v0, L004B68F0
    nop
    lui a3, 0x80
    addiu a0, sp, 0x78
    addiu a1, s0, 0x1CC
    addiu a2, sp, 0x50
    addiu a3, a3, 0x3090
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    b L004B68F0
    nop
L004B6890:
    lui a2, 0x80
    addiu a0, s0, 0x1CC
    addiu a1, sp, 0x50
    jal func_00217440
    addiu a2, a2, 0x30A0
    bnez v0, L004B68F0
    nop
    lui a3, 0x80
    addiu a0, sp, 0x70
    addiu a1, s0, 0x1CC
    addiu a2, sp, 0x50
    addiu a3, a3, 0x30A0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x70(sp)
    mtc1 zero, $f12
    addiu a0, s0, 0x1CC
    jal func_00217600
    addiu a1, sp, 0x50
L004B68F0:
    addiu s1, s1, 0x1
L004B68F4:
    slti v1, s1, 0xC
    bnez v1, L004B66D8
    nop
    lbu v1, 0x610(s0)
    beqz v1, L004B6BF4
    nop
    b L004B6BF4
    sb zero, 0x610(s0)
    lbu v1, 0x610(s0)
L004B6918:
    beql v1, zero, L004B6BE8
    daddu s2, zero, zero
    sb zero, 0x610(s0)
    daddu s2, zero, zero
    b L004B6BE8
    nop
L004B6930:
    lui a1, 0x80
    addiu a2, s2, 0x1
    addiu a0, sp, 0x50
    jal func_00681230
    addiu a1, a1, 0x3060
    lui a2, 0x80
    addiu a0, s0, 0x1CC
    addiu a1, sp, 0x50
    jal func_00217530
    addiu a2, a2, 0x30D0
    beql v0, zero, L004B6998
    lh v1, 0x66E(s0)
    lui a3, 0x80
    addiu a0, sp, 0x68
    addiu a1, s0, 0x1CC
    addiu a2, sp, 0x50
    addiu a3, a3, 0x30E0
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    lh v1, 0x66E(s0)
L004B6998:
    bgezl v1, L004B6BE8
    addiu s2, s2, 0x1
    lw v1, 0x8(s1)
    andi v1, v1, 0x1
    beqz v1, L004B6BE4
    nop
    lbu v1, 0x618(s0)
    bnel v1, zero, L004B69D4
    daddu v1, zero, zero
    lbu v1, 0x619(s0)
    bnez v1, L004B69D0
    nop
    b L004B69D4
    daddiu v1, zero, 0x1
L004B69D0:
    daddu v1, zero, zero
L004B69D4:
    beqz v1, L004B6BE4
    nop
    bne s2, s3, L004B6BE4
    nop
    lui a2, 0x80
    addiu a0, s0, 0x1CC
    addiu a1, sp, 0x50
    jal func_00217440
    addiu a2, a2, 0x30F0
    bnez v0, L004B6BE4
    nop
    jal func_00420340
    nop
    jal func_00420540
    daddu a0, v0, zero
    lh a1, 0x678(s0)
    lui a0, 0x80
    addiu a0, a0, 0x2D20
    lh v1, 0x664(s0)
    sll a2, a1, 1
    addu a0, a0, a2
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004B6A50
    dsll32 v1, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 v1, v1, 16
L004B6A50:
    daddu a0, v0, zero
    dsra32 v1, v1, 16
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, s2, v0
    jal func_0041FE80
    andi a2, v0, 0xFFFF
    addiu v1, zero, 0x2
    beql v0, v1, L004B6AFC
    daddu a0, s0, zero
    jal func_00420340
    nop
    jal func_00420540
    daddu a0, v0, zero
    lh a1, 0x678(s0)
    lui a0, 0x80
    addiu a0, a0, 0x2D20
    lh v1, 0x664(s0)
    sll a2, a1, 1
    addu a0, a0, a2
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004B6ACC
    dsll32 v1, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 v1, v1, 16
L004B6ACC:
    daddu a0, v0, zero
    dsra32 v1, v1, 16
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, s2, v0
    jal func_0041FE80
    andi a2, v0, 0xFFFF
    addiu v1, zero, 0x3
    bne v0, v1, L004B6BE4
    nop
    daddu a0, s0, zero
L004B6AFC:
    jal func_004BA140
    nop
    jal func_00420340
    sh s2, 0x66E(s0)
    jal func_00420540
    daddu a0, v0, zero
    lh a1, 0x678(s0)
    lui a0, 0x80
    addiu a0, a0, 0x2D20
    lh v1, 0x664(s0)
    sll a2, a1, 1
    addu a0, a0, a2
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004B6B54
    dsll32 v1, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 v1, v1, 16
L004B6B54:
    daddu a0, v0, zero
    dsra32 v1, v1, 16
    addiu a3, zero, 0x3
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, s2, v0
    jal func_0041FDC0
    andi a2, v0, 0xFFFF
    lui a3, 0x80
    addiu a0, sp, 0x60
    addiu a1, s0, 0x1CC
    addiu a2, sp, 0x50
    addiu a3, a3, 0x30F0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x60(sp)
    lh a0, 0x678(s0)
    addiu v1, zero, 0x2
    beq a0, v1, L004B6BF4
    nop
    lh v1, 0x5CC(s0)
    bnel v1, zero, L004B6BD8
    addiu v1, v1, 0x1
    addiu v1, zero, 0x1
    b L004B6BDC
    sh v1, 0x5CC(s0)
    addiu v1, v1, 0x1
L004B6BD8:
    sh v1, 0x5CC(s0)
L004B6BDC:
    b L004B6BF4
    nop
L004B6BE4:
    addiu s2, s2, 0x1
L004B6BE8:
    slti v1, s2, 0xC
    bnez v1, L004B6930
    nop
L004B6BF4:
    ld ra, 0x40(sp)
L004B6BF8:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

