/* ASM FALLBACK: C attempts did not reproduce the original (library code with 8-byte branch-target nop padding) */
#include "common.h"
extern "C" void func_00552420(void);
#pragma schedule off
extern "C" asm void hkProcessFactory_Construct(void) {
    addiu sp, sp, -0x20
    lui v1, 0x85
    sd ra, 0x10(sp)
    lui v0, 0x86
    sq s0, 0x0(sp)
    addiu v1, v1, -0x5170
    sw v1, 0x0(a0)
    addiu v0, v0, -0x24B0
    sw v0, 0x0(a0)
    addiu v1, zero, 0x1
    lui v0, 0x86
    sh v1, 0x6(a0)
    addiu v0, v0, -0x28D0
    lui v1, 0x86
    sw v0, 0x0(a0)
    addiu v1, v1, -0x28F0
    sw v1, 0x0(a0)
    lui v0, 0x8000
    sw zero, 0x8(a0)
    daddu s0, a0, zero
    sw zero, 0xC(a0)
    lui at, 0x87
    sw zero, 0x10(a0)
    sw v0, 0x14(a0)
    lw a0, 0x2F58(at)
    lw v0, 0x2C(a0)
    beqz v0, L0053CAB0
    addiu a1, a0, 0x2C
    lw v1, 0x4(a1)
    addiu v1, v1, -0x1
    sw v1, 0x4(a1)
    lw v1, 0x0(a1)
    lw v1, 0x0(v1)
    b L0053CAB8
    sw v1, 0x0(a1)
    nop
L0053CAB0:
    daddu v0, zero, zero
    nop
L0053CAB8:
    beqz v0, L0053CAC8
    addiu a1, zero, 0x1
    b L0053CAD4
    sw v0, 0x18(s0)
L0053CAC8:
    jal func_00552420
    nop
    sw v0, 0x18(s0)
L0053CAD4:
    daddu v0, s0, zero
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on
/* hkProcessFactory_Construct was func_0053CA20 (address 0x0053CA20); evidence: analysis/naming/names.csv */
