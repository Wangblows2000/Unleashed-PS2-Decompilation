#include "common.h"
#pragma schedule off
extern "C" asm void func_00518910(void) {
    lq t0, 0x0(a1)
    jr ra
    sq t0, 0x30(a0)
}
