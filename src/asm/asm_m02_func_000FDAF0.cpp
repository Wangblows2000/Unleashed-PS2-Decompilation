/* ASM FALLBACK: C attempts did not reproduce the original (branch delay-slot fill of duplicated bounds checks) */
#include "common.h"
extern "C" void func_000FE040(void);
#pragma schedule off
extern "C" asm void func_000FDAF0(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_000FE040
    daddu s0, a0, zero
    bltzl v0, L000FDB64
    daddu v0, s0, zero
    lw a0, 0x1C(s0)
    slt v1, v0, a0
    bnel v1, zero, L000FDB2C
    slt at, v0, a0
    daddu v0, s0, zero
    b L000FDB64
    nop
    slt at, v0, a0
L000FDB2C:
    beql at, zero, L000FDB64
    daddu v0, s0, zero
    lw a0, 0x20(s0)
    bnel a0, zero, L000FDB4C
    sll v1, v0, 2
    b L000FDB60
    nop
    sll v1, v0, 2
L000FDB4C:
    addu v1, v1, v0
    sll v1, v1, 1
    addu v0, v1, v0
    sll v0, v0, 2
    addu s0, a0, v0
L000FDB60:
    daddu v0, s0, zero
L000FDB64:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

