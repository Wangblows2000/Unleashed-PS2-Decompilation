/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void func_00527A60(void) {
    addiu sp, sp, -0x70
    addiu v0, zero, 0x1
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw v1, 0x0(a0)
    beq v1, v0, L00527AF8
    daddu s0, a1, zero
    beql v1, zero, L00527AA4
    lw v0, 0x4(s1)
    b L00527B70
    nop
L00527AA4:
    blez v0, L00527B70
    daddu s3, zero, zero
    daddu s2, zero, zero
L00527AB0:
    lw v0, 0x8(s1)
    addu v0, v0, s2
    lw a1, 0x4(v0)
    jal func_00681890
    daddu a0, s0, zero
    bnel v0, zero, L00527AE0
    lw v0, 0x4(s1)
    lw v0, 0x8(s1)
    sll v1, s3, 3
    addu v0, v0, v1
    b L00527B74
    lw v0, 0x0(v0)
L00527AE0:
    addiu s3, s3, 0x1
    slt v0, s3, v0
    bnez v0, L00527AB0
    addiu s2, s2, 0x8
    b L00527B70
    nop
L00527AF8:
    lw s4, 0x4(s1)
    blez s4, L00527B70
    daddu s5, zero, zero
    addu v1, s5, s4
L00527B08:
    lw v0, 0x8(s1)
    sra s3, v1, 1
    sll s2, s3, 3
    addu v0, v0, s2
    lw a1, 0x4(v0)
    jal func_00681890
    daddu a0, s0, zero
    bnez v0, L00527B3C
    nop
    lw v0, 0x8(s1)
    addu v0, v0, s2
    b L00527B74
    lw v0, 0x0(v0)
L00527B3C:
    blez v0, L00527B50
    nop
    b L00527B60
    daddu s5, s3, zero
    nop
L00527B50:
    bgez v0, L00527B60
    nop
    daddu s4, s3, zero
    nop
L00527B60:
    subu v0, s4, s5
    bgtzl v0, L00527B08
    addu v1, s5, s4
    nop
L00527B70:
    addiu v0, zero, -0x1
L00527B74:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

