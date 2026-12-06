/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000DBC50(void);
extern "C" void CNNExtractMotion_vfunc03(void);
extern "C" void func_0051D590(void);
extern "C" void func_0051DA10(void);
#pragma schedule off
extern "C" asm void func_000DB080(void) {
    addiu sp, sp, -0x60
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f22, 0x8(sp)
    daddu s0, zero, zero
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v1, 0x4(a0)
    beqz v1, L000DB3A8
    mov.s $f20, $f12
    lw a1, 0x104(s1)
    beql a1, zero, L000DB3AC
    ld ra, 0x30(sp)
    lw v1, 0x108(s1)
    bnel v1, zero, L000DB0D4
    lw v0, 0x120(s1)
    b L000DB3A8
    nop
    lw v0, 0x120(s1)
L000DB0D4:
    beql v0, zero, L000DB150
    lwc1 $f1, 0x8(a1)
    lwc1 $f2, 0x124(s1)
    lui v0, 0x3F80
    lwc1 $f1, 0x128(s1)
    mtc1 v0, $f0
    nop
    add.s $f1, $f1, $f2
    c.lt.s $f1, $f0
    bc1t L000DB108
    swc1 $f1, 0x128(s1)
    swc1 $f0, 0x128(s1)
    sw zero, 0x120(s1)
L000DB108:
    lwc1 $f12, 0x10C(s1)
    lw a1, 0x4(s1)
    lw a2, 0x104(s1)
    jal func_0051D590
    lw a0, 0xF8(s1)
    lw v0, 0x4(s1)
    lw a0, 0xF0(s1)
    lw a1, 0xF4(s1)
    lw a3, 0x28(v0)
    lw a2, 0xF8(s1)
    jal func_0051DA10
    lwc1 $f12, 0x128(s1)
    sw zero, 0x80(s1)
    addiu s0, zero, 0x1
    sw zero, 0x84(s1)
    b L000DB24C
    sw zero, 0x88(s1)
    lwc1 $f1, 0x8(a1)
L000DB150:
    lui v0, 0x3F80
    mtc1 v0, $f0
    lwc1 $f22, 0x4(a1)
    jal func_000DBC50
    sub.s $f21, $f1, $f0
    bnel v0, zero, L000DB23C
    lw a0, 0xF0(s1)
    lw v0, 0x118(s1)
    andi v0, v0, 0x2
    beql v0, zero, L000DB1E0
    lwc1 $f0, 0x10C(s1)
    lwc1 $f0, 0x10C(s1)
    sub.s $f0, $f0, $f20
    c.lt.s $f0, $f22
    bc1f L000DB238
    swc1 $f0, 0x10C(s1)
    lw v0, 0x118(s1)
    andi v0, v0, 0x1
    beql v0, zero, L000DB1C8
    swc1 $f22, 0x10C(s1)
    swc1 $f21, 0x10C(s1)
    addiu a0, s1, 0x20
    lw v0, 0x11C(s1)
    daddu a1, zero, zero
    addiu v0, v0, 0x1
    jal CNNExtractMotion_vfunc03
    sw v0, 0x11C(s1)
    b L000DB238
    nop
    swc1 $f22, 0x10C(s1)
L000DB1C8:
    addiu v0, zero, 0x1
    sw v0, 0x11C(s1)
    addiu v0, zero, 0x8
    b L000DB238
    sw v0, 0x118(s1)
    lwc1 $f0, 0x10C(s1)
L000DB1E0:
    add.s $f0, $f0, $f20
    c.le.s $f0, $f21
    bc1t L000DB238
    swc1 $f0, 0x10C(s1)
    lw v0, 0x118(s1)
    andi v0, v0, 0x1
    beql v0, zero, L000DB228
    swc1 $f21, 0x10C(s1)
    swc1 $f22, 0x10C(s1)
    addiu s0, zero, 0x1
    lw v0, 0x11C(s1)
    addiu v0, v0, 0x1
    sw v0, 0x11C(s1)
    sw zero, 0x80(s1)
    sw zero, 0x84(s1)
    b L000DB238
    sw zero, 0x88(s1)
    swc1 $f21, 0x10C(s1)
L000DB228:
    addiu v0, zero, 0x1
    sw v0, 0x11C(s1)
    addiu v0, zero, 0x8
    sw v0, 0x118(s1)
L000DB238:
    lw a0, 0xF0(s1)
L000DB23C:
    lw a1, 0x4(s1)
    lw a2, 0x104(s1)
    jal func_0051D590
    lwc1 $f12, 0x10C(s1)
L000DB24C:
    lbu v1, 0x20(s1)
    beql v1, zero, L000DB39C
    lw v1, 0x118(s1)
    lw a1, 0x24(s1)
    lw v1, 0xF0(s1)
    sll a0, a1, 1
    addu a0, a0, a1
    sll a0, a0, 4
    addu a0, v1, a0
    lwc1 $f0, 0x0(a0)
    swc1 $f0, 0xC0(s1)
    lwc1 $f0, 0x4(a0)
    swc1 $f0, 0xC4(s1)
    lwc1 $f0, 0x8(a0)
    swc1 $f0, 0xC8(s1)
    lw v1, 0x12C(s1)
    andi v1, v1, 0x1
    beql v1, zero, L000DB2C8
    lw v1, 0x12C(s1)
    lwc1 $f2, 0x0(a0)
    lui v1, 0x4270
    lwc1 $f1, 0x80(s1)
    mtc1 v1, $f0
    nop
    sub.s $f1, $f2, $f1
    mul.s $f0, $f0, $f1
    div.s $f0, $f0, $f20
    swc1 $f1, 0x40(s1)
    swc1 $f0, 0x50(s1)
    sw zero, 0x0(a0)
    lw v1, 0x12C(s1)
L000DB2C8:
    andi v1, v1, 0x2
    beql v1, zero, L000DB304
    lw v1, 0x12C(s1)
    lwc1 $f2, 0x4(a0)
    lui v1, 0x4270
    lwc1 $f1, 0x84(s1)
    mtc1 v1, $f0
    nop
    sub.s $f1, $f2, $f1
    mul.s $f0, $f0, $f1
    div.s $f0, $f0, $f20
    swc1 $f1, 0x44(s1)
    swc1 $f0, 0x54(s1)
    sw zero, 0x4(a0)
    lw v1, 0x12C(s1)
L000DB304:
    andi v1, v1, 0x4
    beql v1, zero, L000DB340
    lwc1 $f0, 0xC0(s1)
    lwc1 $f2, 0x8(a0)
    lui v1, 0x4270
    lwc1 $f1, 0x88(s1)
    mtc1 v1, $f0
    nop
    sub.s $f1, $f2, $f1
    mul.s $f0, $f0, $f1
    div.s $f0, $f0, $f20
    swc1 $f1, 0x48(s1)
    swc1 $f0, 0x58(s1)
    sw zero, 0x8(a0)
    lwc1 $f0, 0xC0(s1)
L000DB340:
    swc1 $f0, 0x80(s1)
    lwc1 $f0, 0xC4(s1)
    swc1 $f0, 0x84(s1)
    lwc1 $f0, 0xC8(s1)
    beqz s0, L000DB398
    swc1 $f0, 0x88(s1)
    lui a2, 0x7C
    addiu a0, sp, 0x50
    addiu a1, s1, 0x40
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v0, 0x85
    lui a2, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x40
    sw v0, 0x5C(sp)
    addiu a1, s1, 0x50
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
L000DB398:
    lw v1, 0x118(s1)
L000DB39C:
    dsll32 v1, v1, 1
    dsrl32 v1, v1, 1
    sw v1, 0x118(s1)
L000DB3A8:
    ld ra, 0x30(sp)
L000DB3AC:
    lwc1 $f22, 0x8(sp)
    lq s1, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

