#include "common.h"
#pragma schedule off
extern "C" asm void func_00516E40(void) {
    ldl t0, 0x7(a1)
    ldr t0, 0x0(a1)
    ldl t1, 0xF(a1)
    ldr t1, 0x8(a1)
    sdl t0, 0x7(a0)
    sdr t0, 0x0(a0)
    sdl t1, 0xF(a0)
    jr ra
    sdr t1, 0x8(a0)
}
