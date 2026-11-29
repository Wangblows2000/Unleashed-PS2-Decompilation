/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00517130(void);
extern "C" void func_005176C0(void);
extern "C" void func_0051BB70(void);
#pragma schedule off
extern "C" asm void func_0051C290(void) {
    addiu sp, sp, -0x90
    daddu a3, a1, zero
    sd ra, 0x20(sp)
    sltiu at, a3, 0x2
    sq s0, 0x10(sp)
    daddu t2, zero, zero
    swc1 $f20, 0x0(sp)
    bnez at, L0051C300
    daddu s0, a2, zero
    addu v1, t2, a3
L0051C2B8:
    srl a2, v1, 1
    sll v1, a2, 2
    addu v1, v1, a2
    sll v1, v1, 2
    addu v1, a0, v1
    lwc1 $f0, 0x0(v1)
    c.lt.s $f12, $f0
    bc1t L0051C2E8
    nop
    b L0051C2F0
    daddu t2, a2, zero
    nop
L0051C2E8:
    daddu a3, a2, zero
    nop
L0051C2F0:
    subu v1, a3, t2
    sltiu at, v1, 0x2
    beql at, zero, L0051C2B8
    addu v1, t2, a3
L0051C300:
    sll v1, t2, 2
    addu a2, v1, t2
    addiu v1, a1, -0x1
    sll a2, a2, 2
    slt v1, t2, v1
    bnez v1, L0051C340
    addu t1, a0, a2
    lwc1 $f0, 0x4(t1)
    swc1 $f0, 0x0(s0)
    lwc1 $f0, 0x8(t1)
    swc1 $f0, 0x4(s0)
    lwc1 $f0, 0xC(t1)
    swc1 $f0, 0x8(s0)
    lwc1 $f0, 0x10(t1)
    b L0051C450
    swc1 $f0, 0xC(s0)
L0051C340:
    beqz t2, L0051C364
    addiu t0, t1, 0x14
    addiu v0, a1, -0x2
    slt at, t2, v0
    beql at, zero, L0051C368
    daddu a2, s0, zero
    addiu v1, t1, -0x14
    b L0051C378
    addiu v0, t1, 0x28
L0051C364:
    daddu a2, s0, zero
L0051C368:
    jal func_0051BB70
    nop
    b L0051C454
    ld ra, 0x20(sp)
L0051C378:
    lwc1 $f3, 0x0(t1)
    addiu a0, sp, 0x40
    lwc1 $f1, 0x0(t0)
    addiu a1, sp, 0x80
    lwc1 $f0, 0x4(v1)
    addiu a2, sp, 0x70
    sub.s $f2, $f12, $f3
    addiu a3, sp, 0x60
    swc1 $f0, 0x80(sp)
    sub.s $f0, $f1, $f3
    div.s $f20, $f2, $f0
    lwc1 $f0, 0x8(v1)
    swc1 $f0, 0x84(sp)
    lwc1 $f0, 0xC(v1)
    swc1 $f0, 0x88(sp)
    lwc1 $f0, 0x10(v1)
    swc1 $f0, 0x8C(sp)
    lwc1 $f0, 0x4(t1)
    swc1 $f0, 0x70(sp)
    lwc1 $f0, 0x8(t1)
    swc1 $f0, 0x74(sp)
    lwc1 $f0, 0xC(t1)
    swc1 $f0, 0x78(sp)
    lwc1 $f0, 0x10(t1)
    swc1 $f0, 0x7C(sp)
    lwc1 $f0, 0x4(t0)
    swc1 $f0, 0x60(sp)
    lwc1 $f0, 0x8(t0)
    swc1 $f0, 0x64(sp)
    lwc1 $f0, 0xC(t0)
    swc1 $f0, 0x68(sp)
    lwc1 $f0, 0x10(t0)
    swc1 $f0, 0x6C(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x50(sp)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x54(sp)
    lwc1 $f0, 0xC(v0)
    swc1 $f0, 0x58(sp)
    lwc1 $f0, 0x10(v0)
    jal func_00517130
    swc1 $f0, 0x5C(sp)
    addiu a0, sp, 0x30
    addiu a1, sp, 0x70
    addiu a2, sp, 0x60
    jal func_00517130
    addiu a3, sp, 0x50
    daddu a0, s0, zero
    addiu a1, sp, 0x70
    mov.s $f12, $f20
    addiu a2, sp, 0x40
    addiu a3, sp, 0x30
    jal func_005176C0
    addiu t0, sp, 0x60
L0051C450:
    ld ra, 0x20(sp)
L0051C454:
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

