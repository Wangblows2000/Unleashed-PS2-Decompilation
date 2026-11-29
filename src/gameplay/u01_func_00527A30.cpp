/* ASM FALLBACK: original uses beqz+nop without branch-likely (other flags or hand asm) */
#include "common.h"
extern "C" void func_00527500(void);
extern "C" u8 D_00816B60[];
extern "C" s32 D_00873E20;
#pragma schedule off
extern "C" asm void func_00527A30(void) {
    beqz t0, L00527A40
    nop
    b L00527A4C
    sw t0, D_00873E20
L00527A40:
    la v0, D_00816B60
    sw v0, D_00873E20
L00527A4C:
    j func_00527500
    nop
}
