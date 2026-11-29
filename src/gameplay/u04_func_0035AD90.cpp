/* ASM FALLBACK: constant 2 allocated to a2 not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_000D68D0(void);
extern "C" void func_000D6900(void);
extern "C" void func_00119AD0(void);
extern "C" void func_0030A6F0(void);
extern "C" asm void func_0035AD90(void) {
    addiu sp, sp, -0x30
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_00119AD0
    daddu s0, a0, zero
    addiu v1, zero, 0x1
    bnel v0, v1, L1
    addiu a2, zero, 0x2
    jal func_000D68D0
    nop 
    b L2
    daddu v0, zero, zero
L1:
    bnel v0, a2, L2
    addiu v0, zero, -0x1
    daddu a1, s0, zero
    jal func_0030A6F0
    addiu a0, sp, 0x2C
    beqz v0, L3
    nop 
    jal func_000D6900
    lw a0, 0x2C(sp)
    b L2
    daddu v0, zero, zero
L3:
    addiu v0, zero, -0x1
L2:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
