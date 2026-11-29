/* ASM FALLBACK: nested inline delete chain: MW copies a0 to s1 before the first null test; original tests a0 first */
#include "common.h"
extern "C" void func_000D6BF0();
extern "C" void func_002E7190();
#pragma schedule off
extern "C" asm void func_002E5210(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    beqz a0, L2E527C
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    beql s1, zero, L2E5280
    ld ra, 0x20(sp)
    lw s0, 0x0(s1)
    beql s0, zero, L2E5274
    daddu a0, s1, zero
    addiu a0, s0, 0x4
    beql a0, zero, L2E5268
    daddu a0, s0, zero
    beqz a0, L2E5264
    nop
    lw a1, 0x8(s0)
    beqz a1, L2E5264
    nop
    jal func_002E7190
    nop
L2E5264:
    daddu a0, s0, zero
L2E5268:
    jal func_000D6BF0
    nop
    daddu a0, s1, zero
L2E5274:
    jal func_000D6BF0
    nop
L2E527C:
    ld ra, 0x20(sp)
L2E5280:
    daddu v0, zero, zero
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
