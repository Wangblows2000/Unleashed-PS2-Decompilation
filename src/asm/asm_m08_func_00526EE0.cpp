/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00538330(void);
extern "C" void func_00538340(void);
extern "C" void func_005383A0(void);
extern "C" void func_00538460(void);
#pragma schedule off
extern "C" asm void func_00526EE0(void) {
    addiu sp, sp, -0x80
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a2, zero
    sq s2, 0x20(sp)
    daddu s3, a3, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    addiu s1, zero, 0x1
    beq s2, s1, L00526F2C
    sq s0, 0x0(sp)
    beql s2, zero, L00526F40
    daddu a0, s5, zero
    b L00526F34
    nop
L00526F2C:
    b L00526F3C
    addiu s1, zero, 0x2
L00526F34:
    b L0052721C
    ld ra, 0x70(sp)
L00526F3C:
    daddu a0, s5, zero
L00526F40:
    jal func_00538330
    daddu a1, zero, zero
    sll v1, s2, 1
    addiu a0, zero, 0x1A
    addu v1, v1, s2
    subu s0, a0, s2
    sll s6, v1, 2
L00526F5C:
    slti at, s3, 0x1B
    bnez at, L00526F78
    nop
    addiu s2, zero, 0x1A
    b L00526F80
    subu s3, s3, s0
    nop
L00526F78:
    daddu s2, s3, zero
    daddu s3, zero, zero
L00526F80:
    daddu a0, s5, zero
    daddu a1, v0, zero
    daddu a2, s2, zero
    addiu a3, zero, 0x3
    jal func_005383A0
    daddu t0, s1, zero
    blez s2, L005271F8
    daddu a3, zero, zero
    slti at, s2, 0x9
    bnez at, L00527198
    addiu a2, s2, -0x8
    bltz s2, L00526FD0
    daddu v1, zero, zero
    lui at, 0x7FFF
    ori at, at, 0xFFFF
    slt at, s2, at
    beqz at, L00526FD0
    nop
    addiu v1, zero, 0x1
    nop
L00526FD0:
    beqz v1, L00527198
    nop
    lui a1, 0x3F80
    addiu a0, zero, 0x80
L00526FE0:
    addiu a3, a3, 0x8
    lwc1 $f0, 0x0(s4)
    slt v1, a3, a2
    swc1 $f0, 0x0(v0)
    lwc1 $f0, 0x4(s4)
    swc1 $f0, 0x4(v0)
    lwc1 $f0, 0x8(s4)
    swc1 $f0, 0x8(v0)
    sw a1, 0xC(v0)
    sw a0, 0x10(v0)
    sw a0, 0x14(v0)
    sw a0, 0x18(v0)
    sw a0, 0x1C(v0)
    sw a1, 0x28(v0)
    sw zero, 0x2C(v0)
    lwc1 $f0, 0xC(s4)
    swc1 $f0, 0x30(v0)
    lwc1 $f0, 0x10(s4)
    swc1 $f0, 0x34(v0)
    lwc1 $f0, 0x14(s4)
    swc1 $f0, 0x38(v0)
    sw a1, 0x3C(v0)
    sw a0, 0x40(v0)
    sw a0, 0x44(v0)
    sw a0, 0x48(v0)
    sw a0, 0x4C(v0)
    sw a1, 0x58(v0)
    sw zero, 0x5C(v0)
    lwc1 $f0, 0x18(s4)
    swc1 $f0, 0x60(v0)
    lwc1 $f0, 0x1C(s4)
    swc1 $f0, 0x64(v0)
    lwc1 $f0, 0x20(s4)
    swc1 $f0, 0x68(v0)
    sw a1, 0x6C(v0)
    sw a0, 0x70(v0)
    sw a0, 0x74(v0)
    sw a0, 0x78(v0)
    sw a0, 0x7C(v0)
    sw a1, 0x88(v0)
    sw zero, 0x8C(v0)
    lwc1 $f0, 0x24(s4)
    swc1 $f0, 0x90(v0)
    lwc1 $f0, 0x28(s4)
    swc1 $f0, 0x94(v0)
    lwc1 $f0, 0x2C(s4)
    swc1 $f0, 0x98(v0)
    sw a1, 0x9C(v0)
    sw a0, 0xA0(v0)
    sw a0, 0xA4(v0)
    sw a0, 0xA8(v0)
    sw a0, 0xAC(v0)
    sw a1, 0xB8(v0)
    sw zero, 0xBC(v0)
    lwc1 $f0, 0x30(s4)
    swc1 $f0, 0xC0(v0)
    lwc1 $f0, 0x34(s4)
    swc1 $f0, 0xC4(v0)
    lwc1 $f0, 0x38(s4)
    swc1 $f0, 0xC8(v0)
    sw a1, 0xCC(v0)
    sw a0, 0xD0(v0)
    sw a0, 0xD4(v0)
    sw a0, 0xD8(v0)
    sw a0, 0xDC(v0)
    sw a1, 0xE8(v0)
    sw zero, 0xEC(v0)
    lwc1 $f0, 0x3C(s4)
    swc1 $f0, 0xF0(v0)
    lwc1 $f0, 0x40(s4)
    swc1 $f0, 0xF4(v0)
    lwc1 $f0, 0x44(s4)
    swc1 $f0, 0xF8(v0)
    sw a1, 0xFC(v0)
    sw a0, 0x100(v0)
    sw a0, 0x104(v0)
    sw a0, 0x108(v0)
    sw a0, 0x10C(v0)
    sw a1, 0x118(v0)
    sw zero, 0x11C(v0)
    lwc1 $f0, 0x48(s4)
    swc1 $f0, 0x120(v0)
    lwc1 $f0, 0x4C(s4)
    swc1 $f0, 0x124(v0)
    lwc1 $f0, 0x50(s4)
    swc1 $f0, 0x128(v0)
    sw a1, 0x12C(v0)
    sw a0, 0x130(v0)
    sw a0, 0x134(v0)
    sw a0, 0x138(v0)
    sw a0, 0x13C(v0)
    sw a1, 0x148(v0)
    sw zero, 0x14C(v0)
    lwc1 $f0, 0x54(s4)
    swc1 $f0, 0x150(v0)
    lwc1 $f0, 0x58(s4)
    swc1 $f0, 0x154(v0)
    lwc1 $f0, 0x5C(s4)
    swc1 $f0, 0x158(v0)
    addiu s4, s4, 0x60
    sw a1, 0x15C(v0)
    sw a0, 0x160(v0)
    sw a0, 0x164(v0)
    sw a0, 0x168(v0)
    sw a0, 0x16C(v0)
    sw a1, 0x178(v0)
    sw zero, 0x17C(v0)
    bnez v1, L00526FE0
    addiu v0, v0, 0x180
    nop
L00527198:
    slt at, a3, s2
    beqz at, L005271F8
    nop
    lui a1, 0x3F80
    addiu a0, zero, 0x80
    nop
L005271B0:
    addiu a3, a3, 0x1
    lwc1 $f0, 0x0(s4)
    slt v1, a3, s2
    swc1 $f0, 0x0(v0)
    lwc1 $f0, 0x4(s4)
    swc1 $f0, 0x4(v0)
    lwc1 $f0, 0x8(s4)
    swc1 $f0, 0x8(v0)
    addiu s4, s4, 0xC
    sw a1, 0xC(v0)
    sw a0, 0x10(v0)
    sw a0, 0x14(v0)
    sw a0, 0x18(v0)
    sw a0, 0x1C(v0)
    sw a1, 0x28(v0)
    sw zero, 0x2C(v0)
    bnez v1, L005271B0
    addiu v0, v0, 0x30
L005271F8:
    daddu a0, s5, zero
    jal func_00538460
    daddu a1, v0, zero
    bgtz s3, L00526F5C
    subu s4, s4, s6
    daddu a0, s5, zero
    jal func_00538340
    daddu a1, v0, zero
    ld ra, 0x70(sp)
L0052721C:
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

