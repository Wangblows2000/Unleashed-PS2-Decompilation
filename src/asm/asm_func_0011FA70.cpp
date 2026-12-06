/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_0010B540(void);
extern "C" void SQArray_Construct(void);
extern "C" void func_0013EAD0(void);
extern "C" void func_0013EB80(void);
extern "C" void SQTable_Construct(void);
extern "C" void func_0014B7D0(void);
extern "C" void SQVM_Push(void);
extern "C" void func_00157790(void);
#pragma schedule off
extern "C" asm void func_0011FA70(void) {
    addiu sp, sp, -0x120
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a1, 0x34(a0)
    jal func_00157790
    daddu s2, a0, zero
    lwc1 $f1, 0x0(v0)
    lw s1, 0x80(s2)
    lwc1 $f0, 0x4(v0)
    addiu a0, zero, 0x2C
    swc1 $f1, 0x108(sp)
    jal func_0013EAD0
    swc1 $f0, 0x10C(sp)
    daddu s0, v0, zero
    beql s0, zero, L0011FAD8
    lw v1, 0x108(sp)
    daddu a1, s1, zero
    daddu a0, s0, zero
    jal SQTable_Construct
    addiu a2, zero, 0x4
    lw v1, 0x108(sp)
L0011FAD8:
    lui v0, 0x800
    ori v0, v0, 0x100
    bne v1, v0, L00120088
    sw zero, 0x18(s0)
    lw v0, 0x10C(sp)
    addiu a0, zero, 0x24
    lw s5, 0x80(s2)
    lw s3, 0x24(v0)
    lbu v1, 0x21(s3)
    lw v0, 0x3C(s3)
    jal func_0013EAD0
    addu s1, v0, v1
    daddu s4, v0, zero
    addiu a0, zero, 0x24
    jal func_0010B540
    daddu a1, s4, zero
    beql v0, zero, L0011FB34
    lui v0, 0x800
    daddu a0, v0, zero
    daddu a1, s5, zero
    jal SQArray_Construct
    daddu a2, s1, zero
    lui v0, 0x800
L0011FB34:
    sw s4, 0x104(sp)
    ori v1, v0, 0x40
    and v0, v1, v0
    beqz v0, L0011FB54
    sw v1, 0x100(sp)
    lw v0, 0x4(s4)
    addiu v0, v0, 0x1
    sw v0, 0x4(s4)
L0011FB54:
    b L0011FBF4
    daddu s4, zero, zero
L0011FB5C:
    sll a0, s4, 3
    lw v1, 0x104(sp)
    bltz s4, L0011FBF0
    addu a2, v0, a0
    lw v0, 0x1C(v1)
    slt at, s4, v0
    beql at, zero, L0011FBF4
    addiu s4, s4, 0x1
    lw v1, 0x18(v1)
    lwc1 $f0, 0x4(a2)
    lui v0, 0x800
    addu a1, v1, a0
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw v1, 0x0(a2)
    swc1 $f1, 0x118(sp)
    and v0, v1, v0
    beqz v0, L0011FBBC
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0011FBBC:
    lui v0, 0x800
    and v0, a0, v0
    beqz v0, L0011FBF0
    nop
    lw a0, 0x118(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011FBF0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011FBF0:
    addiu s4, s4, 0x1
L0011FBF4:
    lw v0, 0x3C(s3)
    slt v0, s4, v0
    bnel v0, zero, L0011FB5C
    lw v0, 0x40(s3)
    lbu v0, 0x21(s3)
    beql v0, zero, L0011FD18
    lw a0, 0x80(s2)
    lw a0, 0x80(s2)
    lui a1, 0x7B
    addiu a1, a1, -0x4E90
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xF4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0011FC48
    sw a0, 0xF0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0011FC48:
    addiu v1, s1, -0x1
    bltz v1, L0011FCDC
    lw a0, 0x104(sp)
    lw v0, 0x1C(a0)
    slt at, v1, v0
    beql at, zero, L0011FCE0
    lw v1, 0xF0(sp)
    lw a0, 0x18(a0)
    sll a1, v1, 3
    lwc1 $f0, 0xF4(sp)
    lw v1, 0xF0(sp)
    lui v0, 0x800
    addu a1, a0, a1
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    and v0, v1, v0
    swc1 $f0, 0x4(a1)
    swc1 $f1, 0x114(sp)
    beqz v0, L0011FCA8
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0011FCA8:
    lui v0, 0x800
    and v0, a0, v0
    beqz v0, L0011FCDC
    nop
    lw a0, 0x114(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011FCDC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011FCDC:
    lw v1, 0xF0(sp)
L0011FCE0:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0011FD14
    nop
    lw a0, 0xF4(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011FD14
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011FD14:
    lw a0, 0x80(s2)
L0011FD18:
    lui a1, 0x7B
    addiu a1, a1, -0x4E88
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xEC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0011FD4C
    sw a0, 0xE8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0011FD4C:
    lui v0, 0x100
    daddu a0, s0, zero
    ori v0, v0, 0x8
    addiu a1, sp, 0xE8
    sw v0, 0xE0(sp)
    addiu a2, sp, 0xE0
    jal func_0014B7D0
    sw zero, 0xE4(sp)
    lw v1, 0xE0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011FDAC
    lw v1, 0xE8(sp)
    lw v1, 0xE4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011FDA8
    sw v0, 0x4(v1)
    lw a0, 0xE4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011FDA8:
    lw v1, 0xE8(sp)
L0011FDAC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011FDE8
    lw a0, 0x80(s2)
    lw v1, 0xEC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011FDE4
    sw v0, 0x4(v1)
    lw a0, 0xEC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011FDE4:
    lw a0, 0x80(s2)
L0011FDE8:
    lui a1, 0x7B
    addiu a1, a1, -0x4E80
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xDC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0011FE1C
    sw a0, 0xD8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0011FE1C:
    daddu a0, s0, zero
    addiu a1, sp, 0xD8
    jal func_0014B7D0
    addiu a2, s3, 0x14
    lw v1, 0xD8(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011FE6C
    lw a0, 0x80(s2)
    lw v1, 0xDC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011FE68
    sw v0, 0x4(v1)
    lw a0, 0xDC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011FE68:
    lw a0, 0x80(s2)
L0011FE6C:
    lui a1, 0x7B
    addiu a1, a1, -0x51F8
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xD4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0011FEA0
    sw a0, 0xD0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0011FEA0:
    daddu a0, s0, zero
    addiu a1, sp, 0xD0
    jal func_0014B7D0
    addiu a2, s3, 0xC
    lw v1, 0xD0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011FEF0
    lw a0, 0x80(s2)
    lw v1, 0xD4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011FEEC
    sw v0, 0x4(v1)
    lw a0, 0xD4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011FEEC:
    lw a0, 0x80(s2)
L0011FEF0:
    lui a1, 0x7B
    addiu a1, a1, -0x4E78
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xCC(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0011FF24
    sw a0, 0xC8(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0011FF24:
    daddu a0, s0, zero
    addiu a1, sp, 0xC8
    jal func_0014B7D0
    addiu a2, sp, 0x100
    lw v1, 0xC8(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011FF74
    lw a0, 0x80(s2)
    lw v1, 0xCC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011FF70
    sw v0, 0x4(v1)
    lw a0, 0xCC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011FF70:
    lw a0, 0x80(s2)
L0011FF74:
    lui a1, 0x7B
    addiu a1, a1, -0x4E68
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xC4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0011FFA8
    sw a0, 0xC0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0011FFA8:
    lbu v1, 0x21(s3)
    lui v0, 0x100
    ori v0, v0, 0x8
    daddu a0, s0, zero
    addiu a1, sp, 0xC0
    addiu a2, sp, 0xB8
    sw v0, 0xB8(sp)
    jal func_0014B7D0
    sw v1, 0xBC(sp)
    lw v1, 0xB8(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0012000C
    lw v1, 0xC0(sp)
    lw v1, 0xBC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00120008
    sw v0, 0x4(v1)
    lw a0, 0xBC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00120008:
    lw v1, 0xC0(sp)
L0012000C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00120048
    lw v1, 0x100(sp)
    lw v1, 0xC4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00120044
    sw v0, 0x4(v1)
    lw a0, 0xC4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00120044:
    lw v1, 0x100(sp)
L00120048:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00120590
    lui v0, 0xA00
    lw v1, 0x104(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0012058C
    sw v0, 0x4(v1)
    lw a0, 0x104(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L0012058C
    nop
L00120088:
    lw a0, 0x80(s2)
    lui a1, 0x7B
    lw s1, 0x10C(sp)
    addiu a1, a1, -0x4E88
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xB4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L001200C4
    sw a0, 0xB0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L001200C4:
    addiu v0, zero, 0x1
    lui v1, 0x100
    sw v0, 0xAC(sp)
    daddu a0, s0, zero
    ori v0, v1, 0x8
    addiu a1, sp, 0xB0
    sw v0, 0xA8(sp)
    jal func_0014B7D0
    addiu a2, sp, 0xA8
    lw v1, 0xA8(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00120128
    lw v1, 0xB0(sp)
    lw v1, 0xAC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00120124
    sw v0, 0x4(v1)
    lw a0, 0xAC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00120124:
    lw v1, 0xB0(sp)
L00120128:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00120164
    lw a0, 0x80(s2)
    lw v1, 0xB4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00120160
    sw v0, 0x4(v1)
    lw a0, 0xB4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00120160:
    lw a0, 0x80(s2)
L00120164:
    lui a1, 0x7B
    addiu a1, a1, -0x4E80
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0xA4(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00120198
    sw a0, 0xA0(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00120198:
    daddu a0, s0, zero
    addiu a1, sp, 0xA0
    jal func_0014B7D0
    addiu a2, s1, 0x40
    lw v1, 0xA0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001201E8
    lw a0, 0x80(s2)
    lw v1, 0xA4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001201E4
    sw v0, 0x4(v1)
    lw a0, 0xA4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001201E4:
    lw a0, 0x80(s2)
L001201E8:
    lui a1, 0x7B
    addiu a1, a1, -0x4E60
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x9C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0012021C
    sw a0, 0x98(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0012021C:
    lw v1, 0x18(s1)
    lui v0, 0x500
    ori v0, v0, 0x2
    daddu a0, s0, zero
    addiu a1, sp, 0x98
    addiu a2, sp, 0x90
    sw v0, 0x90(sp)
    jal func_0014B7D0
    sw v1, 0x94(sp)
    lw v1, 0x90(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00120280
    lw v1, 0x98(sp)
    lw v1, 0x94(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0012027C
    sw v0, 0x4(v1)
    lw a0, 0x94(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0012027C:
    lw v1, 0x98(sp)
L00120280:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001202BC
    lui v0, 0x100
    lw v1, 0x9C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001202B8
    sw v0, 0x4(v1)
    lw a0, 0x9C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001202B8:
    lui v0, 0x100
L001202BC:
    sw zero, 0xFC(sp)
    ori v0, v0, 0x1
    sw v0, 0xF8(sp)
    lw s4, 0x20(s1)
    beql s4, zero, L001204D0
    lw a0, 0x80(s2)
    lw s5, 0x80(s2)
    jal func_0013EAD0
    addiu a0, zero, 0x24
    daddu s3, v0, zero
    addiu a0, zero, 0x24
    jal func_0010B540
    daddu a1, s3, zero
    beql v0, zero, L0012030C
    lui v0, 0x800
    daddu a0, v0, zero
    daddu a1, s5, zero
    jal SQArray_Construct
    daddu a2, s4, zero
    lui v0, 0x800
L0012030C:
    sw s3, 0x8C(sp)
    ori v1, v0, 0x40
    and v0, v1, v0
    beqz v0, L0012032C
    sw v1, 0x88(sp)
    lw v0, 0x4(s3)
    addiu v0, v0, 0x1
    sw v0, 0x4(s3)
L0012032C:
    lw a0, 0x88(sp)
    lui v1, 0x800
    lw a2, 0xF8(sp)
    lw v0, 0xFC(sp)
    lw a1, 0x8C(sp)
    and v1, a0, v1
    sw a0, 0xF8(sp)
    beqz v1, L0012035C
    sw a1, 0xFC(sp)
    lw v1, 0x4(a1)
    addiu v1, v1, 0x1
    sw v1, 0x4(a1)
L0012035C:
    lui v1, 0x800
    and v1, a2, v1
    beql v1, zero, L00120398
    lw v1, 0x88(sp)
    dsll32 a0, v0, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00120394
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00120394:
    lw v1, 0x88(sp)
L00120398:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001204BC
    daddu s3, zero, zero
    lw a0, 0x8C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001203CC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001203CC:
    daddu s3, zero, zero
    b L001204BC
    nop
L001203D8:
    lui v0, 0x500
    ori a1, v0, 0x2
    sll a2, s3, 2
    lw v1, 0xFC(sp)
    addu v0, a0, a2
    sw a1, 0x80(sp)
    lw v0, 0x0(v0)
    bltz s3, L00120480
    sw v0, 0x84(sp)
    lw v0, 0x1C(v1)
    slt at, s3, v0
    beql at, zero, L00120484
    lw v1, 0x80(sp)
    lw v1, 0x18(v1)
    sll a0, s3, 3
    lui v0, 0x800
    lwc1 $f0, 0x84(sp)
    and v0, a1, v0
    addu v1, v1, a0
    lwc1 $f1, 0x4(v1)
    lw a0, 0x0(v1)
    swc1 $f0, 0x4(v1)
    swc1 $f1, 0x110(sp)
    beqz v0, L0012044C
    sw a1, 0x0(v1)
    lw v1, 0x4(v1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0012044C:
    lui v0, 0x800
    and v0, a0, v0
    beqz v0, L00120480
    nop
    lw a0, 0x110(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00120480
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00120480:
    lw v1, 0x80(sp)
L00120484:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001204BC
    addiu s3, s3, 0x1
    lw a0, 0x84(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001204B8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001204B8:
    addiu s3, s3, 0x1
L001204BC:
    lw v0, 0x20(s1)
    sltu v0, s3, v0
    bnel v0, zero, L001203D8
    lw a0, 0x1C(s1)
    lw a0, 0x80(s2)
L001204D0:
    lui a1, 0x7B
    addiu a1, a1, -0x4E50
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x7C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00120504
    sw a0, 0x78(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00120504:
    daddu a0, s0, zero
    addiu a1, sp, 0x78
    jal func_0014B7D0
    addiu a2, sp, 0xF8
    lw v1, 0x78(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00120554
    lw v1, 0xF8(sp)
    lw v1, 0x7C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00120550
    sw v0, 0x4(v1)
    lw a0, 0x7C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00120550:
    lw v1, 0xF8(sp)
L00120554:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0012058C
    nop
    lw v1, 0xFC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0012058C
    sw v0, 0x4(v1)
    lw a0, 0xFC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0012058C:
    lui v0, 0xA00
L00120590:
    sw s0, 0x74(sp)
    ori v1, v0, 0x20
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001205B4
    sw v1, 0x70(sp)
    lw v0, 0x4(s0)
    addiu v0, v0, 0x1
    sw v0, 0x4(s0)
L001205B4:
    daddu a0, s2, zero
    jal SQVM_Push
    addiu a1, sp, 0x70
    lw v1, 0x70(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00120600
    ld ra, 0x60(sp)
    lw v1, 0x74(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001205FC
    sw v0, 0x4(v1)
    lw a0, 0x74(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001205FC:
    ld ra, 0x60(sp)
L00120600:
    addiu v0, zero, 0x1
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

