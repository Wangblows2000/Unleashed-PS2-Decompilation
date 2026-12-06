/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_000FD190(void);
extern "C" void func_00216E00(void);
extern "C" void func_00216F00(void);
extern "C" void func_00217140(void);
extern "C" void func_00217220(void);
extern "C" void func_002172B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00218A70(void);
extern "C" void func_00218D20(void);
extern "C" void func_002194A0(void);
extern "C" void func_00222FE0(void);
extern "C" void LoadNcpFilesFromArchive(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C4060(void);
extern "C" void func_0033F5D0(void);
extern "C" void func_00345A40(void);
extern "C" void func_004AFC70(void);
extern "C" void func_004B2000(void);
extern "C" void func_004BDD20(void);
extern "C" void func_004BDD30(void);
extern "C" void func_004BE280(void);
extern "C" void func_00539F80(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_004B8240(void) {
    addiu sp, sp, -0x60
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    sq s0, 0x0(sp)
    addiu s2, s1, 0x17C
    addiu a1, s1, 0x1A0
    jal LoadNcpFilesFromArchive
    daddu a0, s2, zero
    addiu s0, s1, 0x18C
    addiu a1, s1, 0x2B8
    jal LoadNcpFilesFromArchive
    daddu a0, s0, zero
    lui a1, 0x80
    daddu a0, s2, zero
    jal func_00222FE0
    addiu a1, a1, 0x3140
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s1, 0x1CC
    lui a1, 0x80
    daddu a0, s0, zero
    jal func_00222FE0
    addiu a1, a1, 0x3150
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s1, 0x2E4
    jal func_000FD190
    addiu a0, s1, 0x1A0
    jal func_000FD190
    addiu a0, s1, 0x2B8
    jal func_00216F00
    addiu a0, s1, 0x1CC
    jal func_00217140
    addiu a0, s1, 0x1CC
    jal func_00217220
    addiu a0, s1, 0x1CC
    jal func_00216F00
    addiu a0, s1, 0x2E4
    jal func_00217140
    addiu a0, s1, 0x2E4
    jal func_00217220
    addiu a0, s1, 0x2E4
    lui a1, 0x80
    addiu a0, s1, 0x1CC
    jal func_00217920
    addiu a1, a1, 0x2DA8
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x58
    addiu a1, s1, 0x1CC
    addiu a2, a2, 0x2DA8
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x58
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x58(sp)
    lh a3, 0x678(s1)
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x1CC
    addiu a1, a1, 0x2DA8
    jal func_00218A70
    addiu a2, a2, 0x2DB8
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
    bgezl v0, L004B8394
    dsll32 v1, v0, 16
    negu v0, v0
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    dsll32 v1, v0, 16
L004B8394:
    lh a0, 0x66A(s1)
    dsra32 v1, v1, 16
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, a0, v0
    dsll32 a0, v0, 16
    jal func_004BDD30
    dsra32 a0, a0, 16
    lh v1, 0x678(s1)
    addiu a0, zero, 0x1
    bnel v1, a0, L004B83E8
    addiu v0, zero, 0x3
    jal func_004BDD20
    nop
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    addiu v0, v0, 0x1
    dsll32 a0, v0, 16
    b L004B840C
    dsra32 a0, a0, 16
L004B83E8:
    bnel v1, v0, L004B8410
    dsll32 a2, a0, 16
    jal func_004BE280
    nop
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    addiu v0, v0, 0x1
    dsll32 a0, v0, 16
    dsra32 a0, a0, 16
L004B840C:
    dsll32 a2, a0, 16
L004B8410:
    lui a1, 0x80
    dsra32 a2, a2, 16
    addiu a0, sp, 0x50
    jal func_00681230
    addiu a1, a1, 0x2DC0
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x1CC
    addiu a1, a1, 0x2DA8
    addiu a2, a2, 0x2DC8
    jal func_00218D20
    addiu a3, sp, 0x50
    daddu a0, s1, zero
    jal func_004B2000
    addiu a1, sp, 0x40
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x1CC
    addiu a1, a1, 0x3000
    addiu a2, a2, 0x2D90
    jal func_00218D20
    addiu a3, sp, 0x40
    sb zero, 0x61F(s1)
    addiu v0, zero, 0x7FFF
    lh v1, 0x5CC(s1)
    bnel v1, v0, L004B8488
    lbu v0, 0x60C(s1)
    addiu v0, zero, 0x1
    sb v0, 0x5C0(s1)
    lbu v0, 0x60C(s1)
L004B8488:
    beql v0, zero, L004B849C
    lw a0, 0x2B4(s1)
    jal func_004AFC70
    daddu a0, s1, zero
    lw a0, 0x2B4(s1)
L004B849C:
    bnel a0, zero, L004B8530
    addiu a1, s1, 0x288
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beqz v0, L004B8528
    daddu s0, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L004B850C
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L004B84FC
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x8A
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, -0x7BD0
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L004B84FC:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L004B850C:
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a0, s0, zero
    addiu a1, s1, 0x288
    jal func_0033F5D0
    daddu a2, v0, zero
    daddu s0, v0, zero
L004B8528:
    b L004B8538
    sw s0, 0x2B4(s1)
L004B8530:
    jal func_00345A40
    nop
L004B8538:
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004B8590
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004B8580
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
L004B8580:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004B8590:
    addiu a1, zero, 0x1
    lw v0, 0x8(v0)
    lw a0, 0x1AC(v0)
    jal func_002C4060
    daddu a2, zero, zero
    jal func_002172B0
    addiu a0, s1, 0x2E4
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

