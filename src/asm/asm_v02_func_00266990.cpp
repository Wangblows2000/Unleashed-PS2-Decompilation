/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000F6370(void);
extern "C" void func_000F68B0(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_000F6BC0(void);
extern "C" void func_00164070(void);
extern "C" void func_001640A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0020F470(void);
extern "C" void func_002119A0(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E30(void);
extern "C" void func_00266C70(void);
extern "C" void func_00517E30(void);
#pragma schedule off
extern "C" asm void func_00266990(void) {
    addiu sp, sp, -0x150
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    lw a2, 0xC4(s1)
    daddu s0, v0, zero
    addiu a0, sp, 0x100
    jal func_00266C70
    daddu a1, s0, zero
    lw v0, 0x104(sp)
    bnez v0, L00266A2C
    nop
    lwc1 $f2, 0x110(sp)
    lwc1 $f1, 0x114(sp)
    lwc1 $f0, 0x118(sp)
    swc1 $f2, 0x94(s1)
    swc1 $f1, 0x98(s1)
    swc1 $f0, 0x9C(s1)
    lwc1 $f2, 0x11C(sp)
    lwc1 $f1, 0x120(sp)
    lwc1 $f0, 0x124(sp)
    swc1 $f2, 0xA0(s1)
    swc1 $f1, 0xA4(s1)
    swc1 $f0, 0xA8(s1)
    lwc1 $f2, 0x128(sp)
    lwc1 $f1, 0x12C(sp)
    lwc1 $f0, 0x130(sp)
    swc1 $f2, 0xAC(s1)
    swc1 $f1, 0xB0(s1)
    swc1 $f0, 0xB4(s1)
    lwc1 $f0, 0x134(sp)
    swc1 $f0, 0xB8(s1)
    lwc1 $f1, 0x138(sp)
    lwc1 $f0, 0x13C(sp)
    swc1 $f1, 0xBC(s1)
    swc1 $f0, 0xC0(s1)
L00266A2C:
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x94
    jal func_00517E30
    sw v0, 0xFC(sp)
    addiu a0, sp, 0xE0
    addiu a1, s1, 0x60
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xA0
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    jal func_00517E30
    sw v0, 0xDC(sp)
    addiu a0, sp, 0xC0
    addiu a1, s1, 0x70
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xAC
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    jal func_00517E30
    sw v0, 0xBC(sp)
    addiu a0, sp, 0xA0
    addiu a1, s1, 0x80
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    lwc1 $f0, 0xB8(s1)
    swc1 $f0, 0x90(s1)
    lbu v0, 0xBC(s1)
    beql v0, zero, L00266BF8
    daddu a0, s1, zero
    jal func_000F6AF0
    daddu a0, s1, zero
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.le.s $f1, $f0
    bc1t L00266B10
    nop
    jal func_000F6BC0
    daddu a0, s1, zero
    andi v1, v0, 0xFF
    addiu v0, zero, 0x1
    bne v1, v0, L00266BF4
    nop
L00266B10:
    lui v0, 0x85
    sw zero, 0x90(sp)
    addiu v0, v0, -0x5D40
    sw zero, 0x98(sp)
    sw v0, 0x9C(sp)
    lui v0, 0x3F80
    sw v0, 0x94(sp)
    lw a0, 0xC8(s1)
    jal func_00212E30
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    lw a0, 0xC8(s1)
    jal func_00212DD0
    addiu a1, s1, 0x80
    addiu a0, sp, 0x80
    addiu a1, s1, 0x60
    jal func_000ED2F0
    addiu a2, s1, 0x80
    lui v0, 0x4270
    addiu a0, sp, 0x70
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x80
    jal func_001640A0
    daddu a0, s1, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x60
    jal func_0016F6F0
    addiu a1, sp, 0x70
    lw a0, 0xC8(s1)
    jal func_002119A0
    addiu a1, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    lw s2, 0xC8(s1)
    jal func_001640A0
    daddu a0, s1, zero
    lwc1 $f1, -0x7F04(gp)
    daddu a0, s2, zero
    jal func_0020F470
    mul.s $f12, $f1, $f0
    lw a1, 0xC8(s1)
    jal func_00212E20
    addiu a0, sp, 0x50
    addiu a0, sp, 0x40
    addiu a1, s1, 0x60
    jal func_000DB420
    addiu a2, sp, 0x50
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4C(sp)
    sw v0, 0x5C(sp)
L00266BF4:
    daddu a0, s1, zero
L00266BF8:
    jal func_000F6AF0
    nop
    mov.s $f12, $f0
    daddu a0, s0, zero
    addiu a1, s1, 0x60
    addiu a2, s1, 0x70
    jal func_000F6370
    addiu a3, s1, 0x80
    lwc1 $f1, 0x90(s1)
    mtc1 zero, $f0
    nop
    c.lt.s $f0, $f1
    bc1f L00266C48
    nop
    jal func_000F6AF0
    daddu a0, s1, zero
    lwc1 $f12, 0x90(s1)
    daddu a0, s0, zero
    jal func_000F68B0
    mov.s $f13, $f0
L00266C48:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x12C(sp)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on

