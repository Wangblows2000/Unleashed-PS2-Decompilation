/* ASM FALLBACK: temporary register (t0) of the character pointer not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_002C0940(void);
extern "C" void func_002C6FA0(void);
extern "C" void func_00681230(void);
extern "C" void func_00681AF0(void);
extern "C" asm void func_002C1980(void) {
    addiu sp, sp, -0x70
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a1, zero
    sq s0, 0x0(sp)
    jal func_002C0940
    daddu a1, zero, zero
    daddu s0, v0, zero
    jal func_00681AF0
    daddu a0, s1, zero
    addiu v1, v0, -0x3
    lui a1, 0x7D
    addu v0, v0, s1
    addu t0, s1, v1
    lb a3, -0x2(v0)
    addiu a0, sp, 0x30
    lb a2, 0x0(t0)
    jal func_00681230
    addiu a1, a1, -0x1B10
    beql s0, zero, L1
    ld ra, 0x20(sp)
    daddu a0, s0, zero
    jal func_002C6FA0
    addiu a1, sp, 0x30
    ld ra, 0x20(sp)
L1:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
