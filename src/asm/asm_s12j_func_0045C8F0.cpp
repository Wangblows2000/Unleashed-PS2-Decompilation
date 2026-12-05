/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_00217710(void);
extern "C" void func_00218D20(void);
extern "C" void func_002C5C30(void);
extern "C" void func_0045A470(void);
extern "C" void func_0045AFE0(void);
extern "C" void func_0045BA60(void);
extern "C" void func_00539F80(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_0045C8F0(void) {
    addiu sp, sp, -0x70
    sd ra, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lbu v1, 0x4(a0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    andi v1, v1, 0xFF
    bnez v1, L0045CD1C
    daddu s0, a0, zero
    lbu v1, -0x5D04(gp)
    beql v1, zero, L0045C944
    lwc1 $f1, 0x34(s0)
    lwc1 $f1, 0x38(s0)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1fl L0045C968
    daddu v1, zero, zero
    b L0045C968
    daddiu v1, zero, 0x1
L0045C944:
    lui v1, 0x3F80
    mtc1 v1, $f0
    nop
    c.lt.s $f1, $f0
    bc1t L0045C964
    nop
    b L0045C968
    daddiu v1, zero, 0x1
L0045C964:
    daddu v1, zero, zero
L0045C968:
    beql v1, zero, L0045C980
    lw v0, -0x52B0(gp)
    lw v1, 0x7C(s0)
    addiu v1, v1, 0x1
    b L0045CD2C
    sw v1, 0x7C(s0)
L0045C980:
    bnel v0, zero, L0045C9D4
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L0045C9C4
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x7CC0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0045C9C4:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L0045C9D4:
    jal func_000E19A0
    nop
    lw v0, 0x8(v0)
    andi v0, v0, 0x1
    beql v0, zero, L0045CA0C
    lw v0, -0x4850(gp)
    lui v0, 0x3
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    sw zero, 0x38(s0)
    lw v0, -0x4850(gp)
L0045CA0C:
    bnel v0, zero, L0045CA60
    lw a0, -0x4850(gp)
    lbu v0, -0x5D58(gp)
    beql v0, zero, L0045CA48
    lwc1 $f1, 0x38(s0)
    lwc1 $f2, 0x38(s0)
    lwc1 $f1, -0x5D5C(gp)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f2, $f1
    c.le.s $f1, $f0
    bc1f L0045CA5C
    swc1 $f1, 0x38(s0)
    b L0045CA5C
    swc1 $f0, 0x38(s0)
L0045CA48:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    sub.s $f0, $f1, $f0
    swc1 $f0, 0x38(s0)
L0045CA5C:
    lw a0, -0x4850(gp)
L0045CA60:
    lw v0, -0x5D60(gp)
    addiu v1, a0, 0x1
    slt v0, a0, v0
    bnez v0, L0045CA78
    sw v1, -0x4850(gp)
    sw zero, -0x4850(gp)
L0045CA78:
    lwc1 $f1, 0x38(s0)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L0045CA98
    lwc1 $f1, 0x38(s0)
    swc1 $f0, 0x38(s0)
    lwc1 $f1, 0x38(s0)
L0045CA98:
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L0045CAC0
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a2, $f0
    b L0045CAD4
    nop
L0045CAC0:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, v0
L0045CAD4:
    lui a1, 0x80
    addiu a0, sp, 0x30
    jal func_00681230
    addiu a1, a1, -0x4228
    lw v0, 0x108(s0)
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x4408
    addiu a2, a2, -0x43D8
    lw a0, 0xF0(v0)
    jal func_00218D20
    addiu a3, sp, 0x30
    jal func_0045A470
    daddu a0, s0, zero
    lbu v0, -0x4818(gp)
    beql v0, zero, L0045CB24
    lwc1 $f1, 0x38(s0)
    jal func_0045AFE0
    daddu a0, s0, zero
    lwc1 $f1, 0x38(s0)
L0045CB24:
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L0045CB4C
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a2, $f0
    b L0045CB60
    nop
L0045CB4C:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, v0
L0045CB60:
    lui a1, 0x80
    addiu a0, sp, 0x50
    jal func_00681230
    addiu a1, a1, -0x4228
    lw v0, 0x108(s0)
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x4408
    addiu a2, a2, -0x43D8
    lw a0, 0xF0(v0)
    jal func_00218D20
    addiu a3, sp, 0x50
    addiu v0, zero, 0x9C4
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    lwc1 $f1, 0x18(s0)
    c.lt.s $f1, $f0
    bc1fl L0045CBBC
    sub.s $f1, $f1, $f0
    mtc1 zero, $f1
    b L0045CBD4
    lui v1, 0x43B4
L0045CBBC:
    addiu v0, zero, 0x2710
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    div.s $f1, $f1, $f0
    lui v1, 0x43B4
L0045CBD4:
    lbu v0, -0x4814(gp)
    mtc1 v1, $f0
    beqz v0, L0045CC50
    mul.s $f20, $f0, $f1
    lw v0, 0x108(s0)
    neg.s $f20, $f20
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x4440
    addiu a2, a2, -0x4250
    lw a0, 0xF0(v0)
    jal func_00217710
    mov.s $f12, $f20
    lw v0, 0x108(s0)
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x4440
    addiu a2, a2, -0x4240
    lw a0, 0xF0(v0)
    jal func_00217710
    mov.s $f12, $f20
    lw v0, 0x108(s0)
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x4440
    mov.s $f12, $f20
    lw a0, 0xF0(v0)
    jal func_00217710
    addiu a2, a2, -0x4238
    b L0045CCB4
    addiu v1, zero, 0x9C4
L0045CC50:
    lw v0, 0x108(s0)
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x4440
    addiu a2, a2, -0x4250
    lw a0, 0xF0(v0)
    jal func_00217710
    mov.s $f12, $f20
    lw v0, 0x108(s0)
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x4440
    addiu a2, a2, -0x4240
    lw a0, 0xF0(v0)
    jal func_00217710
    mov.s $f12, $f20
    lw v0, 0x108(s0)
    lui a1, 0x80
    lui a2, 0x80
    addiu a1, a1, -0x4440
    mov.s $f12, $f20
    lw a0, 0xF0(v0)
    jal func_00217710
    addiu a2, a2, -0x4238
    addiu v1, zero, 0x9C4
L0045CCB4:
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    lwc1 $f1, 0x18(s0)
    c.lt.s $f1, $f0
    bc1fl L0045CCDC
    sub.s $f1, $f1, $f0
    mtc1 zero, $f1
    b L0045CCF4
    lui a0, 0x43B4
L0045CCDC:
    addiu v1, zero, 0x2710
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    div.s $f1, $f1, $f0
    lui a0, 0x43B4
L0045CCF4:
    lbu v1, -0x4818(gp)
    mtc1 a0, $f0
    nop
    mul.s $f0, $f0, $f1
    bnez v1, L0045CD2C
    swc1 $f0, 0x1C(s0)
    jal func_0045AFE0
    daddu a0, s0, zero
    b L0045CD30
    ld ra, 0x20(sp)
L0045CD1C:
    beqz v1, L0045CD2C
    nop
    jal func_0045BA60
    nop
L0045CD2C:
    ld ra, 0x20(sp)
L0045CD30:
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

