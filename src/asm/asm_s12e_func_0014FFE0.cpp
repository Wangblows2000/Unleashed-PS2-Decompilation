/* ASM FALLBACK: 3 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0010B540(void);
extern "C" void SQClosure_Construct(void);
extern "C" void func_00135EF0(void);
extern "C" void func_0013EAD0(void);
extern "C" void func_0013EAE0(void);
extern "C" void func_00155790(void);
#pragma schedule off
extern "C" asm void func_0014FFE0(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    daddu s7, a2, zero
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw s0, 0x80(a0)
    jal func_0013EAD0
    addiu a0, zero, 0x34
    daddu s1, v0, zero
    addiu a0, zero, 0x34
    jal func_0010B540
    daddu a1, s1, zero
    beql v0, zero, L0015004C
    lw s6, 0x4C(s7)
    daddu a0, v0, zero
    daddu a1, s0, zero
    jal SQClosure_Construct
    daddu a2, s7, zero
    lw s6, 0x4C(s7)
L0015004C:
    beql s6, zero, L001502EC
    lui v0, 0x800
    beql s6, zero, L00150060
    addiu s0, zero, 0x4
    daddu s0, s6, zero
L00150060:
    lw v0, 0x30(s1)
    sll a2, s0, 3
    lw a0, 0x28(s1)
    jal func_0013EAE0
    sll a1, v0, 3
    sw v0, 0x28(s1)
    daddu s2, zero, zero
    b L001502DC
    sw s0, 0x30(s1)
L00150084:
    lw v1, 0x50(s7)
    addu a0, v0, s2
    sll a0, a0, 2
    addiu v0, zero, 0x2
    addu s0, v1, a0
    lw v1, 0x0(s0)
    beql v1, v0, L0015023C
    lw a0, 0x78(s4)
    beql v1, zero, L0015019C
    lw v0, 0x10(s0)
    addiu v0, zero, 0x1
    beql v1, v0, L001500C0
    lw v1, 0x2C(s1)
    b L001502DC
    addiu s2, s2, 0x1
L001500C0:
    lw v0, 0x30(s1)
    sltu at, v1, v0
    bnel at, zero, L001500F8
    lw v1, 0x2C(s1)
    sll s5, v1, 1
    beql s5, zero, L001500DC
    addiu s5, zero, 0x4
L001500DC:
    lw a0, 0x28(s1)
    sll a1, v0, 3
    jal func_0013EAE0
    sll a2, s5, 3
    sw v0, 0x28(s1)
    sw s5, 0x30(s1)
    lw v1, 0x2C(s1)
L001500F8:
    addiu v0, v1, 0x1
    sw v0, 0x2C(s1)
    sll v1, v1, 3
    lw v0, 0x28(s1)
    addu a0, v0, v1
    beql a0, zero, L0015014C
    lw v0, 0x34(s4)
    lw v1, -0x51B0(gp)
    lui v0, 0x800
    sw v1, 0x0(a0)
    lwc1 $f0, -0x51AC(gp)
    swc1 $f0, 0x4(a0)
    lw v1, 0x0(a0)
    and v0, v1, v0
    beqz v0, L00150148
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00150148:
    lw v0, 0x34(s4)
L0015014C:
    daddu a0, s4, zero
    lw v1, 0x2C(s1)
    addiu a2, s0, 0xC
    lw a1, 0x18(s4)
    daddu t0, zero, zero
    sll a3, v0, 3
    addiu t1, zero, 0x1
    lw v0, 0x28(s1)
    addiu v1, v1, -0x1
    addu a1, a1, a3
    sll v1, v1, 3
    jal func_00155790
    addu a3, v0, v1
    bnez v0, L001502D8
    nop
    daddu a0, s4, zero
    jal func_00135EF0
    addiu a1, s0, 0xC
    b L001503B4
    daddu v0, zero, zero
L0015019C:
    lw a1, 0x34(s4)
    lw v1, 0x2C(s1)
    lw a0, 0x18(s4)
    addu a1, a1, v0
    lw v0, 0x30(s1)
    sll a1, a1, 3
    sltu at, v1, v0
    bnez at, L001501E4
    addu s5, a0, a1
    sll s0, v1, 1
    beql s0, zero, L001501CC
    addiu s0, zero, 0x4
L001501CC:
    lw a0, 0x28(s1)
    sll a1, v0, 3
    jal func_0013EAE0
    sll a2, s0, 3
    sw v0, 0x28(s1)
    sw s0, 0x30(s1)
L001501E4:
    lw v1, 0x2C(s1)
    addiu v0, v1, 0x1
    sw v0, 0x2C(s1)
    sll v1, v1, 3
    lw v0, 0x28(s1)
    addu a0, v0, v1
    beqz a0, L001502D8
    nop
    lw v1, 0x0(s5)
    lui v0, 0x800
    sw v1, 0x0(a0)
    lwc1 $f0, 0x4(s5)
    swc1 $f0, 0x4(a0)
    lw v1, 0x0(a0)
    and v0, v1, v0
    beqz v0, L001502D8
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    b L001502D8
    sw v0, 0x4(v1)
L0015023C:
    lw v0, 0x10(s0)
    lw v1, 0x2C(s1)
    lw a0, 0xC(a0)
    sll a1, v0, 3
    lw v0, 0x30(s1)
    lw a0, 0x28(a0)
    sltu at, v1, v0
    bnez at, L00150284
    addu s5, a0, a1
    sll s0, v1, 1
    beql s0, zero, L0015026C
    addiu s0, zero, 0x4
L0015026C:
    lw a0, 0x28(s1)
    sll a1, v0, 3
    jal func_0013EAE0
    sll a2, s0, 3
    sw v0, 0x28(s1)
    sw s0, 0x30(s1)
L00150284:
    lw v1, 0x2C(s1)
    addiu v0, v1, 0x1
    sw v0, 0x2C(s1)
    sll v1, v1, 3
    lw v0, 0x28(s1)
    addu a0, v0, v1
    beqz a0, L001502D8
    nop
    lw v1, 0x0(s5)
    lui v0, 0x800
    sw v1, 0x0(a0)
    lwc1 $f0, 0x4(s5)
    swc1 $f0, 0x4(a0)
    lw v1, 0x0(a0)
    and v0, v1, v0
    beqz v0, L001502D8
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001502D8:
    addiu s2, s2, 0x1
L001502DC:
    slt v0, s2, s6
    bnel v0, zero, L00150084
    sll v0, s2, 2
    lui v0, 0x800
L001502EC:
    sw s1, 0x94(sp)
    ori v1, v0, 0x100
    and v0, v1, v0
    beqz v0, L0015030C
    sw v1, 0x90(sp)
    lw v0, 0x4(s1)
    addiu v0, v0, 0x1
    sw v0, 0x4(s1)
L0015030C:
    lwc1 $f1, 0x4(s3)
    lw a0, 0x0(s3)
    lwc1 $f0, 0x94(sp)
    lw v1, 0x90(sp)
    lui v0, 0x800
    swc1 $f1, 0x9C(sp)
    swc1 $f0, 0x4(s3)
    and v0, v1, v0
    beqz v0, L00150344
    sw v1, 0x0(s3)
    lw v1, 0x4(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00150344:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0015037C
    lw v1, 0x90(sp)
    lw a0, 0x9C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00150378
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00150378:
    lw v1, 0x90(sp)
L0015037C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001503B4
    addiu v0, zero, 0x1
    lw a0, 0x94(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001503B0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001503B0:
    addiu v0, zero, 0x1
L001503B4:
    ld ra, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

