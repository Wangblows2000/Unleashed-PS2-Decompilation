/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00185FD0(void);
extern "C" void func_002D6230(void);
#pragma schedule off
extern "C" asm void func_00387EA0(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_002D6230
    lw a0, 0x20(a0)
    daddu a0, v0, zero
    jal func_00185FD0
    addiu s0, zero, 0xC
    addiu v1, zero, 0x2
    beql v0, v1, L00387EF0
    daddu v0, s0, zero
    addiu v1, zero, 0x1
    beql v0, v1, L00387EEC
    addiu s0, zero, -0x1
    beqz v0, L00387EEC
    nop
    b L00387EEC
    nop
    addiu s0, zero, -0x1
L00387EEC:
    daddu v0, s0, zero
L00387EF0:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

