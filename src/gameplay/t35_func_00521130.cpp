#include "common.h"
#pragma schedule off
extern "C" asm void func_00521130(void) {
    qmfc2.ni v0, vf0
    sqc2 vf0, 0x30(a0)
    pextuw v0, zero, v0
    sq v0, 0x20(a0)
    pextuw v0, v0, zero
    sq v0, 0x10(a0)
    dsrl32 v0, v0, 0
    sq v0, 0x0(a0)
    swc1 $f12, 0x30(a0)
    swc1 $f13, 0x34(a0)
    jr ra
    swc1 $f14, 0x38(a0)
}
