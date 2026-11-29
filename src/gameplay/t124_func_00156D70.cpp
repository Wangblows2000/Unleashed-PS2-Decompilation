/* ASM FALLBACK: 6 C attempts; a0/v1 register choice on a reload not reproduced */
#include "common.h"
extern "C" void func_00135B70(void);
extern "C" void func_00135EF0(void);
extern "C" void func_0014AE90(void);
extern "C" void func_0014B650(void);
extern "C" void func_0014DF20(void);
extern "C" void func_001572A0(void);
extern "C" void func_001576B0(void);
#pragma schedule off
extern "C" asm void func_00156D70(void) {
    addiu sp, sp, -0x60
    lui v1, 0xA00
    sd ra, 0x40(sp)
    ori v0, v1, 0x80
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    lw a0, 0x0(a1)
    beq a0, v0, L00156DC8
    daddu s0, a3, zero
    ori v0, v1, 0x8000
    beql a0, v0, L00156DCC
    lui v0, 0x100
    ori v0, v1, 0x20
    beq a0, v0, L00156DC8
    nop
    b L00156FC8
    nop
L00156DC8:
    lui v0, 0x100
L00156DCC:
    sw zero, 0x54(sp)
    ori v0, v0, 0x1
    sw v0, 0x50(sp)
    lw v0, 0x4(s2)
    lw v0, 0x18(v0)
    beqz v0, L00156E1C
    daddu v1, zero, zero
    daddu a0, s3, zero
    jal func_001576B0
    daddu a1, s2, zero
    daddu a0, s3, zero
    jal func_001576B0
    daddu a1, s1, zero
    lw a1, 0x4(s2)
    daddu a0, s3, zero
    addiu a2, zero, 0xE
    addiu a3, zero, 0x2
    jal func_001572A0
    addiu t0, sp, 0x50
    andi v1, v0, 0xFF
L00156E1C:
    bnel v1, zero, L00156F1C
    lwc1 f1, 0x4(s0)
    lw a0, 0x0(s2)
    lui v0, 0xA00
    ori v0, v0, 0x20
    bne a0, v0, L00156EB4
    nop
    lw a0, 0x4(s2)
    daddu a1, s1, zero
    jal func_0014B650
    addiu a2, sp, 0x50
    beql v0, zero, L00156E64
    daddu a0, s3, zero
    lw a0, 0x4(s2)
    jal func_0014AE90
    daddu a1, s1, zero
    b L00156F18
    nop
L00156E64:
    jal func_00135EF0
    daddu a1, s1, zero
    lw v1, 0x50(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00156FF0
    daddu v0, zero, zero
    lw v1, 0x54(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00156EA8
    sw v0, 0x4(v1)
    lw a0, 0x54(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00156EA8:
    daddu v0, zero, zero
    b L00156FF0
    nop
L00156EB4:
    jal func_0014DF20
    nop
    lui a1, 0x7B
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00135B70
    addiu a1, a1, -0x3970
    lw v1, 0x50(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00156FF0
    daddu v0, zero, zero
    lw v1, 0x54(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00156F0C
    sw v0, 0x4(v1)
    lw a0, 0x54(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00156F0C:
    daddu v0, zero, zero
    b L00156FF0
    nop
L00156F18:
    lwc1 f1, 0x4(s0)
L00156F1C:
    lw a0, 0x0(s0)
    lwc1 f0, 0x54(sp)
    lui v0, 0x800
    swc1 f1, 0x5C(sp)
    swc1 f0, 0x4(s0)
    lw v1, 0x50(sp)
    and v0, v1, v0
    beqz v0, L00156F50
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00156F50:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00156F88
    lw v1, 0x50(sp)
    lw a0, 0x5C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00156F84
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00156F84:
    lw v1, 0x50(sp)
L00156F88:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00156FF0
    addiu v0, zero, 0x1
    lw v1, 0x54(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00156FEC
    sw v0, 0x4(v1)
    lw a0, 0x54(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00156FEC
    nop
L00156FC8:
    jal func_0014DF20
    nop
    lui a1, 0x7B
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00135B70
    addiu a1, a1, -0x3950
    b L00156FF0
    daddu v0, zero, zero
L00156FEC:
    addiu v0, zero, 0x1
L00156FF0:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
