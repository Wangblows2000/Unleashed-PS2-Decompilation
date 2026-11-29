/* ASM FALLBACK: vector copy register order and a2 temp not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_0039CED0(void);
extern "C" void func_0039CFA0(void);
extern "C" asm void func_003B4120(void) {
    addiu sp, sp, -0x30
    lui v0, 0x88
    sd ra, 0x10(sp)
    lui v1, 0x88
    sq s0, 0x0(sp)
    lw v0, -0x83C(v0)
    lw a2, -0x850(v1)
    bnez v0, L1
    daddu s0, a0, zero
    addiu a0, sp, 0x20
    jal func_0039CED0
    daddu a1, s0, zero
    lwc1 $f2, 0x20(sp)
    lwc1 $f1, 0x24(sp)
    lwc1 $f0, 0x28(sp)
    swc1 $f2, 0xC0C(s0)
    swc1 $f1, 0xC10(s0)
    swc1 $f0, 0xC14(s0)
    lwc1 $f0, 0xC0C(s0)
    b L2
    swc1 $f0, 0xC08(s0)
L1:
    jal func_0039CFA0
    daddu a1, a2, zero
    swc1 $f0, 0xC08(s0)
L2:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
