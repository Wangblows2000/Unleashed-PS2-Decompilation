/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
#pragma schedule off
extern "C" asm void func_002D3ED0(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, t3, zero
    sq s6, 0x60(sp)
    daddu s7, t2, zero
    sq s5, 0x50(sp)
    daddu s6, t1, zero
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    sq s0, 0x0(sp)
    daddu s1, t0, zero
    sw a0, 0xB8(sp)
    daddu s0, zero, zero
    addu a0, s6, fp
    ld v1, 0x30(a2)
    dsll32 a0, a0, 0
    dsra32 a0, a0, 0
    slt at, a0, v1
    beqz at, L002D3F44
    sw a2, 0xB4(sp)
    dsubu v1, v1, a0
    dsll32 s0, v1, 0
    dsra32 s0, s0, 0
L002D3F44:
    lw v1, 0xB4(sp)
    lhu a0, 0x38(v1)
    andi a0, a0, 0xB0
    addiu v1, zero, 0x20
    andi s4, a0, 0xFFFF
    beql s4, v1, L002D3FE8
    daddu s5, zero, zero
    addiu v1, zero, 0x10
    beq s4, v1, L002D3FE4
    nop
    blez s0, L002D3FE4
    daddu s5, zero, zero
    andi v1, s2, 0xFF
    b L002D3FD8
    sw v1, 0xA0(sp)
L002D3F80:
    dsra32 a0, a0, 0
    beql a0, zero, L002D3FD8
    addiu s5, s5, 0x1
    lw a1, 0x14(a0)
    lw v1, 0x18(a0)
    sltu at, a1, v1
    beql at, zero, L002D3FB4
    lw t9, 0x0(a0)
    addiu v1, a1, 0x1
    sw v1, 0x14(a0)
    sb s2, 0x0(a1)
    b L002D3FC4
    lbu a0, 0x0(a1)
L002D3FB4:
    lw t9, 0x34(t9)
    jalr ra, t9
    lw a1, 0xA0(sp)
    daddu a0, v0, zero
L002D3FC4:
    addiu v1, zero, -0x1
    bne a0, v1, L002D3FD4
    nop
    daddu s3, zero, zero
L002D3FD4:
    addiu s5, s5, 0x1
L002D3FD8:
    slt v1, s5, s0
    bnel v1, zero, L002D3F80
    dsll32 a0, s3, 0
L002D3FE4:
    daddu s5, zero, zero
L002D3FE8:
    blezl s6, L002D4064
    addiu v1, zero, 0x10
    b L002D4058
    slt v1, s5, s6
L002D3FF8:
    dsll32 a0, s3, 0
    dsra32 a0, a0, 0
    beqz a0, L002D4050
    addiu s1, s1, 0x1
    lw a1, 0x14(a0)
    lw v1, 0x18(a0)
    sltu at, a1, v1
    beql at, zero, L002D4030
    lw t9, 0x0(a0)
    addiu v1, a1, 0x1
    sw v1, 0x14(a0)
    sb a2, 0x0(a1)
    b L002D4040
    lbu a0, 0x0(a1)
L002D4030:
    lw t9, 0x34(t9)
    jalr ra, t9
    andi a1, a2, 0xFF
    daddu a0, v0, zero
L002D4040:
    addiu v1, zero, -0x1
    bnel a0, v1, L002D4054
    addiu s5, s5, 0x1
    daddu s3, zero, zero
L002D4050:
    addiu s5, s5, 0x1
L002D4054:
    slt v1, s5, s6
L002D4058:
    bnel v1, zero, L002D3FF8
    lb a2, 0x0(s1)
    addiu v1, zero, 0x10
L002D4064:
    bnel s4, v1, L002D40E4
    daddu s1, zero, zero
    blez s0, L002D40E0
    daddu s1, zero, zero
    b L002D40D4
    andi s5, s2, 0xFF
L002D407C:
    dsra32 a0, a0, 0
    beql a0, zero, L002D40D4
    addiu s1, s1, 0x1
    lw a1, 0x14(a0)
    lw v1, 0x18(a0)
    sltu at, a1, v1
    beql at, zero, L002D40B0
    lw t9, 0x0(a0)
    addiu v1, a1, 0x1
    sw v1, 0x14(a0)
    sb s2, 0x0(a1)
    b L002D40C0
    lbu a0, 0x0(a1)
L002D40B0:
    lw t9, 0x34(t9)
    jalr ra, t9
    daddu a1, s5, zero
    daddu a0, v0, zero
L002D40C0:
    addiu v1, zero, -0x1
    bne a0, v1, L002D40D0
    nop
    daddu s3, zero, zero
L002D40D0:
    addiu s1, s1, 0x1
L002D40D4:
    slt v1, s1, s0
    bnel v1, zero, L002D407C
    dsll32 a0, s3, 0
L002D40E0:
    daddu s1, zero, zero
L002D40E4:
    blezl fp, L002D4160
    addiu v1, zero, 0x20
    b L002D4154
    slt v1, s1, fp
L002D40F4:
    dsll32 a0, s3, 0
    dsra32 a0, a0, 0
    beqz a0, L002D414C
    addiu s7, s7, 0x1
    lw a1, 0x14(a0)
    lw v1, 0x18(a0)
    sltu at, a1, v1
    beql at, zero, L002D412C
    lw t9, 0x0(a0)
    addiu v1, a1, 0x1
    sw v1, 0x14(a0)
    sb a2, 0x0(a1)
    b L002D413C
    lbu a0, 0x0(a1)
L002D412C:
    lw t9, 0x34(t9)
    jalr ra, t9
    andi a1, a2, 0xFF
    daddu a0, v0, zero
L002D413C:
    addiu v1, zero, -0x1
    bnel a0, v1, L002D4150
    addiu s1, s1, 0x1
    daddu s3, zero, zero
L002D414C:
    addiu s1, s1, 0x1
L002D4150:
    slt v1, s1, fp
L002D4154:
    bnel v1, zero, L002D40F4
    lb a2, 0x0(s7)
    addiu v1, zero, 0x20
L002D4160:
    bnel s4, v1, L002D41E0
    lw v1, 0xB4(sp)
    blez s0, L002D41DC
    daddu s4, zero, zero
    b L002D41D0
    andi s1, s2, 0xFF
L002D4178:
    dsra32 a0, a0, 0
    beql a0, zero, L002D41D0
    addiu s4, s4, 0x1
    lw a1, 0x14(a0)
    lw v1, 0x18(a0)
    sltu at, a1, v1
    beql at, zero, L002D41AC
    lw t9, 0x0(a0)
    addiu v1, a1, 0x1
    sw v1, 0x14(a0)
    sb s2, 0x0(a1)
    b L002D41BC
    lbu a0, 0x0(a1)
L002D41AC:
    lw t9, 0x34(t9)
    jalr ra, t9
    daddu a1, s1, zero
    daddu a0, v0, zero
L002D41BC:
    addiu v1, zero, -0x1
    bne a0, v1, L002D41CC
    nop
    daddu s3, zero, zero
L002D41CC:
    addiu s4, s4, 0x1
L002D41D0:
    slt v1, s4, s0
    bnel v1, zero, L002D4178
    dsll32 a0, s3, 0
L002D41DC:
    lw v1, 0xB4(sp)
L002D41E0:
    dsll32 a0, s3, 0
    dsra32 a0, a0, 0
    sd zero, 0x30(v1)
    lw v1, 0xB8(sp)
    sw a0, 0x0(v1)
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
    addiu sp, sp, 0xC0
}
#pragma schedule on

