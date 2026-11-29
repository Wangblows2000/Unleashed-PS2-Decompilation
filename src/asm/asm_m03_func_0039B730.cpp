/* ASM FALLBACK: C attempt did not reproduce the original scheduling (no branch-likely, extra nops) */
#include "common.h"
extern "C" void func_0039B970(void);
extern "C" void func_0039B9F0(void);
#pragma schedule off
extern "C" asm void func_0039B730(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f0, 0x8(a0)
    mov.s $f20, $f12
    c.lt.s $f20, $f0
    bc1t L0039B838
    daddu s0, a0, zero
    lhu v1, 0x2(s0)
    andi v1, v1, 0x2000
    bnez v1, L0039B838
    nop
L0039B764:
    lhu a0, 0x2(s0)
    ori v1, zero, 0x8000
    sh a0, 0x0(s0)
    lwc1 $f0, 0x8(s0)
    swc1 $f0, 0x4(s0)
    lwc1 $f0, 0x10(s0)
    swc1 $f0, 0xC(s0)
    lw a3, 0x18(s0)
    sw a3, 0x14(s0)
    lhu a0, 0x0(a3)
    sh a0, 0x2(s0)
    lh a0, 0x0(a3)
    andi a0, a0, 0x7FF
    mtc1 a0, $f0
    nop
    cvt.s.w $f0, $f0
    swc1 $f0, 0x8(s0)
    lhu a0, 0x0(a3)
    andi a0, a0, 0xC000
    beq a0, v1, L0039B82C
    nop
    bnez a0, L0039B7D8
    nop
    daddu a1, a3, zero
    jal func_0039B970
    addiu a0, s0, 0x10
    b L0039B7F0
    daddu v1, v0, zero
    nop
L0039B7D8:
    addiu a0, s0, 0x10
    addiu a1, s0, 0x1C
    jal func_0039B9F0
    addiu a2, s0, 0x20
    daddu v1, v0, zero
    nop
L0039B7F0:
    sw v1, 0x18(s0)
    lwc1 $f2, 0x8(s0)
    c.le.s $f2, $f20
    bc1t L0039B764
    nop
    lwc1 $f1, 0x4(s0)
    lui v1, 0x3F80
    mtc1 v1, $f0
    nop
    sub.s $f1, $f2, $f1
    div.s $f0, $f0, $f1
    nop
    nop
    b L0039B838
    swc1 $f0, 0x24(s0)
L0039B82C:
    b L0039B7F0
    addiu v1, a3, 0x2
    nop
L0039B838:
    ld ra, 0x20(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

