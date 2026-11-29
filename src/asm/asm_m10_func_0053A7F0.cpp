/* ASM FALLBACK: library code with pipeline/alignment nops not emitted by mwccps2 3.0.1 -O4,s; C not attempted */
#include "common.h"
extern "C" void func_00539ED0(void);
extern "C" void func_0053A0D0(void);
extern "C" void func_0053A170(void);
extern "C" void func_0053B310(void);
extern "C" void func_0053B640(void);
extern "C" void func_0053B6F0(void);
#pragma schedule off
extern "C" asm void func_0053A7F0(void) {
    addiu sp, sp, -0x110
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    daddu s7, a2, zero
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
L0053A824:
    lw a1, 0x8(s3)
L0053A828:
    bnez a1, L0053A878
    nop
    daddu a0, s4, zero
    jal func_0053B6F0
    daddu a1, s3, zero
    daddu a0, v0, zero
    jal func_0053B310
    daddu a1, s3, zero
    lw v0, 0x4(s3)
    bnez v0, L0053A860
    nop
    jal func_00539ED0
    nop
    nop
L0053A860:
    daddu a0, s4, zero
    jal func_0053B640
    daddu a1, s3, zero
    lw a1, 0x8(s3)
    beql a1, zero, L0053A828
    lw a1, 0x8(s3)
L0053A878:
    lbu s1, 0x0(a1)
    andi v1, s1, 0x1F
    sltiu at, v1, 0x10
    beqz at, L0053AFB0
    nop
    lui a0, 0x81
    sll v1, v1, 2
    addiu a0, a0, 0x7FD0
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    addiu a0, a1, 0x1
    jal func_0053A170
    addiu a1, sp, 0x10C
    lw a0, 0x8(s3)
    lw v1, 0x10C(sp)
    addu v1, a0, v1
    b L0053AFB8
    sw v1, 0x8(s3)
    addiu a0, a1, 0x1
    jal func_0053A170
    addiu a1, sp, 0x108
    lw a0, 0x18(s4)
    daddu s0, v0, zero
    lw v1, 0x108(sp)
    lbu a3, 0x1(v0)
    lbu a2, 0x0(v0)
    addu a0, a0, v1
    lbu v1, 0x2(v0)
    sll a3, a3, 8
    or a2, a2, a3
    lbu v0, 0x3(v0)
    sll v1, v1, 16
    or v1, v1, a2
    sll v0, v0, 24
    or v0, v0, v1
    jalr ra, v0
    addiu a1, zero, -0x1
    addiu v1, s0, 0x4
    b L0053AFB8
    sw v1, 0x8(s3)
    addiu a0, a1, 0x1
    addiu a1, sp, 0x104
    jal func_0053A170
    andi s2, s1, 0x40
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0x100
    lbu v1, 0x1(v0)
    addiu s0, v0, 0x4
    lbu a0, 0x2(v0)
    lbu a1, 0x0(v0)
    sll a2, v1, 8
    lbu v1, 0x3(v0)
    sll a0, a0, 16
    or a1, a1, a2
    or a0, a0, a1
    sll v1, v1, 24
    beqz s2, L0053A988
    or a2, v1, a0
    lw v1, 0x104(sp)
    sll v1, v1, 4
    addu v1, s4, v1
    lq v1, 0x20(v1)
    dsll32 v1, v1, 24
    b L0053A998
    dsra32 v1, v1, 24
L0053A988:
    lw a0, 0x18(s4)
    lw v1, 0x104(sp)
    addu v1, a0, v1
    lb v1, 0x0(v1)
L0053A998:
    beqz v1, L0053A9B8
    nop
    lw v1, 0x18(s4)
    addiu a1, zero, -0x1
    lw v0, 0x100(sp)
    jalr ra, a2
    addu a0, v1, v0
    nop
L0053A9B8:
    b L0053AFB8
    sw s0, 0x8(s3)
    addiu a0, a1, 0x1
    addiu a1, sp, 0xFC
    jal func_0053A170
    andi s2, s1, 0x20
    lbu a1, 0x1(v0)
    addiu s0, v0, 0x4
    lbu v1, 0x2(v0)
    lbu a0, 0x0(v0)
    sll a1, a1, 8
    sll v1, v1, 16
    lbu v0, 0x3(v0)
    or a0, a0, a1
    or v1, v1, a0
    sll v0, v0, 24
    beqz s2, L0053AA1C
    or a2, v0, v1
    lw v0, 0xFC(sp)
    sll v0, v0, 4
    addu v0, s4, v0
    lq v0, 0x20(v0)
    dsll32 a0, v0, 0
    b L0053AA2C
    dsra32 a0, a0, 0
L0053AA1C:
    lw v1, 0x18(s4)
    lw v0, 0xFC(sp)
    addu v0, v1, v0
    lw a0, 0x0(v0)
L0053AA2C:
    jalr ra, a2
    addiu a1, zero, -0x1
    b L0053AFB8
    sw s0, 0x8(s3)
    nop
    addiu a0, a1, 0x1
    jal func_0053A170
    addiu a1, sp, 0xF8
    daddu a0, v0, zero
    jal func_0053A0D0
    addiu a1, sp, 0xF4
    daddu a0, v0, zero
    jal func_0053A0D0
    addiu a1, sp, 0xF0
    lbu a1, 0x1(v0)
    addiu s0, v0, 0x4
    lbu a0, 0x0(v0)
    lbu v1, 0x2(v0)
    sll a2, a1, 8
    lw s2, 0xF4(sp)
    or a3, a0, a2
    lbu a1, 0x3(v0)
    sll a2, v1, 16
    lw a0, 0x18(s4)
    lw v1, 0xF8(sp)
    or a2, a2, a3
    sll a1, a1, 24
    or s6, a1, a2
    addu a0, a0, v1
    lw v1, 0xF0(sp)
    mult v1, s2, v1
    beqz s2, L0053AAD0
    addu s5, a0, v1
L0053AAB0:
    lw v0, 0xF0(sp)
    addiu a1, zero, -0x1
    subu s5, s5, v0
    jalr ra, s6
    daddu a0, s5, zero
    addiu s2, s2, -0x1
    bnez s2, L0053AAB0
    nop
L0053AAD0:
    b L0053AFB8
    sw s0, 0x8(s3)
    addiu a0, a1, 0x1
    addiu a1, sp, 0xEC
    jal func_0053A170
    andi s2, s1, 0x20
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0xE8
    lbu a1, 0x1(v0)
    addiu s0, v0, 0x4
    lbu v1, 0x2(v0)
    lbu a0, 0x0(v0)
    sll a1, a1, 8
    sll v1, v1, 16
    lbu v0, 0x3(v0)
    or a0, a0, a1
    or v1, v1, a0
    sll v0, v0, 24
    beqz s2, L0053AB40
    or a2, v0, v1
    lw v0, 0xEC(sp)
    sll v0, v0, 4
    addu v0, s4, v0
    lq v0, 0x20(v0)
    dsll32 v1, v0, 0
    b L0053AB50
    dsra32 v1, v1, 0
L0053AB40:
    lw v1, 0x18(s4)
    lw v0, 0xEC(sp)
    addu v0, v1, v0
    lw v1, 0x0(v0)
L0053AB50:
    lw v0, 0xE8(sp)
    daddu a1, zero, zero
    jalr ra, a2
    addu a0, v1, v0
    b L0053AFB8
    sw s0, 0x8(s3)
    addiu a0, a1, 0x1
    addiu a1, sp, 0xE4
    jal func_0053A170
    andi s2, s1, 0x20
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0xE0
    lbu a1, 0x1(v0)
    addiu s0, v0, 0x4
    lbu v1, 0x2(v0)
    lbu a0, 0x0(v0)
    sll a1, a1, 8
    sll v1, v1, 16
    lbu v0, 0x3(v0)
    or a0, a0, a1
    or v1, v1, a0
    sll v0, v0, 24
    beqz s2, L0053ABD0
    or a2, v0, v1
    lw v0, 0xE4(sp)
    sll v0, v0, 4
    addu v0, s4, v0
    lq v0, 0x20(v0)
    dsll32 v1, v0, 0
    b L0053ABE0
    dsra32 v1, v1, 0
L0053ABD0:
    lw v1, 0x18(s4)
    lw v0, 0xE4(sp)
    addu v0, v1, v0
    lw v1, 0x0(v0)
L0053ABE0:
    lw v0, 0xE0(sp)
    addiu a1, zero, -0x1
    jalr ra, a2
    addu a0, v1, v0
    b L0053AFB8
    sw s0, 0x8(s3)
    addiu a0, a1, 0x1
    addiu a1, sp, 0xDC
    jal func_0053A170
    andi s2, s1, 0x20
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0xD8
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0xD4
    lbu v1, 0x1(v0)
    andi a0, s1, 0x40
    lbu a1, 0x2(v0)
    addiu s0, v0, 0x4
    lbu a2, 0x0(v0)
    sll a3, v1, 8
    lbu v1, 0x3(v0)
    sll a1, a1, 16
    or a2, a2, a3
    or a1, a1, a2
    sll v1, v1, 24
    beqz a0, L0053AC70
    or v1, v1, a1
    lw a0, 0xDC(sp)
    sll a0, a0, 4
    addu a0, s4, a0
    lq a0, 0x20(a0)
    dsll32 a0, a0, 24
    b L0053AC80
    dsra32 a0, a0, 24
L0053AC70:
    lw a1, 0x18(s4)
    lw a0, 0xDC(sp)
    addu a0, a1, a0
    lb a0, 0x0(a0)
L0053AC80:
    beqz a0, L0053ACC8
    nop
    beql s2, zero, L0053ACAC
    lw a0, 0x18(s4)
    lw v0, 0xD8(sp)
    sll v0, v0, 4
    addu v0, s4, v0
    lq v0, 0x20(v0)
    dsll32 a0, v0, 0
    b L0053ACB8
    dsra32 a0, a0, 0
L0053ACAC:
    lw v0, 0xD8(sp)
    addu v0, a0, v0
    lw a0, 0x0(v0)
L0053ACB8:
    lw v0, 0xD4(sp)
    addiu a1, zero, -0x1
    jalr ra, v1
    addu a0, a0, v0
L0053ACC8:
    b L0053AFB8
    sw s0, 0x8(s3)
    addiu a0, a1, 0x1
    addiu a1, sp, 0xD0
    jal func_0053A170
    andi s2, s1, 0x20
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0xCC
    daddu a0, v0, zero
    jal func_0053A0D0
    addiu a1, sp, 0xC8
    daddu a0, v0, zero
    jal func_0053A0D0
    addiu a1, sp, 0xC4
    lbu v1, 0x1(v0)
    addiu s0, v0, 0x4
    lbu a0, 0x2(v0)
    lbu a1, 0x0(v0)
    sll a2, v1, 8
    lbu v1, 0x3(v0)
    sll a0, a0, 16
    or a1, a1, a2
    or a0, a0, a1
    sll v1, v1, 24
    beqz s2, L0053AD58
    or s6, v1, a0
    lw a0, 0xD0(sp)
    lw v1, 0xCC(sp)
    sll a0, a0, 4
    addu a0, s4, a0
    lq a0, 0x20(a0)
    dsll32 a0, a0, 0
    dsra32 a0, a0, 0
    b L0053AD70
    addu s5, a0, v1
L0053AD58:
    lw a1, 0x18(s4)
    lw a0, 0xD0(sp)
    lw v1, 0xCC(sp)
    addu a0, a1, a0
    lw a0, 0x0(a0)
    addu s5, a0, v1
L0053AD70:
    lw s2, 0xC8(sp)
    lw v1, 0xC4(sp)
    mult v1, s2, v1
    beqz s2, L0053ADA8
    addu s5, s5, v1
    nop
L0053AD88:
    lw v0, 0xC4(sp)
    addiu a1, zero, -0x1
    subu s5, s5, v0
    jalr ra, s6
    daddu a0, s5, zero
    addiu s2, s2, -0x1
    bnez s2, L0053AD88
    nop
L0053ADA8:
    b L0053AFB8
    sw s0, 0x8(s3)
    addiu a0, a1, 0x1
    addiu a1, sp, 0xC0
    jal func_0053A170
    andi s2, s1, 0x20
    lbu a1, 0x1(v0)
    addiu s0, v0, 0x4
    lbu v1, 0x2(v0)
    lbu a0, 0x0(v0)
    sll a1, a1, 8
    sll v1, v1, 16
    lbu v0, 0x3(v0)
    or a0, a0, a1
    or v1, v1, a0
    sll v0, v0, 24
    beqz s2, L0053AE0C
    or a1, v0, v1
    lw v0, 0xC0(sp)
    sll v0, v0, 4
    addu v0, s4, v0
    lq v0, 0x20(v0)
    dsll32 a0, v0, 0
    b L0053AE1C
    dsra32 a0, a0, 0
L0053AE0C:
    lw v1, 0x18(s4)
    lw v0, 0xC0(sp)
    addu v0, v1, v0
    lw a0, 0x0(v0)
L0053AE1C:
    jalr ra, a1
    nop
    b L0053AFB8
    sw s0, 0x8(s3)
    nop
    addiu a0, a1, 0x1
    addiu a1, sp, 0xBC
    jal func_0053A170
    andi s2, s1, 0x20
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0xB8
    lbu v1, 0x1(v0)
    andi a0, s1, 0x40
    lbu a1, 0x2(v0)
    addiu s0, v0, 0x4
    lbu a2, 0x0(v0)
    sll a3, v1, 8
    lbu v1, 0x3(v0)
    sll a1, a1, 16
    or a2, a2, a3
    or a1, a1, a2
    sll v1, v1, 24
    beqz a0, L0053AE9C
    or v1, v1, a1
    lw a0, 0xBC(sp)
    sll a0, a0, 4
    addu a0, s4, a0
    lq a0, 0x20(a0)
    dsll32 a0, a0, 24
    b L0053AEAC
    dsra32 a0, a0, 24
L0053AE9C:
    lw a1, 0x18(s4)
    lw a0, 0xBC(sp)
    addu a0, a1, a0
    lb a0, 0x0(a0)
L0053AEAC:
    beqz a0, L0053AEF0
    nop
    beql s2, zero, L0053AED8
    lw a0, 0x18(s4)
    lw v0, 0xB8(sp)
    sll v0, v0, 4
    addu v0, s4, v0
    lq v0, 0x20(v0)
    dsll32 a0, v0, 0
    b L0053AEE4
    dsra32 a0, a0, 0
L0053AED8:
    lw v0, 0xB8(sp)
    addu v0, a0, v0
    lw a0, 0x0(v0)
L0053AEE4:
    jalr ra, v1
    nop
    nop
L0053AEF0:
    b L0053AFB8
    sw s0, 0x8(s3)
    beq s7, a1, L0053AFD0
    nop
    addiu a0, a1, 0x5
    jal func_0053A0D0
    addiu a1, sp, 0xB0
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0xAC
    b L0053AFB8
    sw v0, 0x8(s3)
    addiu a0, a1, 0x1
    jal func_0053A170
    addiu a1, sp, 0xA8
    lw a0, 0x18(s4)
    lw v1, 0xA8(sp)
    addu v1, a0, v1
    lw a2, 0x8(v1)
    beqz a2, L0053AF68
    daddu s0, v0, zero
    lw a0, 0x0(v1)
    lw v1, 0x4(s4)
    bne v1, a0, L0053AF60
    nop
    b L0053AF68
    sw a2, 0x8(s4)
    nop
L0053AF60:
    jalr ra, a2
    addiu a1, zero, -0x1
L0053AF68:
    b L0053AFB8
    sw s0, 0x8(s3)
    beq s7, a1, L0053AFD0
    nop
    addiu a0, a1, 0x1
    jal func_0053A0D0
    addiu a1, sp, 0xA4
    daddu a0, v0, zero
    jal func_0053A0D0
    addiu a1, sp, 0xA0
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0x9C
    lw v1, 0xA4(sp)
    sll v1, v1, 2
    addu v1, v0, v1
    b L0053AFB8
    sw v1, 0x8(s3)
L0053AFB0:
    jal func_00539ED0
    nop
L0053AFB8:
    andi v1, s1, 0x80
    beqz v1, L0053A824
    nop
    b L0053A824
    sw zero, 0x8(s3)
    nop
L0053AFD0:
    ld ra, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

