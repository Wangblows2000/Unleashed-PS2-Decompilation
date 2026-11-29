/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0022E0A0(void) {
    bnel a1, a2, L0022E0B0
    lw t0, 0x4(a3)
    b L0022E374
    sw a1, 0x0(a0)
L0022E0B0:
    lwc1 $f0, 0x0(a1)
    lwc1 $f1, 0x0(t0)
    c.lt.s $f0, $f1
    bc1t L0022E0C8
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L0022E0C8:
    dsll32 t0, a2, 0
    andi t1, v1, 0xFF
    dsra32 t0, t0, 0
    addiu v1, zero, 0x1
    lwc1 $f0, -0x4(t0)
    c.lt.s $f0, $f1
    bc1t L0022E0EC
    addiu a2, t0, -0x4
    daddu v1, zero, zero
L0022E0EC:
    xori v1, v1, 0x1
    beqz t1, L0022E1A8
    andi v1, v1, 0xFF
    beqz v1, L0022E1A8
    nop
    dsll32 a1, a1, 0
    dsll32 v1, a2, 0
    dsra32 a1, a1, 0
    dsra32 v1, v1, 0
    addiu t2, a1, 0x4
    b L0022E124
    addiu t1, zero, 0x1
L0022E11C:
    dsra32 a1, a1, 0
    addiu t2, a1, 0x4
L0022E124:
    lw a2, 0x4(a3)
    dsll32 a1, t2, 0
    dsra32 a1, a1, 0
    lwc1 $f0, 0x0(a1)
    lwc1 $f1, 0x0(a2)
    c.lt.s $f0, $f1
    bc1tl L0022E11C
    dsll32 a1, t2, 0
    dsll32 a2, v1, 0
L0022E148:
    daddu a1, t1, zero
    dsra32 a2, a2, 0
    lwc1 $f0, -0x4(a2)
    c.lt.s $f0, $f1
    bc1t L0022E164
    addiu v1, a2, -0x4
    daddu a1, zero, zero
L0022E164:
    xori a1, a1, 0x1
    bnel a1, zero, L0022E148
    dsll32 a2, v1, 0
    dsll32 t0, t2, 0
    dsll32 a2, v1, 0
    dsra32 t0, t0, 0
    dsra32 a2, a2, 0
    sltu a1, t0, a2
    xori a1, a1, 0x1
    bnel a1, zero, L0022E374
    sw t0, 0x0(a0)
    lwc1 $f1, 0x0(t0)
    addiu t2, t0, 0x4
    lwc1 $f0, 0x0(a2)
    swc1 $f0, 0x0(t0)
    b L0022E124
    swc1 $f1, 0x0(a2)
L0022E1A8:
    beqz v1, L0022E240
    nop
    dsll32 t0, a1, 0
    dsll32 v1, a2, 0
    dsra32 t0, t0, 0
    dsra32 v1, v1, 0
    bnel t0, v1, L0022E1D4
    dsll32 a2, a2, 0
    b L0022E374
    sw t0, 0x0(a0)
L0022E1D0:
    dsll32 a2, a2, 0
L0022E1D4:
    dsll32 v1, a1, 0
    dsra32 a2, a2, 0
    dsra32 v1, v1, 0
    addiu a2, a2, -0x4
    xor v1, v1, a2
    sltiu v1, v1, 0x1
    xori v1, v1, 0x1
    beql v1, zero, L0022E224
    dsll32 t0, a1, 0
    lw v1, 0x4(a3)
    lwc1 $f0, 0x0(a2)
    lwc1 $f1, 0x0(v1)
    c.lt.s $f0, $f1
    bc1t L0022E214
    addiu t0, zero, 0x1
    daddu t0, zero, zero
L0022E214:
    xori v1, t0, 0x1
    bnez v1, L0022E1D0
    nop
    dsll32 t0, a1, 0
L0022E224:
    dsll32 v1, a2, 0
    dsra32 t0, t0, 0
    dsra32 v1, v1, 0
    bnel t0, v1, L0022E2C0
    dsll32 v1, a1, 0
    b L0022E374
    sw t0, 0x0(a0)
L0022E240:
    beqz t1, L0022E2BC
    nop
    dsll32 a2, a2, 0
    dsll32 v1, a1, 0
    dsra32 a2, a2, 0
    dsra32 v1, v1, 0
    addiu a2, a2, 0x4
    addiu a1, v1, 0x4
    dsll32 t0, a2, 0
    b L0022E274
    dsra32 t0, t0, 0
L0022E26C:
    dsra32 v1, v1, 0
    addiu a1, v1, 0x4
L0022E274:
    dsll32 v1, a1, 0
    dsra32 v1, v1, 0
    beql v1, t0, L0022E2A0
    dsll32 v1, a2, 0
    lwc1 $f0, 0x0(v1)
    lw v1, 0x4(a3)
    lwc1 $f1, 0x0(v1)
    c.lt.s $f0, $f1
    bc1tl L0022E26C
    dsll32 v1, a1, 0
    dsll32 v1, a2, 0
L0022E2A0:
    dsll32 a2, a1, 0
    dsra32 v1, v1, 0
    dsra32 a2, a2, 0
    bnel a2, v1, L0022E2BC
    addiu a2, v1, -0x4
    b L0022E374
    sw a2, 0x0(a0)
L0022E2BC:
    dsll32 v1, a1, 0
L0022E2C0:
    dsll32 t2, a2, 0
    dsra32 v1, v1, 0
    dsra32 t2, t2, 0
    lwc1 $f1, 0x0(v1)
    addiu t1, v1, 0x4
    lwc1 $f0, 0x0(t2)
    addiu t0, zero, 0x1
    swc1 $f0, 0x0(v1)
    b L0022E2F0
    swc1 $f1, 0x0(t2)
L0022E2E8:
    dsra32 v1, v1, 0
    addiu t1, v1, 0x4
L0022E2F0:
    lw a1, 0x4(a3)
    dsll32 v1, t1, 0
    dsra32 v1, v1, 0
    lwc1 $f0, 0x0(v1)
    lwc1 $f1, 0x0(a1)
    c.lt.s $f0, $f1
    bc1tl L0022E2E8
    dsll32 v1, t1, 0
    dsll32 a1, t2, 0
L0022E314:
    daddu v1, t0, zero
    dsra32 a1, a1, 0
    lwc1 $f0, -0x4(a1)
    c.lt.s $f0, $f1
    bc1t L0022E330
    addiu t2, a1, -0x4
    daddu v1, zero, zero
L0022E330:
    xori v1, v1, 0x1
    bnel v1, zero, L0022E314
    dsll32 a1, t2, 0
    dsll32 a2, t1, 0
    dsll32 a1, t2, 0
    dsra32 a2, a2, 0
    dsra32 a1, a1, 0
    sltu v1, a2, a1
    xori v1, v1, 0x1
    bnel v1, zero, L0022E374
    sw a2, 0x0(a0)
    lwc1 $f1, 0x0(a2)
    addiu t1, a2, 0x4
    lwc1 $f0, 0x0(a1)
    swc1 $f0, 0x0(a2)
    b L0022E2F0
    swc1 $f1, 0x0(a1)
L0022E374:
    jr ra
    nop
}
#pragma schedule on

