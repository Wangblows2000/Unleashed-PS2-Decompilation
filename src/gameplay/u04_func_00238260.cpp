/* ASM FALLBACK: load scheduling of the ref-counted pointer copies not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_001FA490(void);
extern "C" asm void func_00238260(void) {
    addiu sp, sp, -0x20
    lw v0, 0x0(a1)
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x4(a1)
    daddu s0, a0, zero
    sw v0, 0x0(a0)
    beqz v1, L1
    sw v1, 0x4(a0)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L1:
    lw v0, 0x0(a2)
    lw v1, 0x4(a2)
    sw v0, 0x8(s0)
    beqz v1, L2
    sw v1, 0xC(s0)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L2:
    lui a1, 0x7C
    addiu a0, s0, 0x10
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    sb zero, 0x50(s0)
    daddu v0, s0, zero
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
