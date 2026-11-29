/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00528400(void);
#pragma schedule off
extern "C" asm void func_00528620(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, a0, zero
    sq s6, 0x60(sp)
    addiu s7, zero, 0x1
    sq s5, 0x50(sp)
    daddu s6, a1, zero
    sq s4, 0x40(sp)
    addiu a0, zero, 0x10
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw zero, 0x0(a2)
    lw v0, -0x4128(gp)
    bne v0, s7, L00528698
    daddu s4, a2, zero
    addiu v1, s4, 0x10
    lw a0, 0x0(fp)
    addiu v0, zero, -0x40
    addiu v1, v1, 0x3F
    and v0, v1, v0
    addiu a1, zero, 0x40
    addiu v1, a0, 0x1
    sw v0, 0xC(s4)
    sll v0, v1, 4
    b L005286AC
    addu v0, a1, v0
L00528698:
    lw v1, 0x0(fp)
    addiu v0, s4, 0x10
    sw v0, 0xC(s4)
    sll v0, v1, 2
    addu v0, a0, v0
L005286AC:
    addiu v1, v0, 0x3F
    lw s0, 0xC(s4)
    addiu v0, zero, -0x40
    lw s2, 0x4(fp)
    and v0, v1, v0
    daddu s5, s6, zero
    addu s1, s4, v0
    lw v0, 0x0(fp)
    blez v0, L005287A0
    daddu s3, zero, zero
L005286D4:
    daddu a0, s2, zero
    daddu a1, s5, zero
    jal func_00528400
    daddu a2, s1, zero
    addiu v1, zero, -0x2
    beq v0, v1, L00528780
    nop
    addiu v1, zero, 0x1
    beq v0, v1, L00528720
    nop
    addiu v1, zero, -0x1
    beq v0, v1, L00528718
    nop
    beql v0, zero, L0052878C
    lw v0, 0x0(fp)
    b L00528788
    nop
L00528718:
    subu s7, v1, s3
    nop
L00528720:
    lw v1, -0x4128(gp)
    addiu v0, zero, 0x1
    bne v1, v0, L00528758
    nop
    addiu v0, zero, 0x5000
    addiu v1, s1, 0x20
    sh v0, 0x2(s0)
    sh zero, 0x0(s0)
    addiu v0, zero, 0x6000
    sw v1, 0x4(s0)
    sh v0, 0x12(s0)
    b L00528760
    addiu s0, s0, 0x10
    nop
L00528758:
    sw s1, 0x0(s0)
    addiu s0, s0, 0x4
L00528760:
    lw v0, 0x0(s4)
    addiu v0, v0, 0x1
    sw v0, 0x0(s4)
    lw v1, 0x3C(s2)
    lw v0, 0x38(s2)
    addu s1, s1, v1
    b L00528788
    addu s5, s5, v0
L00528780:
    b L005287B0
    daddu v0, zero, zero
L00528788:
    lw v0, 0x0(fp)
L0052878C:
    addiu s3, s3, 0x1
    slt v0, s3, v0
    bnez v0, L005286D4
    addiu s2, s2, 0x50
    nop
L005287A0:
    subu v1, s5, s6
    sw s6, 0x4(s4)
    daddu v0, s7, zero
    sw v1, 0x8(s4)
L005287B0:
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
    addiu sp, sp, 0xA0
}
#pragma schedule on

