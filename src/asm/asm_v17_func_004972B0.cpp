/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_00100740(void);
extern "C" void func_001640A0(void);
extern "C" void func_001699C0(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016DF00(void);
extern "C" void func_0016DF10(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0016E580(void);
extern "C" void func_0016E5C0(void);
extern "C" void func_0016E820(void);
extern "C" void func_00170090(void);
extern "C" void func_00170A40(void);
extern "C" void func_00172120(void);
extern "C" void func_00183250(void);
extern "C" void func_00183F10(void);
extern "C" void func_00187980(void);
extern "C" void func_00187B60(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F9290(void);
extern "C" void func_001F94C0(void);
extern "C" void func_00497600(void);
extern "C" void func_0049F890(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_004972B0(void) {
    addiu sp, sp, -0x110
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_00170A40
    sq s0, 0x0(sp)
    lbu v1, 0x145E(v0)
    bnez v1, L004975D8
    daddu s0, v0, zero
    lbu v0, 0x12C0(s0)
    bnel v0, zero, L00497310
    lbu v0, 0x12C2(s0)
    lw a1, -0x5964(gp)
    jal func_000DCC90
    addiu a0, sp, 0x100
    daddu a0, s0, zero
    jal func_0016E580
    addiu a1, sp, 0x100
    addiu a0, sp, 0x100
    jal func_000D2760
    addiu a1, zero, -0x1
    b L004975DC
    ld ra, 0x30(sp)
L00497310:
    beql v0, zero, L004973A0
    daddu a0, s1, zero
    lwc1 $f12, 0x5C(s1)
    jal func_0049F890
    daddu a0, s0, zero
    lw a1, -0x5970(gp)
    jal func_000DCC90
    addiu a0, sp, 0xF0
    mtc1 zero, $f12
    daddu a0, s0, zero
    jal func_0016E5C0
    addiu a1, sp, 0xF0
    addiu a0, sp, 0xF0
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a1, -0x5968(gp)
    jal func_000DCC90
    addiu a0, sp, 0xE0
    daddu a0, s0, zero
    jal func_0016E580
    addiu a1, sp, 0xE0
    addiu a0, sp, 0xE0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x80
    jal func_0016DE60
    daddu a1, s0, zero
    addiu a1, s0, 0x1320
    addiu a0, sp, 0x40
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    b L004975D8
    sw v1, 0x8C(sp)
L004973A0:
    jal func_00497600
    nop
    addiu a0, sp, 0xD0
    jal func_0016DE60
    daddu a1, s0, zero
    addiu a0, sp, 0xC0
    jal func_0016DF10
    daddu a1, s0, zero
    addiu a0, sp, 0xB0
    addiu a1, s0, 0x13C0
    jal func_000ED2F0
    addiu a2, sp, 0xD0
    lwc1 $f13, 0xB8(sp)
    jal func_0067B4B8
    lwc1 $f12, 0xB0(sp)
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x70
    sw v0, 0x7C(sp)
    mov.s $f12, $f0
    lui v0, 0x3F80
    sw zero, 0x70(sp)
    sw v0, 0x74(sp)
    jal func_001F8B20
    sw zero, 0x78(sp)
    lui v0, 0x85
    lw s2, -0x596C(gp)
    addiu v0, v0, -0x5D40
    daddu a0, s0, zero
    jal func_0016E820
    sw v0, 0x7C(sp)
    daddu a1, s2, zero
    jal func_00100740
    daddu a0, v0, zero
    bnel v0, zero, L00497530
    lwc1 $f0, -0x595C(gp)
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x9C(sp)
    daddu a0, s1, zero
    jal func_001699C0
    addiu a1, sp, 0x90
    lwc1 $f1, 0x90(sp)
    lui v0, 0x3E80
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L0049749C
    lui v0, 0xBE80
    lw v0, 0x60(s1)
    addiu a1, zero, 0x1
    beql v0, a1, L00497520
    sw zero, 0x6C(s1)
    jal func_0016E2C0
    daddu a0, s0, zero
    addiu v0, zero, 0x1
    sw v0, 0x60(s1)
    sw zero, 0x6C(s1)
    b L00497520
    nop
L0049749C:
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L004974DC
    lw v0, 0x60(s1)
    lw v0, 0x60(s1)
    addiu a1, zero, 0x2
    beql v0, a1, L00497520
    sw zero, 0x6C(s1)
    jal func_0016E2C0
    daddu a0, s0, zero
    addiu v0, zero, 0x2
    sw v0, 0x60(s1)
    sw zero, 0x6C(s1)
    b L00497520
    nop
L004974DC:
    beqz v0, L00497520
    nop
    jal func_001640A0
    daddu a0, s1, zero
    lwc1 $f1, 0x6C(s1)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x6C(s1)
    lwc1 $f1, -0x595C(gp)
    lwc1 $f0, 0x6C(s1)
    c.lt.s $f0, $f1
    bc1t L00497520
    nop
    swc1 $f1, 0x6C(s1)
    daddu a0, s0, zero
    jal func_0016E2C0
    daddu a1, zero, zero
    sw zero, 0x60(s1)
L00497520:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00497534
    sw v0, 0x9C(sp)
L00497530:
    swc1 $f0, 0x6C(s1)
L00497534:
    lui v0, 0x3F80
    addiu a0, sp, 0x60
    mtc1 v0, $f12
    addiu a1, sp, 0xC0
    jal func_001F9290
    addiu a2, sp, 0xA0
    lwc1 $f0, 0x68(sp)
    daddu a0, s0, zero
    lwc1 $f2, 0x60(sp)
    addiu a1, sp, 0xC0
    lwc1 $f1, 0x64(sp)
    swc1 $f0, 0xC8(sp)
    lwc1 $f0, 0x6C(sp)
    swc1 $f2, 0xC0(sp)
    swc1 $f1, 0xC4(sp)
    jal func_0016DF00
    swc1 $f0, 0xCC(sp)
    addiu a0, sp, 0x50
    jal func_00183250
    daddu a1, s0, zero
    jal func_001640A0
    daddu a0, s1, zero
    mov.s $f12, $f0
    daddu a0, s1, zero
    jal func_00172120
    addiu a1, sp, 0x50
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    jal func_00187B60
    sw v0, 0x5C(sp)
    jal func_00187980
    daddu a0, s0, zero
    jal func_00170090
    daddu a0, s1, zero
    jal func_00183F10
    daddu a0, s0, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xBC(sp)
    sw v1, 0xDC(sp)
L004975D8:
    ld ra, 0x30(sp)
L004975DC:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

