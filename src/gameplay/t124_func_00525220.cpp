/* ASM FALLBACK: 6 C attempts reach 60/169; bitfield select branch layout and reload of x->f0 not reproduced */
#include "common.h"
extern "C" void func_00536CA0(void);
extern "C" void func_00536CE0(void);
extern "C" void func_00538270(void);
#pragma schedule off
extern "C" asm void func_00525220(void) {
    addiu sp, sp, -0x60
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    lw v0, -0x41E8(gp)
    bnez v0, L0052524C
    lhu a0, 0x6(a0)
    b L005254AC
    addiu v0, zero, -0x1
L0052524C:
    lw s1, 0x4(v0)
    bnel s1, zero, L00525260
    sll v0, a0, 2
    b L005254AC
    addiu v0, zero, -0x1
L00525260:
    lw v1, -0x4228(gp)
    addu v0, v0, a0
    sll s0, v0, 4
    addu v0, s1, s0
    beqz v1, L005252CC
    sw v0, 0x5C(sp)
    lw v0, -0x41E0(gp)
    beql v0, zero, L005252D0
    lw v1, 0x5C(sp)
    addiu a0, sp, 0x5C
    jalr ra, v1
    addiu a1, zero, 0x1
    bgezl v0, L005252A0
    addiu v1, zero, 0x2
    b L005254B0
    ld ra, 0x30(sp)
L005252A0:
    bnel v0, v1, L005252CC
    sw zero, -0x41E0(gp)
    lw a1, -0x41EC(gp)
    lui a0, 0x8A
    addiu a0, a0, -0x3480
    addiu a2, zero, 0x3F
    daddu a3, zero, zero
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x41EC(gp)
    sw zero, -0x41E0(gp)
L005252CC:
    lw v1, 0x5C(sp)
L005252D0:
    addiu v0, zero, 0x80
    lui a0, 0x8A
    lw a1, -0x41EC(gp)
    dsll32 a3, v0, 0
    addiu a0, a0, -0x3480
    ld t0, 0x10(v1)
    addiu a2, zero, 0x3B
    addiu v0, a1, 0x1
    ld v1, 0x18(v1)
    sd t0, 0x50(sp)
    sd v1, 0x48(sp)
    jal func_00538270
    sw v0, -0x41EC(gp)
    lw a1, -0x41EC(gp)
    lui a0, 0x8A
    addiu a0, a0, -0x3480
    addiu v0, a1, 0x1
    sw v0, -0x41EC(gp)
    lhu a3, 0x4(s2)
    jal func_00538270
    addiu a2, zero, 0x8
    lhu v1, 0x4(s2)
    lui v0, 0x8A
    sw v1, -0x3694(v0)
    lw v1, 0x0(s2)
    andi v0, v1, 0x1
    bnel v0, zero, L00525388
    lbu v1, 0x50(sp)
    andi v1, v1, 0xF
    addiu v0, zero, 0x4
    beq v1, v0, L00525364
    addiu a0, zero, 0x3
    addiu v0, zero, 0x2
    beql v1, v0, L00525368
    addiu a0, zero, 0x1
    b L0052536C
    andi v0, a0, 0x3
L00525364:
    addiu a0, zero, 0x2
L00525368:
    andi v0, a0, 0x3
L0052536C:
    lbu a0, 0x4C(sp)
    sll v1, v0, 3
    addiu v0, zero, -0x19
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x4C(sp)
    lbu v1, 0x50(sp)
L00525388:
    dsll32 v0, v1, 27
    dsrl32 v0, v0, 29
    beql v0, zero, L0052540C
    lw a1, -0x41EC(gp)
    addu v0, s0, s1
    lw v0, 0x4C(v0)
    andi v0, v0, 0x1000
    bnez v0, L00525408
    nop
    lw a1, 0x0(s2)
    addiu v0, zero, -0x2
    and a2, v1, v0
    lhu a0, 0x14(s2)
    addiu v1, zero, -0x19
    lh v0, 0x16(s2)
    andi a3, a1, 0x40
    lbu a1, 0x52(sp)
    andi a0, a0, 0x3
    srl a3, a3, 6
    sll a0, a0, 3
    andi a3, a3, 0x1
    and v1, a1, v1
    or a2, a2, a3
    or v1, v1, a0
    sb a2, 0x50(sp)
    sb v1, 0x52(sp)
    andi v1, v0, 0xFFF
    lhu a0, 0x54(sp)
    addiu v0, zero, -0x1000
    and v0, a0, v0
    or v0, v0, v1
    sh v0, 0x54(sp)
L00525408:
    lw a1, -0x41EC(gp)
L0052540C:
    lui a0, 0x8A
    ld a3, 0x50(sp)
    addiu a0, a0, -0x3480
    addiu a2, zero, 0x14
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x41EC(gp)
    lw a1, -0x41EC(gp)
    lui a0, 0x8A
    ld a3, 0x48(sp)
    addiu a0, a0, -0x3480
    addiu a2, zero, 0x6
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x41EC(gp)
    lui v0, 0x8A
    lwc1 f0, -0x368C(v0)
    mtc1 zero, f1
    nop
    c.eq.s f1, f0
    bc1fl L0052547C
    lui v0, 0x3F80
    lui v0, 0x8A
    lwc1 f0, -0x3688(v0)
    c.eq.s f1, f0
    bc1tl L005254AC
    addiu v0, zero, 0x1
    lui v0, 0x3F80
L0052547C:
    mtc1 zero, f12
    mtc1 v0, f14
    mov.s f13, f12
    jal func_00536CA0
    mov.s f15, f14
    jal func_00536CE0
    nop
    lui v1, 0x8A
    lui v0, 0x8A
    sw zero, -0x368C(v1)
    sw zero, -0x3688(v0)
    addiu v0, zero, 0x1
L005254AC:
    ld ra, 0x30(sp)
L005254B0:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
