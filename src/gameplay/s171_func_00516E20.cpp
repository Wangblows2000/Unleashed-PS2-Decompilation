#include "common.h"
#pragma schedule off
extern "C" asm f32 func_00516E20(f32 x) {
    lui t0, 0x3F80
    mtc1 t0, $f13
    nop
    rsqrt.s $f0, $f13, $f12
    nop
    nop
    jr ra
    nop
}
