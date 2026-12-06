/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000FD190(void);
extern "C" void func_00216E00(void);
extern "C" void func_00216F00(void);
extern "C" void func_00217140(void);
extern "C" void func_00217220(void);
extern "C" void func_002172B0(void);
extern "C" void func_00218A70(void);
extern "C" void func_00218D20(void);
extern "C" void func_002194A0(void);
extern "C" void func_00222FE0(void);
extern "C" void LoadNcpFilesFromArchive(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_004B1EA0(void);
extern "C" void func_004BDD20(void);
extern "C" void func_004BE280(void);
extern "C" void func_004BE290(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_004B8DF0(void) {
    addiu sp, sp, -0x70
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    addiu s2, s0, 0x17C
    addiu a1, s0, 0x1A0
    jal LoadNcpFilesFromArchive
    daddu a0, s2, zero
    addiu s1, s0, 0x18C
    addiu a1, s0, 0x2B8
    jal LoadNcpFilesFromArchive
    daddu a0, s1, zero
    lui a1, 0x80
    daddu a0, s2, zero
    jal func_00222FE0
    addiu a1, a1, 0x3140
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0x1CC
    lui a1, 0x80
    daddu a0, s1, zero
    jal func_00222FE0
    addiu a1, a1, 0x3170
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0x2E4
    jal func_000FD190
    addiu a0, s0, 0x1A0
    jal func_000FD190
    addiu a0, s0, 0x2B8
    jal func_00216F00
    addiu a0, s0, 0x1CC
    jal func_00217140
    addiu a0, s0, 0x1CC
    jal func_00217220
    addiu a0, s0, 0x1CC
    jal func_00216F00
    addiu a0, s0, 0x2E4
    jal func_00217140
    addiu a0, s0, 0x2E4
    jal func_00217220
    addiu a0, s0, 0x2E4
    jal func_002172B0
    addiu a0, s0, 0x1CC
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x68
    addiu a1, s0, 0x1CC
    addiu a2, a2, 0x2DA8
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    lh a0, 0x678(s0)
    lui v1, 0x80
    addiu v1, v1, 0x2D20
    lh v0, 0x664(s0)
    sll a0, a0, 1
    addu v1, v1, a0
    lh v1, 0x0(v1)
    subu v0, v1, v0
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bgezl v0, L004B8F20
    dsll32 v1, v0, 16
    negu v0, v0
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    dsll32 v1, v0, 16
L004B8F20:
    lh a0, 0x66A(s0)
    dsra32 v1, v1, 16
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, a0, v0
    dsll32 a0, v0, 16
    jal func_004BE290
    dsra32 a0, a0, 16
    lh v1, 0x678(s0)
    addiu a0, zero, 0x1
    bnel v1, a0, L004B8F74
    addiu v0, zero, 0x3
    jal func_004BDD20
    nop
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    addiu v0, v0, 0x1
    dsll32 a0, v0, 16
    b L004B8F98
    dsra32 a0, a0, 16
L004B8F74:
    bnel v1, v0, L004B8F9C
    dsll32 a2, a0, 16
    jal func_004BE280
    nop
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    addiu v0, v0, 0x1
    dsll32 a0, v0, 16
    dsra32 a0, a0, 16
L004B8F98:
    dsll32 a2, a0, 16
L004B8F9C:
    lui a1, 0x80
    dsra32 a2, a2, 16
    addiu a0, sp, 0x50
    jal func_00681230
    addiu a1, a1, 0x2DC0
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x1CC
    addiu a1, a1, 0x2DA8
    addiu a2, a2, 0x2DC8
    jal func_00218D20
    addiu a3, sp, 0x50
    daddu a0, s0, zero
    jal func_004B1EA0
    addiu a1, sp, 0x40
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x1CC
    addiu a1, a1, 0x3000
    addiu a2, a2, 0x2D90
    jal func_00218D20
    addiu a3, sp, 0x40
    jal func_002172B0
    addiu a0, s0, 0x2E4
    lui a1, 0x80
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, s0, 0x2E4
    addiu a1, a1, 0x2E68
    addiu a2, a2, 0x3180
    jal func_00218D20
    addiu a3, a3, 0x3190
    lui a1, 0x80
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, s0, 0x2E4
    addiu a1, a1, 0x2E68
    addiu a2, a2, 0x3198
    jal func_00218D20
    addiu a3, a3, 0x3190
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x2E4
    addiu a1, a1, 0x2E68
    addiu a2, a2, 0x31A8
    jal func_00218A70
    addiu a3, zero, 0x1
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x60
    addiu a1, s0, 0x2E4
    addiu a2, a2, 0x2E68
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x60(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x58
    addiu a1, s0, 0x2E4
    addiu a2, a2, 0x31B0
    addiu a3, a3, 0x30B8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x58
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x58(sp)
    lh a0, 0x678(s0)
    lui v1, 0x80
    addiu v1, v1, 0x2D20
    lh v0, 0x664(s0)
    sll a0, a0, 1
    addu v1, v1, a0
    lh v1, 0x0(v1)
    subu v0, v1, v0
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bgezl v0, L004B9108
    dsll32 v1, v0, 16
    negu v0, v0
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    dsll32 v1, v0, 16
L004B9108:
    lui a1, 0x80
    dsra32 v1, v1, 16
    lui a2, 0x80
    sll v0, v1, 1
    lh a3, 0x66A(s0)
    addu v0, v0, v1
    addiu a0, s0, 0x2E4
    sll v0, v0, 2
    addiu a1, a1, 0x31B0
    addu v0, a3, v0
    addiu a2, a2, 0x31B8
    dsll32 a3, v0, 16
    jal func_00218A70
    dsra32 a3, a3, 16
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

