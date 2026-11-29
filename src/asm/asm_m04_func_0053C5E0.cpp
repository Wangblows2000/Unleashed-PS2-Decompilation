/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_005483E0(void);
#pragma schedule off
extern "C" asm void func_0053C5E0(void) {
    addiu sp, sp, -0x50
    addiu v0, zero, 0x2
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw s2, 0xC(a0)
    beq a2, v0, L0053C638
    daddu s3, a0, zero
    addiu v0, zero, 0x1
    beq a2, v0, L0053C630
    nop
    beqz a2, L0053C628
    nop
    b L0053C648
    nop
    nop
L0053C628:
    b L0053C648
    daddu s2, a1, zero
L0053C630:
    b L0053C648
    addu s2, s2, a1
L0053C638:
    lw v0, 0x8(s3)
    lw v0, 0x4(v0)
    subu s2, v0, a1
    nop
L0053C648:
    bltz s2, L0053C700
    nop
    lw s1, 0x8(s3)
    lw v0, 0x4(s1)
    slt at, v0, s2
    beqz at, L0053C6F0
    nop
    lw s0, 0x4(s1)
    addiu v1, s2, 0x1
    slt at, s0, v1
    beqz at, L0053C6E0
    nop
    lw v0, 0x8(s1)
    dsll32 v0, v0, 2
    dsrl32 v0, v0, 2
    slt at, v0, v1
    beqz at, L0053C6A8
    nop
    sll a1, v0, 1
    slt at, v1, a1
    movz a1, v1, at
    daddu a0, s1, zero
    jal func_005483E0
    addiu a2, zero, 0x1
L0053C6A8:
    addiu a0, s2, 0x1
    slt at, s0, a0
    beqz at, L0053C6E0
    nop
L0053C6B8:
    lui at, 0x77
    lw v0, 0x0(s1)
    lb v1, -0x3A70(at)
    addu v0, v0, s0
    sb v1, 0x0(v0)
    addiu s0, s0, 0x1
    slt v0, s0, a0
    bnez v0, L0053C6B8
    nop
    nop
L0053C6E0:
    addiu v0, s2, 0x1
    sw v0, 0x4(s1)
    lw v0, 0x8(s3)
    sw s2, 0x4(v0)
L0053C6F0:
    sw s2, 0xC(s3)
    b L0053C708
    daddu v0, zero, zero
    nop
L0053C700:
    addiu v0, zero, 0x1
    nop
L0053C708:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

