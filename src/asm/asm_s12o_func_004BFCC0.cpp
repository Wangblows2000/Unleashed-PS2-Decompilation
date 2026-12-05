/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E18A0(void);
extern "C" void func_000E1B50(void);
extern "C" void func_00109540(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_001ECFD0(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_001ED970(void);
extern "C" void func_001F94F0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FD0F0(void);
extern "C" void func_002C5C30(void);
extern "C" void func_00364F90(void);
extern "C" void func_00367650(void);
extern "C" void func_0038A000(void);
extern "C" void func_003A0510(void);
extern "C" void func_003A05E0(void);
extern "C" void func_003A2060(void);
extern "C" void func_0042D1F0(void);
extern "C" void func_0042D560(void);
extern "C" void func_004C04C0(void);
extern "C" void func_004C0510(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004BFCC0(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s2, a0, zero
    sq s1, 0x10(sp)
    addiu a0, sp, 0xA8
    jal func_00109CA0
    sq s0, 0x0(sp)
    daddu a0, s2, zero
    jal func_00109540
    daddu a1, zero, zero
    daddu a0, v0, zero
    addiu a1, sp, 0xA8
    jal func_001FD0F0
    daddu a2, zero, zero
    lbu v1, 0x266(s2)
    addiu v0, zero, 0x2
    beql v1, v0, L004C0098
    lw v0, 0xA8(sp)
    addiu v0, zero, 0x1
    beql v1, v0, L004BFD20
    lui v0, 0x88
    b L004C0128
    lw v0, 0xB0(sp)
L004BFD20:
    addiu v1, zero, 0x35
    lw a0, -0x850(v0)
    beql a0, v1, L004BFD40
    addiu a0, sp, 0x40
    addiu v0, zero, 0x59
    bnel a0, v0, L004BFD98
    lw v0, 0xA8(sp)
    addiu a0, sp, 0x40
L004BFD40:
    jal func_001F9D00
    addiu a1, s2, 0xC0
    lw v0, -0x5028(gp)
    addiu a1, sp, 0x40
    jal func_001F94F0
    addiu a0, v0, 0xD0
    lui v0, 0x4170
    lui v1, 0x85
    mtc1 v0, $f1
    addiu v1, v1, -0x5D40
    c.lt.s $f0, $f1
    bc1f L004BFD94
    sw v1, 0x4C(sp)
    lbu v0, 0x267(s2)
    bnez v0, L004BFD94
    nop
    jal func_0042D1F0
    nop
    daddu a0, v0, zero
    jal func_0042D560
    addiu a1, zero, 0x6B
L004BFD94:
    lw v0, 0xA8(sp)
L004BFD98:
    beql v0, zero, L004C0010
    lw v0, 0x270(s2)
    lw v0, 0x270(s2)
    bnel v0, zero, L004BFE2C
    lw a0, -0x5028(gp)
    lw a0, -0x5028(gp)
    lw v0, 0x17C(a0)
    beqz v0, L004BFE28
    nop
    lui v0, 0x85
    sw zero, 0x90(sp)
    addiu v0, v0, 0x1578
    sw v0, 0x9C(sp)
    lui v0, 0x80
    addiu v0, v0, 0x34B0
    sw v0, 0xA0(sp)
    lui v0, 0x80
    addiu v0, v0, 0x34B8
    jal func_001ED970
    sw v0, 0xA4(sp)
    daddu a0, v0, zero
    jal func_003A2060
    addiu a1, sp, 0x90
    lbu v1, 0x267(s2)
    addiu v0, zero, 0x1
    bnel v1, v0, L004BFE18
    addiu v1, zero, 0x1
    jal func_001ED970
    lw a0, -0x5028(gp)
    jal func_003A0510
    daddu a0, v0, zero
    addiu v1, zero, 0x1
L004BFE18:
    lui v0, 0x85
    addiu v0, v0, -0x59D0
    sw v1, 0x270(s2)
    sw v0, 0x9C(sp)
L004BFE28:
    lw a0, -0x5028(gp)
L004BFE2C:
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L004BFE4C
    addiu s1, zero, 0x3
    addiu s1, zero, 0x1
    b L004BFE50
    lui s0, 0x100
L004BFE4C:
    addiu s0, zero, 0x20
L004BFE50:
    lw v0, -0x52B0(gp)
    bnel v0, zero, L004BFEA8
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004BFE98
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
    addiu a2, a2, -0x7B50
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L004BFE98:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004BFEA8:
    daddu a2, s1, zero
    jal func_000E18A0
    daddu a1, zero, zero
    lw v0, 0x8(v0)
    and v0, v0, s0
    beqz v0, L004C0124
    nop
    lw v0, 0x270(s2)
    beql v0, zero, L004BFF68
    lw a0, 0x1AC(s2)
    jal func_001ECFD0
    lw a0, -0x5028(gp)
    beqz v0, L004BFF64
    nop
    lui v0, 0x85
    lw a0, -0x5028(gp)
    addiu v0, v0, 0x1578
    sw zero, 0x70(sp)
    sw v0, 0x7C(sp)
    lui v0, 0x80
    addiu v0, v0, 0x34B0
    sw v0, 0x80(sp)
    lui v0, 0x80
    addiu v0, v0, 0x34C0
    jal func_001ED970
    sw v0, 0x84(sp)
    daddu a0, v0, zero
    jal func_003A2060
    addiu a1, sp, 0x70
    lbu v1, 0x267(s2)
    addiu v0, zero, 0x1
    bnel v1, v0, L004BFF40
    lui v0, 0x1B
    jal func_001ED970
    lw a0, -0x5028(gp)
    jal func_003A05E0
    daddu a0, v0, zero
    lui v0, 0x1B
L004BFF40:
    daddu a1, zero, zero
    ori a0, v0, 0x3A9
    daddu a2, zero, zero
    daddu a3, zero, zero
    jal func_002C5C30
    sw zero, 0x270(s2)
    lui v0, 0x85
    addiu v0, v0, -0x59D0
    sw v0, 0x7C(sp)
L004BFF64:
    lw a0, 0x1AC(s2)
L004BFF68:
    jal func_0038A000
    addiu a1, s2, 0xC0
    jal func_00364F90
    nop
    lw v1, 0x1A0(s2)
    daddu a0, v0, zero
    lui v0, 0x80
    addiu v0, v0, 0x33D0
    sll v1, v1, 2
    addu v0, v0, v1
    lw a1, 0x0(v0)
    jal func_00367650
    addiu a2, zero, 0x2
    daddu a0, s2, zero
    jal func_004C04C0
    addiu a1, zero, 0x1
    lw v0, -0x52B0(gp)
    bnel v0, zero, L004C0000
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004BFFF0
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
    addiu a2, a2, -0x7B50
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L004BFFF0:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004C0000:
    jal func_000E1B50
    nop
    b L004C0124
    nop
L004C0010:
    beqz v0, L004C0124
    nop
    jal func_001ECFD0
    lw a0, -0x5028(gp)
    beqz v0, L004C0124
    nop
    lui v0, 0x85
    lw a0, -0x5028(gp)
    addiu v0, v0, 0x1578
    sw zero, 0x50(sp)
    sw v0, 0x5C(sp)
    lui v0, 0x80
    addiu v0, v0, 0x34B0
    sw v0, 0x60(sp)
    lui v0, 0x80
    addiu v0, v0, 0x34C0
    jal func_001ED970
    sw v0, 0x64(sp)
    daddu a0, v0, zero
    jal func_003A2060
    addiu a1, sp, 0x50
    lbu v1, 0x267(s2)
    addiu v0, zero, 0x1
    bne v1, v0, L004C0084
    nop
    jal func_001ED970
    lw a0, -0x5028(gp)
    jal func_003A05E0
    daddu a0, v0, zero
L004C0084:
    lui v0, 0x85
    sw zero, 0x270(s2)
    addiu v0, v0, -0x59D0
    b L004C0124
    sw v0, 0x5C(sp)
L004C0098:
    beqz v0, L004C0124
    nop
    lbu v1, 0x267(s2)
    bnel v1, zero, L004C00D8
    addiu v0, zero, 0x1
    lbu v0, 0x2EA(s2)
    bnez v0, L004C0124
    nop
    jal func_0042D1F0
    nop
    daddu a0, v0, zero
    jal func_0042D560
    addiu a1, zero, 0x6A
    addiu v0, zero, 0x1
    b L004C0124
    sb v0, 0x2EA(s2)
L004C00D8:
    bne v1, v0, L004C0124
    nop
    lw v1, 0x1A0(s2)
    lui v0, 0x80
    addiu v0, v0, 0x33D0
    sll v1, v1, 2
    addu v0, v0, v1
    lw a1, 0x0(v0)
    jal func_004C0510
    daddu a0, s2, zero
    daddu s0, v0, zero
    bltz s0, L004C0124
    nop
    jal func_0042D1F0
    nop
    dsll32 a1, s0, 16
    daddu a0, v0, zero
    jal func_0042D560
    dsra32 a1, a1, 16
L004C0124:
    lw v0, 0xB0(sp)
L004C0128:
    addiu v1, sp, 0xAC
    sw v1, 0xB4(sp)
    addiu a0, sp, 0xBC
    addiu a1, sp, 0xA8
    addiu a2, sp, 0xB8
    sw v0, 0xB8(sp)
    jal func_00109B10
    addiu a3, sp, 0xB4
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

