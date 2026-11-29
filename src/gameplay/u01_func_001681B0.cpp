/* ASM FALLBACK: refcount copy loads both words before the first store; MW interleaves */
#include "common.h"
#pragma schedule off
extern "C" asm void func_001681B0(void) {
    lw v0, 0x0(a1)
    lw v1, 0x4(a1)
    sw v0, 0x0(a0)
    beqz v1, L001681D0
    sw v1, 0x4(a0)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001681D0:
    jr ra
    daddu v0, a0, zero
}
