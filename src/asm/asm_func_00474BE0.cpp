/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F94F0(void);
extern "C" void func_001F9760(void);
extern "C" void func_00473130(void);
extern "C" void func_00474F80(void);
extern "C" void func_004CB8B0(void);
#pragma schedule off
extern "C" asm void func_00474BE0(void) {
    addiu sp, sp, -0x170
    addiu v0, zero, 0x1
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f22, 0x8(sp)
    daddu s0, a1, zero
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    sb v0, 0x64C(a0)
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x15C(sp)
    jal func_00473130
    daddu a0, s1, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x140
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x14C(sp)
    addiu a0, sp, 0x130
    jal func_00474F80
    daddu a1, s1, zero
    addiu a0, sp, 0x130
    jal func_001F94F0
    addiu a1, sp, 0x140
    lui v1, 0x3F80
    lbu a0, 0x56A(s1)
    mtc1 v1, $f22
    addiu v1, zero, 0x2
    beq a0, v1, L00474C78
    abs.s $f20, $f0
    b L00474C7C
    lwc1 $f21, 0x6B4(s1)
L00474C78:
    lwc1 $f21, 0x6B8(s1)
L00474C7C:
    beql s0, zero, L00474D2C
    lui a1, 0x85
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f20
    bc1fl L00474CB4
    addiu a0, sp, 0xE0
    lui v1, 0x85
    sb zero, 0x64C(s1)
    addiu v1, v1, -0x5D40
    sw v1, 0x13C(sp)
    sw v1, 0x14C(sp)
    b L00474F60
    sw v1, 0x15C(sp)
L00474CB4:
    addiu a1, sp, 0x130
    jal func_000ED2F0
    addiu a2, sp, 0x140
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x150
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x150
    sw v0, 0xDC(sp)
    jal func_001F93C0
    sw v0, 0xEC(sp)
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x150
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu a1, zero, -0x1
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    sw zero, 0x644(s1)
    lw a0, 0x5A8(s1)
    lwc1 $f12, 0x648(s1)
    jal func_004CB8B0
    daddiu s0, zero, 0x1
    b L00474E1C
    nop
L00474D2C:
    lui v0, 0xBF80
    addiu a1, a1, -0x5D40
    lui a0, 0x3F80
    sw v0, 0x110(sp)
    addiu v1, sp, 0x160
    sw zero, 0x104(sp)
    addiu v0, zero, 0xC
    sw a1, 0x10C(sp)
    sw a0, 0x100(sp)
    sw a0, 0x128(sp)
    sw zero, 0x108(sp)
    sw a1, 0x11C(sp)
    sw a1, 0x12C(sp)
    sw zero, 0x114(sp)
    sw zero, 0x118(sp)
    sw zero, 0x120(sp)
    beqz v1, L00474D90
    sw zero, 0x124(sp)
L00474D74:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L00474D74
    nop
L00474D90:
    lwc1 $f1, 0x6BC(s1)
    lbu v0, 0x56A(s1)
    lwc1 $f0, 0x6C0(s1)
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x150
    cvt.s.w $f1, $f1
    sll v0, v0, 4
    addu v0, v0, sp
    addiu a2, v0, 0x100
    cvt.s.w $f0, $f0
    swc1 $f1, 0x160(sp)
    swc1 $f1, 0x164(sp)
    jal func_000DB420
    swc1 $f0, 0x168(sp)
    lui a0, 0x85
    addiu a0, a0, -0x5D40
    sw a0, 0xAC(sp)
    lbu v0, 0x56A(s1)
    sll v0, v0, 2
    addu v0, v0, sp
    lwc1 $f0, 0x160(v0)
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    sw v0, 0x644(s1)
    sb zero, 0x64E(s1)
    lbu v0, 0x56A(s1)
    lw v1, 0x694(s1)
    sll v0, v0, 6
    addu v0, v0, v1
    lwc1 $f0, 0x30(v0)
    swc1 $f0, 0x648(s1)
    sw a0, 0x12C(sp)
    sw a0, 0x11C(sp)
    sw a0, 0x10C(sp)
L00474E1C:
    bnel s0, zero, L00474E2C
    lbu v1, 0x56A(s1)
    mov.s $f20, $f21
    lbu v1, 0x56A(s1)
L00474E2C:
    addiu v0, zero, 0x2
    beq v1, v0, L00474E44
    nop
    nop
    nop
    div.s $f22, $f20, $f21
L00474E44:
    beql s0, zero, L00474E50
    lwc1 $f0, 0x6AC(s1)
    lwc1 $f0, 0x6B0(s1)
L00474E50:
    lwc1 $f2, 0x364(s1)
    lui v1, 0x3F00
    mtc1 v1, $f1
    lui v0, 0x3F80
    mul.s $f3, $f0, $f22
    mul.s $f1, $f1, $f2
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L00474E8C
    cvt.w.s $f0, $f3
    nop
    nop
    div.s $f3, $f3, $f1
    cvt.w.s $f0, $f3
L00474E8C:
    addiu a0, sp, 0x150
    mfc1 v0, $f0
    mov.s $f12, $f20
    jal func_001F94D0
    sw v0, 0x640(s1)
    bnel s0, zero, L00474F24
    lwc1 $f0, 0x640(s1)
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xFC(sp)
    addiu a0, sp, 0x90
    addiu a1, sp, 0x130
    jal func_000ED300
    addiu a2, sp, 0x150
    addiu a0, sp, 0x80
    addiu a1, sp, 0xF0
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xF0
    sw v0, 0x8C(sp)
    addiu a2, sp, 0x140
    jal func_000ED2F0
    sw v0, 0x9C(sp)
    addiu a0, sp, 0x60
    addiu a1, sp, 0x150
    jal func_000DB420
    addiu a2, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    sw v0, 0xFC(sp)
    lwc1 $f0, 0x640(s1)
L00474F24:
    addiu a0, sp, 0x50
    addiu a1, sp, 0x150
    jal func_0016F6F0
    cvt.s.w $f12, $f0
    addiu a1, s1, 0x630
    addiu a0, sp, 0x40
    jal func_000DB420
    addiu a2, sp, 0x50
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    sw v1, 0x5C(sp)
    sw v1, 0x13C(sp)
    sw v1, 0x14C(sp)
    sw v1, 0x15C(sp)
L00474F60:
    ld ra, 0x30(sp)
    lwc1 $f22, 0x8(sp)
    lq s1, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x170
}
#pragma schedule on

