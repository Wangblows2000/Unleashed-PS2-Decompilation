/* ASM FALLBACK: 1 C attempt did not reproduce the original (-O0 code with nested inline accessors) */
#include "common.h"
extern "C" void func_00343CA0(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
extern "C" void func_0067ECC8(void);
#pragma schedule off
extern "C" asm void func_00346E00(void) {
    addiu sp, sp, -0x170
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a0, 0x140(sp)
    sw a1, 0x150(sp)
    swc1 $f12, 0x160(sp)
    daddu s0, zero, zero
    b L00347188
    nop
L00346E44:
    lw v1, 0x140(sp)
    addiu v1, v1, 0xB0
    sw v1, 0x118(sp)
    lw a1, 0x118(sp)
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 2
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0x114(sp)
    lw a0, 0x150(sp)
    lw v1, 0x114(sp)
    lw v1, 0x8(v1)
    bne a0, v1, L00347184
    nop
    lw v0, 0x140(sp)
    addiu v0, v0, 0xB0
    sw v0, 0x110(sp)
    lw a0, 0x110(sp)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 2
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x10C(sp)
    lw v0, 0x10C(sp)
    lw v0, 0x8(v0)
    sw v0, 0x134(sp)
    daddu s2, zero, zero
    b L00346F90
    nop
L00346EC0:
    sw s2, 0x124(sp)
    lw v0, 0x140(sp)
    addiu v0, v0, 0xBC
    sw v0, 0x108(sp)
    lw a0, 0x108(sp)
    lw v1, 0x124(sp)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x104(sp)
    lw v0, 0x104(sp)
    sw v0, 0x100(sp)
    lw v1, 0x134(sp)
    lw v0, 0x100(sp)
    lw v0, 0x48(v0)
    bne v1, v0, L00346F8C
    nop
    sw s2, 0x120(sp)
    lw v0, 0x140(sp)
    addiu v0, v0, 0xBC
    sw v0, 0xFC(sp)
    lw a0, 0xFC(sp)
    lw v1, 0x120(sp)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0xF8(sp)
    lw v0, 0xF8(sp)
    sw v0, 0xF4(sp)
    lw v0, 0xF4(sp)
    lwc1 $f0, 0x18(v0)
    swc1 $f0, 0x13C(sp)
    sw s2, 0x11C(sp)
    lw v0, 0x140(sp)
    addiu fp, v0, 0xBC
    lw v1, 0x11C(sp)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0x0(fp)
    addu v0, v0, v1
    sw v0, 0xF0(sp)
    lw s7, 0xF0(sp)
    lwc1 $f0, 0x1C(s7)
    swc1 $f0, 0x138(sp)
    b L00346FAC
    nop
L00346F8C:
    addiu s2, s2, 0x1
L00346F90:
    lw v0, 0x140(sp)
    lw v0, 0xB8(v0)
    sw v0, 0xEC(sp)
    lw v0, 0xEC(sp)
    sltu v0, s2, v0
    bnez v0, L00346EC0
    nop
L00346FAC:
    lw v0, 0x140(sp)
    addiu s6, v0, 0xB0
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 2
    lw v0, 0x0(s6)
    addu v0, v0, v1
    sw v0, 0xE8(sp)
    lw v0, 0xE8(sp)
    sw v0, 0x130(sp)
    lw v0, 0x130(sp)
    lw v0, 0x10(v0)
    sw v0, 0x12C(sp)
    addiu v0, zero, 0x1
    sw v0, 0x128(sp)
    daddu s1, zero, zero
    b L003470CC
    nop
L00346FF4:
    lw a0, 0x12C(sp)
    sll v1, s1, 4
    lui v0, 0x76
    addiu v0, v0, 0x1D0
    addu v0, v0, v1
    lw v0, 0x0(v0)
    bne a0, v0, L003470C8
    nop
    jal func_0047D8A0
    nop
    daddu a0, v0, zero
    jal func_0047DAA0
    nop
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnez v0, L00347080
    nop
    sll v1, s1, 4
    lui v0, 0x76
    addiu v0, v0, 0x1D0
    addu v1, v0, v1
    addiu v0, sp, 0xB0
    lwc1 $f3, 0x0(v1)
    lwc1 $f2, 0x4(v1)
    lwc1 $f1, 0x8(v1)
    lwc1 $f0, 0xC(v1)
    swc1 $f3, 0x0(v0)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    addiu v0, sp, 0xB0
    sw v0, 0xE4(sp)
    lw s3, 0xE4(sp)
    b L0034710C
    nop
L00347080:
    sll v1, s1, 4
    lui v0, 0x76
    addiu v0, v0, 0x1E0
    addu v1, v0, v1
    addiu v0, sp, 0xB0
    lwc1 $f3, 0x0(v1)
    lwc1 $f2, 0x4(v1)
    lwc1 $f1, 0x8(v1)
    lwc1 $f0, 0xC(v1)
    swc1 $f3, 0x0(v0)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    addiu v0, sp, 0xB0
    sw v0, 0xE0(sp)
    lw s3, 0xE0(sp)
    b L0034710C
    nop
L003470C8:
    addiu s1, s1, 0x1
L003470CC:
    lw v0, 0x128(sp)
    sltu v0, s1, v0
    bnez v0, L00346FF4
    nop
    addiu a0, sp, 0xA0
    daddu a1, zero, zero
    addiu a2, zero, 0x10
    jal func_0067ECC8
    nop
    addiu v0, sp, 0xA0
    addiu v1, sp, 0xB0
    lq v0, 0x0(v0)
    sq v0, 0x0(v1)
    addiu v0, sp, 0xB0
    sw v0, 0xDC(sp)
    lw s3, 0xDC(sp)
L0034710C:
    addiu v0, sp, 0xC0
    lwc1 $f3, 0x0(s3)
    lwc1 $f2, 0x4(s3)
    lwc1 $f1, 0x8(s3)
    lwc1 $f0, 0xC(s3)
    swc1 $f3, 0x0(v0)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    lwc1 $f3, 0xC4(sp)
    lwc1 $f2, 0x160(sp)
    lwc1 $f1, 0x13C(sp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x13C(sp)
    lw v0, 0x140(sp)
    addiu s5, v0, 0xB0
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 2
    lw v0, 0x0(s5)
    addu s4, v0, v1
    lw a0, 0x140(sp)
    lw a1, 0x8(s4)
    lwc1 $f12, 0x13C(sp)
    lwc1 $f13, 0x138(sp)
    jal func_00343CA0
    nop
L00347184:
    addiu s0, s0, 0x1
L00347188:
    lw v1, 0x140(sp)
    lw v1, 0xAC(v1)
    sw v1, 0xD8(sp)
    lw v1, 0xD8(sp)
    sltu v1, s0, v1
    bnez v1, L00346E44
    nop
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    addiu sp, sp, 0x170
    jr ra
    nop
}
#pragma schedule on

