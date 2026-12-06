/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void CSDLIB_CMotion_Construct(void);
extern "C" void func_00287830(void);
extern "C" void func_00287850(void);
#pragma schedule off
extern "C" asm void func_00286CF0(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, 0xCC(a0)
    daddu s0, a1, zero
    bne s0, v0, L00286D1C
    daddu s1, a0, zero
    b L00286E2C
    addiu v0, zero, 0x1
L00286D1C:
    lw v0, 0xC(s1)
    lw v0, 0x34(v0)
    slt at, s0, v0
    beql at, zero, L00286E2C
    daddu v0, zero, zero
    lw a0, 0x84(s1)
    beql a0, zero, L00286D54
    lw v1, 0xC(s1)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, -0x1
    sw zero, 0x84(s1)
    lw v1, 0xC(s1)
L00286D54:
    lw v0, 0x0(v1)
    slti v0, v0, 0x3
    bnel v0, zero, L00286DA8
    lw v0, 0xF4(s1)
    lw v0, 0xF4(s1)
    addiu a0, v0, 0x20
    beql a0, zero, L00286DD4
    sw a0, 0x84(s1)
    lw a1, 0x38(v1)
    sll a2, s0, 3
    lw v0, 0x48(v1)
    addu a1, a1, a2
    sll v1, s0, 2
    addu v0, v0, v1
    lw a2, 0x0(v0)
    jal CSDLIB_CMotion_Construct
    addiu a3, s1, 0x4
    daddu a0, v0, zero
    b L00286DD0
    nop
    lw v0, 0xF4(s1)
L00286DA8:
    addiu a0, v0, 0x20
    beqz a0, L00286DD0
    nop
    lw v0, 0x38(v1)
    daddu a2, zero, zero
    addiu a3, s1, 0x4
    sll v1, s0, 3
    jal CSDLIB_CMotion_Construct
    addu a1, v0, v1
    daddu a0, v0, zero
L00286DD0:
    sw a0, 0x84(s1)
L00286DD4:
    sw s0, 0xCC(s1)
    lw v1, 0xC(s1)
    lw v0, 0x0(v1)
    slti v0, v0, 0x2
    bnel v0, zero, L00286E2C
    addiu v0, zero, 0x1
    lw s2, 0x44(v1)
    beqz s2, L00286E1C
    nop
    sll s0, s0, 3
    addu v0, s2, s0
    lwc1 $f12, 0x0(v0)
    jal func_00287830
    daddu a0, s1, zero
    addu v0, s0, s2
    lwc1 $f12, 0x4(v0)
    jal func_00287850
    daddu a0, s1, zero
L00286E1C:
    addiu v0, zero, 0x1
    b L00286E2C
    nop
    daddu v0, zero, zero
L00286E2C:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

