/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D6500(void);
extern "C" void func_000D6BD0(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD610(void);
extern "C" void func_00218D20(void);
extern "C" void func_0033F5D0(void);
extern "C" void func_00343A90(void);
extern "C" void func_00345A40(void);
extern "C" void func_004AFC70(void);
extern "C" void func_004B0640(void);
extern "C" void func_004B0C30(void);
extern "C" void func_004BDD20(void);
extern "C" void func_004BE280(void);
extern "C" void func_00539F80(void);
extern "C" void func_0053A030(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_004B08C0(void) {
    addiu sp, sp, -0x70
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lh a1, 0x67E(a0)
    beqz a1, L004B0C1C
    daddu s1, a0, zero
    addiu v1, zero, 0x1
    bnel a1, v1, L004B0954
    addiu v1, zero, 0x2
    lbu v1, 0x618(s1)
    bnel v1, zero, L004B0C20
    ld ra, 0x20(sp)
    lw v1, -0x46AC(gp)
    addiu v1, v1, 0x1
    slti at, v1, 0x6
    bnez at, L004B0C1C
    sw v1, -0x46AC(gp)
    addiu a0, s1, 0x288
    jal func_000FD610
    sw zero, -0x46AC(gp)
    beql v0, zero, L004B0930
    lw a0, 0x2B4(s1)
    jal func_000FD190
    addiu a0, s1, 0x288
    jal func_000D6500
    addiu a0, zero, 0x8
    lw a0, 0x2B4(s1)
L004B0930:
    beql a0, zero, L004B0948
    lh v1, 0x67E(s1)
    jal func_00343A90
    daddu a1, zero, zero
    sb zero, 0x616(s1)
    lh v1, 0x67E(s1)
L004B0948:
    addiu v1, v1, 0x1
    b L004B0C1C
    sh v1, 0x67E(s1)
L004B0954:
    bnel a1, v1, L004B0990
    addiu v1, zero, 0x3
    lbu v0, 0x60C(s1)
    bnel v0, zero, L004B0978
    lh a1, 0x688(s1)
    jal func_004B0640
    addiu a1, zero, -0x1
    b L004B0984
    lh v1, 0x67E(s1)
L004B0978:
    jal func_004B0640
    nop
    lh v1, 0x67E(s1)
L004B0984:
    addiu v1, v1, 0x1
    b L004B0C1C
    sh v1, 0x67E(s1)
L004B0990:
    bnel a1, v1, L004B0B3C
    addiu v1, zero, 0x4
    addiu v1, sp, 0x30
    beqz v1, L004B09C0
    addiu v0, zero, 0x30
L004B09A4:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L004B09A4
    nop
L004B09C0:
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f0, 0x6F38(v0)
    ld a0, 0x6F30(v1)
    lui v0, 0x76
    sd a0, 0x30(sp)
    lwc1 $f2, 0x6F40(v0)
    lui v1, 0x76
    swc1 $f0, 0x38(sp)
    daddu a0, s1, zero
    lwc1 $f1, 0x6F44(v1)
    lui v0, 0x76
    lwc1 $f0, 0x6F48(v0)
    swc1 $f2, 0x3C(sp)
    lui v1, 0x76
    swc1 $f1, 0x40(sp)
    lui v0, 0x76
    lwc1 $f1, 0x6F50(v0)
    swc1 $f0, 0x44(sp)
    lui v0, 0x76
    lwc1 $f0, 0x6F54(v0)
    swc1 $f1, 0x48(sp)
    lui v0, 0x76
    lwc1 $f1, 0x6F58(v0)
    swc1 $f0, 0x4C(sp)
    lwc1 $f0, 0x6F60(v1)
    swc1 $f1, 0x50(sp)
    lui v0, 0x76
    lwc1 $f1, 0x6F64(v0)
    swc1 $f0, 0x54(sp)
    lui v0, 0x76
    lwc1 $f0, 0x6F68(v0)
    swc1 $f1, 0x58(sp)
    swc1 $f0, 0x5C(sp)
    lh v1, 0x678(s1)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x30
    beqz v0, L004B0C1C
    nop
    jal func_000FD610
    addiu a0, s1, 0x288
    andi v1, v0, 0xFF
    beqz v1, L004B0C1C
    nop
    lbu v1, 0x618(s1)
    bnez v1, L004B0C1C
    nop
    lw a0, 0x2B4(s1)
    bnel a0, zero, L004B0B24
    addiu a1, s1, 0x288
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beqz v0, L004B0B1C
    daddu s0, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L004B0B00
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L004B0AF0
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
L004B0AF0:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L004B0B00:
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a0, s0, zero
    addiu a1, s1, 0x288
    jal func_0033F5D0
    daddu a2, v0, zero
    daddu s0, v0, zero
L004B0B1C:
    b L004B0B2C
    sw s0, 0x2B4(s1)
L004B0B24:
    jal func_00345A40
    nop
L004B0B2C:
    lh v1, 0x67E(s1)
    addiu v1, v1, 0x1
    b L004B0C1C
    sh v1, 0x67E(s1)
L004B0B3C:
    bne a1, v1, L004B0C1C
    nop
    lbu v0, 0x60C(s1)
    beql v0, zero, L004B0B5C
    daddu a0, s1, zero
    jal func_004AFC70
    nop
    daddu a0, s1, zero
L004B0B5C:
    jal func_004B0C30
    nop
    lh v1, 0x678(s1)
    addiu a0, zero, 0x1
    bnel v1, a0, L004B0B94
    addiu v0, zero, 0x3
    jal func_004BDD20
    nop
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    addiu v0, v0, 0x1
    dsll32 a0, v0, 16
    b L004B0BB8
    dsra32 a0, a0, 16
L004B0B94:
    bnel v1, v0, L004B0BBC
    dsll32 a2, a0, 16
    jal func_004BE280
    nop
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    addiu v0, v0, 0x1
    dsll32 a0, v0, 16
    dsra32 a0, a0, 16
L004B0BB8:
    dsll32 a2, a0, 16
L004B0BBC:
    lui a1, 0x80
    dsra32 a2, a2, 16
    addiu a0, sp, 0x68
    jal func_00681230
    addiu a1, a1, 0x2DC0
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x1CC
    addiu a1, a1, 0x2DA8
    addiu a2, a2, 0x2DC8
    jal func_00218D20
    addiu a3, sp, 0x68
    lh a0, 0x678(s1)
    addiu v1, zero, 0x3
    bnel a0, v1, L004B0C1C
    sh zero, 0x67E(s1)
    lw a0, 0x2B4(s1)
    beql a0, zero, L004B0C14
    addiu v1, zero, 0x1
    jal func_00343A90
    addiu a1, zero, 0x1
    addiu v1, zero, 0x1
L004B0C14:
    sb v1, 0x616(s1)
    sh zero, 0x67E(s1)
L004B0C1C:
    ld ra, 0x20(sp)
L004B0C20:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

