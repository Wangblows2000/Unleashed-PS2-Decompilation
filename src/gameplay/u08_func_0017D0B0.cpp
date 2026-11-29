/* ASM FALLBACK: vector resize re-reads the size field at every use (no CSE); C variants keep it in a register */
#include "common.h"
extern "C" void func_000D6BF0();
extern "C" void func_0017D230();
extern "C" void func_0017D370();
#pragma schedule off
extern "C" asm void func_0017D0B0(void) {
    addiu sp, sp, -0x20
    sd ra, 0x0(sp)
    lw v1, 0x4(a0)
    sltu at, v1, a1
    beql at, zero, L_0017D114
    sltu at, a1, v1
    sw zero, 0x14(sp)
    addiu a3, sp, 0x10
    sw zero, 0x18(sp)
    sw zero, 0x1C(sp)
    lw a2, 0x4(a0)
    lw v1, 0x8(a0)
    lw v0, 0x4(a0)
    sll a2, a2, 4
    addu v1, v1, a2
    subu a2, a1, v0
    jal func_0017D370
    daddu a1, v1, zero
    lw a0, 0x1C(sp)
    beql a0, zero, L_0017D13C
    ld ra, 0x0(sp)
    jal func_000D6BF0
    nop
    b L_0017D138
    nop
L_0017D114:
    beqz at, L_0017D138
    nop
    lw v0, 0x4(a0)
    sll v1, a1, 4
    lw a2, 0x8(a0)
    sll v0, v0, 4
    addu a1, a2, v1
    jal func_0017D230
    addu a2, a2, v0
L_0017D138:
    ld ra, 0x0(sp)
L_0017D13C:
    jr ra
    addiu sp, sp, 0x20
}
