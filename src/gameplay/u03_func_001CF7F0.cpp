/* ASM FALLBACK: struct-copy temporaries and GPR-passed float union not reproduced in C */
#include "common.h"
#pragma schedule off
extern "C" asm void func_001CF7F0(void) {
    addiu sp, sp, -0x30
    lwc1 f2, 0x0(a1)
    sw a2, 0x2C(sp)
    lwc1 f1, 0x4(a1)
    lwc1 f0, 0x8(a1)
    swc1 f2, 0x18(sp)
    swc1 f1, 0x1C(sp)
    swc1 f0, 0x20(sp)
    lwc1 f2, 0x18(sp)
    lwc1 f1, 0x1C(sp)
    lwc1 f0, 0x20(sp)
    swc1 f2, 0x8(sp)
    swc1 f1, 0xC(sp)
    swc1 f0, 0x10(sp)
    lwc1 f3, 0x2C(sp)
    lwc1 f2, 0x8(sp)
    lwc1 f1, 0xC(sp)
    swc1 f3, 0x28(sp)
    swc1 f2, 0x0(a0)
    lw v1, 0x28(sp)
    lwc1 f0, 0x10(sp)
    swc1 f1, 0x4(a0)
    swc1 f0, 0x8(a0)
    sw v1, 0xC(a0)
    jr ra
    addiu sp, sp, 0x30
}
