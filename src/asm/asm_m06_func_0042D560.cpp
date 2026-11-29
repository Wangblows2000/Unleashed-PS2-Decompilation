/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0010CF30(void);
extern "C" void func_00364F90(void);
extern "C" void func_0036B960(void);
extern "C" void func_0036B9C0(void);
extern "C" void func_0036CAC0(void);
extern "C" void func_0042DAD0(void);
extern "C" void func_0042DB00(void);
#pragma schedule off
extern "C" asm void func_0042D560(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    dsll32 s0, s1, 16
    dsra32 s0, s0, 16
    bltz s0, L0042D6EC
    daddu s2, a0, zero
    slti at, s0, 0x70
    beql at, zero, L0042D6F0
    ld ra, 0x30(sp)
    addiu v1, zero, 0x10
    bne s0, v1, L0042D5B4
    nop
    lui v1, 0x88
    addiu a0, zero, 0x35
    lw v1, -0x850(v1)
    bne v1, a0, L0042D6EC
    nop
L0042D5B4:
    lui v1, 0x76
    sll a0, s0, 3
    addiu v1, v1, 0x48B4
    addu a0, v1, a0
    lw a0, 0x0(a0)
    addiu v1, zero, 0x3
    beql a0, v1, L0042D664
    addiu v0, zero, 0x6E
    addiu v1, zero, 0x2
    beq a0, v1, L0042D628
    nop
    addiu v1, zero, 0x1
    beql a0, v1, L0042D600
    daddu a0, s2, zero
    beql a0, zero, L0042D6B0
    sh s1, 0x4(s2)
    b L0042D6AC
    nop
    daddu a0, s2, zero
L0042D600:
    jal func_0042DAD0
    daddu a1, s1, zero
    bnez v0, L0042D6EC
    nop
    daddu a0, s2, zero
    daddu a1, s1, zero
    jal func_0042DB00
    addiu a2, zero, 0x1
    b L0042D6AC
    nop
L0042D628:
    lui v0, 0x88
    jal func_0010CF30
    lhu a0, -0x7C8(v0)
    jal func_00364F90
    andi s0, v0, 0xFFFF
    daddu a1, s0, zero
    jal func_0036CAC0
    daddu a0, v0, zero
    xori v1, v0, 0x2
    sltiu v1, v1, 0x1
    bnez v1, L0042D6EC
    nop
    b L0042D6AC
    sh s1, 0x4(s2)
    addiu v0, zero, 0x6E
L0042D664:
    bne s0, v0, L0042D688
    nop
    jal func_00364F90
    nop
    jal func_0036B9C0
    daddu a0, v0, zero
    andi v1, v0, 0xFF
    beqz v1, L0042D6EC
    nop
L0042D688:
    jal func_00364F90
    nop
    daddu a1, s0, zero
    jal func_0036B960
    daddu a0, v0, zero
    andi v1, v0, 0xFF
    bnez v1, L0042D6EC
    nop
    sh s1, 0x4(s2)
L0042D6AC:
    sh s1, 0x4(s2)
L0042D6B0:
    lw v1, 0x8(s2)
    beqz v1, L0042D6EC
    nop
    lw a0, 0x0(s2)
    beql a0, zero, L0042D6DC
    sb zero, 0x6(s2)
    lhu v1, 0x4(a0)
    ori v1, v1, 0x1
    sh v1, 0x4(a0)
    sw zero, 0x0(s2)
    sb zero, 0x6(s2)
L0042D6DC:
    addiu v1, zero, 0x65
    sw zero, 0x8(s2)
    sw v1, 0x8(s2)
    sw zero, 0xC(s2)
L0042D6EC:
    ld ra, 0x30(sp)
L0042D6F0:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

