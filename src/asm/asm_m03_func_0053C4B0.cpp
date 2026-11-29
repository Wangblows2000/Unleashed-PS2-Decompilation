/* ASM FALLBACK: C attempt did not reproduce the original (no branch-likely scheduling) */
#include "common.h"
extern "C" void func_005483E0(void);
extern "C" void func_00549B50(void);
#pragma schedule off
extern "C" asm void func_0053C4B0(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    lw a0, 0x8(a0)
    lw v0, 0xC(s3)
    lw v1, 0x4(a0)
    subu a1, v1, v0
    slt at, a1, s1
    beqz at, L0053C548
    nop
    addu v0, s1, v1
    lw v1, 0x8(a0)
    subu s0, v0, a1
    addiu v0, s0, 0x1
    dsll32 v1, v1, 2
    dsrl32 v1, v1, 2
    slt at, v1, v0
    beqz at, L0053C528
    nop
    sll a1, v1, 1
    slt at, v0, a1
    movz a1, v0, at
    jal func_005483E0
    addiu a2, zero, 0x1
L0053C528:
    lw v0, 0x8(s3)
    sw s0, 0x4(v0)
    lw v0, 0x8(s3)
    lw v0, 0x0(v0)
    addu v0, s0, v0
    b L0053C570
    sb zero, 0x0(v0)
    nop
L0053C548:
    lw v0, 0x8(a0)
    dsll32 v0, v0, 2
    dsrl32 v0, v0, 2
    slt at, v1, v0
    beqz at, L0053C570
    nop
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sb zero, 0x0(v0)
    nop
L0053C570:
    lw v1, 0x8(s3)
    lw v0, 0xC(s3)
    daddu a1, s2, zero
    daddu a2, s1, zero
    lw v1, 0x0(v1)
    jal func_00549B50
    addu a0, v1, v0
    lw v1, 0xC(s3)
    daddu v0, s1, zero
    addu v1, v1, s1
    sw v1, 0xC(s3)
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

