/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_0011C860(void);
extern "C" void func_00135B70(void);
extern "C" void func_0013EAE0(void);
#pragma schedule off
extern "C" asm void func_0014E630(void) {
    addiu sp, sp, -0x160
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    daddu s7, a1, zero
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a3, zero
    lw v0, 0x110(sp)
    daddu s2, t0, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sq v0, 0xF0(sp)
    lw v0, 0x114(sp)
    lw s1, 0x24(a1)
    sw a2, 0x10C(sp)
    sq v0, 0xE0(sp)
    lw v0, 0x1C(s1)
    lw s0, 0x3C(s1)
    sb t1, 0x10B(sp)
    addu v0, s2, v0
    beq s0, s3, L0014E820
    sq v0, 0xD0(sp)
    lbu v0, 0x21(s1)
    beql v0, zero, L0014E810
    lui a1, 0x7B
    slt at, s3, s0
    beql at, zero, L0014E6C8
    addu v0, s2, s0
    lui a1, 0x7B
    jal func_00135B70
    addiu a1, a1, -0x3E60
    b L0014EB9C
    daddu v0, zero, zero
L0014E6C8:
    daddu s5, zero, zero
    sq v0, 0xC0(sp)
    subu v0, s3, s0
    b L0014E7F8
    sq v0, 0xB0(sp)
L0014E6DC:
    lw a0, 0x28(s4)
    addu v1, s5, v0
    sll fp, v1, 3
    lw v0, 0x18(s4)
    lw v1, 0x2C(s4)
    addu v0, v0, fp
    sltu at, a0, v1
    bnez at, L0014E724
    sq v0, 0xA0(sp)
    sll s6, a0, 1
    beql s6, zero, L0014E70C
    addiu s6, zero, 0x4
L0014E70C:
    lw a0, 0x24(s4)
    sll a1, v1, 3
    jal func_0013EAE0
    sll a2, s6, 3
    sw v0, 0x24(s4)
    sw s6, 0x2C(s4)
L0014E724:
    lw v1, 0x28(s4)
    addiu v0, v1, 0x1
    sw v0, 0x28(s4)
    sll v1, v1, 3
    lw v0, 0x24(s4)
    addu a0, v0, v1
    beql a0, zero, L0014E784
    lw v1, 0x18(s4)
    lq v0, 0xA0(sp)
    lui v1, 0x800
    lw v0, 0x0(v0)
    sw v0, 0x0(a0)
    lq v0, 0xA0(sp)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x4(a0)
    lw v0, 0x0(a0)
    and v0, v0, v1
    beqz v0, L0014E780
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014E780:
    lw v1, 0x18(s4)
L0014E784:
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    addu a1, v1, fp
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    swc1 $f0, 0x4(a1)
    lw v1, -0x51B0(gp)
    swc1 $f1, 0x15C(sp)
    and v0, v1, v0
    beqz v0, L0014E7C0
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014E7C0:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014E7F8
    addiu s5, s5, 0x1
    lw a0, 0x15C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014E7F4
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014E7F4:
    addiu s5, s5, 0x1
L0014E7F8:
    lq v0, 0xB0(sp)
    slt v0, s5, v0
    bnel v0, zero, L0014E6DC
    lq v0, 0xC0(sp)
    b L0014E824
    lw v1, 0x18(s7)
L0014E810:
    jal func_00135B70
    addiu a1, a1, -0x3E60
    b L0014EB9C
    daddu v0, zero, zero
L0014E820:
    lw v1, 0x18(s7)
L0014E824:
    lui v0, 0x801
    bnel v1, v0, L0014E8B0
    lbu v0, 0x10B(sp)
    lw v1, 0x18(s4)
    sll a0, s2, 3
    lw a2, 0x1C(s7)
    lui v0, 0x800
    addu a1, v1, a0
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    lwc1 $f0, 0x10(a2)
    swc1 $f1, 0x158(sp)
    swc1 $f0, 0x4(a1)
    lw v1, 0xC(a2)
    and v0, v1, v0
    beqz v0, L0014E878
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014E878:
    lui v0, 0x800
    and v0, a0, v0
    beqz v0, L0014E8AC
    nop
    lw a0, 0x158(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014E8AC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014E8AC:
    lbu v0, 0x10B(sp)
L0014E8B0:
    bnel v0, zero, L0014E9B4
    lw v1, 0x78(s4)
    lui v0, 0x100
    lw a1, 0x34(s4)
    ori v0, v0, 0x1
    lw v1, 0x30(s4)
    sw v0, 0x120(sp)
    lw a0, 0x68(s4)
    subu s6, s2, a1
    lw v0, 0x64(s4)
    subu fp, v1, a1
    sh zero, 0x140(sp)
    bne v0, a0, L0014E920
    sh zero, 0x142(sp)
    sll s5, a0, 1
    sll v0, a0, 2
    addu v1, s5, a0
    addu v0, v0, s5
    sll v1, v1, 2
    sll v0, v0, 2
    addu v1, v1, a0
    addu v0, v0, s5
    lw a0, 0x60(s4)
    sll a1, v1, 2
    jal func_0011C860
    sll a2, v0, 2
    sw v0, 0x60(s4)
    sw s5, 0x68(s4)
L0014E920:
    lw a0, 0x64(s4)
    lwc1 $f3, 0x118(sp)
    lw v0, 0x60(s4)
    lwc1 $f2, 0x11C(sp)
    lwc1 $f1, 0x120(sp)
    addiu a1, zero, 0x1
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, v1, a0
    sll a2, v1, 2
    lh a0, 0x140(sp)
    addu a2, v0, a2
    lh v1, 0x142(sp)
    lq v0, 0xF0(sp)
    lwc1 $f0, 0x124(sp)
    sw a2, 0x78(s4)
    sw v0, 0x0(a2)
    lq v0, 0xE0(sp)
    sw v0, 0x4(a2)
    swc1 $f3, 0x8(a2)
    lw v0, 0x10C(sp)
    swc1 $f2, 0xC(a2)
    swc1 $f1, 0x10(a2)
    swc1 $f0, 0x14(a2)
    sw zero, 0x18(a2)
    sw s6, 0x1C(a2)
    sw fp, 0x20(a2)
    sw v0, 0x24(a2)
    sw a1, 0x28(a2)
    sw zero, 0x2C(a2)
    sh a0, 0x30(a2)
    sh v1, 0x32(a2)
    lw v0, 0x64(s4)
    addiu v0, v0, 0x1
    b L0014E9C0
    sw v0, 0x64(s4)
L0014E9B4:
    lw v0, 0x28(v1)
    addiu v0, v0, 0x1
    sw v0, 0x28(v1)
L0014E9C0:
    lw a1, 0x78(s4)
    subu a2, s3, s0
    lui v0, 0x800
    addiu v1, s1, 0x58
    ori a0, v0, 0x100
    sh a2, 0x30(a1)
    lw a2, 0x78(s4)
    lw a1, 0x28(s4)
    lhu v0, 0x30(a2)
    subu v0, a1, v0
    sh v0, 0x32(a2)
    lw v0, 0x78(s4)
    sw s7, 0xC(v0)
    lw v0, 0x78(s4)
    sw a0, 0x8(v0)
    lw a0, 0x38(s1)
    lw v0, 0x78(s4)
    sw a0, 0x4(v0)
    lw v0, 0x78(s4)
    sw v1, 0x0(v0)
    lw v0, 0x1C(s1)
    lw v1, 0x1C(s4)
    sll a0, v0, 1
    lq v0, 0xD0(sp)
    addu v0, v0, a0
    sltu at, v1, v0
    beql at, zero, L0014EB90
    lq v0, 0xD0(sp)
    lw v0, 0x20(s4)
    addu s1, a0, v1
    lui v1, 0x100
    sw zero, 0x154(sp)
    ori v1, v1, 0x1
    sltu at, v0, s1
    beqz at, L0014EA74
    sw v1, 0x150(sp)
    beql s1, zero, L0014EA5C
    addiu s0, zero, 0x4
    daddu s0, s1, zero
L0014EA5C:
    lw a0, 0x18(s4)
    sll a1, v0, 3
    jal func_0013EAE0
    sll a2, s0, 3
    sw v0, 0x18(s4)
    sw s0, 0x20(s4)
L0014EA74:
    lw v0, 0x1C(s4)
    sltu at, v0, s1
    beql at, zero, L0014EB40
    daddu s0, s1, zero
    lw a1, 0x150(sp)
    b L0014EAD8
    lui a0, 0x800
L0014EA90:
    sll v1, v1, 3
    addu v1, v0, v1
    beql v1, zero, L0014EAD0
    lw v0, 0x1C(s4)
    lwc1 $f0, 0x154(sp)
    sw a1, 0x0(v1)
    swc1 $f0, 0x4(v1)
    lw v0, 0x0(v1)
    and v0, v0, a0
    beqz v0, L0014EACC
    nop
    lw v1, 0x4(v1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014EACC:
    lw v0, 0x1C(s4)
L0014EAD0:
    addiu v0, v0, 0x1
    sw v0, 0x1C(s4)
L0014EAD8:
    lw v1, 0x1C(s4)
    sltu v0, v1, s1
    bnel v0, zero, L0014EA90
    lw v0, 0x18(s4)
    b L0014EB58
    lw v1, 0x150(sp)
L0014EAF0:
    sll v1, s0, 3
    addu a0, v0, v1
    beql a0, zero, L0014EB40
    addiu s0, s0, 0x1
    lw v1, 0x0(a0)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0014EB3C
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014EB3C
    sw v0, 0x4(v1)
    lw a0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014EB3C:
    addiu s0, s0, 0x1
L0014EB40:
    lw v0, 0x1C(s4)
    sltu v0, s0, v0
    bnel v0, zero, L0014EAF0
    lw v0, 0x18(s4)
    sw s1, 0x1C(s4)
    lw v1, 0x150(sp)
L0014EB58:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0014EB8C
    nop
    lw a0, 0x154(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014EB8C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014EB8C:
    lq v0, 0xD0(sp)
L0014EB90:
    sw v0, 0x30(s4)
    addiu v0, zero, 0x1
    sw s2, 0x34(s4)
L0014EB9C:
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
    addiu sp, sp, 0x160
}
#pragma schedule on

