/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00217440(void);
extern "C" void func_00218D20(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_0040E580(void);
extern "C" void func_0040E5D0(void);
extern "C" void func_0041FE80(void);
extern "C" void func_00420340(void);
extern "C" void func_00420540(void);
extern "C" void func_004B8030(void);
extern "C" void func_004BD9A0(void);
extern "C" void func_004BDD30(void);
extern "C" void func_004BE290(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void MediaViewer_PrevItemPage(void) {
    addiu sp, sp, -0x100
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu a0, zero, zero
    jal func_004BD9A0
    sq s0, 0x0(sp)
    jal func_004BDD30
    daddu a0, zero, zero
    jal func_0040E580
    nop
    daddu a0, v0, zero
    jal func_0040E5D0
    daddu a1, zero, zero
    jal func_004BE290
    daddu a0, zero, zero
    sh zero, 0x682(s3)
    daddu s0, zero, zero
L004B7100:
    jal func_00420340
    nop
    jal func_00420540
    daddu a0, v0, zero
    lh a1, 0x678(s3)
    lui a0, 0x80
    addiu a0, a0, 0x2D20
    lh v1, 0x664(s3)
    sll a2, a1, 1
    addu a0, a0, a2
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004B7150
    dsll32 v1, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 v1, v1, 16
L004B7150:
    daddu a0, v0, zero
    dsra32 v1, v1, 16
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, s0, v0
    jal func_0041FE80
    andi a2, v0, 0xFFFF
    sll v1, s0, 2
    addu v1, v1, sp
    addiu s0, s0, 0x1
    sw v0, 0xA0(v1)
    slti v0, s0, 0xC
    bnez v0, L004B7100
    nop
    lh v0, 0x664(s3)
    lui v1, 0x80
    addiu v1, v1, 0x2D20
    addiu v0, v0, -0x1
    sh v0, 0x664(s3)
    lh a0, 0x678(s3)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    sll a0, a0, 1
    addu v1, v1, a0
    lh v1, 0x0(v1)
    slt at, v0, v1
    beql at, zero, L004B71CC
    daddu s2, zero, zero
    sh v1, 0x664(s3)
    daddu s2, zero, zero
L004B71CC:
    lui a1, 0x80
    addiu a2, s2, 0x1
    addiu a0, sp, 0x60
    jal func_00681230
    addiu a1, a1, 0x3060
    lui a1, 0x80
    addiu a2, s2, 0x1
    addiu a0, sp, 0x50
    jal func_00681230
    addiu a1, a1, 0x30A8
    lui a2, 0x80
    addiu a0, s3, 0x1CC
    addiu a1, sp, 0x50
    jal func_00217440
    addiu a2, a2, 0x2DA0
    bnez v0, L004B7244
    nop
    lui a3, 0x80
    addiu a0, sp, 0xF0
    addiu a1, s3, 0x1CC
    addiu a2, sp, 0x50
    addiu a3, a3, 0x2DA0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF0(sp)
L004B7244:
    jal func_00420340
    nop
    jal func_00420540
    daddu a0, v0, zero
    lh a1, 0x678(s3)
    lui a0, 0x80
    addiu a0, a0, 0x2D20
    lh v1, 0x664(s3)
    sll a2, a1, 1
    addu a0, a0, a2
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004B7294
    dsll32 v1, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 v1, v1, 16
L004B7294:
    daddu a0, v0, zero
    dsra32 v1, v1, 16
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, s2, v0
    jal func_0041FE80
    andi a2, v0, 0xFFFF
    sll s1, s2, 2
    daddu s0, v0, zero
    addu a0, s1, sp
    addiu v1, s0, -0x1
    addiu a0, a0, 0x70
    sltiu at, v1, 0x2
    beqz at, L004B72E0
    sw v0, 0x0(a0)
    daddu a0, s3, zero
    jal func_004B8030
    daddu a1, s2, zero
L004B72E0:
    addu v0, s1, sp
    addiu a0, zero, 0x1
    lw v1, 0xA0(v0)
    beqz v1, L004B7300
    daddiu a2, zero, 0x1
    beql v1, a0, L004B7304
    addiu v0, zero, 0x1
    daddu a2, zero, zero
L004B7300:
    addiu v0, zero, 0x1
L004B7304:
    beqz s0, L004B7318
    daddiu a1, zero, 0x1
    beql s0, v0, L004B731C
    addiu v0, zero, 0x2
    daddu a1, zero, zero
L004B7318:
    addiu v0, zero, 0x2
L004B731C:
    beq v1, v0, L004B7334
    daddiu a0, zero, 0x1
    addiu v0, zero, 0x3
    beql v1, v0, L004B7338
    addiu v0, zero, 0x2
    daddu a0, zero, zero
L004B7334:
    addiu v0, zero, 0x2
L004B7338:
    beq s0, v0, L004B7350
    daddiu v1, zero, 0x1
    addiu v0, zero, 0x3
    beq s0, v0, L004B7350
    nop
    daddu v1, zero, zero
L004B7350:
    beqz a2, L004B739C
    nop
    beqz a1, L004B739C
    nop
    lui a3, 0x80
    addiu a0, sp, 0xE8
    addiu a1, s3, 0x1CC
    addiu a2, sp, 0x60
    addiu a3, a3, 0x3100
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
    b L004B747C
    lh a2, 0x664(s3)
L004B739C:
    beqz a2, L004B73E8
    nop
    beqz v1, L004B73E8
    nop
    lui a3, 0x80
    addiu a0, sp, 0xE0
    addiu a1, s3, 0x1CC
    addiu a2, sp, 0x60
    addiu a3, a3, 0x3110
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE0(sp)
    b L004B7478
    nop
L004B73E8:
    beqz a0, L004B7434
    nop
    beqz a1, L004B7434
    nop
    lui a3, 0x80
    addiu a0, sp, 0xD8
    addiu a1, s3, 0x1CC
    addiu a2, sp, 0x60
    addiu a3, a3, 0x3120
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD8(sp)
    b L004B7478
    nop
L004B7434:
    beqz a0, L004B7478
    nop
    beqz v1, L004B7478
    nop
    lui a3, 0x80
    addiu a0, sp, 0xD0
    addiu a1, s3, 0x1CC
    addiu a2, sp, 0x60
    addiu a3, a3, 0x3130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD0(sp)
L004B7478:
    lh a2, 0x664(s3)
L004B747C:
    lui a1, 0x80
    addiu v0, s2, 0x1
    addiu a0, sp, 0xFC
    addiu a1, a1, 0x2DC0
    sll v1, a2, 1
    addu v1, v1, a2
    sll v1, v1, 2
    jal func_00681230
    addu a2, v0, v1
    lui a2, 0x80
    addiu a0, s3, 0x1CC
    addiu a1, sp, 0x60
    addiu a2, a2, 0x2DC8
    jal func_00218D20
    addiu a3, sp, 0xFC
    addiu s2, s2, 0x1
    slti v1, s2, 0xC
    bnez v1, L004B71CC
    nop
    addiu v1, zero, 0x1
    sb v1, 0x611(s3)
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on
/* MediaViewer_PrevItemPage was func_004B70B0 (address 0x004B70B0); evidence: analysis/naming/names.csv */
