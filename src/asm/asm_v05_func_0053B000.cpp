/* ASM FALLBACK: C attempts did not reproduce the original (unscheduled delay slots, runtime-library code) */
#include "common.h"
extern "C" void func_00539ED0(void);
extern "C" void func_0053A0D0(void);
extern "C" void func_0053A170(void);
extern "C" void func_0053B310(void);
extern "C" void func_0053B640(void);
extern "C" void func_0053B6F0(void);
#pragma schedule off
extern "C" asm void func_0053B000(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    addiu s0, s1, 0x20
    lw a0, 0x8(s1)
L0053B01C:
    sltu v0, zero, a0
    xori v0, v0, 0x1
    bnez v0, L0053B040
    nop
    lbu v1, 0x0(a0)
    andi v0, v1, 0x80
    beqz v0, L0053B090
    nop
    nop
L0053B040:
    daddu a0, s0, zero
    jal func_0053B6F0
    daddu a1, s1, zero
    daddu a0, v0, zero
    jal func_0053B310
    daddu a1, s1, zero
    lw v0, 0x4(s1)
    bnez v0, L0053B070
    nop
    jal func_00539ED0
    nop
    nop
L0053B070:
    daddu a0, s0, zero
    jal func_0053B640
    daddu a1, s1, zero
    lw v0, 0x8(s1)
    bnel v0, zero, L0053B2A8
    lw v0, 0x8(s1)
    b L0053B01C
    lw a0, 0x8(s1)
L0053B090:
    andi v0, v1, 0x1F
    sltiu at, v0, 0x10
    beqz at, L0053B29C
    nop
    lui v1, 0x82
    sll v0, v0, 2
    addiu v1, v1, -0x7FF0
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    addiu a0, a0, 0x1
    jal func_0053A170
    addiu a1, sp, 0xAC
    addiu v0, v0, 0x4
    b L0053B2A4
    sw v0, 0x8(s1)
    addiu a0, a0, 0x1
    jal func_0053A170
    addiu a1, sp, 0xA8
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0xA4
    addiu v0, v0, 0x4
    b L0053B2A4
    sw v0, 0x8(s1)
    addiu a0, a0, 0x1
    jal func_0053A170
    addiu a1, sp, 0xA0
    addiu v0, v0, 0x4
    b L0053B2A4
    sw v0, 0x8(s1)
    addiu a0, a0, 0x1
    jal func_0053A170
    addiu a1, sp, 0x9C
    daddu a0, v0, zero
    jal func_0053A0D0
    addiu a1, sp, 0x98
    daddu a0, v0, zero
    jal func_0053A0D0
    addiu a1, sp, 0x94
    addiu v0, v0, 0x4
    b L0053B2A4
    sw v0, 0x8(s1)
    addiu a0, a0, 0x1
    jal func_0053A170
    addiu a1, sp, 0x90
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0x8C
    addiu v0, v0, 0x4
    b L0053B2A4
    sw v0, 0x8(s1)
    addiu a0, a0, 0x1
    jal func_0053A170
    addiu a1, sp, 0x88
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0x84
    addiu v0, v0, 0x4
    b L0053B2A4
    sw v0, 0x8(s1)
    addiu a0, a0, 0x1
    jal func_0053A170
    addiu a1, sp, 0x80
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0x7C
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0x78
    addiu v0, v0, 0x4
    b L0053B2A4
    sw v0, 0x8(s1)
    addiu a0, a0, 0x1
    jal func_0053A170
    addiu a1, sp, 0x74
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0x70
    daddu a0, v0, zero
    jal func_0053A0D0
    addiu a1, sp, 0x6C
    daddu a0, v0, zero
    jal func_0053A0D0
    addiu a1, sp, 0x68
    addiu v0, v0, 0x4
    b L0053B2A4
    sw v0, 0x8(s1)
    addiu a0, a0, 0x1
    jal func_0053A170
    addiu a1, sp, 0x64
    addiu v0, v0, 0x4
    b L0053B2A4
    sw v0, 0x8(s1)
    addiu a0, a0, 0x1
    jal func_0053A170
    addiu a1, sp, 0x60
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0x5C
    addiu v0, v0, 0x4
    b L0053B2A4
    sw v0, 0x8(s1)
    addiu a0, a0, 0x5
    jal func_0053A0D0
    addiu a1, sp, 0x54
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0x50
    b L0053B2A4
    sw v0, 0x8(s1)
    addiu a0, a0, 0x1
    jal func_0053A170
    addiu a1, sp, 0x4C
    b L0053B2A4
    sw v0, 0x8(s1)
    addiu a0, a0, 0x1
    jal func_0053A0D0
    addiu a1, sp, 0x48
    daddu a0, v0, zero
    jal func_0053A0D0
    addiu a1, sp, 0x44
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0x40
    lw v1, 0x48(sp)
    sll v1, v1, 2
    addu v0, v0, v1
    b L0053B2A4
    sw v0, 0x8(s1)
L0053B29C:
    jal func_00539ED0
    nop
L0053B2A4:
    lw v0, 0x8(s1)
L0053B2A8:
    addiu v1, zero, 0x1
    lbu v0, 0x0(v0)
    andi v0, v0, 0x1F
    bne v0, v1, L0053B2F0
    nop
    lw v0, 0x8(s1)
L0053B2C0:
    addiu a1, sp, 0x3C
    jal func_0053A170
    addiu a0, v0, 0x1
    lw a0, 0x8(s1)
    addiu v1, zero, 0x1
    lw v0, 0x3C(sp)
    addu v0, a0, v0
    sw v0, 0x8(s1)
    lbu v0, 0x0(v0)
    andi v0, v0, 0x1F
    beql v0, v1, L0053B2C0
    lw v0, 0x8(s1)
L0053B2F0:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

