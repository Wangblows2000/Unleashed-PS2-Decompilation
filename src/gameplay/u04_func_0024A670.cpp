/* ASM FALLBACK: float register allocation of the vector updates not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_0059AC00(void);
extern "C" asm void func_0024A670(void) {
    lwc1 $f2, 0x4(a2)
    lui v0, 0xBF80
    mtc1 v0, $f4
    daddu a0, a1, zero
    lui v0, 0x4080
    mul.s $f2, $f2, $f4
    lwc1 $f6, 0x28(a1)
    lwc1 $f5, 0x2C(a1)
    lwc1 $f0, 0x20(a1)
    mtc1 v0, $f3
    lui v0, 0x40A0
    swc1 $f0, 0x20(a1)
    swc1 $f2, 0x24(a1)
    swc1 $f6, 0x28(a1)
    swc1 $f5, 0x2C(a1)
    lwc1 $f2, 0x4(a2)
    lwc1 $f5, 0x38(a1)
    lwc1 $f4, 0x3C(a1)
    lwc1 $f0, 0x30(a1)
    mul.s $f2, $f2, $f3
    swc1 $f0, 0x30(a1)
    swc1 $f2, 0x34(a1)
    swc1 $f5, 0x38(a1)
    swc1 $f4, 0x3C(a1)
    lwc1 $f0, 0x8(a2)
    mtc1 v0, $f1
    j func_0059AC00
    mul.s $f12, $f1, $f0
}
