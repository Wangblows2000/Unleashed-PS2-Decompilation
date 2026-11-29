/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0022E380(void) {
    bnel a1, a2, L0022E390
    lw t0, 0x4(a3)
    b L0022E67C
    sw a1, 0x0(a0)
L0022E390:
    lwc1 $f0, 0x0(a1)
    lwc1 $f1, 0x0(t0)
    c.lt.s $f1, $f0
    bc1t L0022E3A8
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L0022E3A8:
    xori t0, v1, 0x1
    dsll32 v1, a2, 0
    andi t0, t0, 0xFF
    dsra32 v1, v1, 0
    lwc1 $f0, -0x4(v1)
    addiu a2, v1, -0x4
    c.lt.s $f1, $f0
    bc1t L0022E3D0
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L0022E3D0:
    beqz t0, L0022E494
    andi v1, v1, 0xFF
    beqz v1, L0022E494
    nop
    dsll32 a1, a1, 0
    dsll32 v1, a2, 0
    dsra32 a1, a1, 0
    dsra32 v1, v1, 0
    addiu t2, a1, 0x4
    b L0022E404
    addiu t1, zero, 0x1
L0022E3FC:
    dsra32 a1, a1, 0
    addiu t2, a1, 0x4
L0022E404:
    lw a2, 0x4(a3)
    dsll32 a1, t2, 0
    dsra32 a1, a1, 0
    lwc1 $f0, 0x0(a1)
    lwc1 $f1, 0x0(a2)
    c.lt.s $f1, $f0
    bc1t L0022E428
    daddu a1, t1, zero
    daddu a1, zero, zero
L0022E428:
    xori a1, a1, 0x1
    bnel a1, zero, L0022E3FC
    dsll32 a1, t2, 0
    dsll32 a2, v1, 0
L0022E438:
    daddu a1, t1, zero
    dsra32 a2, a2, 0
    lwc1 $f0, -0x4(a2)
    c.lt.s $f1, $f0
    bc1t L0022E454
    addiu v1, a2, -0x4
    daddu a1, zero, zero
L0022E454:
    bnel a1, zero, L0022E438
    dsll32 a2, v1, 0
    dsll32 t0, t2, 0
    dsll32 a2, v1, 0
    dsra32 t0, t0, 0
    dsra32 a2, a2, 0
    sltu a1, t0, a2
    xori a1, a1, 0x1
    bnel a1, zero, L0022E67C
    sw t0, 0x0(a0)
    lwc1 $f1, 0x0(t0)
    addiu t2, t0, 0x4
    lwc1 $f0, 0x0(a2)
    swc1 $f0, 0x0(t0)
    b L0022E404
    swc1 $f1, 0x0(a2)
L0022E494:
    beqz v1, L0022E528
    nop
    dsll32 t0, a1, 0
    dsll32 v1, a2, 0
    dsra32 t0, t0, 0
    dsra32 v1, v1, 0
    bnel t0, v1, L0022E4C0
    dsll32 a2, a2, 0
    b L0022E67C
    sw t0, 0x0(a0)
L0022E4BC:
    dsll32 a2, a2, 0
L0022E4C0:
    dsll32 v1, a1, 0
    dsra32 a2, a2, 0
    dsra32 v1, v1, 0
    addiu a2, a2, -0x4
    xor v1, v1, a2
    sltiu v1, v1, 0x1
    xori v1, v1, 0x1
    beql v1, zero, L0022E50C
    dsll32 t0, a1, 0
    lw v1, 0x4(a3)
    lwc1 $f0, 0x0(a2)
    lwc1 $f1, 0x0(v1)
    c.lt.s $f1, $f0
    bc1t L0022E500
    addiu t0, zero, 0x1
    daddu t0, zero, zero
L0022E500:
    bnez t0, L0022E4BC
    nop
    dsll32 t0, a1, 0
L0022E50C:
    dsll32 v1, a2, 0
    dsra32 t0, t0, 0
    dsra32 v1, v1, 0
    bnel t0, v1, L0022E5BC
    dsll32 v1, a1, 0
    b L0022E67C
    sw t0, 0x0(a0)
L0022E528:
    beqz t0, L0022E5B8
    nop
    dsll32 a2, a2, 0
    dsll32 v1, a1, 0
    dsra32 a2, a2, 0
    dsra32 v1, v1, 0
    addiu a2, a2, 0x4
    addiu a1, v1, 0x4
    dsll32 t2, a2, 0
    addiu t0, zero, 0x1
    b L0022E560
    dsra32 t2, t2, 0
L0022E558:
    dsra32 v1, v1, 0
    addiu a1, v1, 0x4
L0022E560:
    dsll32 v1, a1, 0
    dsra32 v1, v1, 0
    beql v1, t2, L0022E59C
    dsll32 v1, a2, 0
    lwc1 $f0, 0x0(v1)
    lw v1, 0x4(a3)
    lwc1 $f1, 0x0(v1)
    c.lt.s $f1, $f0
    bc1t L0022E58C
    daddu t1, t0, zero
    daddu t1, zero, zero
L0022E58C:
    xori v1, t1, 0x1
    bnel v1, zero, L0022E558
    dsll32 v1, a1, 0
    dsll32 v1, a2, 0
L0022E59C:
    dsll32 a2, a1, 0
    dsra32 v1, v1, 0
    dsra32 a2, a2, 0
    bnel a2, v1, L0022E5B8
    addiu a2, v1, -0x4
    b L0022E67C
    sw a2, 0x0(a0)
L0022E5B8:
    dsll32 v1, a1, 0
L0022E5BC:
    dsll32 t2, a2, 0
    dsra32 v1, v1, 0
    dsra32 t2, t2, 0
    lwc1 $f1, 0x0(v1)
    addiu t1, v1, 0x4
    lwc1 $f0, 0x0(t2)
    addiu t0, zero, 0x1
    swc1 $f0, 0x0(v1)
    b L0022E5EC
    swc1 $f1, 0x0(t2)
L0022E5E4:
    dsra32 v1, v1, 0
    addiu t1, v1, 0x4
L0022E5EC:
    lw a1, 0x4(a3)
    dsll32 v1, t1, 0
    dsra32 v1, v1, 0
    lwc1 $f0, 0x0(v1)
    lwc1 $f1, 0x0(a1)
    c.lt.s $f1, $f0
    bc1t L0022E610
    daddu v1, t0, zero
    daddu v1, zero, zero
L0022E610:
    xori v1, v1, 0x1
    bnel v1, zero, L0022E5E4
    dsll32 v1, t1, 0
    dsll32 a1, t2, 0
L0022E620:
    daddu v1, t0, zero
    dsra32 a1, a1, 0
    lwc1 $f0, -0x4(a1)
    c.lt.s $f1, $f0
    bc1t L0022E63C
    addiu t2, a1, -0x4
    daddu v1, zero, zero
L0022E63C:
    bnel v1, zero, L0022E620
    dsll32 a1, t2, 0
    dsll32 a2, t1, 0
    dsll32 a1, t2, 0
    dsra32 a2, a2, 0
    dsra32 a1, a1, 0
    sltu v1, a2, a1
    xori v1, v1, 0x1
    bnel v1, zero, L0022E67C
    sw a2, 0x0(a0)
    lwc1 $f1, 0x0(a2)
    addiu t1, a2, 0x4
    lwc1 $f0, 0x0(a1)
    swc1 $f0, 0x0(a2)
    b L0022E5EC
    swc1 $f1, 0x0(a1)
L0022E67C:
    jr ra
    nop
}
#pragma schedule on

