/* ASM FALLBACK: float register order of the vector member copies not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" asm void func_002667F0(void) {
    lw v1, 0x0(a1)
    daddu v0, a0, zero
    sw v1, 0x0(a0)
    lw v1, 0x4(a1)
    sw v1, 0x4(a0)
    lwc1 $f2, 0x8(a1)
    lwc1 $f1, 0xC(a1)
    lwc1 $f0, 0x10(a1)
    swc1 $f2, 0x8(a0)
    swc1 $f1, 0xC(a0)
    swc1 $f0, 0x10(a0)
    lwc1 $f2, 0x14(a1)
    lwc1 $f1, 0x18(a1)
    lwc1 $f0, 0x1C(a1)
    swc1 $f2, 0x14(a0)
    swc1 $f1, 0x18(a0)
    swc1 $f0, 0x1C(a0)
    lw v1, 0x20(a1)
    sw v1, 0x20(a0)
    lw v1, 0x24(a1)
    sw v1, 0x24(a0)
    lwc1 $f2, 0x28(a1)
    lwc1 $f1, 0x2C(a1)
    lwc1 $f0, 0x30(a1)
    swc1 $f2, 0x28(a0)
    swc1 $f1, 0x2C(a0)
    jr ra
    swc1 $f0, 0x30(a0)
}
