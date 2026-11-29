/* ASM FALLBACK: store/addiu scheduling before the call not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_001576B0(void);
extern "C" asm void func_00116D20(void) {
    addiu sp, sp, -0x20
    lui v0, 0x100
    ori v1, v0, 0x8
    sd ra, 0x0(sp)
    sltu v0, zero, a1
    sw v1, 0x18(sp)
    sw v0, 0x1C(sp)
    jal func_001576B0
    addiu a1, sp, 0x18
    lw a0, 0x18(sp)
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L1
    ld ra, 0x0(sp)
    lw a0, 0x1C(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L2
    sw v1, 0x4(a0)
    lw a0, 0x1C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop 
L2:
    ld ra, 0x0(sp)
L1:
    jr ra
    addiu sp, sp, 0x20
}
