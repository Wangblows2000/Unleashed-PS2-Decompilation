/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00536D80(void);
extern "C" void func_00536DC0(void);
extern "C" void func_005371A0(void);
extern "C" void func_005371B0(void);
extern "C" void func_005371F0(void);
extern "C" void func_00537240(void);
extern "C" void func_00537260(void);
#pragma schedule off
extern "C" asm void func_00526AE0(void) {
    addiu sp, sp, -0x90
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, -0x4160(gp)
    daddu s0, a0, zero
    beq v1, s0, L00526B30
    daddu s3, a2, zero
    lw a0, -0x415C(gp)
    addiu v1, zero, 0x1
    sw s0, -0x4160(gp)
    beqz a0, L00526B30
    sw v1, -0x4164(gp)
    jal func_005371B0
    nop
    sw zero, -0x415C(gp)
L00526B30:
    lw v1, -0x4164(gp)
    beql v1, zero, L00526BC0
    addiu v1, zero, 0x1A
    addiu a3, zero, 0x1
    beql s0, a3, L00526B6C
    addiu a3, zero, 0x2
    beqz s0, L00526B6C
    nop
    b L00526B64
    nop
    addiu a3, zero, 0x2
    b L00526B6C
    nop
L00526B64:
    b L00526E78
    ld ra, 0x50(sp)
L00526B6C:
    lui v0, 0x8A
    addiu a0, sp, 0x60
    lw t0, -0x32E0(v0)
    daddu a1, zero, zero
    lui v0, 0x8A
    lw t1, -0x32DC(v0)
    lui v0, 0x8A
    lw t2, -0x32D8(v0)
    lui v0, 0x8A
    lw t3, -0x32D4(v0)
    jal func_00536D80
    addiu a2, zero, 0x1
    jal func_00536DC0
    addiu a0, sp, 0x60
    jal func_005371F0
    nop
    jal func_005371A0
    addiu a0, zero, 0x1
    sw v0, -0x415C(gp)
    sw zero, -0x4164(gp)
    addiu v1, zero, 0x1A
L00526BC0:
    sll v0, s0, 1
    subu s1, v1, s0
    addu v0, v0, s0
    sll s0, v0, 2
L00526BD0:
    slti at, s3, 0x1B
    bnez at, L00526BE8
    nop
    addiu s2, zero, 0x1A
    b L00526BF0
    subu s3, s3, s1
L00526BE8:
    daddu s2, s3, zero
    daddu s3, zero, zero
L00526BF0:
    lw a0, -0x415C(gp)
    daddu a1, s2, zero
    addiu a2, zero, 0x3
    jal func_00537240
    daddu a3, zero, zero
    blez s2, L00526E60
    daddu a3, zero, zero
    slti at, s2, 0x9
    bnez at, L00526E00
    addiu a2, s2, -0x8
    bltz s2, L00526C38
    daddu v1, zero, zero
    lui at, 0x7FFF
    ori at, at, 0xFFFF
    slt at, s2, at
    beqz at, L00526C38
    nop
    addiu v1, zero, 0x1
L00526C38:
    beqz v1, L00526E00
    nop
    lui a1, 0x3F80
    addiu a0, zero, 0x80
L00526C48:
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
    bnez v1, L00526C48
    addiu v0, v0, 0x180
    nop
L00526E00:
    slt at, a3, s2
    beqz at, L00526E60
    nop
    lui a1, 0x3F80
    addiu a0, zero, 0x80
    nop
L00526E18:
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
    bnez v1, L00526E18
    addiu v0, v0, 0x30
L00526E60:
    jal func_00537260
    daddu a0, v0, zero
    sw v0, -0x415C(gp)
    bgtz s3, L00526BD0
    subu s4, s4, s0
    ld ra, 0x50(sp)
L00526E78:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

