/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_0034C7B0(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
extern "C" void func_0067ECC8(void);
#pragma schedule off
extern "C" asm void func_00347A00(void) {
    addiu sp, sp, -0x1B0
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
    sw a0, 0x190(sp)
    sw a1, 0x1A0(sp)
    daddu s3, zero, zero
    b L00347BE8
    nop
L00347A40:
    sw s3, 0x170(sp)
    lw v0, 0x190(sp)
    addiu v0, v0, 0xB0
    sw v0, 0x15C(sp)
    lw a0, 0x15C(sp)
    lw v1, 0x170(sp)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 2
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x158(sp)
    lw v0, 0x158(sp)
    sw v0, 0x154(sp)
    lw v1, 0x1A0(sp)
    lw v0, 0x154(sp)
    lw v0, 0x8(v0)
    bne v1, v0, L00347BE4
    nop
    sw s3, 0x16C(sp)
    lw v0, 0x190(sp)
    addiu v0, v0, 0xB0
    sw v0, 0x150(sp)
    lw a0, 0x150(sp)
    lw v1, 0x16C(sp)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 2
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x14C(sp)
    lw v0, 0x14C(sp)
    sw v0, 0x168(sp)
    lw v0, 0x168(sp)
    lw v0, 0x10(v0)
    sw v0, 0x164(sp)
    addiu v0, zero, 0x1
    sw v0, 0x160(sp)
    daddu s2, zero, zero
    b L00347BA4
    nop
L00347AE4:
    lw a0, 0x164(sp)
    sll v1, s2, 4
    lui v0, 0x76
    addiu v0, v0, 0x1D0
    addu v0, v0, v1
    lw v0, 0x0(v0)
    bne a0, v0, L00347BA0
    nop
    jal func_0047D8A0
    nop
    daddu a0, v0, zero
    jal func_0047DAA0
    nop
    dsll32 v1, v0, 24
    dsra32 v1, v1, 24
    bnez v1, L00347B64
    nop
    sll a0, s2, 4
    lui v1, 0x76
    addiu v1, v1, 0x1D0
    addu a0, v1, a0
    addiu v1, sp, 0xC0
    lwc1 $f3, 0x0(a0)
    lwc1 $f2, 0x4(a0)
    lwc1 $f1, 0x8(a0)
    lwc1 $f0, 0xC(a0)
    swc1 $f3, 0x0(v1)
    swc1 $f2, 0x4(v1)
    swc1 $f1, 0x8(v1)
    swc1 $f0, 0xC(v1)
    b L00347BD8
    nop
L00347B64:
    sll a0, s2, 4
    lui v1, 0x76
    addiu v1, v1, 0x1E0
    addu a0, v1, a0
    addiu v1, sp, 0xC0
    lwc1 $f3, 0x0(a0)
    lwc1 $f2, 0x4(a0)
    lwc1 $f1, 0x8(a0)
    lwc1 $f0, 0xC(a0)
    swc1 $f3, 0x0(v1)
    swc1 $f2, 0x4(v1)
    swc1 $f1, 0x8(v1)
    swc1 $f0, 0xC(v1)
    b L00347BD8
    nop
L00347BA0:
    addiu s2, s2, 0x1
L00347BA4:
    lw v0, 0x160(sp)
    sltu v0, s2, v0
    bnez v0, L00347AE4
    nop
    addiu a0, sp, 0xA0
    daddu a1, zero, zero
    addiu a2, zero, 0x10
    jal func_0067ECC8
    nop
    addiu v1, sp, 0xA0
    addiu a0, sp, 0xC0
    lq v1, 0x0(v1)
    sq v1, 0x0(a0)
L00347BD8:
    addiu s4, sp, 0xC0
    b L00347C34
    nop
L00347BE4:
    addiu s3, s3, 0x1
L00347BE8:
    lw v0, 0x190(sp)
    lw v0, 0xAC(v0)
    sw v0, 0x148(sp)
    lw v0, 0x148(sp)
    sltu v0, s3, v0
    bnez v0, L00347A40
    nop
    addiu a0, sp, 0xB0
    daddu a1, zero, zero
    addiu a2, zero, 0x10
    jal func_0067ECC8
    nop
    addiu v1, sp, 0xB0
    addiu a0, sp, 0xC0
    lq v1, 0x0(v1)
    sq v1, 0x0(a0)
    addiu v1, sp, 0xC0
    sw v1, 0x144(sp)
    lw s4, 0x144(sp)
L00347C34:
    addiu v1, sp, 0xD0
    lwc1 $f3, 0x0(s4)
    lwc1 $f2, 0x4(s4)
    lwc1 $f1, 0x8(s4)
    lwc1 $f0, 0xC(s4)
    swc1 $f3, 0x0(v1)
    swc1 $f2, 0x4(v1)
    swc1 $f1, 0x8(v1)
    swc1 $f0, 0xC(v1)
    daddu s0, zero, zero
    b L00347F14
    nop
L00347C64:
    lw v1, 0x190(sp)
    addiu v1, v1, 0xBC
    sw v1, 0x140(sp)
    lw a1, 0x140(sp)
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0x13C(sp)
    lw a0, 0x1A0(sp)
    lw v1, 0x13C(sp)
    lw v1, 0x48(v1)
    bne a0, v1, L00347F10
    nop
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0x138(sp)
    lw a0, 0x138(sp)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x134(sp)
    lw a0, 0x134(sp)
    jal func_0034C7B0
    nop
    sw v0, 0x18C(sp)
    lw v1, 0x190(sp)
    addiu v1, v1, 0xBC
    sw v1, 0x130(sp)
    lw a1, 0x130(sp)
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0x12C(sp)
    lw v1, 0x12C(sp)
    lwc1 $f0, 0x18(v1)
    swc1 $f0, 0x188(sp)
    daddu s1, zero, zero
    b L00347F00
    nop
L00347D18:
    lw v1, 0x190(sp)
    addiu v1, v1, 0xBC
    sw v1, 0x128(sp)
    lw a1, 0x128(sp)
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0x124(sp)
    lw v1, 0x124(sp)
    addiu v1, v1, 0xC
    sw v1, 0x17C(sp)
    lw v1, 0x17C(sp)
    addiu v1, v1, 0x8
    sw v1, 0x120(sp)
    lw a1, 0x120(sp)
    sll v1, s1, 1
    addu v1, v1, s1
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0x11C(sp)
    lw v1, 0x11C(sp)
    sw v1, 0x118(sp)
    lw v1, 0x190(sp)
    addiu v1, v1, 0xBC
    sw v1, 0x114(sp)
    lw a1, 0x114(sp)
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0x110(sp)
    lw v1, 0x110(sp)
    addiu v1, v1, 0xC
    sw v1, 0x180(sp)
    lw v1, 0x180(sp)
    addiu v1, v1, 0x8
    sw v1, 0x10C(sp)
    lw a1, 0x10C(sp)
    sll v1, s1, 1
    addu v1, v1, s1
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0x108(sp)
    lw v1, 0x108(sp)
    sw v1, 0x104(sp)
    lw v1, 0x104(sp)
    lwc1 $f1, 0x14(v1)
    lw v1, 0x118(sp)
    lwc1 $f0, 0x1C(v1)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x184(sp)
    lwc1 $f1, 0x188(sp)
    lwc1 $f0, 0xD8(sp)
    c.lt.s $f1, $f0
    bc1t L00347E28
    nop
    lwc1 $f1, 0x188(sp)
    lwc1 $f0, 0x184(sp)
    add.s $f1, $f1, $f0
    lwc1 $f0, 0xDC(sp)
    c.le.s $f1, $f0
    bc1t L00347E94
    nop
L00347E28:
    lw v1, 0x190(sp)
    addiu v1, v1, 0xBC
    sw v1, 0x100(sp)
    lw a1, 0x100(sp)
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0xFC(sp)
    lw v1, 0xFC(sp)
    addiu v1, v1, 0xC
    sw v1, 0x178(sp)
    lw v1, 0x178(sp)
    addiu v1, v1, 0x8
    sw v1, 0xF8(sp)
    lw a1, 0xF8(sp)
    sll v1, s1, 1
    addu v1, v1, s1
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0xF4(sp)
    lw fp, 0xF4(sp)
    sb zero, 0x0(fp)
    b L00347EEC
    nop
L00347E94:
    lw v1, 0x190(sp)
    addiu s7, v1, 0xBC
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 4
    lw v1, 0x0(s7)
    addu v1, v1, a0
    sw v1, 0xF0(sp)
    lw v1, 0xF0(sp)
    addiu v1, v1, 0xC
    sw v1, 0x174(sp)
    lw v1, 0x174(sp)
    addiu s6, v1, 0x8
    sll v1, s1, 1
    addu v1, v1, s1
    sll a0, v1, 4
    lw v1, 0x0(s6)
    addu v1, v1, a0
    sw v1, 0xEC(sp)
    lw s5, 0xEC(sp)
    addiu v1, zero, 0x1
    sb v1, 0x0(s5)
L00347EEC:
    lwc1 $f1, 0x188(sp)
    lwc1 $f0, 0x184(sp)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x188(sp)
    addiu s1, s1, 0x1
L00347F00:
    lw v1, 0x18C(sp)
    sltu v1, s1, v1
    bnez v1, L00347D18
    nop
L00347F10:
    addiu s0, s0, 0x1
L00347F14:
    lw v1, 0x190(sp)
    lw v1, 0xB8(v1)
    sw v1, 0xE8(sp)
    lw v1, 0xE8(sp)
    sltu v1, s0, v1
    bnez v1, L00347C64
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
    addiu sp, sp, 0x1B0
    jr ra
    nop
}
#pragma schedule on

