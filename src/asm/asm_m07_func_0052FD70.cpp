/* ASM FALLBACK: library code with pipeline nops not emitted by mwccps2 3.0.1 -O4,s game settings */
#include "common.h"
extern "C" void func_0052FCB0(void);
extern "C" void func_0052FD30(void);
#pragma schedule off
extern "C" asm void func_0052FD70(void) {
    addiu sp, sp, -0x10
    daddu t8, a1, zero
    beqz a0, L00530018
    sd ra, 0x0(sp)
    beql t8, zero, L0053001C
    ld ra, 0x0(sp)
    lwc1 $f2, 0x0(t8)
    addiu v1, zero, 0x2
    lwc1 $f1, 0x4(t8)
    lwc1 $f0, 0x8(t8)
    swc1 $f2, 0x0(a0)
    swc1 $f1, 0x4(a0)
    swc1 $f0, 0x8(a0)
    lwc1 $f0, 0xC(t8)
    swc1 $f0, 0xC(a0)
    lw a1, 0x10(t8)
    sw a1, 0x10(a0)
    lw a1, 0x14(t8)
    sw a1, 0x14(a0)
    lw a1, 0x18(t8)
    sw a1, 0x18(a0)
    lw a1, 0x1C(t8)
    sw a1, 0x1C(a0)
    lw a1, 0x20(t8)
    sw a1, 0x20(a0)
    lw a1, 0x24(t8)
    sw a1, 0x24(a0)
    lw a1, 0x28(t8)
    sw a1, 0x28(a0)
    lw a1, 0x2C(t8)
    sw a1, 0x2C(a0)
    lw a1, 0x30(t8)
    sw a1, 0x30(a0)
    lw a1, 0x34(t8)
    sw a1, 0x34(a0)
    lw a1, 0x38(t8)
    sw a1, 0x38(a0)
    lw a1, 0x3C(t8)
    sw a1, 0x3C(a0)
    lw a1, 0x40(t8)
    sw a1, 0x40(a0)
    lw a1, 0x44(t8)
    sw a1, 0x44(a0)
    lw a1, 0x48(t8)
    sw a1, 0x48(a0)
    lwc1 $f0, 0x4C(t8)
    swc1 $f0, 0x4C(a0)
    lwc1 $f0, 0x50(t8)
    swc1 $f0, 0x50(a0)
    lwc1 $f0, 0x54(t8)
    swc1 $f0, 0x54(a0)
    lw a1, 0x48(a0)
    beql a1, v1, L0052FE68
    lw v1, 0x44(a0)
    addiu v1, zero, 0x1
    beq a1, v1, L0052FE64
    nop
    beql a1, zero, L0052FE74
    addiu v1, a0, 0x58
    b L0052FE70
    sw zero, 0x48(a0)
L0052FE64:
    lw v1, 0x44(a0)
L0052FE68:
    ori v1, v1, 0x200
    sw v1, 0x44(a0)
L0052FE70:
    addiu v1, a0, 0x58
L0052FE74:
    addiu a1, zero, -0x10
    sw v1, 0x14(a0)
    lw a0, 0x10(a0)
    lw a3, 0x14(t8)
    sll a0, a0, 3
    addu a0, v1, a0
    addiu a0, a0, 0xF
    beqz a2, L0052FFA0
    and a0, a0, a1
    lw a1, 0x10(t8)
    blez a1, L00530018
    daddu t7, zero, zero
L0052FEA4:
    lw a1, 0x0(a3)
    sw a1, 0x0(v1)
    lw t1, 0xC(a2)
    lw t2, 0x10(a2)
    blez t1, L0052FF10
    daddu t3, zero, zero
    lui t0, 0x1E0
L0052FEC0:
    lw a1, 0x0(t2)
    and a1, a1, t0
    beqz a1, L0052FEE8
    nop
    lh a1, 0x8(t2)
    bne t7, a1, L0052FF00
    nop
    b L0052FF18
    addiu t0, zero, 0x1
    nop
L0052FEE8:
    lw a1, 0x8(t2)
    bne t7, a1, L0052FF00
    nop
    b L0052FF18
    addiu t0, zero, 0x1
    nop
L0052FF00:
    addiu t3, t3, 0x1
    slt a1, t3, t1
    bnez a1, L0052FEC0
    addiu t2, t2, 0x28
L0052FF10:
    daddu t0, zero, zero
    nop
L0052FF18:
    addiu a1, zero, 0x1
    bne t0, a1, L0052FF78
    nop
    lw t0, 0x0(a3)
    addiu a1, zero, 0x800
    beq t0, a1, L0052FF60
    nop
    addiu a1, zero, 0x400
    beq t0, a1, L0052FF48
    nop
    b L0052FF80
    nop
L0052FF48:
    sw a0, 0x4(v1)
    jal func_0052FD30
    lw a1, 0x4(a3)
    b L0052FF80
    addiu a0, a0, 0x70
    nop
L0052FF60:
    sw a0, 0x4(v1)
    jal func_0052FCB0
    lw a1, 0x4(a3)
    b L0052FF80
    addiu a0, a0, 0xE0
    nop
L0052FF78:
    lw a1, 0x4(a3)
    sw a1, 0x4(v1)
L0052FF80:
    lw a1, 0x10(t8)
    addiu t7, t7, 0x1
    addiu a3, a3, 0x8
    slt a1, t7, a1
    bnez a1, L0052FEA4
    addiu v1, v1, 0x8
    b L00530018
    nop
L0052FFA0:
    lw a1, 0x10(t8)
    blez a1, L00530018
    daddu t7, zero, zero
L0052FFAC:
    lw a2, 0x0(a3)
    addiu a1, zero, 0x800
    sw a2, 0x0(v1)
    lw a2, 0x0(a3)
    beq a2, a1, L0052FFF0
    nop
    addiu a1, zero, 0x400
    beq a2, a1, L0052FFD8
    nop
    b L00530000
    nop
L0052FFD8:
    sw a0, 0x4(v1)
    jal func_0052FD30
    lw a1, 0x4(a3)
    b L00530000
    addiu a0, a0, 0x70
    nop
L0052FFF0:
    sw a0, 0x4(v1)
    jal func_0052FCB0
    lw a1, 0x4(a3)
    addiu a0, a0, 0xE0
L00530000:
    lw a1, 0x10(t8)
    addiu t7, t7, 0x1
    addiu a3, a3, 0x8
    slt a1, t7, a1
    bnez a1, L0052FFAC
    addiu v1, v1, 0x8
L00530018:
    ld ra, 0x0(sp)
L0053001C:
    jr ra
    addiu sp, sp, 0x10
}
#pragma schedule on

