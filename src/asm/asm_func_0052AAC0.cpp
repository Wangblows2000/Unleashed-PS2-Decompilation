/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0052AE70(void);
extern "C" void func_00536CA0(void);
extern "C" void func_00536CE0(void);
extern "C" void func_00538270(void);
#pragma schedule off
extern "C" asm void func_0052AAC0(void) {
    addiu sp, sp, -0x70
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v0, -0x42A8(gp)
    lhu s0, 0x6(a0)
    bnez v0, L0052AAF4
    daddu s2, a0, zero
    b L0052AE50
    addiu v0, zero, -0x1
L0052AAF4:
    lw a0, 0x4(v0)
    bnel a0, zero, L0052AB08
    sll v1, s0, 2
    b L0052AE50
    addiu v0, zero, -0x1
L0052AB08:
    lui v0, 0x8A
    addu v1, v1, s0
    lw v0, -0x36E8(v0)
    sll v1, v1, 4
    addu s1, a0, v1
    beqz v0, L0052AB78
    sw s1, 0x6C(sp)
    lbu v1, 0x8(s1)
    addiu v0, zero, 0xA
    beq v1, v0, L0052AB6C
    nop
    addiu v0, zero, 0x9
    beq v1, v0, L0052AB60
    nop
    addiu v0, zero, 0x8
    beq v1, v0, L0052AB54
    nop
    b L0052AB6C
    nop
L0052AB54:
    lui s1, 0x8A
    b L0052ABE8
    addiu s1, s1, -0x3F20
L0052AB60:
    lui s1, 0x8A
    b L0052ABE8
    addiu s1, s1, -0x3EF0
L0052AB6C:
    lui s1, 0x8A
    b L0052ABE8
    addiu s1, s1, -0x3F20
L0052AB78:
    lw v1, -0x4228(gp)
    beqz v1, L0052ABD4
    nop
    lui v0, 0x8A
    lw v0, -0x369C(v0)
    beq v0, s0, L0052ABD4
    nop
    addiu a0, sp, 0x6C
    jalr ra, v1
    addiu a1, zero, 0x1
    bgezl v0, L0052ABB0
    addiu v1, zero, 0x2
    b L0052AE54
    ld ra, 0x40(sp)
L0052ABB0:
    bne v0, v1, L0052ABD4
    nop
    lw a1, -0x422C(gp)
    addiu a2, zero, 0x3F
    lw a0, -0x4230(gp)
    daddu a3, zero, zero
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x422C(gp)
L0052ABD4:
    lui v0, 0x8A
    addiu v1, zero, -0x1
    sw s0, -0x369C(v0)
    lui v0, 0x8A
    sw v1, -0x3698(v0)
L0052ABE8:
    addiu v0, zero, 0xFF
    ld a1, 0x18(s1)
    dsll32 v1, v0, 0
    lwu a0, 0x10(s2)
    ori v0, zero, 0xFFFF
    ld a2, 0x10(s1)
    or v0, v0, v1
    sd a1, 0x58(sp)
    dsll v1, a0, 16
    lw a1, -0x422C(gp)
    or v1, v1, a0
    sd a2, 0x60(sp)
    and a3, v1, v0
    lw a0, -0x4230(gp)
    addiu v0, a1, 0x1
    addiu a2, zero, 0x3B
    jal func_00538270
    sw v0, -0x422C(gp)
    daddu a0, zero, zero
    jal func_0052AE70
    daddu a1, s2, zero
    lw v0, 0x0(s2)
    andi v0, v0, 0x10
    beql v0, zero, L0052AC6C
    lw v1, 0x0(s2)
    andi v0, zero, 0x1
    lbu a0, 0x5C(sp)
    sll v1, v0, 2
    addiu v0, zero, -0x5
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x5C(sp)
    lw v1, 0x0(s2)
L0052AC6C:
    andi v0, v1, 0x1
    bnel v0, zero, L0052ACC0
    lbu v1, 0x60(sp)
    andi v1, v1, 0xF
    addiu v0, zero, 0x4
    beq v1, v0, L0052AC9C
    addiu a0, zero, 0x3
    addiu v0, zero, 0x2
    beql v1, v0, L0052ACA0
    addiu a0, zero, 0x1
    b L0052ACA4
    andi v0, a0, 0x3
L0052AC9C:
    addiu a0, zero, 0x2
L0052ACA0:
    andi v0, a0, 0x3
L0052ACA4:
    lbu a0, 0x5C(sp)
    sll v1, v0, 3
    addiu v0, zero, -0x19
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x5C(sp)
    lbu v1, 0x60(sp)
L0052ACC0:
    dsll32 v0, v1, 27
    dsrl32 v0, v0, 29
    beql v0, zero, L0052AD44
    lw a1, -0x422C(gp)
    lw v0, 0x6C(sp)
    lw v0, 0x4C(v0)
    andi v0, v0, 0x1000
    bnez v0, L0052AD40
    nop
    lhu a0, 0x14(s2)
    addiu v0, zero, -0x2
    lbu a1, 0x62(sp)
    and a2, v1, v0
    addiu v1, zero, -0x19
    lw a3, 0x0(s2)
    andi a0, a0, 0x3
    lh v0, 0x16(s2)
    and v1, a1, v1
    sll a0, a0, 3
    or v1, v1, a0
    andi a3, a3, 0x40
    sb v1, 0x62(sp)
    srl a3, a3, 6
    andi v1, v0, 0xFFF
    lhu a0, 0x64(sp)
    addiu v0, zero, -0x1000
    andi a1, a3, 0x1
    or a1, a2, a1
    and v0, a0, v0
    sb a1, 0x60(sp)
    or v0, v0, v1
    sh v0, 0x64(sp)
L0052AD40:
    lw a1, -0x422C(gp)
L0052AD44:
    addiu a2, zero, 0x14
    lw a0, -0x4230(gp)
    ld a3, 0x60(sp)
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x422C(gp)
    lw a1, -0x422C(gp)
    addiu a2, zero, 0x6
    lw a0, -0x4230(gp)
    ld a3, 0x58(sp)
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x422C(gp)
    lw v1, 0x0(s2)
    lui v0, 0x2000
    and v0, v1, v0
    beql v0, zero, L0052AD98
    lwc1 $f20, 0x8(s2)
    mtc1 zero, $f20
    b L0052AD9C
    mov.s $f21, $f20
L0052AD98:
    lwc1 $f21, 0xC(s2)
L0052AD9C:
    lui v0, 0x8A
    lw v0, -0x36C8(v0)
    andi v0, v0, 0x18
    bnez v0, L0052AE28
    sw zero, -0x424C(gp)
    lui v0, 0x8A
    lwc1 $f0, -0x368C(v0)
    c.eq.s $f20, $f0
    bc1fl L0052ADDC
    lui v0, 0x3F80
    lui v0, 0x8A
    lwc1 $f0, -0x3688(v0)
    c.eq.s $f21, $f0
    bc1tl L0052AE0C
    lw v1, 0x0(s2)
    lui v0, 0x3F80
L0052ADDC:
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
    lw v1, 0x0(s2)
L0052AE0C:
    lui v0, 0x2000
    and v0, v1, v0
    bnel v0, zero, L0052AE50
    addiu v0, zero, 0x1
    addiu v0, zero, 0x1
    b L0052AE4C
    sw v0, -0x424C(gp)
L0052AE28:
    lui v0, 0x3F00
    lui v1, 0x77
    mtc1 v0, $f1
    nop
    add.s $f0, $f1, $f20
    lui v0, 0x77
    swc1 $f0, -0x4640(v1)
    add.s $f0, $f1, $f21
    swc1 $f0, -0x463C(v0)
L0052AE4C:
    addiu v0, zero, 0x1
L0052AE50:
    ld ra, 0x40(sp)
L0052AE54:
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

