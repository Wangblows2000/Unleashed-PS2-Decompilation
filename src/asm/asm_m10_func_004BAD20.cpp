/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000FD190(void);
extern "C" void func_000FD610(void);
extern "C" void func_0010DB10(void);
extern "C" void func_00216E60(void);
extern "C" void func_00216E70(void);
extern "C" void func_00217220(void);
extern "C" void func_00217530(void);
extern "C" void func_00217920(void);
extern "C" void func_002194A0(void);
extern "C" void func_00223570(void);
extern "C" void MovieManager_Construct(void);
extern "C" void func_0023BC40(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C0BE0(void);
extern "C" void func_002C1850(void);
extern "C" void func_002C1FC0(void);
extern "C" void func_002C2510(void);
extern "C" void func_003432D0(void);
extern "C" void func_00343A90(void);
extern "C" void func_00364F90(void);
extern "C" void func_00365470(void);
extern "C" void func_0040E580(void);
extern "C" void func_0040E5D0(void);
extern "C" void func_0040E5F0(void);
extern "C" void func_0040E650(void);
extern "C" void func_004224A0(void);
extern "C" void func_004A2FC0(void);
extern "C" void func_004AF760(void);
extern "C" void func_004B9DC0(void);
extern "C" void func_004BD990(void);
extern "C" void func_004BDA40(void);
extern "C" void func_004BDA50(void);
extern "C" void func_004BDD20(void);
extern "C" void func_004BE280(void);
extern "C" void func_00539F80(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_004BAD20(void) {
    addiu sp, sp, -0x50
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v1, 0x618(a0)
    beqz v1, L004BAD64
    daddu s1, a0, zero
    lwc1 $f1, 0x654(s1)
    lui v1, 0x3F80
    mtc1 v1, $f0
    nop
    c.lt.s $f1, $f0
    bc1tl L004BAD68
    daddu v1, zero, zero
    sb zero, 0x618(s1)
    b L004BAD68
    daddiu v1, zero, 0x1
L004BAD64:
    daddu v1, zero, zero
L004BAD68:
    beql v1, zero, L004BB308
    lbu v1, 0x61B(s1)
    lbu v1, 0x622(s1)
    bnez v1, L004BB304
    nop
    lui v1, 0x3F80
    addiu v0, zero, 0x1
    sw v1, 0x654(s1)
    sw v1, 0x658(s1)
    sb v0, 0x619(s1)
    lbu v0, 0x61B(s1)
    beql v0, zero, L004BB0AC
    lh a0, 0x678(s1)
    jal func_004AF760
    daddu a0, s1, zero
    sb zero, 0x60E(s1)
    sb zero, 0x61B(s1)
    lbu v0, 0x61C(s1)
    beql v0, zero, L004BAEA0
    lw v0, 0x19C(s1)
    lh v1, 0x678(s1)
    bnel v1, zero, L004BADF0
    addiu v0, zero, 0x1
    jal func_004BD990
    nop
    dsll32 v1, v0, 16
    dsra32 v1, v1, 16
    addiu v0, zero, 0xC
    div v1, v0
    mflo v0
    dsll32 v0, v0, 16
    b L004BAE98
    dsra32 v0, v0, 16
    addiu v0, zero, 0x1
L004BADF0:
    bnel v1, v0, L004BAE28
    addiu v0, zero, 0x2
    jal func_004BDD20
    nop
    dsll32 v1, v0, 16
    dsra32 v1, v1, 16
    addiu v0, zero, 0xC
    addiu v1, v1, 0x60
    div v1, v0
    mflo v0
    dsll32 v0, v0, 16
    b L004BAE98
    dsra32 v0, v0, 16
    addiu v0, zero, 0x2
L004BAE28:
    bnel v1, v0, L004BAE60
    addiu v0, zero, 0x3
    jal func_004BDA40
    nop
    dsll32 v1, v0, 16
    dsra32 v1, v1, 16
    addiu v0, zero, 0xC
    addiu v1, v1, 0x90
    div v1, v0
    mflo v0
    dsll32 v0, v0, 16
    b L004BAE98
    dsra32 v0, v0, 16
    addiu v0, zero, 0x3
L004BAE60:
    bnel v1, v0, L004BAE98
    daddu v0, zero, zero
    jal func_004BE280
    nop
    dsll32 v1, v0, 16
    dsra32 v1, v1, 16
    addiu v0, zero, 0xC
    addiu v1, v1, 0xB4
    div v1, v0
    mflo v0
    dsll32 v0, v0, 16
    b L004BAE98
    dsra32 v0, v0, 16
    daddu v0, zero, zero
L004BAE98:
    sh v0, 0x664(s1)
    lw v0, 0x19C(s1)
L004BAEA0:
    beql v0, zero, L004BAF20
    addiu a0, s1, 0x2E4
    lw v0, -0x4EC0(gp)
    bnel v0, zero, L004BAF00
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L004BAEF0
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x8A
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, -0x7BB0
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L004BAEF0:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L004BAF00:
    jal func_0023BC40
    nop
    lw v1, 0x19C(s1)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x19C(s1)
    addiu a0, s1, 0x2E4
L004BAF20:
    jal func_00216E60
    nop
    beql v0, zero, L004BAF68
    daddu a0, s1, zero
    jal func_00217220
    addiu a0, s1, 0x2E4
    jal func_00216E70
    addiu a0, s1, 0x2E4
    jal func_000FD610
    addiu a0, s1, 0x2B8
    beqz v0, L004BAF64
    nop
    addiu a0, s1, 0x18C
    jal func_00223570
    addiu a1, s1, 0x2B8
    jal func_000FD190
    addiu a0, s1, 0x2B8
L004BAF64:
    daddu a0, s1, zero
L004BAF68:
    jal func_004B9DC0
    nop
    bnez v0, L004BB058
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004BAFD0
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004BAFC0
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7BF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004BAFC0:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004BAFD0:
    jal func_002C1850
    lw a0, 0x8(v0)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004BB030
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004BB020
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7BF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004BB020:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004BB030:
    addiu a1, zero, 0x42
    lw a0, 0x8(v0)
    jal func_002C0BE0
    daddu a2, zero, zero
    lw v0, 0x624(s1)
    bnez v0, L004BB058
    nop
    addiu a0, s1, 0x12C
    jal func_004224A0
    daddu a1, zero, zero
L004BB058:
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_00217920
    addiu a1, a1, 0x2EB8
    lui a2, 0x80
    lui a3, 0x80
    addiu a1, s1, 0x240
    addiu a0, sp, 0x48
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2D70
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x48
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x48(sp)
    b L004BB584
    ld ra, 0x20(sp)
    lh a0, 0x678(s1)
L004BB0AC:
    lui v1, 0x80
    addiu v1, v1, 0x2D20
    lh v0, 0x664(s1)
    sll a0, a0, 1
    addu v1, v1, a0
    lh v1, 0x0(v1)
    subu v0, v1, v0
    dsll32 s0, v0, 16
    dsra32 s0, s0, 16
    bgez s0, L004BB0E4
    nop
    negu v0, s0
    dsll32 s0, v0, 16
    dsra32 s0, s0, 16
L004BB0E4:
    jal func_0040E580
    nop
    dsll32 v1, s0, 16
    daddu a0, v0, zero
    dsra32 v1, v1, 16
    lh a1, 0x66A(s1)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, a1, v0
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    jal func_0040E5D0
    andi a1, v0, 0xFFFF
    lh a0, 0x678(s1)
    lui v1, 0x80
    addiu v1, v1, 0x2D20
    lh v0, 0x664(s1)
    sll a0, a0, 1
    addu v1, v1, a0
    lh v1, 0x0(v1)
    subu v0, v1, v0
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bgezl v0, L004BB15C
    dsll32 v1, v0, 16
    negu v0, v0
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    dsll32 v1, v0, 16
L004BB15C:
    lh a0, 0x66A(s1)
    dsra32 v1, v1, 16
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, a0, v0
    dsll32 a0, v0, 16
    jal func_004BDA50
    dsra32 a0, a0, 16
    sh zero, 0x68A(s1)
    lhu v0, 0x68A(s1)
    addiu v0, v0, 0x1
    jal func_0040E580
    sh v0, 0x68A(s1)
    lhu a1, 0x68A(s1)
    jal func_0040E5F0
    daddu a0, v0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0xE
    lh a1, 0x678(s1)
    lui a0, 0x80
    addiu a0, a0, 0x2D20
    lh v1, 0x664(s1)
    sll a1, a1, 1
    addu a0, a0, a1
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004BB1F4
    dsll32 a1, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 a1, v1, 16
L004BB1F4:
    lui a0, 0x80
    dsra32 a1, a1, 16
    lh a2, 0x66A(s1)
    sll v1, a1, 1
    addiu a0, a0, 0x2C20
    addu a1, v1, a1
    sll a1, a1, 2
    addiu v1, zero, -0x1
    addu a1, a2, a1
    dsll32 a1, a1, 16
    dsra32 a1, a1, 16
    sll a1, a1, 1
    addu a0, a0, a1
    lh a1, 0x0(a0)
    bne a1, v1, L004BB2F4
    nop
    lbu v1, 0x61B(s1)
    bnel v1, zero, L004BB2EC
    addiu v1, zero, -0x1
    addiu v0, zero, 0x1
    sb v0, 0x61B(s1)
    sb v0, 0x61C(s1)
    sh v0, 0x680(s1)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004BB2A8
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004BB298
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7BF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004BB298:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004BB2A8:
    jal func_002C1850
    lw a0, 0x8(v0)
    lw v1, 0x624(s1)
    bnel v1, zero, L004BB2CC
    lw a0, 0x284(s1)
    addiu a0, s1, 0x12C
    jal func_004224A0
    addiu a1, zero, 0x1
    lw a0, 0x284(s1)
L004BB2CC:
    beqz a0, L004BB2E8
    nop
    jal func_00343A90
    daddu a1, zero, zero
    sb zero, 0x615(s1)
    jal func_003432D0
    lw a0, 0x284(s1)
L004BB2E8:
    addiu v1, zero, -0x1
L004BB2EC:
    b L004BB580
    sh v1, 0x66E(s1)
L004BB2F4:
    lui a0, 0x88
    sh v1, 0x66E(s1)
    jal func_0010DB10
    addiu a0, a0, -0x850
L004BB304:
    lbu v1, 0x61B(s1)
L004BB308:
    beql v1, zero, L004BB4AC
    lh v1, 0x66E(s1)
    lw a0, 0x19C(s1)
    bnez a0, L004BB324
    nop
    b L004BB340
    daddu v1, zero, zero
L004BB324:
    jal func_004A2FC0
    nop
    beql v0, zero, L004BB340
    daddu v1, zero, zero
    b L004BB340
    daddiu v1, zero, 0x1
    daddu v1, zero, zero
L004BB340:
    beqz v1, L004BB580
    nop
    lw v0, 0x19C(s1)
    beql v0, zero, L004BB3CC
    addiu a0, s1, 0x2E4
    lw v0, -0x4EC0(gp)
    bnel v0, zero, L004BB3AC
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L004BB39C
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x8A
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, -0x7BB0
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L004BB39C:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L004BB3AC:
    jal func_0023BC40
    nop
    lw v1, 0x19C(s1)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x19C(s1)
    addiu a0, s1, 0x2E4
L004BB3CC:
    jal func_00216E60
    nop
    beql v0, zero, L004BB414
    sw zero, 0x654(s1)
    jal func_00217220
    addiu a0, s1, 0x2E4
    jal func_00216E70
    addiu a0, s1, 0x2E4
    jal func_000FD610
    addiu a0, s1, 0x2B8
    beqz v0, L004BB410
    nop
    addiu a0, s1, 0x18C
    jal func_00223570
    addiu a1, s1, 0x2B8
    jal func_000FD190
    addiu a0, s1, 0x2B8
L004BB410:
    sw zero, 0x654(s1)
L004BB414:
    lui v0, 0x3FC0
    sw v0, 0x658(s1)
    addiu v0, zero, 0x1
    sb v0, 0x618(s1)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004BB47C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004BB46C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7BF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004BB46C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004BB47C:
    addiu a1, zero, 0x9
    lw a0, 0x8(v0)
    jal func_002C1FC0
    daddu a2, zero, zero
    jal func_0040E580
    nop
    daddu a0, v0, zero
    jal func_0040E650
    daddu a1, zero, zero
    b L004BB580
    nop
    lh v1, 0x66E(s1)
L004BB4AC:
    bltz v1, L004BB580
    nop
    daddu s0, zero, zero
L004BB4B8:
    lui a1, 0x80
    addiu a2, s0, 0x1
    addiu a0, sp, 0x30
    jal func_00681230
    addiu a1, a1, 0x3060
    lui a2, 0x80
    addiu a0, s1, 0x1CC
    addiu a1, sp, 0x30
    jal func_00217530
    addiu a2, a2, 0x30F0
    beql v0, zero, L004BB574
    addiu s0, s0, 0x1
    lbu v1, 0x618(s1)
    bnez v1, L004BB570
    nop
    sw zero, 0x654(s1)
    lui v0, 0x3F00
    sw v0, 0x658(s1)
    addiu v0, zero, 0x1
    sb v0, 0x618(s1)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004BB560
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004BB550
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7BF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004BB550:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004BB560:
    addiu a1, zero, 0x3C
    lw a0, 0x8(v0)
    jal func_002C1FC0
    daddu a2, zero, zero
L004BB570:
    addiu s0, s0, 0x1
L004BB574:
    slti v1, s0, 0xC
    bnez v1, L004BB4B8
    nop
L004BB580:
    ld ra, 0x20(sp)
L004BB584:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

