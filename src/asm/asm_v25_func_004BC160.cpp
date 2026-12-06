/* ASM FALLBACK: 2 C attempts did not reproduce the original */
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
extern "C" void func_00222FD0(void);
extern "C" void func_00222FE0(void);
extern "C" void LoadNcpFilesFromArchive(void);
extern "C" void func_00223570(void);
extern "C" void func_0033F5D0(void);
extern "C" void func_003432D0(void);
extern "C" void func_00343A90(void);
extern "C" void func_00345A40(void);
extern "C" void func_004224A0(void);
extern "C" void MediaViewer_OpenBaseScenes(void);
extern "C" void func_004AFC70(void);
extern "C" void func_004AFD90(void);
extern "C" void func_004B8DF0(void);
extern "C" void func_004B9160(void);
extern "C" void func_004B9230(void);
extern "C" void func_004BD210(void);
extern "C" void func_004BE100(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067ECC8(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_004BC160(void) {
    addiu sp, sp, -0x40
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lh a1, 0x67A(a0)
    bnez a1, L004BC200
    daddu s1, a0, zero
    lh v1, 0x66E(s1)
    bltzl v1, L004BC860
    ld ra, 0x20(sp)
    daddu s0, zero, zero
L004BC18C:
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
    beql v0, zero, L004BC1EC
    addiu s0, s0, 0x1
    sb zero, 0x60E(s1)
    addiu a1, zero, -0x1
    lh a2, 0x67A(s1)
    lui a0, 0x3F00
    addiu v1, zero, 0x1
    addiu a2, a2, 0x1
    sh a2, 0x67A(s1)
    sh a1, 0x66E(s1)
    sw zero, 0x654(s1)
    sw a0, 0x658(s1)
    sb v1, 0x618(s1)
    addiu s0, s0, 0x1
L004BC1EC:
    slti v1, s0, 0xC
    bnez v1, L004BC18C
    nop
    b L004BC85C
    nop
L004BC200:
    addiu a3, zero, 0x1
    bnel a1, a3, L004BC31C
    addiu v1, zero, 0x2
    lbu v1, 0x618(s1)
    bnez v1, L004BC85C
    nop
    lw v1, -0x4690(gp)
    addiu v1, v1, 0x1
    slti at, v1, 0x6
    bnez at, L004BC85C
    sw v1, -0x4690(gp)
    lui a1, 0x80
    addiu a0, s1, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217A50
    sw zero, -0x4690(gp)
    bnez v0, L004BC258
    nop
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EB8
L004BC258:
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_00217A50
    addiu a1, a1, 0x2EA0
    bnel v0, zero, L004BC284
    sb zero, 0x615(s1)
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EA0
    sb zero, 0x615(s1)
L004BC284:
    lw a0, 0x284(s1)
    beql a0, zero, L004BC2B8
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
L004BC2B8:
    jal func_000FD610
    nop
    beql v0, zero, L004BC2D4
    addiu a0, s1, 0x1CC
    jal func_000FD190
    addiu a0, s1, 0x258
    addiu a0, s1, 0x1CC
L004BC2D4:
    jal func_00216E60
    nop
    beql v0, zero, L004BC304
    addiu a0, s1, 0x17C
    jal func_00216E70
    addiu a0, s1, 0x1CC
    addiu a0, s1, 0x17C
    jal func_00223570
    addiu a1, s1, 0x1A0
    jal func_000FD190
    addiu a0, s1, 0x1A0
    addiu a0, s1, 0x17C
L004BC304:
    jal func_00222FD0
    nop
    lh v1, 0x67A(s1)
    addiu v1, v1, 0x1
    b L004BC85C
    sh v1, 0x67A(s1)
L004BC31C:
    bnel a1, v1, L004BC360
    addiu v1, zero, 0x3
    addiu a0, s1, 0x1A0
    addiu a1, zero, 0x2C
    addiu a2, zero, 0xB
    jal func_000FD460
    daddu t0, zero, zero
    addiu a0, s1, 0x2B8
    addiu a1, zero, 0x2D
    addiu a2, zero, 0xB
    addiu a3, zero, 0x1
    jal func_000FD460
    daddu t0, zero, zero
    lh v1, 0x67A(s1)
    addiu v1, v1, 0x1
    b L004BC85C
    sh v1, 0x67A(s1)
L004BC360:
    bnel a1, v1, L004BC48C
    addiu v1, zero, 0x4
    jal func_000FD610
    addiu a0, s1, 0x1A0
    beql v0, zero, L004BC394
    daddu v1, zero, zero
    jal func_000FD610
    addiu a0, s1, 0x2B8
    beqz v0, L004BC390
    nop
    b L004BC394
    daddiu v1, zero, 0x1
L004BC390:
    daddu v1, zero, zero
L004BC394:
    beqz v1, L004BC85C
    nop
    jal func_004BD210
    addiu a0, s1, 0x2FC
    beqz v0, L004BC85C
    nop
    addiu v0, zero, 0x1
    lui v1, 0x80
    sh v0, 0x67E(s1)
    addiu v1, v1, 0x2D20
    lh a0, 0x678(s1)
    lh v0, 0x664(s1)
    sll a0, a0, 1
    addu v1, v1, a0
    lh v1, 0x0(v1)
    subu v0, v1, v0
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bgezl v0, L004BC3F4
    dsll32 a0, v0, 16
    negu v0, v0
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    dsll32 a0, v0, 16
L004BC3F4:
    lh a1, 0x66A(s1)
    dsra32 a0, a0, 16
    lw v0, -0x5298(gp)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, a1, v1
    dsll32 s0, v1, 16
    bnez v0, L004BC464
    dsra32 s0, s0, 16
    lb v0, -0x5328(gp)
    bnez v0, L004BC458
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
L004BC458:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
L004BC464:
    lw a0, -0x5298(gp)
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a1, s0, zero
    jal func_004BE100
    daddu a0, v0, zero
    lh v1, 0x67A(s1)
    addiu v1, v1, 0x1
    b L004BC85C
    sh v1, 0x67A(s1)
L004BC48C:
    bnel a1, v1, L004BC510
    addiu v1, zero, 0x5
    jal func_000FD610
    addiu a0, s1, 0x288
    andi v1, v0, 0xFF
    beqz v1, L004BC85C
    nop
    lh v1, 0x5CC(s1)
    addiu v0, zero, 0x7FFF
    bnel v1, v0, L004BC4C4
    daddu a0, s1, zero
    addiu v0, zero, 0x1
    sb v0, 0x5C0(s1)
    daddu a0, s1, zero
L004BC4C4:
    jal func_004B8DF0
    nop
    sb zero, 0x60D(s1)
    lh v1, 0x67A(s1)
    addiu v1, v1, 0x1
    sh v1, 0x67A(s1)
    lw v1, 0x624(s1)
    bnel v1, zero, L004BC4F8
    lui v1, 0x3F80
    addiu a0, s1, 0x12C
    jal func_004224A0
    addiu a1, zero, 0x1
    lui v1, 0x3F80
L004BC4F8:
    lui a0, 0x3F00
    sw v1, 0x654(s1)
    addiu v1, zero, 0x1
    sw a0, 0x658(s1)
    b L004BC85C
    sb v1, 0x619(s1)
L004BC510:
    bnel a1, v1, L004BC564
    addiu v1, zero, 0x6
    jal func_004B9230
    nop
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x2E4
    addiu a1, a1, 0x31B0
    jal func_00217530
    addiu a2, a2, 0x3080
    beqz v0, L004BC85C
    nop
    sw zero, 0x654(s1)
    lui v1, 0x3F00
    sw v1, 0x658(s1)
    addiu v1, zero, 0x1
    sb v1, 0x618(s1)
    lh v1, 0x67A(s1)
    addiu v1, v1, 0x1
    b L004BC85C
    sh v1, 0x67A(s1)
L004BC564:
    bnel a1, v1, L004BC658
    addiu v1, zero, 0x7
    lbu v1, 0x618(s1)
    bnez v1, L004BC85C
    nop
    lw v1, -0x468C(gp)
    addiu v1, v1, 0x1
    slti at, v1, 0x6
    bnez at, L004BC85C
    sw v1, -0x468C(gp)
    lui a1, 0x80
    addiu a0, s1, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217A50
    sw zero, -0x468C(gp)
    bnez v0, L004BC5B8
    nop
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EB8
L004BC5B8:
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_00217A50
    addiu a1, a1, 0x2EA0
    bnel v0, zero, L004BC5E4
    daddu a0, s1, zero
    lui a1, 0x80
    addiu a0, s1, 0x240
    jal func_002178B0
    addiu a1, a1, 0x2EA0
    daddu a0, s1, zero
L004BC5E4:
    jal func_004B9160
    nop
    sb zero, 0x616(s1)
    lw a0, 0x2B4(s1)
    beql a0, zero, L004BC624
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
L004BC624:
    jal func_000FD610
    nop
    beql v0, zero, L004BC640
    addiu a0, zero, 0x8
    jal func_000FD190
    addiu a0, s1, 0x288
    addiu a0, zero, 0x8
L004BC640:
    jal func_000D6500
    nop
    lh v1, 0x67A(s1)
    addiu v1, v1, 0x1
    b L004BC85C
    sh v1, 0x67A(s1)
L004BC658:
    bnel a1, v1, L004BC6B4
    addiu v1, zero, 0x8
    addiu a0, s1, 0x1A0
    addiu a1, zero, 0x2A
    addiu a2, zero, 0xB
    jal func_000FD460
    daddu t0, zero, zero
    lbu v0, 0x60C(s1)
    bnel v0, zero, L004BC694
    lh a1, 0x688(s1)
    daddu a0, s1, zero
    jal func_004AFD90
    addiu a1, zero, -0x1
    b L004BC6A8
    lh v1, 0x67A(s1)
L004BC694:
    jal func_004AFD90
    daddu a0, s1, zero
    jal func_004AFC70
    daddu a0, s1, zero
    lh v1, 0x67A(s1)
L004BC6A8:
    addiu v1, v1, 0x1
    b L004BC85C
    sh v1, 0x67A(s1)
L004BC6B4:
    bne a1, v1, L004BC85C
    nop
    jal func_000FD610
    addiu a0, s1, 0x1A0
    andi v1, v0, 0xFF
    beqz v1, L004BC85C
    nop
    jal func_000FD610
    addiu a0, s1, 0x258
    andi v1, v0, 0xFF
    beqz v1, L004BC85C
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
    bnel v0, zero, L004BC7D0
    sb zero, 0x615(s1)
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beqz v0, L004BC7C8
    daddu s0, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L004BC7AC
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L004BC79C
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
L004BC79C:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L004BC7AC:
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a0, s0, zero
    addiu a1, s1, 0x258
    jal func_0033F5D0
    daddu a2, v0, zero
    daddu s0, v0, zero
L004BC7C8:
    b L004BC7E8
    sw s0, 0x284(s1)
L004BC7D0:
    lw a0, 0x284(s1)
    jal func_00343A90
    daddu a1, zero, zero
    lw a0, 0x284(s1)
    jal func_00345A40
    addiu a1, s1, 0x258
L004BC7E8:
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
    bnez v1, L004BC85C
    nop
    addiu a0, s1, 0x12C
    jal func_004224A0
    daddu a1, zero, zero
L004BC85C:
    ld ra, 0x20(sp)
L004BC860:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

