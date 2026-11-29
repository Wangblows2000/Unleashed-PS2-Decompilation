/* ASM FALLBACK: second branch block layout (bc1t+nop, b) not reproducible from C */
#include "common.h"
extern f32 D_008702F0;
extern f32 D_00870308;
extern f32 D_0087030C;
#pragma schedule off
extern "C" asm int func_002BEE10(char* p, int a) {
    bnel a1, zero, L1
    lwc1 $f3, 0x170(a0)
    lwc1 $f3, 0x174(a0)
    lwc1 $f2, D_008702F0
    lwc1 $f1, D_00870308
    lwc1 $f0, 0x154(a0)
    add.s $f2, $f2, $f3
    add.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1fl L3
    daddu v0, zero, zero
    b L3
    addiu v0, zero, 1
L1:
    lwc1 $f2, D_0087030C
    lwc1 $f1, D_00870308
    lwc1 $f0, 0x154(a0)
    add.s $f2, $f2, $f3
    sub.s $f1, $f2, $f1
    c.lt.s $f0, $f1
    bc1t L2
    nop
    b L3
    addiu v0, zero, 1
L2:
    daddu v0, zero, zero
L3:
    jr ra
    nop
}
