#include "common.h"
#pragma schedule off
extern "C" asm void func_0053B4D0(void) {
    lq s0, 0x120(a0)
    lwc1 $f20, 0x288(a0)
    lq s1, 0x130(a0)
    lwc1 $f21, 0x28C(a0)
    lq s2, 0x140(a0)
    lwc1 $f22, 0x290(a0)
    lq s3, 0x150(a0)
    lwc1 $f23, 0x294(a0)
    lq s4, 0x160(a0)
    lwc1 $f24, 0x298(a0)
    lq s5, 0x170(a0)
    lwc1 $f25, 0x29C(a0)
    lq s6, 0x180(a0)
    lwc1 $f26, 0x2A0(a0)
    lq s7, 0x190(a0)
    lwc1 $f27, 0x2A4(a0)
    lq fp, 0x200(a0)
    lwc1 $f28, 0x2A8(a0)
    lwc1 $f29, 0x2AC(a0)
    lw sp, 0x1C(a0)
    lwc1 $f30, 0x2B0(a0)
    lw v0, 0x224(a0)
    lwc1 $f31, 0x2B4(a0)
    jr a2
    sub sp, sp, v0
}
