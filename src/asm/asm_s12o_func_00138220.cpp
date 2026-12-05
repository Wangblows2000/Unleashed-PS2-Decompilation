/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0013EAE0(void);
#pragma schedule off
extern "C" asm void func_00138220(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw a0, 0x64(a0)
    blez a0, L00138614
    daddu s0, a1, zero
    lbu v1, 0xCC(s1)
    beql v1, zero, L00138618
    addiu v1, zero, 0x1
    addiu t0, a0, -0x1
    lw v1, 0x60(s1)
    lbu a0, 0x4(s0)
    sll a1, t0, 3
    beqz a0, L001385F0
    addu a1, v1, a1
    addiu a3, zero, 0x14
    beql a0, a3, L001385C0
    lbu v1, 0x4(a1)
    addiu v1, zero, 0x10
    beql a0, v1, L0013853C
    lbu v1, 0x4(a1)
    addiu v1, zero, 0xF
    beq a0, v1, L00138538
    nop
    addiu v1, zero, 0x1
    beql a0, v1, L00138504
    lbu a0, 0x4(a1)
    addiu a2, zero, 0xA
    beql a0, a2, L001384A0
    lbu a2, 0x4(a1)
    addiu a2, zero, 0x20
    beql a0, a2, L00138420
    lbu a0, 0x4(a1)
    addiu a2, zero, 0x7
    beql a0, a2, L0013839C
    lbu a0, 0x4(a1)
    addiu a2, zero, 0xE
    beql a0, a2, L00138320
    lbu a0, 0x4(a1)
    addiu v1, zero, 0x13
    beql a0, v1, L001382DC
    lw v1, 0xA8(s1)
    b L00138614
    nop
L001382DC:
    beqz v1, L00138614
    nop
    lbu a0, 0x5(s0)
    addiu v1, zero, 0xFF
    beq a0, v1, L00138614
    nop
    lbu a0, 0x4(a1)
    addiu v1, zero, 0x6
    bne a0, v1, L00138614
    nop
    lw v1, 0x0(s1)
    slt at, v1, t0
    beqz at, L00138614
    nop
    addiu v1, zero, 0x5
    b L00138614
    sb v1, 0x4(a1)
L00138320:
    bne a0, v1, L00138614
    nop
    lbu a3, 0x5(a1)
    lbu a0, 0x6(s0)
    bne a3, a0, L00138614
    nop
    lw a0, 0x8(s1)
    sltu a0, a3, a0
    bnel a0, zero, L00138350
    sll a0, a3, 2
    b L00138378
    daddu v1, zero, zero
L00138350:
    lw a2, 0x4(s1)
    addu a3, a0, a3
    sll a3, a3, 2
    lui a0, 0x100
    addu a2, a2, a3
    ori a0, a0, 0x1
    lw a2, 0x0(a2)
    beql a2, a0, L00138378
    daddu v1, zero, zero
    andi v1, v1, 0xFF
L00138378:
    bnez v1, L00138614
    nop
    lw a0, 0x0(s0)
    addiu v1, zero, 0x9
    sb a0, 0x6(a1)
    sb v1, 0x4(a1)
    lbu v1, 0x5(s0)
    b L0013869C
    sb v1, 0x5(a1)
L0013839C:
    bne a0, v1, L00138614
    nop
    lbu a3, 0x5(a1)
    lw a0, 0x0(s0)
    bne a3, a0, L00138614
    nop
    lw a0, 0x8(s1)
    sltu a0, a3, a0
    bnel a0, zero, L001383CC
    sll a0, a3, 2
    b L001383F4
    daddu v1, zero, zero
L001383CC:
    lw a2, 0x4(s1)
    addu a3, a0, a3
    sll a3, a3, 2
    lui a0, 0x100
    addu a2, a2, a3
    ori a0, a0, 0x1
    lw a2, 0x0(a2)
    beql a2, a0, L001383F4
    daddu v1, zero, zero
    andi v1, v1, 0xFF
L001383F4:
    bnez v1, L00138614
    nop
    addiu v1, zero, 0x8
    sb v1, 0x4(a1)
    lbu v1, 0x5(s0)
    sb v1, 0x5(a1)
    lbu v1, 0x6(s0)
    sb v1, 0x6(a1)
    lbu v1, 0x7(s0)
    b L0013869C
    sb v1, 0x7(a1)
L00138420:
    bne a0, v1, L00138614
    nop
    lbu a3, 0x5(a1)
    lw a0, 0x0(s0)
    bne a3, a0, L00138614
    nop
    lw a0, 0x8(s1)
    sltu a0, a3, a0
    bnel a0, zero, L00138450
    sll a0, a3, 2
    b L00138478
    daddu v1, zero, zero
L00138450:
    lw a2, 0x4(s1)
    addu a3, a0, a3
    sll a3, a3, 2
    lui a0, 0x100
    addu a2, a2, a3
    ori a0, a0, 0x1
    lw a2, 0x0(a2)
    beql a2, a0, L00138478
    daddu v1, zero, zero
    andi v1, v1, 0xFF
L00138478:
    bnez v1, L00138614
    nop
    addiu a0, zero, 0x20
    addiu v1, zero, 0xFF
    sb a0, 0x4(a1)
    lbu a0, 0x5(s0)
    sb a0, 0x5(a1)
    sb v1, 0x6(a1)
    b L0013869C
    sb v1, 0x7(a1)
L001384A0:
    addiu v1, zero, 0xE
    beql a2, v1, L001384C0
    lbu a0, 0x5(a1)
    addiu v1, a2, -0x11
    sltiu at, v1, 0x2
    beql at, zero, L001384E0
    addiu v1, zero, 0xA
    lbu a0, 0x5(a1)
L001384C0:
    lw v1, 0x0(s0)
    bne a0, v1, L001384DC
    nop
    lbu v1, 0x5(s0)
    sb v1, 0x5(a1)
    b L0013869C
    sb zero, 0xCC(s1)
L001384DC:
    addiu v1, zero, 0xA
L001384E0:
    bne a2, v1, L00138614
    nop
    addiu v1, zero, 0x17
    sb v1, 0x4(a1)
    lbu v1, 0x5(s0)
    sb v1, 0x6(a1)
    lw v1, 0x0(s0)
    b L0013869C
    sb v1, 0x7(a1)
L00138504:
    bne a0, v1, L00138614
    nop
    lw v1, 0x0(s0)
    slti at, v1, 0x100
    beqz at, L00138614
    nop
    addiu v1, zero, 0x4
    sb v1, 0x4(a1)
    lbu v1, 0x5(s0)
    sb v1, 0x6(a1)
    lw v1, 0x0(s0)
    b L0013869C
    sb v1, 0x7(a1)
L00138538:
    lbu v1, 0x4(a1)
L0013853C:
    addiu t0, zero, 0x1
    bne v1, t0, L00138614
    nop
    lbu a3, 0x5(a1)
    lw v1, 0x0(s0)
    bne a3, v1, L00138614
    nop
    lw v1, 0x8(s1)
    sltu v1, a3, v1
    bnel v1, zero, L00138570
    sll v1, a3, 2
    b L00138598
    daddu v1, zero, zero
L00138570:
    lw a2, 0x4(s1)
    addu a3, v1, a3
    sll a3, a3, 2
    lui v1, 0x100
    addu a2, a2, a3
    ori v1, v1, 0x1
    lw a2, 0x0(a2)
    beql a2, v1, L00138598
    daddu v1, zero, zero
    andi v1, t0, 0xFF
L00138598:
    bnez v1, L00138614
    nop
    sb a0, 0x4(a1)
    addiu v1, zero, 0xFF
    lbu a0, 0x5(s0)
    sb a0, 0x5(a1)
    lbu a0, 0x6(s0)
    sb a0, 0x6(a1)
    b L0013869C
    sb v1, 0x7(a1)
L001385C0:
    bne v1, a3, L00138614
    nop
    lbu v1, 0x5(a1)
    lw a0, 0x0(a1)
    lbu a2, 0x5(s0)
    addu v1, v1, a0
    bne a2, v1, L00138614
    nop
    addiu v1, a0, 0x1
    sw v1, 0x0(a1)
    b L0013869C
    sb a3, 0x4(a1)
L001385F0:
    lbu v1, 0x4(a1)
    bnez v1, L00138614
    nop
    lw v1, 0x64(s1)
    addiu v1, v1, -0x1
    sw v1, 0x64(s1)
    lw v1, 0xA0(s1)
    addiu v1, v1, -0x1
    sw v1, 0xA0(s1)
L00138614:
    addiu v1, zero, 0x1
L00138618:
    sb v1, 0xCC(s1)
    lw a0, 0x64(s1)
    lw v1, 0x68(s1)
    sltu at, a0, v1
    bnel at, zero, L00138658
    lw a0, 0x64(s1)
    sll s2, a0, 1
    beql s2, zero, L0013863C
    addiu s2, zero, 0x4
L0013863C:
    lw a0, 0x60(s1)
    sll a1, v1, 3
    jal func_0013EAE0
    sll a2, s2, 3
    sw v0, 0x60(s1)
    sw s2, 0x68(s1)
    lw a0, 0x64(s1)
L00138658:
    addiu v1, a0, 0x1
    sw v1, 0x64(s1)
    sll a0, a0, 3
    lw v1, 0x60(s1)
    addu a0, v1, a0
    beql a0, zero, L001386A0
    ld ra, 0x30(sp)
    lw v1, 0x0(s0)
    sw v1, 0x0(a0)
    lbu v1, 0x4(s0)
    sb v1, 0x4(a0)
    lbu v1, 0x5(s0)
    sb v1, 0x5(a0)
    lbu v1, 0x6(s0)
    sb v1, 0x6(a0)
    lbu v1, 0x7(s0)
    sb v1, 0x7(a0)
L0013869C:
    ld ra, 0x30(sp)
L001386A0:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

