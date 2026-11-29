/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0051E680(void);
extern "C" void func_0052AE70(void);
extern "C" void func_00536CA0(void);
extern "C" void func_00536CE0(void);
extern "C" void func_00538270(void);
#pragma schedule off
extern "C" asm void func_0052A450(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    addiu s6, zero, 0x2
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, zero, zero
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f1, -0x56A0(gp)
    lw v0, -0x42A8(gp)
    lwc1 $f0, -0x569C(gp)
    swc1 $f1, 0xB0(sp)
    bnez v0, L0052A4A4
    swc1 $f0, 0xB4(sp)
    b L0052AA88
    addiu v0, zero, -0x1
L0052A4A4:
    lw s0, 0x4(v0)
    bnel s0, zero, L0052A4B8
    lhu v1, 0x6(a0)
    b L0052AA88
    addiu v0, zero, -0x1
L0052A4B8:
    lhu v0, 0x6(a1)
    sw a0, 0xC8(sp)
    bne v1, v0, L0052A4CC
    sw a1, 0xCC(sp)
    addiu s6, zero, 0x1
L0052A4CC:
    lui v0, 0x8A
    lui t5, 0x8A
    lw t1, -0x4228(gp)
    lui a1, 0x8A
    lui a0, 0x8A
    lw t2, -0x36E8(v0)
    daddu s2, zero, zero
    addiu t7, sp, 0xC8
    addiu t6, sp, 0xB8
    addiu t5, t5, -0x36B0
    addiu t4, sp, 0xB0
    addiu t3, sp, 0xC0
    addiu a3, zero, 0x9
    addiu a2, zero, 0x8
    addiu t0, zero, 0xA
    addiu v1, zero, 0x1
    addiu a1, a1, -0x3F20
    addiu a0, a0, -0x3EF0
L0052A514:
    lw v0, 0x0(t7)
    lhu v0, 0x6(v0)
    sll s3, v0, 2
    addu s3, s3, v0
    sll s3, s3, 4
    addu s3, s0, s3
    beqz t2, L0052A578
    sw s3, 0x0(t6)
    lw v0, 0x0(t6)
    lbu v0, 0x8(v0)
    beq v0, t0, L0052A570
    nop
    beq v0, a3, L0052A568
    nop
    beq v0, a2, L0052A560
    nop
    b L0052A570
    nop
    nop
L0052A560:
    b L0052A5C8
    sw a1, 0x0(t6)
L0052A568:
    b L0052A5C8
    sw a0, 0x0(t6)
L0052A570:
    b L0052A5C8
    sw a1, 0x0(t6)
L0052A578:
    beqz t1, L0052A5A0
    nop
    lw s4, 0x14(t5)
    andi s3, v0, 0xFFFF
    beq s4, s3, L0052A598
    nop
    daddu s1, v1, zero
    nop
L0052A598:
    andi v0, v0, 0xFFFF
    sw v0, 0x0(t4)
L0052A5A0:
    lw v0, 0x0(t7)
    lhu s4, 0x6(v0)
    sll s3, s4, 2
    addu s3, s3, s4
    sll s3, s3, 4
    addu s3, s0, s3
    sw s3, 0x0(t3)
    lhu v0, 0x6(v0)
    sw v0, 0x14(t5)
    nop
L0052A5C8:
    addiu s2, s2, 0x1
    sltiu v0, s2, 0x2
    addiu t7, t7, 0x4
    addiu t6, t6, 0x4
    addiu t5, t5, 0x4
    addiu t4, t4, 0x4
    bnez v0, L0052A514
    addiu t3, t3, 0x4
    lw v0, -0x4228(gp)
    beql v0, zero, L0052A640
    lw a2, 0xCC(sp)
    beqz s1, L0052A63C
    nop
    addiu a0, sp, 0xC0
    jalr ra, v0
    daddu a1, s6, zero
    bgezl v0, L0052A618
    addiu v1, zero, 0x2
    b L0052AA8C
    ld ra, 0x80(sp)
L0052A618:
    bne v0, v1, L0052A63C
    nop
    lw a1, -0x422C(gp)
    addiu a2, zero, 0x3F
    lw a0, -0x4230(gp)
    daddu a3, zero, zero
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x422C(gp)
L0052A63C:
    lw a2, 0xCC(sp)
L0052A640:
    addiu v0, zero, 0xFF
    dsll32 v1, v0, 0
    lw a1, -0x422C(gp)
    ori v0, zero, 0xFFFF
    lw a0, -0x4230(gp)
    lwu a3, 0x10(a2)
    or v0, v0, v1
    addiu v1, a1, 0x1
    sw v1, -0x422C(gp)
    addiu a2, zero, 0x3B
    dsll v1, a3, 16
    or v1, v1, a3
    jal func_00538270
    and a3, v1, v0
    lw v0, 0xB8(sp)
    daddu s1, zero, zero
    lw v1, 0xBC(sp)
    addiu s4, sp, 0xC8
    addiu s3, sp, 0x90
    addiu s2, sp, 0xA0
    ld a1, 0x10(v0)
    ld a0, 0x18(v0)
    sd a1, 0xA0(sp)
    ld v0, 0x10(v1)
    sd a0, 0x90(sp)
    sd v0, 0xA8(sp)
    ld v0, 0x18(v1)
    sd v0, 0x98(sp)
L0052A6B0:
    lw a1, 0x0(s4)
    lhu v1, 0x6(a1)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v0, v0, 4
    addu v0, s0, v0
    lw s5, 0x4C(v0)
    jal func_0052AE70
    daddu a0, s1, zero
    lw v0, 0x0(s4)
    lw v0, 0x0(v0)
    andi v0, v0, 0x10
    beqz v0, L0052A708
    nop
    andi v0, zero, 0x1
    lbu a0, 0x4(s3)
    sll v1, v0, 2
    addiu v0, zero, -0x5
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x4(s3)
    nop
L0052A708:
    lw v0, 0x0(s4)
    lw v1, 0x0(v0)
    andi v0, v1, 0x1
    bnez v0, L0052A770
    nop
    andi v1, v1, 0xF
    addiu v0, zero, 0x4
    beq v1, v0, L0052A748
    addiu a0, zero, 0x3
    addiu v0, zero, 0x2
    beq v1, v0, L0052A740
    nop
    b L0052A750
    nop
L0052A740:
    b L0052A750
    addiu a0, zero, 0x1
L0052A748:
    addiu a0, zero, 0x2
    nop
L0052A750:
    andi v0, a0, 0x3
    lbu a0, 0x4(s3)
    sll v1, v0, 3
    addiu v0, zero, -0x19
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x4(s3)
    nop
L0052A770:
    lbu a0, 0x0(s2)
    dsll32 v0, a0, 27
    dsrl32 v0, v0, 29
    beqz v0, L0052A7F0
    nop
    andi v0, s5, 0x1000
    bnez v0, L0052A7F0
    nop
    lw v1, 0x0(s4)
    addiu v0, zero, -0x2
    and a2, a0, v0
    addiu a0, zero, -0x19
    addiu v0, zero, -0x1000
    lw a3, 0x0(v1)
    lhu a1, 0x14(v1)
    andi a3, a3, 0x40
    srl a3, a3, 6
    andi a1, a1, 0x3
    andi a3, a3, 0x1
    lh v1, 0x16(v1)
    or a2, a2, a3
    sll a1, a1, 3
    sb a2, 0x0(s2)
    lbu a2, 0x2(s2)
    andi v1, v1, 0xFFF
    and a0, a2, a0
    or a0, a0, a1
    sb a0, 0x2(s2)
    lhu a0, 0x4(s2)
    and v0, a0, v0
    or v0, v0, v1
    sh v0, 0x4(s2)
L0052A7F0:
    addiu v0, zero, 0x1
    bne s1, v0, L0052A8A0
    nop
    andi v0, s5, 0x2000
    bnez v0, L0052A8A0
    nop
    lbu v0, 0x6(s3)
    dsll32 v0, v0, 25
    dsrl32 v0, v0, 28
    bnez v0, L0052A850
    nop
    lhu v0, 0x2(s3)
    dsll32 v0, v0, 22
    dsrl32 v0, v0, 26
    andi v0, v0, 0x4
    beqz v0, L0052A8A0
    nop
    lbu a0, 0x7(s3)
    addiu v0, zero, -0x20
    daddiu v1, zero, 0xF
    and v0, a0, v0
    or v0, v0, v1
    b L0052A8A0
    sb v0, 0x7(s3)
L0052A850:
    lhu v0, 0x2(s3)
    dsll32 v0, v0, 22
    dsrl32 v0, v0, 26
    andi v0, v0, 0x4
    bnez v0, L0052A888
    nop
    lbu a0, 0x7(s3)
    addiu v0, zero, -0x20
    daddiu v1, zero, 0x10
    and v0, a0, v0
    or v0, v0, v1
    b L0052A8A0
    sb v0, 0x7(s3)
    nop
L0052A888:
    lbu a0, 0x7(s3)
    addiu v0, zero, -0x20
    daddiu v1, zero, 0x1F
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x7(s3)
L0052A8A0:
    lw a1, -0x422C(gp)
    addiu v0, s1, 0x14
    lw a0, -0x4230(gp)
    dsll32 a2, v0, 0
    ld a3, 0x0(s2)
    addiu v0, a1, 0x1
    dsrl32 a2, a2, 0
    jal func_00538270
    sw v0, -0x422C(gp)
    lw a1, -0x422C(gp)
    addiu v0, s1, 0x6
    dsll32 a2, v0, 0
    lw a0, -0x4230(gp)
    ld a3, 0x0(s3)
    dsrl32 a2, a2, 0
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x422C(gp)
    addiu s1, s1, 0x1
    addiu s4, s4, 0x4
    sltiu v0, s1, 0x2
    addiu s3, s3, 0x8
    bnez v0, L0052A6B0
    addiu s2, s2, 0x8
    lw a0, 0xC8(sp)
    lui v0, 0x2000
    lw v1, 0x0(a0)
    and v0, v1, v0
    beql v0, zero, L0052A924
    lwc1 $f20, 0x8(a0)
    mtc1 zero, $f20
    b L0052A928
    mov.s $f21, $f20
L0052A924:
    lwc1 $f21, 0xC(a0)
L0052A928:
    lui v0, 0x8A
    lw v0, -0x36C8(v0)
    andi v0, v0, 0x18
    bnez v0, L0052A9B8
    sw zero, -0x424C(gp)
    lui v0, 0x8A
    lwc1 $f0, -0x368C(v0)
    c.eq.s $f20, $f0
    bc1fl L0052A968
    lui v0, 0x3F80
    lui v0, 0x8A
    lwc1 $f0, -0x3688(v0)
    c.eq.s $f21, $f0
    bc1tl L0052A998
    lw v1, 0xC8(sp)
    lui v0, 0x3F80
L0052A968:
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
    lw v1, 0xC8(sp)
L0052A998:
    lui v0, 0x2000
    lw v1, 0x0(v1)
    and v0, v1, v0
    bnel v0, zero, L0052A9E0
    addiu v0, zero, 0x2
    addiu v0, zero, 0x1
    b L0052A9DC
    sw v0, -0x424C(gp)
L0052A9B8:
    lui v0, 0x3F00
    lui v1, 0x77
    mtc1 v0, $f1
    nop
    add.s $f0, $f1, $f20
    lui v0, 0x77
    swc1 $f0, -0x4640(v1)
    add.s $f0, $f1, $f21
    swc1 $f0, -0x463C(v0)
L0052A9DC:
    addiu v0, zero, 0x2
L0052A9E0:
    bnel s6, v0, L0052AA88
    addiu v0, zero, 0x1
    lw a0, 0xCC(sp)
    lui v0, 0x2000
    lw v1, 0x0(a0)
    and v0, v1, v0
    beql v0, zero, L0052AA0C
    lwc1 $f0, 0x8(a0)
    mtc1 zero, $f0
    b L0052AA10
    mov.s $f2, $f0
L0052AA0C:
    lwc1 $f2, 0xC(a0)
L0052AA10:
    lui v0, 0x8A
    addiu v1, zero, 0x5
    lw v0, -0x36C8(v0)
    andi a0, v0, 0x7
    beq a0, v1, L0052AA3C
    nop
    addiu v0, zero, 0x1
    beq a0, v0, L0052AA3C
    nop
    b L0052AA64
    lui v0, 0x3F00
L0052AA3C:
    lui v1, 0x77
    lui v0, 0x77
    lui a0, 0x77
    addiu a1, zero, 0x3
    swc1 $f0, -0x4600(v1)
    addiu a0, a0, -0x4630
    jal func_0051E680
    swc1 $f2, -0x45FC(v0)
    b L0052AA84
    nop
L0052AA64:
    lui v1, 0x77
    mtc1 v0, $f1
    nop
    add.s $f0, $f1, $f0
    lui v0, 0x77
    swc1 $f0, -0x4640(v1)
    add.s $f0, $f1, $f2
    swc1 $f0, -0x463C(v0)
L0052AA84:
    addiu v0, zero, 0x1
L0052AA88:
    ld ra, 0x80(sp)
L0052AA8C:
    lwc1 $f21, 0x4(sp)
    lq s6, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

