/* ASM FALLBACK: original keeps the global base address in v1; MW folds it into each store */
#include "common.h"
struct Big16 { char b[16]; }; extern "C" Big16 D_008A41D0;
#pragma schedule off
extern "C" asm void func_00536370(void) {
    la v1, D_008A41D0
    swc1 f12, 0x0(v1)
    swc1 f13, 0x4(v1)
    swc1 f14, 0x8(v1)
    jr ra
    swc1 f15, 0xC(v1)
}
