/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6500(void);
extern "C" void func_000D6BD0(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_00216E00(void);
extern "C" void func_00216E60(void);
extern "C" void func_00216E70(void);
extern "C" void func_00216F00(void);
extern "C" void func_00217140(void);
extern "C" void func_00217220(void);
extern "C" void func_00217530(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217A50(void);
extern "C" void func_00218A70(void);
extern "C" void func_00218D20(void);
extern "C" void func_002194A0(void);
extern "C" void func_00222FD0(void);
extern "C" void func_00222FE0(void);
extern "C" void LoadNcpFilesFromArchive(void);
extern "C" void func_00223570(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C0BE0(void);
extern "C" void func_002C1850(void);
extern "C" void func_002C1FC0(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C4060(void);
extern "C" void func_0033F5D0(void);
extern "C" void func_003432D0(void);
extern "C" void func_00343A90(void);
extern "C" void func_00345A40(void);
extern "C" void func_004224A0(void);
extern "C" void MediaViewer_OpenBaseScenes(void);
extern "C" void func_004AFC70(void);
extern "C" void func_004AFD90(void);
extern "C" void func_004B0640(void);
extern "C" void func_004B0CB0(void);
extern "C" void func_004B8240(void);
extern "C" void func_004B85D0(void);
extern "C" void func_004B86A0(void);
extern "C" void func_004BD210(void);
extern "C" void func_004BD990(void);
extern "C" void func_004BDA40(void);
extern "C" void func_004BDBA0(void);
extern "C" void func_004BDD20(void);
extern "C" void func_004BE280(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067ECC8(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_004BB5A0(void) {
    addiu sp, sp, -0x60
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lh a1, 0x67A(a0)
    bnez a1, L004BB6A8
    daddu s1, a0, zero
    lh v1, 0x66E(s1)
    bltzl v1, L004BC148
    ld ra, 0x20(sp)
    daddu s0, zero, zero
L004BB5CC:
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
    beql v0, zero, L004BB694
    addiu s0, s0, 0x1
    sb zero, 0x60E(s1)
    addiu v0, zero, -0x1
    sh v0, 0x66E(s1)
    lui v1, 0x3F00
    lh a0, 0x67A(s1)
    addiu v0, zero, 0x1
    addiu a0, a0, 0x1
    sh a0, 0x67A(s1)
    sw zero, 0x654(s1)
    sw v1, 0x658(s1)
    sb v0, 0x618(s1)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004BB680
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004BB670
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
L004BB670:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004BB680:
    addiu a1, zero, 0x1E
    lw a0, 0x8(v0)
    jal func_002C1FC0
    daddu a2, zero, zero
    addiu s0, s0, 0x1
L004BB694:
    slti v1, s0, 0xC
    bnez v1, L004BB5CC
    nop
    b L004BC144
    nop
L004BB6A8:
    addiu t0, zero, 0x1
    bnel a1, t0, L004BB7C4
    addiu v1, zero, 0x2
    lbu v1, 0x618(s1)
    bnez v1, L004BC144
    nop
    lw v1, -0x4698(gp)
    addiu v1, v1, 0x1
    slti at, v1, 0x6
    bnez at, L004BC144
    sw v1, -0x4698(gp)
    lui a1, 0x80
    addiu a0, s1, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217A50
    sw zero, -0x4698(gp)
    bnez v0, L004BB700
    nop
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EB8
L004BB700:
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_00217A50
    addiu a1, a1, 0x2EA0
    bnel v0, zero, L004BB72C
    sb zero, 0x615(s1)
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EA0
    sb zero, 0x615(s1)
L004BB72C:
    lw a0, 0x284(s1)
    beql a0, zero, L004BB760
    addiu a0, s1, 0x258
    jal func_00343A90
    daddu a1, zero, zero
    jal func_003432D0
    lw a0, 0x284(s1)
    lw v1, 0x284(s1)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x284(s1)
    addiu a0, s1, 0x258
L004BB760:
    jal func_000FD610
    nop
    beql v0, zero, L004BB77C
    addiu a0, s1, 0x1CC
    jal func_000FD190
    addiu a0, s1, 0x258
    addiu a0, s1, 0x1CC
L004BB77C:
    jal func_00216E60
    nop
    beql v0, zero, L004BB7AC
    addiu a0, s1, 0x17C
    jal func_00216E70
    addiu a0, s1, 0x1CC
    addiu a0, s1, 0x17C
    jal func_00223570
    addiu a1, s1, 0x1A0
    jal func_000FD190
    addiu a0, s1, 0x1A0
    addiu a0, s1, 0x17C
L004BB7AC:
    jal func_00222FD0
    nop
    lh v1, 0x67A(s1)
    addiu v1, v1, 0x1
    b L004BC144
    sh v1, 0x67A(s1)
L004BB7C4:
    bnel a1, v1, L004BB834
    addiu v1, zero, 0x3
    daddu a3, t0, zero
    addiu a0, s1, 0x1A0
    addiu a1, zero, 0x2C
    addiu a2, zero, 0xB
    jal func_000FD460
    daddu t0, zero, zero
    addiu a0, s1, 0x2B8
    addiu a1, zero, 0x2B
    addiu a2, zero, 0xB
    addiu a3, zero, 0x1
    jal func_000FD460
    daddu t0, zero, zero
    lbu v0, 0x60C(s1)
    bnel v0, zero, L004BB81C
    lh a1, 0x688(s1)
    daddu a0, s1, zero
    jal func_004B0640
    addiu a1, zero, -0x1
    b L004BB828
    lh v1, 0x67A(s1)
L004BB81C:
    jal func_004B0640
    daddu a0, s1, zero
    lh v1, 0x67A(s1)
L004BB828:
    addiu v1, v1, 0x1
    b L004BC144
    sh v1, 0x67A(s1)
L004BB834:
    bnel a1, v1, L004BB8AC
    addiu v1, zero, 0x4
    jal func_000FD610
    addiu a0, s1, 0x1A0
    beql v0, zero, L004BB88C
    daddu v1, zero, zero
    jal func_000FD610
    addiu a0, s1, 0x2B8
    beqz v0, L004BB888
    nop
    jal func_004BD210
    addiu a0, s1, 0x2FC
    beqz v0, L004BB888
    nop
    jal func_000FD610
    addiu a0, s1, 0x288
    andi v1, v0, 0xFF
    beqz v1, L004BB888
    nop
    b L004BB88C
    daddiu v1, zero, 0x1
L004BB888:
    daddu v1, zero, zero
L004BB88C:
    beqz v1, L004BC144
    nop
    jal func_004B8240
    daddu a0, s1, zero
    lh v1, 0x67A(s1)
    addiu v1, v1, 0x1
    b L004BC144
    sh v1, 0x67A(s1)
L004BB8AC:
    bnel a1, v1, L004BB9EC
    addiu v1, zero, 0x5
    jal func_000FD610
    addiu a0, s1, 0x288
    andi v0, v0, 0xFF
    beql v0, zero, L004BB910
    lh v1, 0x678(s1)
    lw a0, 0x2B4(s1)
    beqz a0, L004BB90C
    nop
    jal func_00343A90
    daddu a1, zero, zero
    jal func_003432D0
    lw a0, 0x2B4(s1)
    jal func_004B0CB0
    daddu a0, s1, zero
    lbu v0, 0x60C(s1)
    beqz v0, L004BB90C
    nop
    lw a0, 0x2B4(s1)
    jal func_00343A90
    addiu a1, zero, 0x1
    addiu v0, zero, 0x1
    sb v0, 0x616(s1)
L004BB90C:
    lh v1, 0x678(s1)
L004BB910:
    addiu a0, zero, 0x1
    bnel v1, a0, L004BB93C
    addiu v0, zero, 0x3
    jal func_004BDD20
    nop
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    addiu v0, v0, 0x1
    dsll32 a0, v0, 16
    b L004BB960
    dsra32 a0, a0, 16
L004BB93C:
    bnel v1, v0, L004BB964
    dsll32 a2, a0, 16
    jal func_004BE280
    nop
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    addiu v0, v0, 0x1
    dsll32 a0, v0, 16
    dsra32 a0, a0, 16
L004BB960:
    dsll32 a2, a0, 16
L004BB964:
    lui a1, 0x80
    dsra32 a2, a2, 16
    addiu a0, sp, 0x40
    jal func_00681230
    addiu a1, a1, 0x2DC0
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x1CC
    addiu a1, a1, 0x2DA8
    addiu a2, a2, 0x2DC8
    jal func_00218D20
    addiu a3, sp, 0x40
    lh a0, 0x678(s1)
    addiu v1, zero, 0x3
    bnel a0, v1, L004BB9C4
    sb zero, 0x60D(s1)
    lw a0, 0x2B4(s1)
    beqz a0, L004BB9C0
    nop
    jal func_00343A90
    addiu a1, zero, 0x1
    addiu v1, zero, 0x1
    sb v1, 0x616(s1)
L004BB9C0:
    sb zero, 0x60D(s1)
L004BB9C4:
    lui a1, 0x3F80
    lh a2, 0x67A(s1)
    lui a0, 0x3F00
    addiu v1, zero, 0x1
    addiu a2, a2, 0x1
    sh a2, 0x67A(s1)
    sw a1, 0x654(s1)
    sw a0, 0x658(s1)
    b L004BC144
    sb v1, 0x619(s1)
L004BB9EC:
    bnel a1, v1, L004BBB44
    addiu v1, zero, 0x6
    lbu v1, 0x619(s1)
    bnez v1, L004BC144
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x58
    addiu a1, s1, 0x2E4
    addiu a2, a2, 0x2E90
    jal func_002194A0
    addiu a3, a3, 0x2D70
    lui v0, 0x85
    addiu a0, sp, 0x58
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x58(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x50
    addiu a1, s1, 0x2E4
    addiu a2, a2, 0x3160
    addiu a3, a3, 0x2D70
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x50(sp)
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
    bgezl v0, L004BBAAC
    dsll32 a0, v0, 16
    negu v0, v0
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    dsll32 a0, v0, 16
L004BBAAC:
    lh a1, 0x66A(s1)
    dsra32 a0, a0, 16
    lw v0, -0x5298(gp)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, a1, v1
    dsll32 s0, v1, 16
    bnez v0, L004BBB1C
    dsra32 s0, s0, 16
    lb v0, -0x5328(gp)
    bnez v0, L004BBB10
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
L004BBB10:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
L004BBB1C:
    lw a0, -0x5298(gp)
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a1, s0, zero
    jal func_004BDBA0
    daddu a0, v0, zero
    lh v1, 0x67A(s1)
    addiu v1, v1, 0x1
    b L004BC144
    sh v1, 0x67A(s1)
L004BBB44:
    bnel a1, v1, L004BBD88
    addiu v1, zero, 0x7
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x2E4
    addiu a1, a1, 0x2E90
    jal func_00217530
    addiu a2, a2, 0x2D70
    beqz v0, L004BBC2C
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x48
    addiu a1, s1, 0x2E4
    addiu a2, a2, 0x2E90
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x48
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x48(sp)
    lw a0, 0x2B4(s1)
    beql a0, zero, L004BBBC4
    lw v0, -0x4D0C(gp)
    jal func_00343A90
    addiu a1, zero, 0x1
    addiu v0, zero, 0x1
    sb v0, 0x616(s1)
    lw v0, -0x4D0C(gp)
L004BBBC4:
    bnel v0, zero, L004BBC18
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004BBC08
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
L004BBC08:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004BBC18:
    addiu a1, zero, 0x1
    lw v0, 0x8(v0)
    lw a0, 0x1AC(v0)
    jal func_002C4060
    daddu a2, zero, zero
L004BBC2C:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x2E4
    addiu a1, a1, 0x3160
    jal func_00217530
    addiu a2, a2, 0x2DA0
    beql v0, zero, L004BBD50
    lbu v0, 0x619(s1)
    lbu v1, 0x61F(s1)
    beqz v1, L004BBD4C
    nop
    lh a0, 0x678(s1)
    bnel a0, zero, L004BBC8C
    addiu v1, zero, 0x1
    jal func_004BD990
    nop
    dsll32 a0, v0, 16
    addiu v1, zero, 0xC
    dsra32 a0, a0, 16
    div a0, v1
    mflo v1
    dsll32 v1, v1, 16
    b L004BBD24
    dsra32 v1, v1, 16
L004BBC8C:
    bnel a0, v1, L004BBCC0
    addiu v1, zero, 0x2
    jal func_004BDD20
    nop
    dsll32 a0, v0, 16
    addiu v1, zero, 0xC
    dsra32 a0, a0, 16
    addiu a0, a0, 0x60
    div a0, v1
    mflo v1
    dsll32 v1, v1, 16
    b L004BBD24
    dsra32 v1, v1, 16
L004BBCC0:
    bnel a0, v1, L004BBCF4
    addiu v1, zero, 0x3
    jal func_004BDA40
    nop
    dsll32 a0, v0, 16
    addiu v1, zero, 0xC
    dsra32 a0, a0, 16
    addiu a0, a0, 0x90
    div a0, v1
    mflo v1
    dsll32 v1, v1, 16
    b L004BBD24
    dsra32 v1, v1, 16
L004BBCF4:
    bnel a0, v1, L004BBD24
    daddu v1, zero, zero
    jal func_004BE280
    nop
    dsll32 a0, v0, 16
    addiu v1, zero, 0xC
    dsra32 a0, a0, 16
    addiu a0, a0, 0xB4
    div a0, v1
    mflo v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
L004BBD24:
    sh v1, 0x664(s1)
    lui a0, 0x3F00
    lh a1, 0x67A(s1)
    addiu v1, zero, 0x1
    addiu a1, a1, 0x1
    sh a1, 0x67A(s1)
    sw zero, 0x654(s1)
    sw a0, 0x658(s1)
    b L004BC144
    sb v1, 0x618(s1)
L004BBD4C:
    lbu v0, 0x619(s1)
L004BBD50:
    beql v0, zero, L004BBD78
    daddu a0, s1, zero
    lw a0, 0x2B4(s1)
    beql a0, zero, L004BBD70
    addiu v0, zero, 0x1
    jal func_00343A90
    addiu a1, zero, 0x1
    addiu v0, zero, 0x1
L004BBD70:
    sb v0, 0x616(s1)
    daddu a0, s1, zero
L004BBD78:
    jal func_004B86A0
    nop
    b L004BC144
    nop
L004BBD88:
    bnel a1, v1, L004BBE24
    addiu v1, zero, 0x8
    lbu v1, 0x618(s1)
    bnez v1, L004BC144
    nop
    lw v1, -0x4694(gp)
    addiu v1, v1, 0x1
    slti at, v1, 0x6
    bnez at, L004BC144
    sw v1, -0x4694(gp)
    jal func_004B85D0
    sw zero, -0x4694(gp)
    sb zero, 0x616(s1)
    lw a0, 0x2B4(s1)
    beql a0, zero, L004BBDF0
    addiu a0, s1, 0x288
    jal func_00343A90
    daddu a1, zero, zero
    jal func_003432D0
    lw a0, 0x2B4(s1)
    lw v1, 0x2B4(s1)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x2B4(s1)
    addiu a0, s1, 0x288
L004BBDF0:
    jal func_000FD610
    nop
    beql v0, zero, L004BBE0C
    addiu a0, zero, 0x8
    jal func_000FD190
    addiu a0, s1, 0x288
    addiu a0, zero, 0x8
L004BBE0C:
    jal func_000D6500
    nop
    lh v1, 0x67A(s1)
    addiu v1, v1, 0x1
    b L004BC144
    sh v1, 0x67A(s1)
L004BBE24:
    bnel a1, v1, L004BBE84
    addiu v1, zero, 0x9
    daddu a3, t0, zero
    addiu a0, s1, 0x1A0
    addiu a1, zero, 0x2A
    addiu a2, zero, 0xB
    jal func_000FD460
    daddu t0, zero, zero
    lbu v0, 0x60C(s1)
    bnel v0, zero, L004BBE64
    lh a1, 0x688(s1)
    daddu a0, s1, zero
    jal func_004AFD90
    addiu a1, zero, -0x1
    b L004BBE78
    lh v1, 0x67A(s1)
L004BBE64:
    jal func_004AFD90
    daddu a0, s1, zero
    jal func_004AFC70
    daddu a0, s1, zero
    lh v1, 0x67A(s1)
L004BBE78:
    addiu v1, v1, 0x1
    b L004BC144
    sh v1, 0x67A(s1)
L004BBE84:
    bne a1, v1, L004BC144
    nop
    jal func_000FD610
    addiu a0, s1, 0x1A0
    andi v1, v0, 0xFF
    beqz v1, L004BC144
    nop
    jal func_000FD610
    addiu a0, s1, 0x258
    andi v1, v0, 0xFF
    beqz v1, L004BC144
    nop
    addiu s0, s1, 0x17C
    addiu a1, s1, 0x1A0
    jal LoadNcpFilesFromArchive
    daddu a0, s0, zero
    jal func_000FD190
    addiu a0, s1, 0x1A0
    lui a1, 0x80
    daddu a0, s0, zero
    jal func_00222FE0
    addiu a1, a1, 0x2D30
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s1, 0x1CC
    jal func_00216F00
    addiu a0, s1, 0x1CC
    jal func_00217140
    addiu a0, s1, 0x1CC
    jal func_00217220
    addiu a0, s1, 0x1CC
    jal MediaViewer_OpenBaseScenes
    daddu a0, s1, zero
    lw v0, 0x284(s1)
    bnel v0, zero, L004BBFA0
    sb zero, 0x615(s1)
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beqz v0, L004BBF98
    daddu s0, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L004BBF7C
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L004BBF6C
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
L004BBF6C:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L004BBF7C:
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a0, s0, zero
    addiu a1, s1, 0x258
    jal func_0033F5D0
    daddu a2, v0, zero
    daddu s0, v0, zero
L004BBF98:
    b L004BBFB8
    sw s0, 0x284(s1)
L004BBFA0:
    lw a0, 0x284(s1)
    jal func_00343A90
    daddu a1, zero, zero
    lw a0, 0x284(s1)
    jal func_00345A40
    addiu a1, s1, 0x258
L004BBFB8:
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_00217A50
    addiu a1, a1, 0x2EB8
    bnez v0, L004BBFE0
    nop
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EB8
L004BBFE0:
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_00217A50
    addiu a1, a1, 0x2EA0
    bnel v0, zero, L004BC00C
    lw v0, -0x4D0C(gp)
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EA0
    lw v0, -0x4D0C(gp)
L004BC00C:
    bnel v0, zero, L004BC060
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004BC050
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
L004BC050:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004BC060:
    jal func_002C1850
    lw a0, 0x8(v0)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004BC0C0
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004BC0B0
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
L004BC0B0:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004BC0C0:
    addiu a1, zero, 0x42
    lw a0, 0x8(v0)
    jal func_002C0BE0
    daddu a2, zero, zero
    sh zero, 0x67A(s1)
    addiu v0, zero, 0x1
    sb v0, 0x60D(s1)
    lui a1, 0x80
    sb zero, 0x60E(s1)
    lui a2, 0x80
    sb zero, 0x5C0(s1)
    addiu a0, s1, 0x1CC
    lh a3, 0x678(s1)
    addiu a1, a1, 0x2D40
    jal func_00218A70
    addiu a2, a2, 0x2D78
    addiu a0, s1, 0x600
    daddu a1, zero, zero
    addiu a2, zero, 0xC
    jal func_0067ECC8
    sh zero, 0x682(s1)
    lui v1, 0x3F80
    lui a0, 0x3F00
    sw v1, 0x654(s1)
    addiu v1, zero, 0x1
    sw a0, 0x658(s1)
    sb v1, 0x619(s1)
    lw v1, 0x624(s1)
    bnez v1, L004BC144
    nop
    addiu a0, s1, 0x12C
    jal func_004224A0
    daddu a1, zero, zero
L004BC144:
    ld ra, 0x20(sp)
L004BC148:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

