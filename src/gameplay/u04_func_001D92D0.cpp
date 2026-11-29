/* ASM FALLBACK: branch-likely placement of the lower clamp not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_001D93F0(void);
extern "C" void func_001D9470(void);
extern "C" asm void func_001D92D0(void) {
    addiu sp, sp, -0x30
    lui v0, 0x3F80
    mtc1 v0, $f0
    sd ra, 0x20(sp)
    c.lt.s $f0, $f12
    sq s0, 0x10(sp)
    daddu s0, a0, zero
    bc1f L1
    swc1 $f20, 0x0(sp)
    b L2
    nop 
L1:
    mov.s $f0, $f12
L2:
    mtc1 zero, $f20
    nop 
    c.le.s $f20, $f0
    bc1tl L3
    mov.s $f20, $f0
L3:
    jal func_001D9470
    daddu a0, s0, zero
    mul.s $f12, $f20, $f0
    jal func_001D93F0
    daddu a0, s0, zero
    ld ra, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x30
}
