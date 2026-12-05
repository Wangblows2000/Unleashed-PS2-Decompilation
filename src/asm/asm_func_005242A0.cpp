/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_005245F0(void);
extern "C" void func_00536CA0(void);
extern "C" void func_00536CE0(void);
extern "C" void func_00538270(void);
#pragma schedule off
extern "C" asm void func_005242A0(void) {
    addiu sp, sp, -0x60
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v0, -0x42A8(gp)
    lhu s0, 0x6(a0)
    bnez v0, L005242D0
    daddu s1, a0, zero
    b L005245CC
    addiu v0, zero, -0x1
L005242D0:
    lw a0, 0x4(v0)
    bnel a0, zero, L005242E4
    sll v0, s0, 2
    b L005245CC
    addiu v0, zero, -0x1
L005242E4:
    lw v1, -0x4228(gp)
    addu v0, v0, s0
    sll v0, v0, 4
    addu v0, a0, v0
    beqz v1, L0052434C
    sw v0, 0x5C(sp)
    lui v0, 0x8A
    lw v0, -0x369C(v0)
    beq v0, s0, L0052434C
    nop
    addiu a0, sp, 0x5C
    jalr ra, v1
    addiu a1, zero, 0x1
    bgezl v0, L00524328
    addiu v1, zero, 0x2
    b L005245D0
    ld ra, 0x30(sp)
L00524328:
    bne v0, v1, L0052434C
    nop
    lw a1, -0x422C(gp)
    addiu a2, zero, 0x3F
    lw a0, -0x4230(gp)
    daddu a3, zero, zero
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x422C(gp)
L0052434C:
    lui v0, 0x8A
    addiu v1, zero, -0x1
    sw s0, -0x369C(v0)
    addiu a2, zero, 0x3B
    lui v0, 0x8A
    lw a3, 0x5C(sp)
    sw v1, -0x3698(v0)
    addiu v0, zero, 0xFF
    lwu a0, 0x10(s1)
    dsll32 v1, v0, 0
    ld t1, 0x10(a3)
    ori v0, zero, 0xFFFF
    ld t0, 0x18(a3)
    or v0, v0, v1
    lw a1, -0x422C(gp)
    dsll v1, a0, 16
    sd t1, 0x50(sp)
    or v1, v1, a0
    sd t0, 0x48(sp)
    addiu a0, a1, 0x1
    sw a0, -0x422C(gp)
    lw a0, -0x4230(gp)
    jal func_00538270
    and a3, v1, v0
    daddu a0, zero, zero
    jal func_005245F0
    daddu a1, s1, zero
    lw v0, 0x0(s1)
    andi v0, v0, 0x10
    beql v0, zero, L005243E8
    lw v1, 0x0(s1)
    andi v0, zero, 0x1
    lbu a0, 0x4C(sp)
    sll v1, v0, 2
    addiu v0, zero, -0x5
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x4C(sp)
    lw v1, 0x0(s1)
L005243E8:
    andi v0, v1, 0x1
    bnel v0, zero, L0052443C
    lbu v1, 0x50(sp)
    andi v1, v1, 0xF
    addiu v0, zero, 0x4
    beq v1, v0, L00524418
    addiu a0, zero, 0x3
    addiu v0, zero, 0x2
    beql v1, v0, L0052441C
    addiu a0, zero, 0x1
    b L00524420
    andi v0, a0, 0x3
L00524418:
    addiu a0, zero, 0x2
L0052441C:
    andi v0, a0, 0x3
L00524420:
    lbu a0, 0x4C(sp)
    sll v1, v0, 3
    addiu v0, zero, -0x19
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x4C(sp)
    lbu v1, 0x50(sp)
L0052443C:
    dsll32 v0, v1, 27
    dsrl32 v0, v0, 29
    beql v0, zero, L005244C0
    lw a1, -0x422C(gp)
    lw v0, 0x5C(sp)
    lw v0, 0x4C(v0)
    andi v0, v0, 0x1000
    bnez v0, L005244BC
    nop
    lhu a0, 0x14(s1)
    addiu v0, zero, -0x2
    lbu a1, 0x52(sp)
    and a2, v1, v0
    addiu v1, zero, -0x19
    lw a3, 0x0(s1)
    andi a0, a0, 0x3
    lh v0, 0x16(s1)
    and v1, a1, v1
    sll a0, a0, 3
    or v1, v1, a0
    andi a3, a3, 0x40
    sb v1, 0x52(sp)
    srl a3, a3, 6
    andi v1, v0, 0xFFF
    lhu a0, 0x54(sp)
    addiu v0, zero, -0x1000
    andi a1, a3, 0x1
    or a1, a2, a1
    and v0, a0, v0
    sb a1, 0x50(sp)
    or v0, v0, v1
    sh v0, 0x54(sp)
L005244BC:
    lw a1, -0x422C(gp)
L005244C0:
    addiu a2, zero, 0x14
    lw a0, -0x4230(gp)
    ld a3, 0x50(sp)
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x422C(gp)
    lw a1, -0x422C(gp)
    addiu a2, zero, 0x6
    lw a0, -0x4230(gp)
    ld a3, 0x48(sp)
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x422C(gp)
    lw v1, 0x0(s1)
    lui v0, 0x2000
    and v0, v1, v0
    beql v0, zero, L00524514
    lwc1 $f20, 0x8(s1)
    mtc1 zero, $f20
    b L00524518
    mov.s $f21, $f20
L00524514:
    lwc1 $f21, 0xC(s1)
L00524518:
    lui v0, 0x8A
    lw v0, -0x36C8(v0)
    andi v0, v0, 0x18
    bnez v0, L005245A4
    sw zero, -0x424C(gp)
    lui v0, 0x8A
    lwc1 $f0, -0x368C(v0)
    c.eq.s $f20, $f0
    bc1fl L00524558
    lui v0, 0x3F80
    lui v0, 0x8A
    lwc1 $f0, -0x3688(v0)
    c.eq.s $f21, $f0
    bc1tl L00524588
    lw v1, 0x0(s1)
    lui v0, 0x3F80
L00524558:
    mtc1 v0, $f14
    mov.s $f12, $f20
    mov.s $f13, $f21
    jal func_00536CA0
    mov.s $f15, $f14
    jal func_00536CE0
    nop
    lui v1, 0x8A
    lui v0, 0x8A
    swc1 $f20, -0x368C(v1)
    swc1 $f21, -0x3688(v0)
    lw v1, 0x0(s1)
L00524588:
    lui v0, 0x2000
    and v0, v1, v0
    bnel v0, zero, L005245CC
    addiu v0, zero, 0x1
    addiu v0, zero, 0x1
    b L005245C8
    sw v0, -0x424C(gp)
L005245A4:
    lui v0, 0x3F00
    lui v1, 0x77
    mtc1 v0, $f1
    nop
    add.s $f0, $f1, $f20
    lui v0, 0x77
    swc1 $f0, -0x4AA0(v1)
    add.s $f0, $f1, $f21
    swc1 $f0, -0x4A9C(v0)
L005245C8:
    addiu v0, zero, 0x1
L005245CC:
    ld ra, 0x30(sp)
L005245D0:
    lwc1 $f21, 0x4(sp)
    lq s1, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

