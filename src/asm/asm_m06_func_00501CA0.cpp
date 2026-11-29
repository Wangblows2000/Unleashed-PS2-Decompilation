/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00501CA0(void) {
    lw t0, -0x34(a0)
    lw v1, -0x38(a0)
    beqz t0, L00501D8C
    addiu a3, a0, -0x40
    lw a0, 0x0(t0)
    bnez a0, L00501CD4
    nop
    lw a0, 0x4(t0)
    bnez a0, L00501CD4
    nop
    lw a0, 0x0(a1)
    bne t0, a0, L00501D8C
    nop
L00501CD4:
    beql v1, zero, L00501CE4
    sw v1, 0x8(t0)
    sw t0, 0xC(v1)
    sw v1, 0x8(t0)
L00501CE4:
    lw a0, 0x10(a3)
    lw a3, 0x10(t0)
    addu a0, a3, a0
    beqz v1, L00501E94
    sw a0, 0x10(t0)
    lw a0, 0x0(v1)
    bnel a0, zero, L00501D20
    lw a0, 0x8(v1)
    lw a0, 0x4(v1)
    bnez a0, L00501D1C
    nop
    lw a0, 0x0(a1)
    bne v1, a0, L00501E94
    nop
L00501D1C:
    lw a0, 0x8(v1)
L00501D20:
    beql a0, zero, L00501D30
    lw a0, 0x8(v1)
    sw t0, 0xC(a0)
    lw a0, 0x8(v1)
L00501D30:
    sw a0, 0x8(t0)
    lw a3, 0x10(t0)
    lw a0, 0x10(v1)
    addu a0, a3, a0
    sw a0, 0x10(t0)
    lw a3, 0x0(v1)
    beql a3, zero, L00501D60
    lw a0, 0x4(v1)
    lw a0, 0x4(v1)
    b L00501D64
    sw a0, 0x4(a3)
    lw a0, 0x4(v1)
L00501D60:
    sw a0, 0x0(a2)
L00501D64:
    lw a0, 0x4(v1)
    beql a0, zero, L00501D80
    lw v1, 0x0(v1)
    lw v1, 0x0(v1)
    b L00501D84
    sw v1, 0x0(a0)
    lw v1, 0x0(v1)
L00501D80:
    sw v1, 0x0(a1)
L00501D84:
    b L00501E94
    nop
L00501D8C:
    beql v1, zero, L00501E24
    lw a0, 0x0(a1)
    lw t0, 0x0(v1)
    bnel t0, zero, L00501DBC
    sw t0, 0x0(a3)
    lw a0, 0x4(v1)
    bnez a0, L00501DB8
    nop
    lw a0, 0x0(a1)
    bne v1, a0, L00501E20
    nop
L00501DB8:
    sw t0, 0x0(a3)
L00501DBC:
    lw a0, 0x4(v1)
    beqz a0, L00501DD0
    sw a0, 0x4(a3)
    b L00501DD4
    sw a3, 0x0(a0)
L00501DD0:
    sw a3, 0x0(a1)
L00501DD4:
    lw a0, 0x0(a3)
    beql a0, zero, L00501DEC
    sw a3, 0x0(a2)
    b L00501DEC
    sw a3, 0x4(a0)
    sw a3, 0x0(a2)
L00501DEC:
    lw a0, 0x8(v1)
    beqz a0, L00501DFC
    sw a0, 0x8(a3)
    sw a3, 0xC(a0)
L00501DFC:
    lw a0, 0xC(a3)
    beql a0, zero, L00501E10
    lw v1, 0x10(v1)
    sw a3, 0x8(a0)
    lw v1, 0x10(v1)
L00501E10:
    lw a0, 0x10(a3)
    addu v1, a0, v1
    b L00501E94
    sw v1, 0x10(a3)
L00501E20:
    lw a0, 0x0(a1)
L00501E24:
    beql a0, zero, L00501E8C
    sw zero, 0x0(a3)
    addiu t0, zero, 0x20
    b L00501E64
    daddu a2, a3, zero
L00501E38:
    lw a2, 0xC(a2)
    beql a2, zero, L00501E74
    sw a3, 0x4(a0)
    lw v1, 0x0(a2)
    beqz v1, L00501E64
    nop
    sw a3, 0x0(a2)
    sw a3, 0x4(v1)
    sw v1, 0x0(a3)
    b L00501E94
    sw a2, 0x4(a3)
L00501E64:
    daddu v1, t0, zero
    bgtz v1, L00501E38
    addiu t0, t0, -0x1
    sw a3, 0x4(a0)
L00501E74:
    sw zero, 0x4(a3)
    lw v1, 0x0(a1)
    sw v1, 0x0(a3)
    b L00501E94
    sw a3, 0x0(a1)
    sw zero, 0x0(a3)
L00501E8C:
    sw zero, 0x4(a3)
    sw a3, 0x0(a1)
L00501E94:
    jr ra
    nop
}
#pragma schedule on

