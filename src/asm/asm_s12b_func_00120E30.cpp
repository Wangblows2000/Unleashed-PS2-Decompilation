/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_0010B540(void);
extern "C" void func_001162C0(void);
extern "C" void func_001179D0(void);
extern "C" void func_00118E10(void);
extern "C" void func_00121210(void);
extern "C" void func_00121250(void);
extern "C" void func_00121370(void);
extern "C" void func_00121450(void);
extern "C" void func_001216B0(void);
extern "C" void func_0013EAD0(void);
extern "C" void func_0013EAE0(void);
extern "C" void func_00149E70(void);
extern "C" void SQTable_Construct(void);
extern "C" void func_0014B490(void);
#pragma schedule off
extern "C" asm void SQClass_Construct(void) {
    addiu sp, sp, -0x90
    lui v0, 0x85
    sd ra, 0x50(sp)
    lui v1, 0x85
    sq s4, 0x40(sp)
    addiu v0, v0, -0x4E20
    sq s3, 0x30(sp)
    addiu v1, v1, -0x4F20
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    sw v0, 0x0(a0)
    lui a1, 0x85
    sw zero, 0x4(a0)
    lui v0, 0x100
    addiu a1, a1, -0x4F60
    sw zero, 0x8(a0)
    sw a1, 0x0(a0)
    ori v0, v0, 0x1
    sw v1, 0x0(a0)
    daddu s0, a2, zero
    sw zero, 0x20(a0)
    sw zero, 0x24(a0)
    sw zero, 0x28(a0)
    sw zero, 0x2C(a0)
    sw zero, 0x30(a0)
    sw zero, 0x34(a0)
    sw zero, 0x38(a0)
    sw zero, 0x3C(a0)
    sw zero, 0x40(a0)
    sw v0, 0x44(a0)
    sw zero, 0x48(a0)
    sw s0, 0x1C(a0)
    sw zero, 0x4C(a0)
    sw zero, 0x50(a0)
    sw v0, 0x88(sp)
    sw zero, 0x58(a0)
    lw v0, 0x40(a0)
    sltiu at, v0, 0x12
    beqz at, L00120EF8
    sw zero, 0x8C(sp)
    lw a0, 0x38(s2)
    sll a1, v0, 3
    jal func_0013EAE0
    addiu a2, zero, 0x90
    sw v0, 0x38(s2)
    addiu v0, zero, 0x12
    sw v0, 0x40(s2)
L00120EF8:
    lw v0, 0x3C(s2)
    sltiu at, v0, 0x12
    beql at, zero, L00120FC4
    addiu s3, zero, 0x12
    lw a1, 0x88(sp)
    b L00120F5C
    lui a0, 0x800
L00120F14:
    sll v1, v1, 3
    addu v1, v0, v1
    beql v1, zero, L00120F54
    lw v0, 0x3C(s2)
    lwc1 $f0, 0x8C(sp)
    sw a1, 0x0(v1)
    swc1 $f0, 0x4(v1)
    lw v0, 0x0(v1)
    and v0, v0, a0
    beqz v0, L00120F50
    nop
    lw v1, 0x4(v1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00120F50:
    lw v0, 0x3C(s2)
L00120F54:
    addiu v0, v0, 0x1
    sw v0, 0x3C(s2)
L00120F5C:
    lw v1, 0x3C(s2)
    sltiu v0, v1, 0x12
    bnel v0, zero, L00120F14
    lw v0, 0x38(s2)
    b L00120FE0
    lw v1, 0x88(sp)
L00120F74:
    sll v1, s3, 3
    addu a0, v0, v1
    beql a0, zero, L00120FC4
    addiu s3, s3, 0x1
    lw v1, 0x0(a0)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00120FC0
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00120FC0
    sw v0, 0x4(v1)
    lw a0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00120FC0:
    addiu s3, s3, 0x1
L00120FC4:
    lw v0, 0x3C(s2)
    sltu v0, s3, v0
    bnel v0, zero, L00120F74
    lw v0, 0x38(s2)
    addiu v0, zero, 0x12
    sw v0, 0x3C(s2)
    lw v1, 0x88(sp)
L00120FE0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00121018
    lw v0, 0x1C(s2)
    lw a0, 0x8C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00121014
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00121014:
    lw v0, 0x1C(s2)
L00121018:
    beqz v0, L00121174
    nop
    jal func_001216B0
    addiu a0, sp, 0x70
    lw a1, 0x24(s0)
    addiu a0, s2, 0x20
    jal func_00121450
    addiu a2, sp, 0x70
    addiu a0, sp, 0x70
    jal func_00121370
    addiu a1, zero, -0x1
    b L00121078
    daddu s4, zero, zero
L0012104C:
    sll s3, s4, 4
    addiu a0, zero, 0x10
    jal func_0010B540
    addu a1, v0, s3
    beql v0, zero, L00121078
    addiu s4, s4, 0x1
    daddu a0, v0, zero
    lw v0, 0x20(s0)
    jal func_00121250
    addu a1, v0, s3
    addiu s4, s4, 0x1
L00121078:
    lw v1, 0x24(s0)
    sltu v0, s4, v1
    bnel v0, zero, L0012104C
    lw v0, 0x20(s2)
    sw v1, 0x24(s2)
    jal func_001216B0
    addiu a0, sp, 0x60
    lw a1, 0x30(s0)
    addiu a0, s2, 0x2C
    jal func_00121450
    addiu a2, sp, 0x60
    addiu a0, sp, 0x60
    jal func_00121370
    addiu a1, zero, -0x1
    b L001210E4
    daddu s4, zero, zero
L001210B8:
    sll s3, s4, 4
    addiu a0, zero, 0x10
    jal func_0010B540
    addu a1, v0, s3
    beql v0, zero, L001210E4
    addiu s4, s4, 0x1
    daddu a0, v0, zero
    lw v0, 0x2C(s0)
    jal func_00121250
    addu a1, v0, s3
    addiu s4, s4, 0x1
L001210E4:
    lw v1, 0x30(s0)
    sltu v0, s4, v1
    bnel v0, zero, L001210B8
    lw v0, 0x2C(s2)
    sw v1, 0x30(s2)
    jal func_00118E10
    addiu a0, sp, 0x80
    lw a1, 0x3C(s0)
    addiu a0, s2, 0x38
    jal func_001179D0
    addiu a2, sp, 0x80
    addiu a0, sp, 0x80
    jal func_001162C0
    addiu a1, zero, -0x1
    b L00121150
    daddu s4, zero, zero
L00121124:
    sll s3, s4, 3
    addiu a0, zero, 0x8
    jal func_0010B540
    addu a1, v0, s3
    beql v0, zero, L00121150
    addiu s4, s4, 0x1
    daddu a0, v0, zero
    lw v0, 0x38(s0)
    jal func_00121210
    addu a1, v0, s3
    addiu s4, s4, 0x1
L00121150:
    lw v1, 0x3C(s0)
    sltu v0, s4, v1
    bnel v0, zero, L00121124
    lw v0, 0x38(s2)
    sw v1, 0x3C(s2)
    lw v1, 0x1C(s2)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00121174:
    beql s0, zero, L0012118C
    addiu a0, zero, 0x2C
    jal func_0014B490
    lw a0, 0x18(s0)
    b L001211BC
    sw v0, 0x18(s2)
L0012118C:
    jal func_0013EAD0
    nop
    daddu s0, v0, zero
    beql s0, zero, L001211B4
    sw zero, 0x18(s0)
    daddu a0, s0, zero
    daddu a1, s1, zero
    jal SQTable_Construct
    daddu a2, zero, zero
    sw zero, 0x18(s0)
L001211B4:
    daddu v0, s0, zero
    sw v0, 0x18(s2)
L001211BC:
    addiu a0, s1, 0x3C
    lw v1, 0x4(v0)
    daddu a1, s2, zero
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
    sb zero, 0x54(s2)
    sw zero, 0xC(s2)
    sw zero, 0x10(s2)
    jal func_00149E70
    sw s1, 0x14(s2)
    daddu v0, s2, zero
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on
/* SQClass_Construct was func_00120E30 (address 0x00120E30); evidence: analysis/naming/names.csv */
