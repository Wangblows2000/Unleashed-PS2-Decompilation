/* ASM FALLBACK: non-gp module (lui at global load, s0-held result) not reproducible with MW C */
#include "common.h"
extern "C" char D_00872F58[];
extern "C" void func_00552A30();
extern "C" void hkProcessFactory_Construct();
#pragma schedule on
extern "C" asm void* func_0053CD50(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    addiu a1, zero, 0x1C
    sq s0, 0x0(sp)
    lw a0, D_00872F58
    jal func_00552A30
    addiu a2, zero, 0x34
    addiu v1, zero, 0x1C
    daddu s0, v0, zero
    beqz v0, @skip
    sh v1, 0x4(v0)
    jal hkProcessFactory_Construct
    daddu a0, v0, zero
@skip:
    daddu v0, s0, zero
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
