/* ASM FALLBACK: C attempts did not reproduce the original (bnel/b block with dead delay-slot duplicate) */
#include "common.h"
extern "C" void func_000D9530(void);
extern "C" void func_000D9720(void);
extern "C" void func_00388EE0(void);
#pragma schedule off
extern "C" asm void func_00992290(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x6A8(a0)
    beqz v1, L009922F0
    daddu s0, a0, zero
    lw v1, 0x6AC(s0)
    bnel v1, zero, L009922C0
    lw v1, 0xE8(s0)
    b L009922F4
    ld ra, 0x10(sp)
    lw v1, 0xE8(s0)
L009922C0:
    beqz v1, L009922F0
    nop
    jal func_00388EE0
    lw a0, 0x720(s0)
    jal func_000D9530
    addiu a0, s0, 0x4B0
    lw a1, 0xE8(s0)
    addiu a0, s0, 0x4D0
    lui a2, 0x8000
    daddu a3, zero, zero
    jal func_000D9720
    addiu t0, zero, 0x1
L009922F0:
    ld ra, 0x10(sp)
L009922F4:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

