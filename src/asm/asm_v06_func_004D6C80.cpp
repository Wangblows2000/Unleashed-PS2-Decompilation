/* ASM FALLBACK: inlined function-local-static singleton getters and vector temporaries not reproduced in C */
#include "common.h"
extern "C" void func_001F8AC0(void);
extern "C" void func_001F9E70(void);
extern "C" void func_001FA390(void);
extern "C" void func_001FA410(void);
extern "C" void func_001FA490(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AFA30(void);
extern "C" void func_002AFAE0(void);
extern "C" void func_004D6F90(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004D6C80(void) {
    addiu sp, sp, -0x180
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v1, 0x4C(a0)
    beqz v1, L004D6F80
    daddu s0, a0, zero
    lbu v0, 0x4D(s0)
    bnel v0, zero, L004D6CDC
    lwc1 $f1, 0x54(s0)
    lwc1 $f2, 0x54(s0)
    lui v0, 0x3F80
    lwc1 $f3, -0x57EC(gp)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    madd.s $f1, $f3, $f12
    mtc1 v0, $f0
    nop
    c.lt.s $f0, $f1
    bc1f L004D6D00
    swc1 $f1, 0x54(s0)
    b L004D6D00
    swc1 $f0, 0x54(s0)
L004D6CDC:
    lwc1 $f2, -0x57EC(gp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    msub.s $f1, $f2, $f12
    c.lt.s $f1, $f0
    bc1f L004D6D00
    swc1 $f1, 0x54(s0)
    swc1 $f0, 0x54(s0)
L004D6D00:
    lwc1 $f0, 0x54(s0)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    swc1 $f0, 0x130(sp)
    swc1 $f0, 0x134(sp)
    swc1 $f0, 0x138(sp)
    lw a0, 0x50(s0)
    jal func_004D6F90
    addiu a1, sp, 0x130
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    lbu v0, 0x4D(s0)
    bnel v0, zero, L004D6D5C
    lwc1 $f2, 0x54(s0)
    lwc1 $f1, 0x54(s0)
    lui v0, 0x3F80
    mtc1 v0, $f3
    lwc1 $f0, -0x57E8(gp)
    sub.s $f1, $f3, $f1
    b L004D6D80
    mul.s $f1, $f0, $f1
L004D6D5C:
    lui v1, 0x3F80
    mtc1 v1, $f3
    lui v0, 0xBF80
    lwc1 $f1, -0x57E8(gp)
    sub.s $f2, $f3, $f2
    mul.s $f1, $f1, $f2
    mtc1 v0, $f0
    nop
    mul.s $f1, $f0, $f1
L004D6D80:
    lwc1 $f0, -0x7ED8(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x120
    swc1 $f3, 0x114(sp)
    sw v0, 0x11C(sp)
    mul.s $f0, $f0, $f1
    addiu a1, sp, 0x110
    sw zero, 0x110(sp)
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    jal func_001F8AC0
    sw zero, 0x118(sp)
    lw a1, 0x50(s0)
    lwc1 $f0, 0x120(sp)
    lui a0, 0x85
    addiu v1, zero, -0x1
    addiu a0, a0, -0x5D40
    swc1 $f0, 0x4F0(a1)
    lwc1 $f0, 0x124(sp)
    swc1 $f0, 0x4F4(a1)
    lwc1 $f0, 0x128(sp)
    swc1 $f0, 0x4F8(a1)
    lwc1 $f0, 0x12C(sp)
    swc1 $f0, 0x4FC(a1)
    sw a0, 0x11C(sp)
    lw a0, 0x58(s0)
    beql a0, v1, L004D6F84
    ld ra, 0x10(sp)
    lui a1, 0x7C
    addiu a0, sp, 0x140
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lwc1 $f1, -0x57F0(gp)
    lui v0, 0x85
    lwc1 $f0, -0x460C(gp)
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    addiu a0, sp, 0xD0
    addiu a1, sp, 0xC0
    sw zero, 0xC0(sp)
    add.s $f0, $f1, $f0
    sw zero, 0xC8(sp)
    jal func_001FA410
    swc1 $f0, 0xC4(sp)
    addiu a0, sp, 0x140
    jal func_001F9E70
    addiu a1, sp, 0xD0
    lwc1 $f0, -0x57E4(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x80
    sw v0, 0xCC(sp)
    addiu a1, sp, 0x70
    sw v0, 0x7C(sp)
    swc1 $f0, 0x70(sp)
    swc1 $f0, 0x74(sp)
    jal func_001FA390
    swc1 $f0, 0x78(sp)
    addiu a0, sp, 0x140
    jal func_001F9E70
    addiu a1, sp, 0x80
    lui v0, 0x85
    addiu a0, sp, 0x30
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x20
    sw v0, 0x7C(sp)
    lwc1 $f0, 0x54(s0)
    sw v0, 0x2C(sp)
    swc1 $f0, 0x20(sp)
    swc1 $f0, 0x24(sp)
    jal func_001FA390
    swc1 $f0, 0x28(sp)
    addiu a0, sp, 0x140
    jal func_001F9E70
    addiu a1, sp, 0x30
    lw v0, -0x4D3C(gp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    bnez v0, L004D6F0C
    sw v1, 0x2C(sp)
    lb v0, -0x5284(gp)
    bnez v0, L004D6F00
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7890
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L004D6F00:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L004D6F0C:
    lw a0, -0x4D3C(gp)
    lw a1, 0x58(s0)
    jal func_002AFA30
    addiu a2, sp, 0x140
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L004D6F74
    lw a1, 0x58(s0)
    lb v0, -0x5284(gp)
    bnez v0, L004D6F64
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7890
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L004D6F64:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a1, 0x58(s0)
L004D6F74:
    lw a0, -0x4D3C(gp)
    jal func_002AFAE0
    daddu a2, zero, zero
L004D6F80:
    ld ra, 0x10(sp)
L004D6F84:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x180
}
#pragma schedule on

