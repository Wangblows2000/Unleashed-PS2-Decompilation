/* ASM FALLBACK: and-operand order of the flag test not reproducible from C (same shape as 0x002D4640) */
#include "common.h"
#pragma schedule off
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
extern "C" asm void func_002D46E0(void) {
    addiu sp, sp, -0x10
    andi v1, a1, 0xFF
    sd ra, 0x0(sp)
    lbu a1, 0x3A(a0)
    or v1, a1, v1
    sb v1, 0x3A(a0)
    lw v1, 0x20(a0)
    bnel v1, zero, L1
    lbu a1, 0x3B(a0)
    lbu v1, 0x3A(a0)
    ori v1, v1, 0x1
    sb v1, 0x3A(a0)
    lbu a1, 0x3B(a0)
L1:
    lbu v1, 0x3A(a0)
    and v1, v1, a1
    andi v1, v1, 0xFF
    beql v1, zero, L2
    ld ra, 0x0(sp)
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0xF60
    jal func_0067B560
    nop 
    ld ra, 0x0(sp)
L2:
    jr ra
    addiu sp, sp, 0x10
}
