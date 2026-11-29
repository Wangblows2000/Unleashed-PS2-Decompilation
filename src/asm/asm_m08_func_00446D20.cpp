/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00447410(void);
extern "C" void func_00447460(void);
#pragma schedule off
extern "C" asm void func_00446D20(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    mtc1 zero, $f0
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    lwc1 $f2, 0x70(a0)
    lwc1 $f1, 0x28(a0)
    lwc1 $f20, 0xA4(a0)
    sub.s $f1, $f2, $f1
    abs.s $f4, $f1
    lwc1 $f1, 0xC0(a0)
    c.le.s $f4, $f1
    bc1t L00446D68
    daddu s0, a1, zero
    b L0044702C
    swc1 $f0, 0xA8(s1)
L00446D68:
    lw v0, 0x80(s1)
    sltiu at, v0, 0x8
    beql at, zero, L00447030
    lwc1 $f3, 0x70(s1)
    lui v1, 0x80
    sll v0, v0, 2
    addiu v1, v1, -0x5400
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    b L0044702C
    mov.s $f0, $f20
    lui v0, 0x3F80
    mtc1 v0, $f13
    jal func_00447410
    mov.s $f12, $f20
    b L0044702C
    nop
    c.eq.s $f0, $f20
    bc1f L00446DEC
    nop
    lw v1, 0x7C(s1)
    bnel v1, zero, L00446DDC
    addiu v0, zero, 0x1
    lwc1 $f0, 0x84(s1)
    b L0044702C
    neg.s $f0, $f0
    addiu v0, zero, 0x1
L00446DDC:
    bne v1, v0, L0044702C
    nop
    b L0044702C
    lwc1 $f0, 0x84(s1)
L00446DEC:
    beql s0, zero, L00446E0C
    lwc1 $f1, 0xCC(s1)
    lwc1 $f13, 0x8C(s1)
    jal func_00447410
    mov.s $f12, $f20
    b L0044702C
    nop
    lwc1 $f1, 0xCC(s1)
L00446E0C:
    c.lt.s $f4, $f1
    bc1f L0044702C
    nop
    lui v0, 0x3FC0
    mtc1 v0, $f13
    jal func_00447410
    mov.s $f12, $f20
    b L0044702C
    nop
    lwc1 $f13, 0xD0(s1)
    jal func_00447410
    mov.s $f12, $f20
    b L0044702C
    nop
    beql s0, zero, L00446E64
    lui v0, 0x3F80
    lwc1 $f13, 0x8C(s1)
    jal func_00447410
    mov.s $f12, $f20
    b L0044702C
    nop
    lui v0, 0x3F80
L00446E64:
    mtc1 v0, $f13
    jal func_00447410
    mov.s $f12, $f20
    b L0044702C
    nop
    lwc1 $f2, 0xA8(s1)
    lwc1 $f1, -0x7AC4(gp)
    c.eq.s $f0, $f20
    mul.s $f1, $f2, $f1
    bc1f L00446ECC
    swc1 $f1, 0xA8(s1)
    lwc1 $f1, 0xA8(s1)
    c.eq.s $f0, $f1
    bc1f L00446ECC
    nop
    lw v1, 0x7C(s1)
    bnel v1, zero, L00446EBC
    addiu v0, zero, 0x1
    lwc1 $f0, 0x84(s1)
    b L0044702C
    neg.s $f0, $f0
    addiu v0, zero, 0x1
L00446EBC:
    bne v1, v0, L0044702C
    nop
    b L0044702C
    lwc1 $f0, 0x84(s1)
L00446ECC:
    beql s0, zero, L00446EF0
    lwc1 $f3, 0xA4(s1)
    lwc1 $f13, 0x8C(s1)
    daddu a0, s1, zero
    jal func_00447410
    mov.s $f12, $f20
    b L0044702C
    nop
    lwc1 $f3, 0xA4(s1)
L00446EF0:
    lwc1 $f1, 0xA8(s1)
    abs.s $f2, $f3
    abs.s $f1, $f1
    c.le.s $f2, $f1
    bc1tl L00446F10
    lwc1 $f1, 0xBC(s1)
    swc1 $f3, 0xA8(s1)
    lwc1 $f1, 0xBC(s1)
L00446F10:
    c.le.s $f4, $f1
    bc1fl L00446F3C
    lwc1 $f1, 0xC0(s1)
    lwc1 $f12, 0xA8(s1)
    lui v0, 0x3F80
    mtc1 v0, $f13
    jal func_00447410
    daddu a0, s1, zero
    b L0044702C
    nop
    lwc1 $f1, 0xC0(s1)
L00446F3C:
    c.le.s $f4, $f1
    bc1f L0044702C
    nop
    lwc1 $f12, 0xA8(s1)
    lwc1 $f13, 0x88(s1)
    jal func_00447410
    daddu a0, s1, zero
    b L0044702C
    nop
    lwc1 $f2, 0xA8(s1)
    lwc1 $f1, -0x7AC4(gp)
    mul.s $f1, $f2, $f1
    beqz s0, L00446FC0
    swc1 $f1, 0xA8(s1)
    lwc1 $f1, 0xBC(s1)
    c.le.s $f4, $f1
    bc1fl L00446FA0
    lwc1 $f1, 0xC0(s1)
    lui v0, 0x3F80
    mtc1 v0, $f13
    jal func_00447410
    mov.s $f12, $f20
    b L0044702C
    nop
    lwc1 $f1, 0xC0(s1)
L00446FA0:
    c.le.s $f4, $f1
    bc1f L0044702C
    nop
    lwc1 $f13, 0x8C(s1)
    jal func_00447410
    mov.s $f12, $f20
    b L0044702C
    nop
L00446FC0:
    lwc1 $f3, 0xA4(s1)
    lwc1 $f1, 0xA8(s1)
    abs.s $f2, $f3
    abs.s $f1, $f1
    c.le.s $f2, $f1
    bc1tl L00446FE4
    lwc1 $f1, 0xBC(s1)
    swc1 $f3, 0xA8(s1)
    lwc1 $f1, 0xBC(s1)
L00446FE4:
    c.le.s $f4, $f1
    bc1fl L00447010
    lwc1 $f1, 0xC0(s1)
    lwc1 $f12, 0xA8(s1)
    lui v0, 0x3F80
    mtc1 v0, $f13
    jal func_00447410
    daddu a0, s1, zero
    b L0044702C
    nop
    lwc1 $f1, 0xC0(s1)
L00447010:
    c.le.s $f4, $f1
    bc1f L0044702C
    nop
    lwc1 $f12, 0xA8(s1)
    lwc1 $f13, 0x88(s1)
    jal func_00447410
    daddu a0, s1, zero
L0044702C:
    lwc1 $f3, 0x70(s1)
L00447030:
    lwc1 $f2, 0x28(s1)
    lwc1 $f1, 0xB8(s1)
    sub.s $f2, $f3, $f2
    add.s $f2, $f0, $f2
    abs.s $f2, $f2
    c.le.s $f2, $f1
    bc1fl L00447088
    daddu a0, s1, zero
    beql s0, zero, L00447078
    lwc1 $f13, -0x7E08(gp)
    lui v0, 0x3F80
    daddu a0, s1, zero
    mtc1 v0, $f13
    jal func_00447410
    mov.s $f12, $f20
    b L00447084
    nop
    lwc1 $f13, -0x7E08(gp)
L00447078:
    daddu a0, s1, zero
    jal func_00447410
    mov.s $f12, $f20
L00447084:
    daddu a0, s1, zero
L00447088:
    jal func_00447460
    mov.s $f12, $f0
    ld ra, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

