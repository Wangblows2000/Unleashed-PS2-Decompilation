#include "common.h"
#pragma schedule off
extern "C" asm void func_0052FD30(void) {
    lq t0, 0x0(a1)
    lq t1, 0x10(a1)
    lq t2, 0x20(a1)
    lq t3, 0x30(a1)
    lq t4, 0x40(a1)
    lq t5, 0x50(a1)
    lq t6, 0x60(a1)
    sq t0, 0x0(a0)
    sq t1, 0x10(a0)
    sq t2, 0x20(a0)
    sq t3, 0x30(a0)
    sq t4, 0x40(a0)
    sq t5, 0x50(a0)
    jr ra
    sq t6, 0x60(a0)
}
