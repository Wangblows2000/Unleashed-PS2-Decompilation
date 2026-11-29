/* ASM FALLBACK: object address kept in $s0 across the call; C forms tried fold it into a gp-relative store */
#include "common.h"
extern "C" f32 D_00872CA8;
extern "C" f32 func_0067B2A0(f32);
#pragma schedule off
extern "C" asm void func_000D7960(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    mtc1 zero, f12
    sq s0, 0x0(sp)
    jal func_0067B2A0
    la s0, D_00872CA8
    swc1 f0, 0x0(s0)
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
