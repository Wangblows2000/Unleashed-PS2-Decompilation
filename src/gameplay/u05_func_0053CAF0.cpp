/* ASM FALLBACK: deleting dtor: MW C uses beql/gp and no post-jal nop; asm reproduces the original */
#include "common.h"
extern "C" void func_00552AF0();
extern "C" char D_0084AE90[];
extern "C" char D_0085DB50[];
extern "C" char D_0085D730[];
extern "C" char D_00872F58[];
#pragma schedule on
extern "C" asm void hkBaseObject_Construct11(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    beqz s0, L53C418
    la v0, D_0085D730
    beqz s0, L53C3F0
    sw v0, 0x0(s0)
    la v0, D_0085DB50
    beqz s0, L53C3F0
    sw v0, 0x0(s0)
    la v0, D_0084AE90
    sw v0, 0x0(s0)
L53C3F0:
    dsll32 v0, a1, 16
    dsra32 v0, v0, 16
    blez v0, L53C418
    lw a0, D_00872F58
    lhu a2, 0x4(s0)
    daddu a1, s0, zero
    jal func_00552AF0
    addiu a3, zero, 0x17
    nop
L53C418:
    daddu v0, s0, zero
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
/* hkBaseObject_Construct11 was func_0053CAF0 (address 0x0053CAF0); evidence: analysis/naming/names.csv */
