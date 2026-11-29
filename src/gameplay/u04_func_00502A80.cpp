/* ASM FALLBACK: null-checked byte clear loop of a local not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_0066EB90(void);
extern "C" asm void func_00502A80(void) {
    addiu sp, sp, -0x20
    sd ra, 0x0(sp)
    lb v1, 0x286(a0)
    beqz v1, L1
    daddu a1, a0, zero
    addiu v1, sp, 0x18
    beqz v1, L2
    addiu v0, zero, 0x6
L3:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop 
    nop 
    bnez v0, L3
    nop 
L2:
    addiu v1, zero, 0x1
    addiu v0, zero, 0x7F
    sb v0, 0x19(sp)
    sb v1, 0x18(sp)
    sb v1, 0x287(a1)
    sw zero, 0x26C(a1)
    lw a0, 0x288(a1)
    lw a1, 0x28C(a1)
    jal func_0066EB90
    addiu a2, sp, 0x18
L1:
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
