/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00517810(void) {
    addiu sp, sp, -0x20
    lui v1, 0x77
    lwc1 $f2, -0x7460(v1)
    lwc1 $f3, 0x14(a1)
    lwc1 $f4, 0x28(a1)
    lui v1, 0x77
    lwc1 $f1, -0x745C(v1)
    swc1 $f2, 0x10(sp)
    lwc1 $f2, 0x0(a1)
    swc1 $f1, 0x14(sp)
    lui v1, 0x77
    lwc1 $f0, -0x7458(v1)
    add.s $f1, $f2, $f3
    add.s $f1, $f4, $f1
    swc1 $f0, 0x18(sp)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1t L005178CC
    nop
    lui v1, 0x3F80
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f1
    sqrt.s $f2, $f0
    lui v1, 0x3F00
    mtc1 v1, $f1
    nop
    mul.s $f0, $f1, $f2
    div.s $f2, $f1, $f2
    swc1 $f0, 0xC(a0)
    lwc1 $f1, 0x18(a1)
    lwc1 $f0, 0x24(a1)
    sub.s $f0, $f1, $f0
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x0(a0)
    lwc1 $f1, 0x20(a1)
    lwc1 $f0, 0x8(a1)
    sub.s $f0, $f1, $f0
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x4(a0)
    lwc1 $f1, 0x4(a1)
    lwc1 $f0, 0x10(a1)
    sub.s $f0, $f1, $f0
    mul.s $f0, $f2, $f0
    b L00517A0C
    swc1 $f0, 0x8(a0)
L005178CC:
    c.le.s $f3, $f2
    bc1t L005178DC
    daddu a3, zero, zero
    addiu a3, zero, 0x1
L005178DC:
    sll a2, a3, 4
    sll v1, a3, 2
    addu a2, a1, a2
    addu v1, a2, v1
    lwc1 $f0, 0x0(v1)
    c.le.s $f4, $f0
    bc1tl L00517904
    sll v1, a3, 4
    addiu a3, zero, 0x2
    sll v1, a3, 4
L00517904:
    sll t5, a3, 2
    addu t2, a1, v1
    addu t0, t5, sp
    addu v1, t2, t5
    lw a2, 0x10(t0)
    lwc1 $f1, 0x0(v1)
    sll t4, a2, 2
    lui v1, 0x3F80
    mtc1 v1, $f0
    sll v1, a2, 4
    addu a2, a1, v1
    addu v1, t4, sp
    lw a3, 0x10(v1)
    addu v1, a2, t4
    sll t3, a3, 2
    lwc1 $f3, 0x0(v1)
    sll v1, a3, 4
    addu a1, a1, v1
    addu v1, a1, t3
    lwc1 $f2, 0x0(v1)
    add.s $f2, $f3, $f2
    sub.s $f1, $f1, $f2
    add.s $f0, $f0, $f1
    sqrt.s $f4, $f0
    lui v1, 0x3F00
    mtc1 v1, $f1
    nop
    mul.s $f0, $f1, $f4
    swc1 $f0, 0x0(t0)
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f4
    bc1tl L0051799C
    addu v1, a2, t3
    nop
    nop
    div.s $f4, $f1, $f4
    addu v1, a2, t3
L0051799C:
    addu t1, a2, t5
    lwc1 $f1, 0x0(v1)
    addu a2, a1, t5
    addu t0, t2, t4
    addu a3, t4, sp
    addu v1, a1, t4
    lwc1 $f0, 0x0(v1)
    addu a1, t2, t3
    sub.s $f0, $f1, $f0
    addu v1, t3, sp
    mul.s $f0, $f4, $f0
    swc1 $f0, 0xC(a0)
    lwc1 $f3, 0x0(t1)
    lwc1 $f2, 0x0(t0)
    lwc1 $f1, 0x0(a2)
    lwc1 $f0, 0x0(a1)
    add.s $f2, $f3, $f2
    add.s $f0, $f1, $f0
    mul.s $f1, $f4, $f2
    mul.s $f0, $f4, $f0
    swc1 $f1, 0x0(a3)
    swc1 $f0, 0x0(v1)
    lwc1 $f2, 0x0(sp)
    lwc1 $f1, 0x4(sp)
    lwc1 $f0, 0x8(sp)
    swc1 $f2, 0x0(a0)
    swc1 $f1, 0x4(a0)
    swc1 $f0, 0x8(a0)
L00517A0C:
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

