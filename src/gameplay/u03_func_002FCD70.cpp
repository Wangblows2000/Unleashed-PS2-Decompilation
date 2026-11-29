/* ASM FALLBACK: register allocation of stream pointer and masks not reproduced in C */
#include "common.h"
#pragma schedule off
extern "C" asm void func_002FCD70(void) {
    addiu sp, sp, -0x10
    lw v0, 0x0(a0)
    lui a1, 0xFF00
    lui v1, 0xFF
    lw a2, 0x0(v0)
    addiu v0, v0, 0x4
    sw v0, 0x0(a0)
    and v0, a2, a1
    srl a0, v0, 24
    and v0, a2, v1
    srl v1, v0, 8
    andi v0, a2, 0xFF00
    or v1, a0, v1
    sll v0, v0, 8
    or v1, v0, v1
    andi v0, a2, 0xFF
    sll v0, v0, 24
    or v0, v0, v1
    sw v0, 0xC(sp)
    lwc1 f0, 0xC(sp)
    jr ra
    addiu sp, sp, 0x10
}
