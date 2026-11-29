/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0052FB50(void) {
    lw a3, 0x10(a0)
    addiu v1, zero, -0x10
    lw v0, 0x14(a0)
    sll a2, a3, 3
    addiu a2, a2, 0x67
    beqz a1, L0052FC4C
    and v1, a2, v1
    blez a3, L0052FCA0
    daddu t6, zero, zero
    blez a3, L0052FCA0
    lw t4, 0x10(a1)
    lw t2, 0xC(a1)
    lui t1, 0x1E0
    addiu t0, zero, 0x1
    addiu a2, zero, 0x400
    addiu a3, zero, 0x800
L0052FB90:
    blez t2, L0052FBF0
    daddu t5, zero, zero
    daddu t3, t4, zero
    nop
L0052FBA0:
    lw a1, 0x0(t3)
    and a1, a1, t1
    beqz a1, L0052FBC8
    nop
    lh a1, 0x8(t3)
    bne t6, a1, L0052FBE0
    nop
    b L0052FBF8
    daddu a1, t0, zero
    nop
L0052FBC8:
    lw a1, 0x8(t3)
    bne t6, a1, L0052FBE0
    nop
    b L0052FBF8
    daddu a1, t0, zero
    nop
L0052FBE0:
    addiu t5, t5, 0x1
    slt a1, t5, t2
    bnez a1, L0052FBA0
    addiu t3, t3, 0x28
L0052FBF0:
    daddu a1, zero, zero
    nop
L0052FBF8:
    bne a1, t0, L0052FC30
    nop
    lw a1, 0x0(v0)
    beq a1, a3, L0052FC28
    nop
    beq a1, a2, L0052FC20
    nop
    b L0052FC30
    nop
    nop
L0052FC20:
    b L0052FC30
    addiu v1, v1, 0x70
L0052FC28:
    addiu v1, v1, 0xE0
    nop
L0052FC30:
    lw a1, 0x10(a0)
    addiu t6, t6, 0x1
    slt a1, t6, a1
    bnez a1, L0052FB90
    addiu v0, v0, 0x8
    b L0052FCA0
    nop
L0052FC4C:
    blez a3, L0052FCA0
    daddu t0, zero, zero
    addiu a2, zero, 0x400
    addiu a3, zero, 0x800
L0052FC5C:
    lw a1, 0x0(v0)
    beq a1, a3, L0052FC80
    nop
    beq a1, a2, L0052FC78
    nop
    b L0052FC88
    nop
L0052FC78:
    b L0052FC88
    addiu v1, v1, 0x70
L0052FC80:
    addiu v1, v1, 0xE0
    nop
L0052FC88:
    lw a1, 0x10(a0)
    addiu t0, t0, 0x1
    slt a1, t0, a1
    bnez a1, L0052FC5C
    addiu v0, v0, 0x8
    nop
L0052FCA0:
    addiu v1, v1, 0xF
    addiu v0, zero, -0x10
    jr ra
    and v0, v1, v0
}
#pragma schedule on

