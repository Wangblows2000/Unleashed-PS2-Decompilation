/* ASM FALLBACK: C matches except load order of the two stacked call arguments */
#include "common.h"
extern "C" void func_000D2990(void);
#pragma schedule off
extern "C" asm void NepsTask_vfunc02(void) {
    addiu sp, sp, -0x10
    sd ra, 0x0(sp)
    lbu v1, 0x184(a0)
    bnez v1, L_00242E84
    daddu a1, a0, zero
    lui a3, 0x76
    addiu a0, a1, 0x140
    addiu a2, zero, 0x5
    addiu a3, a3, -0x2AB0
    jal func_000D2990
    addiu t0, zero, 0x3E8
    b L_00242EB0
    ld ra, 0x0(sp)
L_00242E84:
    lbu a0, 0x185(a1)
    addiu v1, zero, 0x1
    bne a0, v1, L_00242EAC
    nop 
    lw t0, 0x18C(a1)
    lui a3, 0x76
    lw a2, 0x188(a1)
    addiu a0, a1, 0x140
    jal func_000D2990
    addiu a3, a3, -0x2AA0
L_00242EAC:
    ld ra, 0x0(sp)
L_00242EB0:
    jr ra
    addiu sp, sp, 0x10
}
/* NepsTask_vfunc02 was func_00242E50 (address 0x00242E50); evidence: analysis/naming/names.csv */
