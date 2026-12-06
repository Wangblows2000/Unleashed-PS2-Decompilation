/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DBC50(void);
extern "C" void CNNExtractMotion_vfunc01(void);
extern "C" void CNNExtractMotion_vfunc02(void);
extern "C" void CNNExtractMotion_vfunc03(void);
extern "C" void func_0051D590(void);
extern "C" void func_0051DA10(void);
#pragma schedule off
extern "C" asm void func_000DAE30(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    daddu s0, a0, zero
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v1, 0x4(a0)
    beqz v1, L000DB020
    mov.s $f20, $f12
    lw a1, 0x104(s0)
    beql a1, zero, L000DB024
    ld ra, 0x20(sp)
    lw v1, 0x108(s0)
    bnel v1, zero, L000DAE7C
    lw v0, 0x120(s0)
    b L000DB020
    nop
    lw v0, 0x120(s0)
L000DAE7C:
    beql v0, zero, L000DAF04
    lwc1 $f1, 0x8(a1)
    lwc1 $f2, 0x124(s0)
    lui v0, 0x3F80
    lwc1 $f1, 0x128(s0)
    mtc1 v0, $f0
    nop
    add.s $f1, $f1, $f2
    c.lt.s $f1, $f0
    bc1t L000DAEB0
    swc1 $f1, 0x128(s0)
    swc1 $f0, 0x128(s0)
    sw zero, 0x120(s0)
L000DAEB0:
    lwc1 $f12, 0x10C(s0)
    lw a1, 0x4(s0)
    lw a2, 0x104(s0)
    jal func_0051D590
    lw a0, 0xF8(s0)
    lw v0, 0x4(s0)
    lw a0, 0xF0(s0)
    lw a1, 0xF4(s0)
    lw a3, 0x28(v0)
    lw a2, 0xF8(s0)
    jal func_0051DA10
    lwc1 $f12, 0x128(s0)
    lw a1, 0xF8(s0)
    lwc1 $f13, 0x128(s0)
    lw a2, 0xF4(s0)
    mov.s $f12, $f20
    jal CNNExtractMotion_vfunc02
    addiu a0, s0, 0x20
    b L000DB014
    lw v1, 0x118(s0)
    lwc1 $f1, 0x8(a1)
L000DAF04:
    lui v0, 0x3F80
    mtc1 v0, $f0
    lwc1 $f22, 0x4(a1)
    jal func_000DBC50
    sub.s $f21, $f1, $f0
    bnel v0, zero, L000DAFF0
    lw a0, 0xF0(s0)
    lw v0, 0x118(s0)
    andi v0, v0, 0x2
    beql v0, zero, L000DAF94
    lwc1 $f0, 0x10C(s0)
    lwc1 $f0, 0x10C(s0)
    sub.s $f0, $f0, $f20
    c.lt.s $f0, $f22
    bc1f L000DAFEC
    swc1 $f0, 0x10C(s0)
    lw v0, 0x118(s0)
    andi v0, v0, 0x1
    beql v0, zero, L000DAF7C
    swc1 $f22, 0x10C(s0)
    swc1 $f21, 0x10C(s0)
    addiu a0, s0, 0x20
    lw v0, 0x11C(s0)
    daddu a1, zero, zero
    addiu v0, v0, 0x1
    jal CNNExtractMotion_vfunc03
    sw v0, 0x11C(s0)
    b L000DAFEC
    nop
    swc1 $f22, 0x10C(s0)
L000DAF7C:
    addiu v0, zero, 0x1
    sw v0, 0x11C(s0)
    addiu v0, zero, 0x8
    b L000DAFEC
    sw v0, 0x118(s0)
    lwc1 $f0, 0x10C(s0)
L000DAF94:
    add.s $f0, $f0, $f20
    c.le.s $f0, $f21
    bc1t L000DAFEC
    swc1 $f0, 0x10C(s0)
    lw v0, 0x118(s0)
    andi v0, v0, 0x1
    beql v0, zero, L000DAFDC
    swc1 $f21, 0x10C(s0)
    swc1 $f22, 0x10C(s0)
    addiu a0, s0, 0x20
    lw v0, 0x11C(s0)
    daddu a1, zero, zero
    addiu v0, v0, 0x1
    jal CNNExtractMotion_vfunc03
    sw v0, 0x11C(s0)
    b L000DAFEC
    nop
    swc1 $f21, 0x10C(s0)
L000DAFDC:
    addiu v0, zero, 0x1
    sw v0, 0x11C(s0)
    addiu v0, zero, 0x8
    sw v0, 0x118(s0)
L000DAFEC:
    lw a0, 0xF0(s0)
L000DAFF0:
    lw a1, 0x4(s0)
    lw a2, 0x104(s0)
    jal func_0051D590
    lwc1 $f12, 0x10C(s0)
    lw a1, 0xF0(s0)
    mov.s $f12, $f20
    jal CNNExtractMotion_vfunc01
    addiu a0, s0, 0x20
    lw v1, 0x118(s0)
L000DB014:
    dsll32 v1, v1, 1
    dsrl32 v1, v1, 1
    sw v1, 0x118(s0)
L000DB020:
    ld ra, 0x20(sp)
L000DB024:
    lwc1 $f22, 0x8(sp)
    lq s0, 0x10(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

