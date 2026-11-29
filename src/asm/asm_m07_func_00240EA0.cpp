/* ASM FALLBACK: C attempt did not reproduce the original (register allocation in GS packet build) */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00240EA0(void) {
    addiu sp, sp, -0x20
    srl t4, a3, 4
    sll v1, t4, 1
    sq s1, 0x10(sp)
    addu v1, v1, t4
    sll v1, v1, 1
    addiu v1, v1, 0x8
    sll v1, v1, 4
    sltu at, a2, v1
    beqz at, L00240ED4
    sq s0, 0x0(sp)
    b L002410C8
    addiu v0, zero, -0x2
L00240ED4:
    bnel a1, zero, L00240EE8
    srl a0, t3, 8
    b L002410C8
    addiu v0, zero, -0x1
    srl a0, t3, 8
L00240EE8:
    beqz t1, L00240F20
    srl a2, a3, 6
    addiu v1, zero, 0x2
    beql t1, v1, L00240F08
    sll t5, t0, 5
    b L00240F38
    dsll32 v1, a0, 0
    sll t5, t0, 5
L00240F08:
    bgez t5, L00240F34
    sra v0, t5, 4
    addiu v0, t5, 0xF
    sra v0, v0, 4
    b L00240F34
    nop
L00240F20:
    sll t5, t0, 6
    bgez t5, L00240F34
    sra v0, t5, 4
    addiu v0, t5, 0xF
    sra v0, v0, 4
L00240F34:
    dsll32 v1, a0, 0
L00240F38:
    dsll32 s0, t1, 0
    dsra32 v1, v1, 0
    dsra32 s0, s0, 0
    dsll32 a0, v1, 0
    dsll t7, s0, 24
    dsll32 v1, a2, 0
    or t7, t7, a0
    dsra32 v1, v1, 0
    sq zero, 0x0(a1)
    dsll32 t6, v1, 16
    lui a3, 0x7000
    dsll32 v1, t0, 0
    or t6, t6, t7
    dsrl32 v1, v1, 0
    dsll32 a0, s0, 24
    dsll32 v1, v1, 0
    or a0, a0, t6
    ori a2, v1, 0x10
    addiu s1, zero, 0x3F
    lui v1, 0x5000
    addiu t6, zero, 0x50
    sw v1, 0x0(a1)
    addiu t7, a1, 0x70
    addiu v1, a1, 0x20
    addiu t9, zero, 0x51
    sw v1, 0x4(a1)
    addiu t8, zero, 0x53
    lui v1, 0x1000
    sq zero, 0x10(a1)
    sw a3, 0x10(a1)
    ori t3, v1, 0x4
    dsll32 t0, v1, 0
    sq zero, 0x20(a1)
    lui v1, 0x5100
    sw t3, 0x20(a1)
    ori t1, v1, 0x4
    addiu a3, zero, 0x3
    sw t1, 0x2C(a1)
    or a3, a3, t0
    sq zero, 0x30(a1)
    or v1, v0, v1
    sd a3, 0x30(a1)
    addiu a3, zero, 0xE
    sd a3, 0x38(a1)
    sq zero, 0x40(a1)
    sd zero, 0x40(a1)
    sd s1, 0x48(a1)
    sq zero, 0x50(a1)
    sd a0, 0x50(a1)
    sd t6, 0x58(a1)
    addiu a0, zero, 0x52
    sq zero, 0x60(a1)
    daddu t6, zero, zero
    sd a2, 0x60(a1)
    sd a0, 0x68(a1)
    dsll32 a2, v0, 0
    addiu a1, zero, 0x2
    lui a0, 0x3000
    or s1, a1, t0
    or a0, v0, a0
    lui a1, 0x800
    dsra32 a2, a2, 0
    addiu v0, t4, -0x1
    b L002410A8
    dsll32 t0, a1, 0
    sq zero, 0x0(t7)
L00241040:
    sll s0, t6, 4
    sw t3, 0x0(t7)
    xor a1, t6, v0
    sw t1, 0xC(t7)
    sltiu a1, a1, 0x1
    sd s1, 0x10(t7)
    dsll a1, a1, 15
    sd a3, 0x18(t7)
    or a1, a2, a1
    sq zero, 0x20(t7)
    dsll32 s0, s0, 0
    sd s0, 0x20(t7)
    or a1, a1, t0
    sd t9, 0x28(t7)
    addiu t6, t6, 0x1
    sq zero, 0x30(t7)
    sd zero, 0x30(t7)
    sd t8, 0x38(t7)
    sq zero, 0x40(t7)
    sd a1, 0x40(t7)
    sq zero, 0x50(t7)
    sw a0, 0x50(t7)
    sw t2, 0x54(t7)
    sw v1, 0x5C(t7)
    addu t2, t2, t5
    addiu t7, t7, 0x60
L002410A8:
    slt a1, t6, t4
    bnel a1, zero, L00241040
    sq zero, 0x0(t7)
    sq zero, 0x0(t7)
    lui v0, 0x6000
    sw v0, 0x0(t7)
    daddu v0, zero, zero
    sw zero, 0x4(t7)
L002410C8:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

