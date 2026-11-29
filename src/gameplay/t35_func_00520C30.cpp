#include "common.h"
#pragma schedule off
extern "C" asm void func_00520C30(void) {
    qmfc2.ni v0, vf0
    sqc2 vf0, 0x30(a0)
    pextuw v0, zero, v0
    sq v0, 0x20(a0)
    pextuw v0, v0, zero
    sq v0, 0x10(a0)
    dsrl32 v0, v0, 0
    jr ra
    sq v0, 0x0(a0)
}
