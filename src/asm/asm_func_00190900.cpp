/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_002C1A00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5C30(void);
extern "C" void func_00539F80(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_00190900(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    lw v1, -0x4D0C(gp)
    bnez v1, L0019096C
    daddu s0, a0, zero
    lb v1, -0x5344(gp)
    bnez v1, L00190960
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x130
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00190960:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
L0019096C:
    lw a0, -0x4D0C(gp)
    sll a2, s2, 2
    lw v1, 0x6CC(s0)
    sltiu at, s2, 0x36
    lw s1, 0x8(a0)
    beqz at, L00191170
    addu s0, v1, a2
    lui v1, 0x7B
    addiu v1, v1, 0x19B0
    addu v1, a2, v1
    lw v1, 0x0(v1)
    jr v1
    nop
    lui v0, 0x4
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x5
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x6
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x7
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x8
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0xA
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0xB
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0xC
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0xD
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x10
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x11
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x12
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x13
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x14
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x15
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x36
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x36
    addiu a1, zero, 0x10
    ori a0, v0, 0x5A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x2F
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x32
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x33
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x34
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x13
    daddu a1, zero, zero
    ori a0, v0, 0x8AE
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x31
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x30
    daddu a1, zero, zero
    ori a0, v0, 0x5A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x22
    daddu a1, zero, zero
    ori a0, v0, 0x23A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x2
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    addiu a0, zero, 0x3EA9
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x3
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x4
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x5
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x6
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0xC
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x7
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x8
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x9
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x1
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x2
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0xA
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0xD
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0xE
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0xF
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0xB
    daddu a1, zero, zero
    ori a0, v0, 0x3EA9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v1, 0x88
    lw a0, -0x850(v1)
    slti v1, a0, 0x18
    bnel v1, zero, L00190F20
    slti v1, a0, 0x24
    slti at, a0, 0x1E
    beqz at, L00190F1C
    nop
    lui v0, 0x2
    daddu a1, zero, zero
    ori a0, v0, 0x11A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
L00190F1C:
    slti v1, a0, 0x24
L00190F20:
    bnel v1, zero, L00191174
    ld ra, 0x30(sp)
    slti at, a0, 0x2A
    beqz at, L00191170
    nop
    lui v0, 0x8
    daddu a1, zero, zero
    ori a0, v0, 0x15A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x1F
    daddu a1, zero, zero
    ori a0, v0, 0x3A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v0, 0x6
    daddu a1, zero, zero
    ori a0, v0, 0x2A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    lui v1, 0x88
    lw a1, -0x850(v1)
    slti v1, a1, 0xC
    bnez v1, L00190FC8
    daddu a0, zero, zero
    slti at, a1, 0x12
    beql at, zero, L00190FCC
    slti v1, a1, 0x1E
    lui v1, 0x76
    addiu v1, v1, -0x4F98
    addu v1, v1, a2
    b L00191024
    lw a0, 0x0(v1)
L00190FC8:
    slti v1, a1, 0x1E
L00190FCC:
    bnel v1, zero, L00190FFC
    slti v1, a1, 0x2A
    slti at, a1, 0x24
    beqz at, L00190FF8
    nop
    lui v1, 0x76
    sll a0, s2, 2
    addiu v1, v1, -0x4F84
    addu v1, v1, a0
    b L00191024
    lw a0, 0x0(v1)
L00190FF8:
    slti v1, a1, 0x2A
L00190FFC:
    bnez v1, L00191024
    nop
    slti at, a1, 0x30
    beqz at, L00191024
    nop
    lui v1, 0x76
    sll a0, s2, 2
    addiu v1, v1, -0x4F70
    addu v1, v1, a0
    lw a0, 0x0(v1)
L00191024:
    beqz a0, L00191170
    nop
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00191170
    sw v0, 0x0(s0)
    beqz s1, L00191170
    nop
    jal func_00680488
    nop
    lw a2, -0x7348(gp)
    lui v1, 0x76
    addiu v1, v1, -0x4F00
    daddu a0, s1, zero
    divu v0, a2
    mfhi v0
    sll v0, v0, 2
    addu v0, v1, v0
    lw a2, 0x0(v0)
    jal func_002C1A00
    daddu a1, zero, zero
    b L00191170
    nop
    beqz s1, L00191170
    nop
    jal func_00680488
    nop
    lw a2, -0x7344(gp)
    lui v1, 0x76
    addiu v1, v1, -0x4EF0
    daddu a0, s1, zero
    divu v0, a2
    mfhi v0
    sll v0, v0, 2
    addu v0, v1, v0
    lw a2, 0x0(v0)
    jal func_002C1A00
    daddu a1, zero, zero
    b L00191170
    nop
    beqz s1, L00191170
    nop
    jal func_00680488
    nop
    lw a2, -0x7340(gp)
    addiu v1, gp, -0x7338
    daddu a0, s1, zero
    divu v0, a2
    mfhi v0
    sll v0, v0, 2
    addu v0, v1, v0
    lw a2, 0x0(v0)
    jal func_002C1A00
    daddu a1, zero, zero
    b L00191170
    nop
    beqz s1, L00191170
    nop
    lui v1, 0x88
    addiu a0, zero, 0xA
    lw s0, -0x850(v1)
    bnel s0, a0, L0019113C
    addiu v1, zero, 0x16
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_002C1A00
    daddu a2, zero, zero
    addiu v1, zero, 0x16
L0019113C:
    bnel s0, v1, L00191158
    addiu v1, zero, 0x28
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_002C1A00
    addiu a2, zero, 0x1
    addiu v1, zero, 0x28
L00191158:
    bne s0, v1, L00191170
    nop
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_002C1A00
    addiu a2, zero, 0x2
L00191170:
    ld ra, 0x30(sp)
L00191174:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

