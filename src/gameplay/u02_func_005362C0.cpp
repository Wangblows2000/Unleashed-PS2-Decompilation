#include "common.h"
#pragma schedule off
extern "C" asm void func_005362C0(void) {
    lqc2 vf4, 0x0(a1)
    vmul.xyz vf5, vf4, vf4
    vaddy.x vf5, vf5, vf5y
    vaddz.x vf5, vf5, vf5z
    vsqrt Q, vf5x
    vwaitq
    vaddq.x vf5, vf0, Q
    vnop
    vnop
    vdiv Q, vf0w, vf5x
    vsub.xyzw vf6, vf0, vf0
    vwaitq
    vmulq.xyz vf6, vf4, Q
    jr ra
    sqc2 vf6, 0x0(a0)
}
