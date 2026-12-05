/* ASM FALLBACK: 5 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_004FE3B0(void);
extern "C" void func_00500420(void);
extern "C" void func_005008F0(void);
extern "C" void func_005011D0(void);
extern "C" void func_00537330(void);
#pragma schedule off
extern "C" asm void func_004FED60(void) {
    addiu sp, sp, -0x30
    lui a2, 0x77
    sd ra, 0x20(sp)
    lui a1, 0x77
    sq s1, 0x10(sp)
    addiu a2, a2, -0x77E0
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lhu v1, 0x42(a0)
    addiu s0, s1, 0x30
    lhu v0, 0x3A(a0)
    addiu a3, s0, 0xC0
    lhu t0, 0x40(a0)
    addiu a1, a1, -0x77A0
    srl v1, v1, 1
    slti at, v0, 0x201
    srl a0, t0, 1
    mtc1 a0, $f0
    nop
    cvt.s.w $f3, $f0
    mtc1 v1, $f0
    beqz at, L004FEDC4
    cvt.s.w $f2, $f0
    b L004FEDC8
    addiu v1, zero, 0x9
L004FEDC4:
    addiu v1, zero, 0xA
L004FEDC8:
    lhu v0, 0xC(s0)
    slti at, v0, 0x101
    beql at, zero, L004FEDDC
    addiu v0, zero, 0x9
    addiu v0, zero, 0x8
L004FEDDC:
    lui t0, 0x4500
    lui a0, 0x4180
    mtc1 t0, $f0
    nop
    sub.s $f0, $f0, $f3
    mtc1 a0, $f1
    nop
    mul.s $f1, $f1, $f0
    lui a0, 0x4F00
    mtc1 a0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L004FEE24
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 t0, $f0
    b L004FEE3C
    lui a0, 0x4180
L004FEE24:
    lui a0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 t0, $f0
    nop
    or t0, t0, a0
    lui a0, 0x4180
L004FEE3C:
    mtc1 a0, $f1
    lui a0, 0x4500
    mtc1 a0, $f0
    nop
    sub.s $f0, $f0, $f2
    lui a0, 0x4F00
    mul.s $f1, $f1, $f0
    mtc1 a0, $f0
    nop
    c.le.s $f0, $f1
    bc1t L004FEE7C
    sw t0, 0x10(a2)
    cvt.w.s $f0, $f1
    mfc1 t0, $f0
    b L004FEE98
    lui a0, 0x4180
L004FEE7C:
    sub.s $f0, $f1, $f0
    lui a0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 t0, $f0
    nop
    or t0, t0, a0
    lui a0, 0x4180
L004FEE98:
    mtc1 a0, $f1
    lui a0, 0x4500
    mtc1 a0, $f0
    nop
    add.s $f0, $f0, $f3
    lui a0, 0x4F00
    mul.s $f1, $f1, $f0
    mtc1 a0, $f0
    nop
    c.le.s $f0, $f1
    bc1t L004FEED8
    sw t0, 0x14(a2)
    cvt.w.s $f0, $f1
    mfc1 t0, $f0
    b L004FEEF4
    lui a0, 0x4180
L004FEED8:
    sub.s $f0, $f1, $f0
    lui a0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 t0, $f0
    nop
    or t0, t0, a0
    lui a0, 0x4180
L004FEEF4:
    mtc1 a0, $f1
    lui a0, 0x4500
    mtc1 a0, $f0
    nop
    add.s $f0, $f0, $f2
    lui a0, 0x4F00
    mul.s $f1, $f1, $f0
    mtc1 a0, $f0
    nop
    c.le.s $f0, $f1
    bc1t L004FEF34
    sw t0, 0x30(a2)
    cvt.w.s $f0, $f1
    mfc1 t0, $f0
    b L004FEF50
    sw t0, 0x34(a2)
L004FEF34:
    sub.s $f0, $f1, $f0
    lui a0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 t0, $f0
    nop
    or t0, t0, a0
    sw t0, 0x34(a2)
L004FEF50:
    lui a0, 0x4180
    lhu t0, 0xA(s0)
    mtc1 a0, $f1
    lui a0, 0x4500
    lhu a2, 0xC(s0)
    mtc1 a0, $f0
    srl t0, t0, 1
    lui a0, 0x4F00
    mtc1 t0, $f2
    srl a2, a2, 1
    cvt.s.w $f3, $f2
    sub.s $f0, $f0, $f3
    mul.s $f1, $f1, $f0
    mtc1 a2, $f2
    mtc1 a0, $f0
    nop
    c.le.s $f0, $f1
    bc1t L004FEFAC
    cvt.s.w $f2, $f2
    cvt.w.s $f0, $f1
    mfc1 a2, $f0
    b L004FEFC8
    lui a0, 0x4180
L004FEFAC:
    sub.s $f0, $f1, $f0
    lui a0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, a0
    lui a0, 0x4180
L004FEFC8:
    mtc1 a0, $f1
    lui a0, 0x4500
    mtc1 a0, $f0
    nop
    sub.s $f0, $f0, $f2
    lui a0, 0x4F00
    mul.s $f1, $f1, $f0
    mtc1 a0, $f0
    nop
    c.le.s $f0, $f1
    bc1t L004FF008
    sw a2, 0x10(a1)
    cvt.w.s $f0, $f1
    mfc1 a2, $f0
    b L004FF024
    lui a0, 0x4180
L004FF008:
    sub.s $f0, $f1, $f0
    lui a0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, a0
    lui a0, 0x4180
L004FF024:
    mtc1 a0, $f1
    lui a0, 0x4500
    mtc1 a0, $f0
    nop
    add.s $f0, $f0, $f3
    lui a0, 0x4F00
    mul.s $f1, $f1, $f0
    mtc1 a0, $f0
    nop
    c.le.s $f0, $f1
    bc1t L004FF064
    sw a2, 0x14(a1)
    cvt.w.s $f0, $f1
    mfc1 a2, $f0
    b L004FF080
    lui a0, 0x4180
L004FF064:
    sub.s $f0, $f1, $f0
    lui a0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, a0
    lui a0, 0x4180
L004FF080:
    mtc1 a0, $f1
    lui a0, 0x4500
    mtc1 a0, $f0
    nop
    add.s $f0, $f0, $f2
    lui a0, 0x4F00
    mul.s $f1, $f1, $f0
    mtc1 a0, $f0
    nop
    c.le.s $f0, $f1
    bc1t L004FF0C0
    sw a2, 0x30(a1)
    cvt.w.s $f0, $f1
    mfc1 a2, $f0
    b L004FF0DC
    sw a2, 0x34(a1)
L004FF0C0:
    sub.s $f0, $f1, $f0
    lui a0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, a0
    sw a2, 0x34(a1)
L004FF0DC:
    dsll32 v1, v1, 0
    lhu t0, 0xA(s0)
    dsrl32 v1, v1, 0
    lhu a2, 0xE(s0)
    dsll32 v0, v0, 0
    dsll a1, v1, 26
    dsrl32 v0, v0, 0
    srl t0, t0, 6
    dsll v1, v0, 30
    dsll32 t0, t0, 0
    addiu v0, zero, 0x8
    dsra32 t0, t0, 0
    dsll a2, a2, 20
    dsll t0, t0, 14
    dsll32 v0, v0, 0
    or a2, t0, a2
    or a1, a1, a2
    or v1, v1, a1
    or v0, v1, v0
    sd v0, 0x8(a3)
    sd zero, 0x0(a3)
    sd zero, 0x10(a3)
    sd zero, 0x18(a3)
    lhu a1, 0x8(s0)
    jal func_004FE3B0
    daddu a0, s1, zero
    lhu t0, 0xA(s0)
    lhu a2, 0x10(s0)
    slt at, t0, a2
    beql at, zero, L004FF15C
    daddu v0, t0, zero
    daddu v0, a2, zero
L004FF15C:
    lhu a3, 0x12(s0)
    andi v0, v0, 0xFFFF
    lui a1, 0x8A
    lhu t1, 0xC(s0)
    daddu a0, s1, zero
    srl t2, v0, 5
    jal func_00500420
    addiu a1, a1, -0x6A60
    sw v0, -0x43F0(gp)
    lui a1, 0x8A
    lhu a2, 0xA(s0)
    daddu a0, s1, zero
    lhu a3, 0xC(s0)
    addiu a1, a1, -0x6510
    jal func_005008F0
    srl t0, a2, 5
    addiu a1, zero, 0x400
    sw v0, -0x43B0(gp)
    addiu a0, s0, 0x18
    addiu a3, s1, 0x480
    daddu a2, a1, zero
    addiu t0, zero, 0x1080
    jal func_00537330
    addiu t1, zero, 0x2
    sw v0, 0xB8(s0)
    sw zero, 0xE4(s0)
    lhu a1, 0xA(s0)
    lhu a2, 0xC(s0)
    lhu a3, 0xE(s0)
    jal func_005011D0
    daddu a0, s1, zero
    srl v1, v0, 13
    lw v0, 0xE4(s0)
    addu v0, v0, v1
    sw v0, 0xE8(s0)
    lhu a1, 0x10(s0)
    lhu a2, 0x12(s0)
    lhu a3, 0x14(s0)
    jal func_005011D0
    daddu a0, s1, zero
    srl v1, v0, 13
    lw v0, 0xE8(s0)
    addu v0, v0, v1
    sw v0, 0xEC(s0)
    lhu a1, 0xA(s0)
    lhu a2, 0xC(s0)
    lhu a3, 0xE(s0)
    jal func_005011D0
    daddu a0, s1, zero
    sw v0, 0xF0(s0)
    lhu a1, 0x10(s0)
    lhu a2, 0x12(s0)
    lhu a3, 0x14(s0)
    jal func_005011D0
    daddu a0, s1, zero
    lw v1, 0xF0(s0)
    addu v0, v1, v0
    sw v0, 0xF0(s0)
    lhu a1, 0xA(s0)
    lhu a2, 0xC(s0)
    lhu a3, 0x16(s0)
    jal func_005011D0
    daddu a0, s1, zero
    lw v1, 0xF0(s0)
    addu v1, v1, v0
    sw v1, 0xF0(s0)
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

