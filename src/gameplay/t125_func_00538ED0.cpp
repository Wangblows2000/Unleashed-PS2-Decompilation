/* ASM FALLBACK: register allocation of the C version (s0-s7/fp assignment) not reproducible */
#include "common.h"
#pragma schedule off
extern "C" void func_00538B10(void);
extern "C" asm void func_00538ED0(void) {
    addiu sp, sp, -0xE0
    daddu v0, zero, zero
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    daddu s6, t0, zero
    sq s4, 0x40(sp)
    daddu s5, a2, zero
    sq s3, 0x30(sp)
    daddu s4, t1, zero
    sq s2, 0x20(sp)
    daddu s3, t2, zero
    sq s1, 0x10(sp)
    daddu s2, t3, zero
    sq s0, 0x0(sp)
    lw s1, 0x0(a1)
    bne a0, s1, L_00538F40
    sw a1, 0xDC(sp)
    lui v1, 0x5000
    addiu s1, a0, 0x20
    pcpyld v1, zero, v1
    sq v1, 0x0(a0)
    lui v1, 0x7000
    sw s1, 0x4(a0)
    pcpyld v1, zero, v1
    sq v1, 0x10(a0)
L_00538F40:
    addiu v1, zero, 0x1B
    beql s5, v1, L_00538FE4
    addiu v0, zero, 0x20
    addiu v1, zero, 0x2C
    beq s5, v1, L_00538FE0
    nop
    addiu v1, zero, 0x24
    beq s5, v1, L_00538FE0
    nop
    addiu v1, zero, 0x30
    beq s5, v1, L_00538FE0
    nop
    beqz s5, L_00538FE0
    nop
    addiu v1, zero, 0x31
    beq s5, v1, L_00538FE0
    nop
    addiu v1, zero, 0x1
    beq s5, v1, L_00538FE0
    nop
    addiu v1, zero, 0x3A
    beql s5, v1, L_00538FE4
    addiu v0, zero, 0x10
    addiu v1, zero, 0x32
    beq s5, v1, L_00538FD4
    nop
    addiu v1, zero, 0x2
    beq s5, v1, L_00538FD4
    nop
    addiu v1, zero, 0x13
    beql s5, v1, L_00538FE4
    addiu v0, zero, 0x8
    addiu v1, zero, 0x14
    beql s5, v1, L_00538FE4
    addiu v0, zero, 0x4
    b L_00538FE4
    nop
L_00538FD4:
    addiu v0, zero, 0x10
    b L_00538FE4
    nop
L_00538FE0:
    addiu v0, zero, 0x20
L_00538FE4:
    mult a0, s6, s4
    lui at, 0x7
    addiu v1, zero, -0x10
    ori at, at, 0xFFF1
    mult a0, a3, a0
    srl a0, a0, 3
    addiu a0, a0, 0xF
    and fp, a0, v1
    sltu at, fp, at
    bnez at, L_00539058
    addiu s7, zero, 0x1
    sll a0, s5, 1
    lui v1, 0x77
    addu a0, a0, s5
    addiu v1, v1, -0x44F0
    sll a0, a0, 1
    addu v1, v1, a0
    lhu a0, 0x4(v1)
    divu s4, a0
    addiu v1, a0, -0x1
    and v1, s4, v1
    mflo s7
    beql v1, zero, L_0053904C
    mult v1, s6, a0
    addiu s7, s7, 0x1
    mult v1, s6, a0
L_0053904C:
    daddu s4, a0, zero
    mult v1, a3, v1
    srl fp, v1, 3
L_00539058:
    mult a0, s6, s4
    addiu v1, s6, 0x3F
    srl v1, v1, 6
    daddu s0, zero, zero
    sw v1, 0xC0(sp)
    mult v0, v0, a0
    beqz s7, L_00539138
    srl v0, v0, 3
    addiu v1, v0, 0xFF
    addiu v0, zero, -0x100
    and v0, v1, v0
    sq v0, 0xB0(sp)
    addiu v1, fp, 0xF
    addiu v0, zero, -0x10
    and v0, v1, v0
    sq v0, 0xA0(sp)
L_00539098:
    lw v0, 0xE0(sp)
    addiu a0, s1, 0x10
    lw a2, 0xC0(sp)
    daddu a1, s3, zero
    daddu a3, s5, zero
    daddu t0, fp, zero
    addu t3, v0, s0
    daddu t1, s6, zero
    jal func_00538B10
    daddu t2, s4, zero
    lhu a0, 0x10(s1)
    sll v0, v0, 4
    addu a1, v0, s1
    lui a3, 0x5100
    lui v0, 0x1000
    addiu v1, a1, 0x10
    andi a0, a0, 0x7FFF
    sq zero, 0x0(s1)
    addiu a2, a0, 0x2
    addiu s0, s0, 0x1
    or v0, a2, v0
    lui a0, 0x3000
    sw v0, 0x0(s1)
    or a2, a2, a3
    lq v0, 0xB0(sp)
    sw a2, 0xC(s1)
    addiu s1, v1, 0x10
    addu s3, s3, v0
    sltu v1, s0, s7
    lhu v0, 0x0(a1)
    andi v0, v0, 0x7FFF
    sq zero, 0x10(a1)
    or a0, v0, a0
    sw a0, 0x10(a1)
    or v0, v0, a3
    sw s2, 0x14(a1)
    sw v0, 0x1C(a1)
    lq v0, 0xA0(sp)
    bnez v1, L_00539098
    addu s2, s2, v0
L_00539138:
    lui v1, 0x6000
    pcpyld v1, zero, v1
    sq v1, 0x0(s1)
    daddu v0, s3, zero
    lw v1, 0xDC(sp)
    sw s1, 0x0(v1)
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xE0
}
