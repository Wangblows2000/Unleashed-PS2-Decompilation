/* ASM FALLBACK: global vector address materialisation and load order not reproduced in C */
#include "common.h"
extern "C" void Displayer_Construct2(void);
#pragma schedule off
extern "C" asm void DisplayerBase_Construct2(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    jal Displayer_Construct2
    daddu s0, a0, zero
    lui v0, 0x85
    lui v1, 0x8A
    addiu v0, v0, -0x5E60
    addiu v1, v1, 0x4618
    sw v0, 0x18(s0)
    lui v0, 0x8A
    lwc1 f2, 0x4618(v0)
    lwc1 f1, 0x4(v1)
    lwc1 f0, 0x8(v1)
    daddu v0, s0, zero
    swc1 f2, 0x1C(s0)
    swc1 f1, 0x20(s0)
    swc1 f0, 0x24(s0)
    sw zero, 0x28(s0)
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
/* DisplayerBase_Construct2 was func_000D2930 (address 0x000D2930); evidence: analysis/naming/names.csv */
