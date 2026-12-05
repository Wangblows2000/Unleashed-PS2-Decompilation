/* ASM FALLBACK: 4 C attempts did not reproduce the original (stack slot and register allocation) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00163F10(void);
extern "C" void func_00164070(void);
extern "C" void func_00164080(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016E010(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0017F480(void);
extern "C" void func_00182E50(void);
extern "C" void func_00183250(void);
extern "C" void func_001835D0(void);
extern "C" void func_00183660(void);
extern "C" void func_001843F0(void);
extern "C" void func_001856E0(void);
extern "C" void func_00188090(void);
extern "C" void func_001DBE00(void);
extern "C" void func_001E6A50(void);
extern "C" void func_001F9300(void);
#pragma schedule off
extern "C" asm void func_001B5040(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    swc1 $f20, 0x0(sp)
    lw a0, 0x114(v0)
    daddu s0, v0, zero
    addiu a1, sp, 0xEC
    addiu a2, sp, 0xE8
    jal func_00167510
    addiu a3, zero, 0xE2
    beql v0, zero, L001B508C
    lwc1 $f20, -0x50B4(gp)
    jal func_00167660
    lw a0, 0xEC(sp)
    lwc1 $f1, 0xE8(sp)
    mul.s $f20, $f1, $f0
L001B508C:
    jal func_00164080
    daddu a0, s1, zero
    c.le.s $f0, $f20
    bc1tl L001B50B0
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_001856E0
    addiu a1, zero, 0x1B
    daddu a0, s0, zero
L001B50B0:
    jal func_00182E50
    nop
    beql v0, zero, L001B5140
    daddu a0, s0, zero
    lw a1, -0x7050(gp)
    jal func_000DCC90
    addiu a0, sp, 0xC0
    daddu a1, s1, zero
    addiu a0, sp, 0xB8
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0xC0
    lw s0, 0xBC(sp)
    beql s0, zero, L001B5130
    addiu a0, sp, 0xC0
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B512C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B512C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001B512C:
    addiu a0, sp, 0xC0
L001B5130:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L001B5464
    ld ra, 0x30(sp)
L001B5140:
    jal func_001E6A50
    nop
    beql v0, zero, L001B516C
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    jal func_001DBE00
    daddu a1, s1, zero
    beql v0, zero, L001B5188
    daddu a0, s0, zero
    b L001B5460
    nop
L001B516C:
    daddu a0, s0, zero
    lw t9, 0x58(t9)
    jalr ra, t9
    daddu a1, s1, zero
    bnez v0, L001B5460
    nop
    daddu a0, s0, zero
L001B5188:
    jal func_0016E010
    addiu a1, zero, 0x1
    beql v0, zero, L001B51A8
    lbu v0, 0x68(s1)
    jal func_001843F0
    daddu a0, s0, zero
    sb zero, 0x68(s1)
    lbu v0, 0x68(s1)
L001B51A8:
    beql v0, zero, L001B5274
    addiu a0, sp, 0x70
    lw a0, 0x114(s0)
    addiu a1, sp, 0xE4
    addiu a2, sp, 0xE0
    jal func_00167510
    addiu a3, zero, 0xD
    beql v0, zero, L001B51DC
    lwc1 $f20, -0x50B4(gp)
    jal func_00167660
    lw a0, 0xE4(sp)
    lwc1 $f1, 0xE0(sp)
    mul.s $f20, $f1, $f0
L001B51DC:
    jal func_00164080
    daddu a0, s1, zero
    c.le.s $f0, $f20
    bc1t L001B5270
    nop
    lw a1, -0x7058(gp)
    jal func_000DCC90
    addiu a0, sp, 0xA8
    daddu a1, s1, zero
    addiu a0, sp, 0xA0
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0xA8
    lw s0, 0xA4(sp)
    beql s0, zero, L001B5260
    addiu a0, sp, 0xA8
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B525C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B525C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001B525C:
    addiu a0, sp, 0xA8
L001B5260:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L001B5460
    nop
L001B5270:
    addiu a0, sp, 0x70
L001B5274:
    jal func_00183250
    daddu a1, s0, zero
    addiu a0, sp, 0x60
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x70
    jal func_001F9300
    addiu a1, sp, 0x60
    lui v0, 0x85
    addiu a1, sp, 0xDC
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0xD8
    sw v0, 0x6C(sp)
    mov.s $f20, $f0
    sw v0, 0x7C(sp)
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0x1E
    beql v0, zero, L001B52D4
    lwc1 $f0, -0x50B4(gp)
    jal func_00167660
    lw a0, 0xDC(sp)
    lwc1 $f1, 0xD8(sp)
    mul.s $f0, $f1, $f0
L001B52D4:
    c.lt.s $f20, $f0
    bc1fl L001B5320
    addiu a0, sp, 0x50
    lbu v0, 0x69(s1)
    bnez v0, L001B531C
    nop
    addiu v0, zero, 0x1
    sb v0, 0x69(s1)
    lbu v0, 0x6A(s1)
    beql v0, zero, L001B5314
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_0016E2C0
    addiu a1, zero, 0x67
    b L001B531C
    nop
L001B5314:
    jal func_0016E2C0
    addiu a1, zero, 0x65
L001B531C:
    addiu a0, sp, 0x50
L001B5320:
    jal func_00183250
    daddu a1, s0, zero
    addiu a0, sp, 0x40
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x50
    jal func_001F9300
    addiu a1, sp, 0x40
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1t L001B5358
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L001B5358:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4C(sp)
    beqz v1, L001B5418
    sw v0, 0x5C(sp)
    jal func_0017F480
    daddu a0, s0, zero
    lwc1 $f2, 0x6C(s1)
    lui v0, 0x3F40
    mtc1 v0, $f1
    nop
    add.s $f0, $f2, $f0
    c.le.s $f0, $f1
    bc1t L001B5418
    swc1 $f0, 0x6C(s1)
    lw a1, -0x7054(gp)
    jal func_000DCC90
    addiu a0, sp, 0x90
    daddu a1, s1, zero
    addiu a0, sp, 0x88
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x90
    lw s0, 0x8C(sp)
    beql s0, zero, L001B5408
    addiu a0, sp, 0x90
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B5404
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B5404
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001B5404:
    addiu a0, sp, 0x90
L001B5408:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L001B5460
    nop
L001B5418:
    lw a0, 0x114(s0)
    addiu a1, sp, 0xD4
    addiu a2, sp, 0xD0
    jal func_00167510
    addiu a3, zero, 0xE
    beql v0, zero, L001B5444
    lwc1 $f20, -0x50B4(gp)
    jal func_00167660
    lw a0, 0xD4(sp)
    lwc1 $f1, 0xD0(sp)
    mul.s $f20, $f1, $f0
L001B5444:
    jal func_00188090
    daddu a0, s0, zero
    c.lt.s $f0, $f20
    bc1f L001B5460
    nop
    jal func_00183660
    daddu a0, s0, zero
L001B5460:
    ld ra, 0x30(sp)
L001B5464:
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on

