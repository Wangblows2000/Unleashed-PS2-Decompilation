/* ASM FALLBACK: beqz+nop vs beql delay-slot placement not reproduced in C */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0052BC00(void) {
    lui v0, 0x8A
    sw zero, -0x3724(v0)
    lui v0, 0x8A
    sw zero, -0x3720(v0)
    lui v0, 0x8A
    sw zero, -0x36CC(v0)
    andi v0, a0, 0x1
    beql v0, zero, L0052BC2C
    andi v0, a0, 0x2
    b L0052BEA0
    addiu v0, zero, 0x1
L0052BC2C:
    beqz v0, L0052BC4C
    nop
    addiu v1, zero, 0x1
    lui v0, 0x8A
    sw v1, -0x3744(v0)
    lui v0, 0x8A
    b L0052BC5C
    sw v1, -0x3740(v0)
L0052BC4C:
    lui v1, 0x8A
    lui v0, 0x8A
    sw zero, -0x3744(v1)
    sw zero, -0x3740(v0)
L0052BC5C:
    andi v0, a0, 0x10
    beqz v0, L0052BC78
    nop
    addiu v1, zero, 0x1
    lui v0, 0x8A
    b L0052BC80
    sw v1, -0x373C(v0)
L0052BC78:
    lui v0, 0x8A
    sw zero, -0x373C(v0)
L0052BC80:
    andi a1, a0, 0x60
    addiu v0, zero, 0x20
    bne a1, v0, L0052BCA0
    nop
    addiu v1, zero, 0x1
    lui v0, 0x8A
    b L0052BCA8
    sw v1, -0x3750(v0)
L0052BCA0:
    lui v0, 0x8A
    sw zero, -0x3750(v0)
L0052BCA8:
    addiu v0, zero, 0x40
    bne a1, v0, L0052BCC4
    nop
    addiu v1, zero, 0x1
    lui v0, 0x8A
    b L0052BCCC
    sw v1, -0x374C(v0)
L0052BCC4:
    lui v0, 0x8A
    sw zero, -0x374C(v0)
L0052BCCC:
    addiu v0, zero, 0x60
    bne a1, v0, L0052BCE8
    nop
    addiu v1, zero, 0x1
    lui v0, 0x8A
    b L0052BCF0
    sw v1, -0x3748(v0)
L0052BCE8:
    lui v0, 0x8A
    sw zero, -0x3748(v0)
L0052BCF0:
    lui v0, 0x8A
    andi v1, a0, 0x80
    sw zero, -0x3730(v0)
    addiu v0, zero, 0x80
    bne v1, v0, L0052BD18
    nop
    addiu v1, zero, 0x1
    lui v0, 0x8A
    b L0052BD20
    sw v1, -0x372C(v0)
L0052BD18:
    lui v0, 0x8A
    sw zero, -0x372C(v0)
L0052BD20:
    andi v0, a0, 0x800
    beqz v0, L0052BD3C
    nop
    addiu v1, zero, 0x1
    lui v0, 0x8A
    b L0052BD44
    sw v1, -0x3728(v0)
L0052BD3C:
    lui v0, 0x8A
    sw zero, -0x3728(v0)
L0052BD44:
    lui v1, 0x8A
    andi v0, a0, 0x7000
    sw zero, -0x371C(v1)
    addiu v1, zero, 0x1000
    bnel v0, v1, L0052BD98
    andi v1, a0, 0x100
    addiu a2, zero, 0x1
    lui v1, 0x8A
    sw a2, -0x371C(v1)
    lw v1, -0x40E8(gp)
    bnez v1, L0052BD94
    nop
    lui v1, 0x8A
    lbu a1, -0x40E9(gp)
    sw a2, -0x3728(v1)
    addiu v1, zero, 0x80
    beq a1, v1, L0052BD94
    nop
    lui v1, 0x8A
    sw a2, -0x3720(v1)
L0052BD94:
    andi v1, a0, 0x100
L0052BD98:
    beql v1, zero, L0052BDD4
    addiu v1, zero, 0x3000
    addiu a0, zero, 0x2
    lui v1, 0x8A
    sw a0, -0x371C(v1)
    addiu a1, zero, 0x1
    lui v1, 0x8A
    lbu a0, -0x40E1(gp)
    sw a1, -0x3750(v1)
    addiu v1, zero, 0x80
    beq a0, v1, L0052BDD0
    nop
    lui v1, 0x8A
    sw a1, -0x3720(v1)
L0052BDD0:
    addiu v1, zero, 0x3000
L0052BDD4:
    bnel v0, v1, L0052BDEC
    addiu v1, zero, 0x4000
    addiu a0, zero, 0x4
    lui v1, 0x8A
    sw a0, -0x371C(v1)
    addiu v1, zero, 0x4000
L0052BDEC:
    bnel v0, v1, L0052BE04
    addiu v1, zero, 0x5000
    addiu a0, zero, 0x8
    lui v1, 0x8A
    sw a0, -0x371C(v1)
    addiu v1, zero, 0x5000
L0052BE04:
    bnel v0, v1, L0052BE1C
    addiu v1, zero, 0x7000
    addiu a0, zero, 0x10
    lui v1, 0x8A
    sw a0, -0x371C(v1)
    addiu v1, zero, 0x7000
L0052BE1C:
    bnel v0, v1, L0052BE34
    addiu v1, zero, 0x6000
    addiu a0, zero, 0x20
    lui v1, 0x8A
    sw a0, -0x371C(v1)
    addiu v1, zero, 0x6000
L0052BE34:
    bnel v0, v1, L0052BE4C
    addiu v1, zero, 0x2000
    addiu a0, zero, 0x40
    lui v1, 0x8A
    sw a0, -0x371C(v1)
    addiu v1, zero, 0x2000
L0052BE4C:
    bne v0, v1, L0052BE60
    nop
    addiu v1, zero, 0x80
    lui v0, 0x8A
    sw v1, -0x371C(v0)
L0052BE60:
    lui v0, 0x8A
    lw v0, -0x371C(v0)
    andi v0, v0, 0xFC
    beql v0, zero, L0052BEA0
    daddu v0, zero, zero
    lwc1 f0, -0x40DC(gp)
    lui v0, 0x3F80
    mtc1 v0, f1
    nop
    c.eq.s f1, f0
    bc1t L0052BE9C
    nop
    addiu v1, zero, 0x1
    lui v0, 0x8A
    sw v1, -0x3720(v0)
L0052BE9C:
    daddu v0, zero, zero
L0052BEA0:
    jr ra
    nop
}
