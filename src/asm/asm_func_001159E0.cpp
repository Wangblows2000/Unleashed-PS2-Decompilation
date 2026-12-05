/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0010D470(void);
extern "C" void func_0010D4A0(void);
extern "C" void func_0010D4D0(void);
extern "C" void func_001160F0(void);
extern "C" void func_0067ECC8(void);
#pragma schedule off
extern "C" asm void func_001159E0(void) {
    addiu sp, sp, -0xE0
    addiu a2, zero, 0x40
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, a1, zero
    sq s6, 0x60(sp)
    daddu a1, zero, zero
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    addiu a0, sp, 0xA0
    sq s2, 0x20(sp)
    daddu s4, zero, zero
    sq s1, 0x10(sp)
    jal func_0067ECC8
    sq s0, 0x0(sp)
    lw v1, 0x0(s5)
    bnel v1, zero, L00115A6C
    lw s3, 0x8(s5)
    addiu v1, zero, 0x20
    daddu a1, zero, zero
    sw v1, 0x10(s5)
    ori a0, zero, 0xFFFF
    sll v1, a1, 2
L00115A48:
    addu v1, s5, v1
    sh a1, 0x20(v1)
    sh a0, 0x22(v1)
    addiu a1, a1, 0x1
    slti v1, a1, 0x20
    bnel v1, zero, L00115A48
    sll v1, a1, 2
    b L00115D44
    ld ra, 0x90(sp)
L00115A6C:
    addiu s1, zero, -0x1
    lw s2, 0x18(s5)
    addiu s6, zero, 0x1
    daddu s0, s1, zero
    b L00115BB8
    daddu s7, zero, zero
L00115A84:
    addiu v1, zero, 0x1
    lw v0, -0x83C(v0)
    bnel v0, v1, L00115AC0
    daddu a0, s3, zero
    lui a0, 0x88
    jal func_0010D470
    addiu a0, a0, -0x850
    bnez v0, L00115ABC
    nop
    lui v1, 0x88
    lh a0, 0x0(s3)
    lw v1, -0x844(v1)
    bnel a0, v1, L00115BB4
    addiu s7, s7, 0x1
L00115ABC:
    daddu a0, s3, zero
L00115AC0:
    jal func_001160F0
    daddu a1, fp, zero
    bnel v0, zero, L00115B44
    daddu v1, zero, zero
    lw v1, 0xC(s5)
    bnez v1, L00115BB0
    nop
    daddu v1, zero, zero
    b L00115B44
    nop
L00115AE8:
    daddu a3, zero, zero
    b L00115B0C
    addu a2, s3, a0
L00115AF4:
    lh a1, 0x4(a2)
    addu a0, a0, sp
    lh a0, 0xA0(a0)
    beq a1, a0, L00115B18
    nop
    addiu a3, a3, 0x1
L00115B0C:
    slt a0, a3, s4
    bnel a0, zero, L00115AF4
    sll a0, a3, 1
L00115B18:
    bnel a3, s4, L00115B44
    addiu v1, v1, 0x1
    lh a1, 0x4(a2)
    sll a0, a3, 1
    addu a0, a0, sp
    sh a1, 0xA0(a0)
    lw a0, 0x10(s5)
    slti at, a0, 0x20
    beqz at, L00115B54
    addiu s4, s4, 0x1
    addiu v1, v1, 0x1
L00115B44:
    lh a0, 0x2(s3)
    slt a0, v1, a0
    bnel a0, zero, L00115AE8
    sll a0, v1, 1
L00115B54:
    lui v1, 0x88
    lw v1, -0x828(v1)
    beql v1, zero, L00115B8C
    sw s3, 0xC(s5)
    sw s3, 0xC(s5)
    lui v1, 0x88
    lw v1, -0x834(v1)
    lh a0, 0x5C(s3)
    bnel a0, v1, L00115B84
    lh s1, 0x0(s3)
    b L00115BB0
    daddu s6, zero, zero
L00115B84:
    b L00115BB0
    daddu s0, a0, zero
L00115B8C:
    lh s2, 0x0(s3)
    lh v1, 0x18(s5)
    bnel v1, s2, L00115BA4
    slt at, s1, s2
    daddu s6, zero, zero
    slt at, s1, s2
L00115BA4:
    beqz at, L00115BB0
    nop
    daddu s1, s2, zero
L00115BB0:
    addiu s7, s7, 0x1
L00115BB4:
    addiu s3, s3, 0xA0
L00115BB8:
    lw v1, 0x4(s5)
    lw v1, 0x8(v1)
    slt v1, s7, v1
    bnel v1, zero, L00115A84
    lui v0, 0x88
    lui v1, 0x88
    lw v1, -0x828(v1)
    beqz v1, L00115C98
    nop
    beqz s6, L00115CC8
    nop
    bltz s0, L00115CC8
    nop
    lui v0, 0x88
    lw v0, -0x834(v0)
    slt at, v0, s0
    beql at, zero, L00115C04
    addiu s2, s0, -0x1
    addiu s2, s0, 0x1
L00115C04:
    bltz s1, L00115C2C
    nop
    lui a0, 0x88
    sw s1, 0x18(s5)
    addiu a0, a0, -0x850
    daddu a1, s1, zero
    jal func_0010D4A0
    sw s1, 0x1C(s5)
    lui v0, 0x88
    sw s1, -0x840(v0)
L00115C2C:
    lui a0, 0x88
    daddu a1, s0, zero
    jal func_0010D4D0
    addiu a0, a0, -0x850
    lui v1, 0x88
    sw s0, -0x830(v1)
    lw v1, 0x4(s5)
    lw a1, 0x8(s5)
    lw a0, 0x8(v1)
    b L00115C84
    daddu a2, zero, zero
L00115C58:
    bnel v1, s2, L00115C80
    addiu a2, a2, 0x1
    lh a0, 0x0(a1)
    beq a0, s1, L00115C74
    nop
    lui v1, 0x88
    sw a0, -0x840(v1)
L00115C74:
    lui v1, 0x88
    b L00115CC8
    sw s2, -0x830(v1)
L00115C80:
    addiu a1, a1, 0xA0
L00115C84:
    slt v1, a2, a0
    bnel v1, zero, L00115C58
    lh v1, 0x5C(a1)
    b L00115CC8
    nop
L00115C98:
    beqz s6, L00115CBC
    nop
    lw v1, 0x18(s5)
    slt at, v1, s2
    beqz at, L00115CBC
    nop
    sw s2, 0x18(s5)
    lui v1, 0x88
    sw s2, -0x840(v1)
L00115CBC:
    bltz s1, L00115CC8
    nop
    sw s1, 0x1C(s5)
L00115CC8:
    blezl s4, L00115D1C
    daddu a1, zero, zero
    slti at, s4, 0x21
    bnez at, L00115CE4
    sw s4, 0x10(s5)
    addiu v1, zero, 0x20
    sw v1, 0x10(s5)
L00115CE4:
    daddu a3, zero, zero
    ori a0, zero, 0xFFFF
L00115CEC:
    sll a1, a3, 2
    sll v1, a3, 1
    addu a2, s5, a1
    addu v1, v1, sp
    lh a1, 0xA0(v1)
    addiu a3, a3, 0x1
    sh a1, 0x20(a2)
    slti v1, a3, 0x20
    bnez v1, L00115CEC
    sh a0, 0x22(a2)
    b L00115D40
    nop
L00115D1C:
    b L00115D30
    ori a0, zero, 0xFFFF
L00115D24:
    addu v1, s5, v1
    addiu a1, a1, 0x1
    sh a0, 0x22(v1)
L00115D30:
    lw v1, 0x10(s5)
    slt v1, a1, v1
    bnel v1, zero, L00115D24
    sll v1, a1, 2
L00115D40:
    ld ra, 0x90(sp)
L00115D44:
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
#pragma schedule on

