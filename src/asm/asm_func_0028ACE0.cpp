/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_0028BFA0(void);
extern "C" void func_0028DF20(void);
extern "C" void func_0028F1D0(void);
extern "C" void func_0028F1E0(void);
#pragma schedule off
extern "C" asm void func_0028ACE0(void) {
    addiu sp, sp, -0x170
    addiu v1, zero, 0x1
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    lw a0, 0x4(a1)
    bne a0, v1, L0028B200
    daddu s1, a2, zero
    lwc1 $f12, 0x40(s3)
    addiu a0, sp, 0x16C
    addiu a1, sp, 0x168
    addiu a2, sp, 0x164
    jal func_0028BFA0
    daddu s0, zero, zero
    lw v1, 0x16C(sp)
    bltz v1, L0028AE30
    nop
    lw a3, 0x3C(s2)
    slt at, v1, a3
    beqz at, L0028AE30
    nop
    lw a2, 0x40(s2)
    sll v1, v1, 2
    addu v1, a2, v1
    lw a0, 0x0(v1)
    bltz a0, L0028AE30
    nop
    lwc1 $f1, 0x164(sp)
    sll v1, a0, 2
    mtc1 zero, $f0
    addu v1, v1, a0
    lw a1, 0x20(s1)
    sll v1, v1, 2
    c.eq.s $f0, $f1
    bc1f L0028AD90
    addu s0, a1, v1
    lw v1, 0x168(sp)
    slt at, v1, a3
    beql at, zero, L0028AE14
    lwc1 $f0, 0x4(s0)
L0028AD90:
    lw a0, 0x168(sp)
    lui v1, 0x3F80
    mtc1 v1, $f0
    daddu t0, zero, zero
    lwc1 $f5, 0x164(sp)
    sll v1, a0, 2
    addu v1, a2, v1
    lw a0, 0x0(v1)
    sub.s $f4, $f0, $f5
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu a3, a1, v1
L0028ADC4:
    sll v1, t0, 3
    addu a2, a3, v1
    addu a1, s0, v1
    lwc1 $f2, 0x4(a2)
    addu v1, v1, sp
    lwc1 $f3, 0x4(a1)
    addiu t0, t0, 0x1
    lwc1 $f0, 0x8(a2)
    addiu a0, v1, 0x150
    mula.s $f2, $f5
    slti v1, t0, 0x2
    madd.s $f2, $f3, $f4
    lwc1 $f1, 0x8(a1)
    mula.s $f0, $f5
    swc1 $f2, 0x0(a0)
    madd.s $f0, $f1, $f4
    bnez v1, L0028ADC4
    swc1 $f0, 0x4(a0)
    b L0028AE30
    nop
L0028AE14:
    lwc1 $f2, 0x8(s0)
    lwc1 $f1, 0xC(s0)
    swc1 $f0, 0x150(sp)
    lwc1 $f0, 0x10(s0)
    swc1 $f2, 0x154(sp)
    swc1 $f1, 0x158(sp)
    swc1 $f0, 0x15C(sp)
L0028AE30:
    beql s0, zero, L0028B078
    lw v1, 0x8C(s3)
    jal func_0028F1D0
    daddu a0, s2, zero
    beql v0, zero, L0028AE5C
    daddu a0, s2, zero
    lwc1 $f1, 0x150(sp)
    lwc1 $f0, 0x158(sp)
    swc1 $f0, 0x150(sp)
    swc1 $f1, 0x158(sp)
    daddu a0, s2, zero
L0028AE5C:
    jal func_0028F1E0
    nop
    beql v0, zero, L0028AE80
    lw a0, 0x8C(s3)
    lwc1 $f1, 0x154(sp)
    lwc1 $f0, 0x15C(sp)
    swc1 $f0, 0x154(sp)
    swc1 $f1, 0x15C(sp)
    lw a0, 0x8C(s3)
L0028AE80:
    bnel a0, zero, L0028AEB0
    lw v1, 0x94(s3)
    addiu a0, s3, 0x98
    addiu v1, s3, 0xE8
    sw a0, 0x8C(s3)
    sw v1, 0x90(s3)
    addiu a0, s3, 0x138
    sw a0, 0x94(s3)
    addiu v1, zero, 0x1
    sw zero, 0x13C(s3)
    b L0028AFD8
    sw v1, 0x88(s3)
L0028AEB0:
    bnel v1, zero, L0028AFDC
    lw a0, 0x0(s0)
    lw t3, 0x90(s3)
    daddu t4, zero, zero
L0028AEC0:
    sll v1, t4, 1
    addu v1, v1, t4
    sll a1, v1, 2
    addiu t4, t4, 0x1
    addu a3, t3, a1
    addu t2, a0, a1
    lwc1 $f0, 0x0(a3)
    addu v1, a1, sp
    addiu a2, v1, 0xF0
    addiu t1, v1, 0x120
    lwc1 $f2, 0x0(t2)
    lw t0, 0x8(t2)
    swc1 $f0, 0x0(a2)
    lw a1, 0x8(a3)
    lwc1 $f0, 0x4(a3)
    slti v1, t4, 0x4
    lwc1 $f1, 0x4(t2)
    swc1 $f2, 0x0(t1)
    swc1 $f0, 0x4(a2)
    swc1 $f1, 0x4(t1)
    sw a1, 0x8(a2)
    bnez v1, L0028AEC0
    sw t0, 0x8(t1)
    lw v1, 0x13C(s3)
    beql v1, zero, L0028AF3C
    addiu a0, s3, 0x98
    jal func_0028DF20
    nop
    jal func_0028DF20
    lw a0, 0x90(s3)
    addiu a0, s3, 0x98
L0028AF3C:
    addiu v1, s3, 0xE8
    sw a0, 0x8C(s3)
    sw v1, 0x90(s3)
    addiu a0, s3, 0x138
    daddu v1, zero, zero
    sw a0, 0x94(s3)
L0028AF54:
    sll a0, v1, 2
    lw a1, 0x8C(s3)
    addu a2, a0, v1
    sll a0, v1, 1
    sll t1, a2, 2
    addu a0, a0, v1
    addu t0, a1, t1
    sll a0, a0, 2
    addiu v1, v1, 0x1
    addu a1, a0, sp
    addiu a0, a1, 0x120
    lwc1 $f2, 0x0(a0)
    addiu a1, a1, 0xF0
    lwc1 $f0, 0x4(a0)
    lw a3, 0x8(a0)
    lw a2, 0x8(a1)
    lwc1 $f1, 0x0(a1)
    swc1 $f2, 0x0(t0)
    swc1 $f0, 0x4(t0)
    slti a0, v1, 0x4
    lwc1 $f0, 0x4(a1)
    lw a1, 0x8C(s3)
    addu a1, a1, t1
    sw a3, 0x8(a1)
    lw a1, 0x90(s3)
    addu a1, a1, t1
    swc1 $f1, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw a1, 0x90(s3)
    addu a1, a1, t1
    bnez a0, L0028AF54
    sw a2, 0x8(a1)
    sw zero, 0x13C(s3)
L0028AFD8:
    lw a0, 0x0(s0)
L0028AFDC:
    lwc1 $f3, 0x150(sp)
    lw v1, 0x94(s3)
    lwc1 $f2, 0x154(sp)
    lwc1 $f1, 0x15C(sp)
    daddu a3, zero, zero
    lwc1 $f0, 0x158(sp)
    sw a0, 0x0(v1)
    lw v1, 0x8C(s3)
    swc1 $f3, 0xC(v1)
    lw v1, 0x8C(s3)
    swc1 $f2, 0x10(v1)
    lw v1, 0x8C(s3)
    swc1 $f3, 0x20(v1)
    lw v1, 0x8C(s3)
    swc1 $f1, 0x24(v1)
    lw v1, 0x8C(s3)
    swc1 $f0, 0x34(v1)
    lw v1, 0x8C(s3)
    swc1 $f2, 0x38(v1)
    lw v1, 0x8C(s3)
    swc1 $f0, 0x48(v1)
    lw v1, 0x8C(s3)
    swc1 $f1, 0x4C(v1)
L0028B038:
    sll a0, a3, 2
    lw v1, 0x8C(s3)
    addu a1, a0, a3
    sll a2, a1, 2
    lw a0, 0x90(s3)
    addu a1, v1, a2
    addiu a3, a3, 0x1
    lwc1 $f0, 0xC(a1)
    slti v1, a3, 0x4
    addu a0, a0, a2
    swc1 $f0, 0xC(a0)
    lwc1 $f0, 0x10(a1)
    bnez v1, L0028B038
    swc1 $f0, 0x10(a0)
    b L0028B204
    ld ra, 0x40(sp)
L0028B078:
    bnel v1, zero, L0028B0A4
    lw a0, 0x94(s3)
    addiu v1, s3, 0x98
    addiu a0, s3, 0xE8
    sw v1, 0x8C(s3)
    sw a0, 0x90(s3)
    addiu v1, zero, 0x1
    sw zero, 0x94(s3)
    sw zero, 0x13C(s3)
    b L0028B200
    sw v1, 0x88(s3)
L0028B0A4:
    beqz a0, L0028B200
    nop
    lw v1, 0x13C(s3)
    beql v1, zero, L0028B0C4
    sw zero, 0x94(s3)
    jal func_0028DF20
    nop
    sw zero, 0x94(s3)
L0028B0C4:
    daddu t4, zero, zero
    lw a0, 0x8C(s3)
    lw t3, 0x90(s3)
L0028B0D0:
    sll v1, t4, 2
    addu v1, v1, t4
    sll a1, v1, 2
    addiu t4, t4, 0x1
    addu t2, a0, a1
    addu v1, a1, sp
    lwc1 $f2, 0x0(t2)
    addiu t1, v1, 0xA0
    lwc1 $f0, 0x4(t2)
    addu a3, t3, a1
    addiu a2, v1, 0x50
    lw t0, 0x8(t2)
    swc1 $f2, 0x0(t1)
    lw a1, 0x8(a3)
    swc1 $f0, 0x4(t1)
    slti v1, t4, 0x4
    lwc1 $f1, 0xC(t2)
    sw t0, 0x8(t1)
    lwc1 $f0, 0x10(t2)
    swc1 $f1, 0xC(t1)
    lwc1 $f1, 0x0(a3)
    swc1 $f0, 0x10(t1)
    lwc1 $f0, 0x4(a3)
    swc1 $f1, 0x0(a2)
    lwc1 $f1, 0xC(a3)
    swc1 $f0, 0x4(a2)
    sw a1, 0x8(a2)
    lwc1 $f0, 0x10(a3)
    swc1 $f1, 0xC(a2)
    bnez v1, L0028B0D0
    swc1 $f0, 0x10(a2)
    lw v1, 0x13C(s3)
    beql v1, zero, L0028B16C
    addiu v1, s3, 0x98
    jal func_0028DF20
    nop
    jal func_0028DF20
    lw a0, 0x90(s3)
    addiu v1, s3, 0x98
L0028B16C:
    addiu a0, s3, 0xE8
    sw v1, 0x8C(s3)
    daddu v1, zero, zero
    sw a0, 0x90(s3)
L0028B17C:
    sll a0, v1, 1
    lw a1, 0x8C(s3)
    addu a2, a0, v1
    sll a0, v1, 2
    sll t1, a2, 2
    addu a0, a0, v1
    addu t0, a1, t1
    sll a0, a0, 2
    addiu v1, v1, 0x1
    addu a1, a0, sp
    addiu a0, a1, 0xA0
    lwc1 $f2, 0x0(a0)
    addiu a1, a1, 0x50
    lwc1 $f0, 0x4(a0)
    lw a3, 0x8(a0)
    lw a2, 0x8(a1)
    lwc1 $f1, 0x0(a1)
    swc1 $f2, 0x0(t0)
    swc1 $f0, 0x4(t0)
    slti a0, v1, 0x4
    lwc1 $f0, 0x4(a1)
    lw a1, 0x8C(s3)
    addu a1, a1, t1
    sw a3, 0x8(a1)
    lw a1, 0x90(s3)
    addu a1, a1, t1
    swc1 $f1, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw a1, 0x90(s3)
    addu a1, a1, t1
    bnez a0, L0028B17C
    sw a2, 0x8(a1)
    sw zero, 0x13C(s3)
L0028B200:
    ld ra, 0x40(sp)
L0028B204:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x170
}
#pragma schedule on

