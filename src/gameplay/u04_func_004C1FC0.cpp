/* ASM FALLBACK: argument-register allocation of the inlined flag test not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_004C1890(void);
extern "C" void func_004C1DB0(void);
extern "C" void func_004C1E60(void);
extern "C" asm void func_004C1FC0(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    jal func_004C1E60
    lw a0, 0x4(a0)
    lw a0, 0x4(s0)
    lbu a1, 0xD0(a0)
    dsll32 v1, a1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L1
    daddiu v1, zero, 0x1
    dsll32 v1, a1, 30
    dsrl32 v1, v1, 31
    beql v1, zero, L1
    daddu v1, zero, zero
    daddiu v1, zero, 0x1
L1:
    bnel v1, zero, L2
    ld ra, 0x10(sp)
    jal func_004C1890
    nop 
    jal func_004C1DB0
    lw a0, 0x4(s0)
    ld ra, 0x10(sp)
L2:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
