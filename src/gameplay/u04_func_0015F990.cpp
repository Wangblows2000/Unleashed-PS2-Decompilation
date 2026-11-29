/* ASM FALLBACK: branch layout of the index check and stack slot order not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_001601D0(void);
extern "C" asm void func_0015F990(void) {
    addiu sp, sp, -0x30
    sd ra, 0x0(sp)
    lw a3, 0x1E8(a0)
    beql a3, zero, L1
    daddu v1, zero, zero
    addiu v1, zero, -0x1
    beq a1, v1, L2
    nop 
    bltz a1, L2
    nop 
    lw v1, 0x1EC(a0)
    sltu at, a1, v1
    beqz at, L2
    nop 
    sll v1, a1, 2
    addu v1, a3, v1
    b L1
    lw v1, 0x0(v1)
L2:
    daddu v1, zero, zero
L1:
    beql v1, zero, L3
    ld ra, 0x0(sp)
    sw a2, 0x18(sp)
    swc1 $f12, 0x1C(sp)
    addiu a1, v1, 0x24
    addiu a0, sp, 0x20
    jal func_001601D0
    addiu a2, sp, 0x18
    ld ra, 0x0(sp)
L3:
    jr ra
    addiu sp, sp, 0x30
}
