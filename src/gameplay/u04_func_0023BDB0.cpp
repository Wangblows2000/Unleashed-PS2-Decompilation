/* ASM FALLBACK: argument register reused across a call inside the loop, not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_00240BD0(void);
extern "C" void func_00681890(void);
extern "C" asm void func_0023BDB0(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    b L1
    daddu s0, a0, zero
L5:
    beql a1, zero, L2
    lw a0, 0x4(s0)
    daddu a0, a1, zero
    jal func_00681890
    addiu a1, s0, 0x48
    bnel v0, zero, L3
    daddu v0, zero, zero
    lw a0, 0x4(s0)
L2:
    beqz a0, L4
    nop 
    jal func_00240BD0
    nop 
    sb zero, 0x48(s0)
    b L3
    addiu v0, zero, 0x1
L1:
    lbu v0, 0x0(s0)
    bnez v0, L5
    nop 
L4:
    daddu v0, zero, zero
L3:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
