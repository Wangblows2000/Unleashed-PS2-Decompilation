/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0051ADF0(void);
#pragma schedule off
extern "C" asm void func_0051B150(void) {
    addiu sp, sp, -0x40
    daddu a3, a1, zero
    sd ra, 0x30(sp)
    sltiu at, a3, 0x2
    sq s2, 0x20(sp)
    mov.s $f16, $f12
    sq s1, 0x10(sp)
    daddu t0, zero, zero
    sq s0, 0x0(sp)
    bnez at, L0051B1C8
    daddu s0, a2, zero
    addu v1, t0, a3
L0051B180:
    srl a2, v1, 1
    sll v1, a2, 1
    addu v1, v1, a2
    sll v1, v1, 3
    addu v1, a0, v1
    lwc1 $f0, 0x0(v1)
    c.lt.s $f16, $f0
    bc1t L0051B1B0
    nop
    b L0051B1B8
    daddu t0, a2, zero
    nop
L0051B1B0:
    daddu a3, a2, zero
    nop
L0051B1B8:
    subu v1, a3, t0
    sltiu at, v1, 0x2
    beql at, zero, L0051B180
    addu v1, t0, a3
L0051B1C8:
    addiu v1, a1, -0x1
    sll a1, t0, 1
    slt v1, t0, v1
    addu a1, a1, t0
    sll a1, a1, 3
    bnez v1, L0051B1F0
    addu s2, a0, a1
    lw v1, 0x4(s2)
    b L0051B280
    sw v1, 0x0(s0)
L0051B1F0:
    lwc1 $f12, 0x0(s2)
    lwc1 $f13, 0x10(s2)
    lwc1 $f14, 0x18(s2)
    lwc1 $f15, 0x20(s2)
    jal func_0051ADF0
    addiu s1, s2, 0x18
    lwc1 $f1, 0x4(s2)
    lui a0, 0x4040
    lwc1 $f4, 0x4(s1)
    lui v1, 0xC000
    lwc1 $f6, 0x14(s2)
    cvt.s.w $f7, $f1
    cvt.s.w $f4, $f4
    lwc1 $f5, 0xC(s1)
    sub.s $f4, $f4, $f7
    sub.s $f5, $f5, $f6
    add.s $f4, $f5, $f4
    mtc1 v1, $f1
    nop
    mul.s $f1, $f1, $f4
    sub.s $f1, $f1, $f5
    mula.s $f1, $f0
    sub.s $f1, $f4, $f6
    mtc1 a0, $f3
    nop
    madd.s $f1, $f3, $f1
    mula.s $f0, $f1
    mtc1 zero, $f2
    nop
    madd.s $f1, $f3, $f6
    adda.s $f2, $f7
    madd.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    sw v1, 0x0(s0)
L0051B280:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

