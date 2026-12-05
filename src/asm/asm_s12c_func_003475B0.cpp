/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00345D30(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
extern "C" void func_0067ECC8(void);
#pragma schedule off
extern "C" asm void func_003475B0(void) {
    addiu sp, sp, -0x160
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
    daddu s2, zero, zero
    b L00347798
    nop
L003475F0:
    sw s2, 0x130(sp)
    lw v0, 0x140(sp)
    addiu v0, v0, 0xB0
    sw v0, 0x110(sp)
    lw a0, 0x110(sp)
    lw v1, 0x130(sp)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 2
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x10C(sp)
    lw v0, 0x10C(sp)
    sw v0, 0x108(sp)
    lw v1, 0x150(sp)
    lw v0, 0x108(sp)
    lw v0, 0x8(v0)
    bne v1, v0, L00347794
    nop
    sw s2, 0x12C(sp)
    lw v0, 0x140(sp)
    addiu v0, v0, 0xB0
    sw v0, 0x104(sp)
    lw a0, 0x104(sp)
    lw v1, 0x12C(sp)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 2
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x100(sp)
    lw v0, 0x100(sp)
    sw v0, 0x128(sp)
    lw v0, 0x128(sp)
    lw v0, 0x10(v0)
    sw v0, 0x124(sp)
    addiu v0, zero, 0x1
    sw v0, 0x120(sp)
    daddu s0, zero, zero
    b L00347754
    nop
L00347694:
    lw a0, 0x124(sp)
    sll v1, s0, 4
    lui v0, 0x76
    addiu v0, v0, 0x1D0
    addu v0, v0, v1
    lw v0, 0x0(v0)
    bne a0, v0, L00347750
    nop
    jal func_0047D8A0
    nop
    daddu a0, v0, zero
    jal func_0047DAA0
    nop
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnez v0, L00347714
    nop
    sll v1, s0, 4
    lui v0, 0x76
    addiu v0, v0, 0x1D0
    addu v1, v0, v1
    addiu v0, sp, 0xC0
    lwc1 $f3, 0x0(v1)
    lwc1 $f2, 0x4(v1)
    lwc1 $f1, 0x8(v1)
    lwc1 $f0, 0xC(v1)
    swc1 $f3, 0x0(v0)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    b L00347788
    nop
L00347714:
    sll v1, s0, 4
    lui v0, 0x76
    addiu v0, v0, 0x1E0
    addu v1, v0, v1
    addiu v0, sp, 0xC0
    lwc1 $f3, 0x0(v1)
    lwc1 $f2, 0x4(v1)
    lwc1 $f1, 0x8(v1)
    lwc1 $f0, 0xC(v1)
    swc1 $f3, 0x0(v0)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    b L00347788
    nop
L00347750:
    addiu s0, s0, 0x1
L00347754:
    lw v0, 0x120(sp)
    sltu v0, s0, v0
    bnez v0, L00347694
    nop
    addiu a0, sp, 0xA0
    daddu a1, zero, zero
    addiu a2, zero, 0x10
    jal func_0067ECC8
    nop
    addiu v0, sp, 0xA0
    addiu v1, sp, 0xC0
    lq v0, 0x0(v0)
    sq v0, 0x0(v1)
L00347788:
    addiu s3, sp, 0xC0
    b L003477E4
    nop
L00347794:
    addiu s2, s2, 0x1
L00347798:
    lw v0, 0x140(sp)
    lw v0, 0xAC(v0)
    sw v0, 0xFC(sp)
    lw v0, 0xFC(sp)
    sltu v0, s2, v0
    bnez v0, L003475F0
    nop
    addiu a0, sp, 0xB0
    daddu a1, zero, zero
    addiu a2, zero, 0x10
    jal func_0067ECC8
    nop
    addiu v0, sp, 0xB0
    addiu v1, sp, 0xC0
    lq v0, 0x0(v0)
    sq v0, 0x0(v1)
    addiu v0, sp, 0xC0
    sw v0, 0xF8(sp)
    lw s3, 0xF8(sp)
L003477E4:
    addiu v0, sp, 0xD0
    lwc1 $f3, 0x0(s3)
    lwc1 $f2, 0x4(s3)
    lwc1 $f1, 0x8(s3)
    lwc1 $f0, 0xC(s3)
    swc1 $f3, 0x0(v0)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    daddu s1, zero, zero
    b L003478CC
    nop
L00347814:
    sw s1, 0x11C(sp)
    lw v0, 0x140(sp)
    addiu v0, v0, 0xBC
    sw v0, 0xF4(sp)
    lw a0, 0xF4(sp)
    lw v1, 0x11C(sp)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0xF0(sp)
    lw fp, 0xF0(sp)
    lw v1, 0x150(sp)
    lw v0, 0x48(fp)
    bne v1, v0, L003478C8
    nop
    sw s1, 0x118(sp)
    lw v0, 0x140(sp)
    addiu s7, v0, 0xBC
    lw v1, 0x118(sp)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0x0(s7)
    addu v0, v0, v1
    sw v0, 0xEC(sp)
    lw s6, 0xEC(sp)
    lwc1 $f0, 0x18(s6)
    swc1 $f0, 0x13C(sp)
    sw s1, 0x114(sp)
    lw v0, 0x140(sp)
    addiu s5, v0, 0xBC
    lw v1, 0x114(sp)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0x0(s5)
    addu v0, v0, v1
    sw v0, 0xE8(sp)
    lw s4, 0xE8(sp)
    lwc1 $f0, 0x1C(s4)
    swc1 $f0, 0x138(sp)
    b L003478E8
    nop
L003478C8:
    addiu s1, s1, 0x1
L003478CC:
    lw v0, 0x140(sp)
    lw v0, 0xB8(v0)
    sw v0, 0xE4(sp)
    lw v0, 0xE4(sp)
    sltu v0, s1, v0
    bnez v0, L00347814
    nop
L003478E8:
    lwc1 $f1, 0xD4(sp)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L0034793C
    nop
    lw a0, 0x140(sp)
    lw a1, 0x150(sp)
    jal func_00345D30
    nop
    swc1 $f0, 0x134(sp)
    lwc1 $f1, 0x13C(sp)
    lwc1 $f0, 0x134(sp)
    add.s $f1, $f1, $f0
    lwc1 $f0, 0xD8(sp)
    c.lt.s $f1, $f0
    bc1f L0034795C
    nop
    addiu v0, zero, 0x1
    b L00347960
    nop
L0034793C:
    lwc1 $f1, 0x13C(sp)
    lwc1 $f0, 0xDC(sp)
    c.le.s $f1, $f0
    bc1t L0034795C
    nop
    addiu v0, zero, 0x1
    b L00347960
    nop
L0034795C:
    daddu v0, zero, zero
L00347960:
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
    addiu sp, sp, 0x160
    jr ra
    nop
}
#pragma schedule on

