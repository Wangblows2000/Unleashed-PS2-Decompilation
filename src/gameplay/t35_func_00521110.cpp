#include "common.h"
#pragma schedule off
extern "C" asm void func_00521110(void) {
    sq zero, 0x0(a0)
    sq zero, 0x10(a0)
    sq zero, 0x20(a0)
    sqc2 vf0, 0x30(a0)
    swc1 $f12, 0x0(a0)
    swc1 $f13, 0x14(a0)
    jr ra
    swc1 $f14, 0x28(a0)
}
