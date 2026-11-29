/* ASM FALLBACK: 6 C attempts; c.eq.s operand order not reproduced */
#include "common.h"
extern "C" void func_00164070(void);
extern "C" void func_004708C0(void);
extern "C" void func_00475500(void);
extern "C" void func_00475AA0(void);
extern "C" void func_00476100(void);
extern "C" void func_004CC770(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_004716D0(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    lw s0, 0x650(v0)
    bnez s0, L0047176C
    daddu s1, v0, zero
    lw t9, 0x1C(s1)
    lw t9, 0x78(t9)
    jalr ra, t9
    daddu a0, s1, zero
    beqz v0, L004718E4
    nop
    lw t9, 0x1C(s1)
    lwc1 f12, -0x7744(gp)
    daddu a0, s1, zero
    addiu a1, zero, 0x14
    addiu a2, zero, 0x1
    lw t9, 0x70(t9)
    jalr ra, t9
    daddu a3, zero, zero
    addiu v0, zero, 0x1
    jal func_00680488
    sb v0, 0x662(s1)
    bgez v0, L00471750
    andi v1, v0, 0x1
    beqz v1, L00471750
    nop
    addiu v1, v1, -0x2
L00471750:
    beql v1, zero, L0047175C
    addiu a1, zero, 0x7
    addiu a1, zero, 0x6
L0047175C:
    jal func_00476100
    daddu a0, s1, zero
    b L004718E4
    nop
L0047176C:
    addiu v1, zero, 0xA
    bnel s0, v1, L0047178C
    lw v1, 0x654(s1)
    daddu a0, s1, zero
    jal func_004708C0
    daddu a1, zero, zero
    b L004718E4
    nop
L0047178C:
    beql s0, v1, L0047183C
    lbu v1, 0x68(s2)
    sll v0, s0, 1
    lui v1, 0x80
    addu a0, v0, s0
    lw t9, 0x1C(s1)
    lui v0, 0x80
    sll a1, a0, 2
    addiu v1, v1, -0x2D80
    addiu v0, v0, -0x2D78
    addu v0, v0, a1
    addu v1, v1, a1
    lw a1, 0x0(v1)
    lwc1 f12, -0x7744(gp)
    lw a2, 0x0(v0)
    daddu a0, s1, zero
    lw t9, 0x70(t9)
    jalr ra, t9
    daddu a3, zero, zero
    addiu a0, s1, 0x650
    jal func_004CC770
    daddu a1, s0, zero
    addiu v1, zero, 0x1
    beql s0, v1, L004717FC
    lw a0, 0x65C(s1)
    sb v1, 0x68(s2)
    sw zero, 0x5C(s2)
    lw a0, 0x65C(s1)
L004717FC:
    addiu a1, zero, 0x1
    bnel a0, a1, L00471824
    addiu v1, zero, -0x1
    daddu a0, s1, zero
    jal func_00475500
    daddu a2, a1, zero
    lwc1 f0, 0x6C4(s1)
    swc1 f0, 0x60(s2)
    b L004718E4
    swc1 f0, 0x364(s1)
L00471824:
    bne a0, v1, L004718E4
    nop
    lwc1 f0, 0x6C8(s1)
    swc1 f0, 0x60(s2)
    b L004718E4
    swc1 f0, 0x364(s1)
L0047183C:
    beqz v1, L004718E4
    nop
    sll v1, s0, 1
    addu a0, v1, s0
    lui v1, 0x80
    sll a0, a0, 2
    addiu v1, v1, -0x2D7C
    addu v1, v1, a0
    lwc1 f2, 0x60(s2)
    lwc1 f1, 0x5C(s2)
    lwc1 f0, 0x0(v1)
    add.s f1, f1, f2
    c.lt.s f1, f0
    bc1t L004718E4
    swc1 f1, 0x5C(s2)
    lw v0, 0x65C(s1)
    bnel v0, zero, L004718C4
    daddu a0, s1, zero
    lui v1, 0x80
    lui v0, 0x80
    lw t9, 0x1C(s1)
    addiu v1, v1, -0x2D74
    addiu v0, v0, -0x2D6C
    addu v1, v1, a0
    addu v0, v0, a0
    lw a1, 0x0(v1)
    lw a2, 0x0(v0)
    lwc1 f12, -0x7744(gp)
    lw t9, 0x70(t9)
    daddu a0, s1, zero
    jalr ra, t9
    daddu a3, zero, zero
    b L004718DC
    addiu v1, zero, 0x1
L004718C4:
    jal func_004708C0
    daddu a1, zero, zero
    daddu a0, s1, zero
    jal func_00475AA0
    daddu a1, zero, zero
    addiu v1, zero, 0x1
L004718DC:
    sb v1, 0x662(s1)
    sb zero, 0x68(s2)
L004718E4:
    blezl s0, L00471958
    ld ra, 0x30(sp)
    slti at, s0, 0x8
    beqz at, L00471954
    nop
    lwc1 f2, 0x64(s2)
    mtc1 zero, f1
    nop
    c.eq.s f2, f1
    bc1t L00471954
    nop
    lwc1 f0, 0x564(s1)
    sub.s f0, f2, f0
    c.le.s f0, f1
    bc1f L00471954
    swc1 f0, 0x64(s2)
    jal func_00680488
    swc1 f1, 0x64(s2)
    bgez v0, L00471940
    andi v1, v0, 0x1
    beqz v1, L00471940
    nop
    addiu v1, v1, -0x2
L00471940:
    beql v1, zero, L0047194C
    addiu a1, zero, 0x7
    addiu a1, zero, 0x6
L0047194C:
    jal func_00476100
    daddu a0, s1, zero
L00471954:
    ld ra, 0x30(sp)
L00471958:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
