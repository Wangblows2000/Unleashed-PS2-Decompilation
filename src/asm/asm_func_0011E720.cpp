/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0011E620(void);
#pragma schedule off
extern "C" asm void func_0011E720(void) {
    addiu sp, sp, -0xF0
    lui v0, 0x100
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, t0, zero
    sq s6, 0x60(sp)
    daddu s7, a3, zero
    sq s5, 0x50(sp)
    daddu s6, a2, zero
    sq s4, 0x40(sp)
    ori a2, v0, 0x1
    sq s3, 0x30(sp)
    slt at, s6, s7
    sq s2, 0x20(sp)
    daddu s5, a0, zero
    sq s1, 0x10(sp)
    daddu s4, a1, zero
    sq s0, 0x0(sp)
    lw s1, 0x4(a1)
    sw zero, 0xC4(sp)
    sw a2, 0xC0(sp)
    sw a2, 0xC8(sp)
    beqz at, L0011EDA0
    sw zero, 0xCC(sp)
    lw a1, 0x18(s1)
    sll v0, s6, 3
    sq v0, 0xB0(sp)
    lui a0, 0x800
    daddu v1, zero, zero
    addu v0, a1, v0
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0xCC(sp)
    lw a1, 0x0(v0)
    and v0, a1, a0
    beqz v0, L0011E7C4
    sw a1, 0xC8(sp)
    lw a0, 0xCC(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, 0x1
    sw v0, 0x4(a0)
L0011E7C4:
    lui v0, 0x800
    and v0, a2, v0
    beql v0, zero, L0011E800
    daddu s3, s6, zero
    dsll32 a0, v1, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011E7FC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011E7FC:
    daddu s3, s6, zero
L0011E800:
    addiu s2, s7, 0x1
L0011E804:
    addiu s3, s3, 0x1
L0011E808:
    slt at, s7, s3
    bnel at, zero, L0011E8CC
    lw v0, 0x18(s1)
    lw v0, 0x18(s1)
    sll v1, s3, 3
    daddu a0, s5, zero
    daddu a1, s4, zero
    addiu a3, sp, 0xC8
    daddu t0, fp, zero
    addu a2, v0, v1
    jal func_0011E620
    addiu t1, sp, 0xEC
    bnel v0, zero, L0011E8C0
    lw v0, 0xEC(sp)
    lw v1, 0xC0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011E87C
    lw v1, 0xC8(sp)
    lw a0, 0xC4(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011E878
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011E878:
    lw v1, 0xC8(sp)
L0011E87C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011EE18
    daddu v0, zero, zero
    lw v1, 0xCC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011E8B4
    sw v0, 0x4(v1)
    lw a0, 0xCC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011E8B4:
    daddu v0, zero, zero
    b L0011EE18
    nop
L0011E8C0:
    blezl v0, L0011E808
    addiu s3, s3, 0x1
L0011E8C8:
    lw v0, 0x18(s1)
L0011E8CC:
    addiu s2, s2, -0x1
    sll s0, s2, 3
    daddu a0, s5, zero
    daddu a1, s4, zero
    addiu a3, sp, 0xC8
    addu a2, v0, s0
    daddu t0, fp, zero
    jal func_0011E620
    addiu t1, sp, 0xEC
    bnel v0, zero, L0011E978
    lw v0, 0xEC(sp)
    lw v1, 0xC0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011E934
    lw v1, 0xC8(sp)
    lw a0, 0xC4(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011E930
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011E930:
    lw v1, 0xC8(sp)
L0011E934:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011EE18
    daddu v0, zero, zero
    lw v1, 0xCC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011E96C
    sw v0, 0x4(v1)
    lw a0, 0xCC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011E96C:
    daddu v0, zero, zero
    b L0011EE18
    nop
L0011E978:
    bgtz v0, L0011E8C8
    nop
    slt at, s3, s2
    beql at, zero, L0011EB00
    lw a1, 0x18(s1)
    lw a1, 0x18(s1)
    sll v0, s3, 3
    sq v0, 0xA0(sp)
    lui a0, 0x800
    lw a2, 0xC0(sp)
    addu v0, a1, v0
    lw v1, 0xC4(sp)
    lwc1 $f0, 0x4(v0)
    lw a1, 0x0(v0)
    swc1 $f0, 0xC4(sp)
    and v0, a1, a0
    beqz v0, L0011E9D0
    sw a1, 0xC0(sp)
    lw a0, 0xC4(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, 0x1
    sw v0, 0x4(a0)
L0011E9D0:
    lui v0, 0x800
    and v0, a2, v0
    beql v0, zero, L0011EA0C
    lw a0, 0x18(s1)
    dsll32 a0, v1, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011EA08
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011EA08:
    lw a0, 0x18(s1)
L0011EA0C:
    lui v1, 0x800
    lq v0, 0xA0(sp)
    addu a2, a0, v0
    addu v0, a0, s0
    lw a1, 0x0(a2)
    lwc1 $f1, 0x4(a2)
    lwc1 $f0, 0x4(v0)
    swc1 $f1, 0xE0(sp)
    swc1 $f0, 0x4(a2)
    lw a0, 0x0(v0)
    and v0, a0, v1
    beqz v0, L0011EA50
    sw a0, 0x0(a2)
    lw v1, 0x4(a2)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0011EA50:
    lui v0, 0x800
    and v0, a1, v0
    beql v0, zero, L0011EA88
    lw a0, 0x18(s1)
    lw a0, 0xE0(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011EA84
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011EA84:
    lw a0, 0x18(s1)
L0011EA88:
    lwc1 $f0, 0xC4(sp)
    lw v1, 0xC0(sp)
    lui v0, 0x800
    addu a1, a0, s0
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    and v0, v1, v0
    swc1 $f0, 0x4(a1)
    swc1 $f1, 0xDC(sp)
    beqz v0, L0011EAC4
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0011EAC4:
    lui v0, 0x800
    and v0, a0, v0
    beqz v0, L0011E804
    nop
    lw a0, 0xDC(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011E804
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L0011E804
    nop
L0011EB00:
    lui a0, 0x800
    lq v0, 0xB0(sp)
    lw a2, 0xC0(sp)
    lw v1, 0xC4(sp)
    addu v0, a1, v0
    lwc1 $f0, 0x4(v0)
    lw a1, 0x0(v0)
    swc1 $f0, 0xC4(sp)
    and v0, a1, a0
    beqz v0, L0011EB3C
    sw a1, 0xC0(sp)
    lw a0, 0xC4(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, 0x1
    sw v0, 0x4(a0)
L0011EB3C:
    lui v0, 0x800
    and v0, a2, v0
    beql v0, zero, L0011EB78
    lw a0, 0x18(s1)
    dsll32 a0, v1, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011EB74
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011EB74:
    lw a0, 0x18(s1)
L0011EB78:
    lui v1, 0x800
    lq v0, 0xB0(sp)
    addu a2, a0, v0
    addu v0, a0, s0
    lw a1, 0x0(a2)
    lwc1 $f1, 0x4(a2)
    lwc1 $f0, 0x4(v0)
    swc1 $f1, 0xD4(sp)
    swc1 $f0, 0x4(a2)
    lw a0, 0x0(v0)
    and v0, a0, v1
    beqz v0, L0011EBBC
    sw a0, 0x0(a2)
    lw v1, 0x4(a2)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0011EBBC:
    lui v0, 0x800
    and v0, a1, v0
    beql v0, zero, L0011EBF4
    lw a0, 0x18(s1)
    lw a0, 0xD4(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011EBF0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011EBF0:
    lw a0, 0x18(s1)
L0011EBF4:
    lwc1 $f0, 0xC4(sp)
    lw v1, 0xC0(sp)
    lui v0, 0x800
    addu a1, a0, s0
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    and v0, v1, v0
    swc1 $f0, 0x4(a1)
    swc1 $f1, 0xD0(sp)
    beqz v0, L0011EC30
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0011EC30:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0011EC68
    daddu a2, s6, zero
    lw a0, 0xD0(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011EC64
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011EC64:
    daddu a2, s6, zero
L0011EC68:
    addiu a3, s2, -0x1
    daddu a0, s5, zero
    daddu a1, s4, zero
    jal func_0011E720
    daddu t0, fp, zero
    bnel v0, zero, L0011ED04
    addiu a2, s2, 0x1
    lw v1, 0xC0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011ECC0
    lw v1, 0xC8(sp)
    lw a0, 0xC4(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011ECBC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011ECBC:
    lw v1, 0xC8(sp)
L0011ECC0:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011EE18
    daddu v0, zero, zero
    lw v1, 0xCC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011ECF8
    sw v0, 0x4(v1)
    lw a0, 0xCC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011ECF8:
    daddu v0, zero, zero
    b L0011EE18
    nop
L0011ED04:
    daddu a0, s5, zero
    daddu a1, s4, zero
    daddu a3, s7, zero
    jal func_0011E720
    daddu t0, fp, zero
    bnel v0, zero, L0011EDA4
    lw v1, 0xC0(sp)
    lw v1, 0xC0(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011ED5C
    lw v1, 0xC8(sp)
    lw a0, 0xC4(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011ED58
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011ED58:
    lw v1, 0xC8(sp)
L0011ED5C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011EE18
    daddu v0, zero, zero
    lw v1, 0xCC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011ED94
    sw v0, 0x4(v1)
    lw a0, 0xCC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011ED94:
    daddu v0, zero, zero
    b L0011EE18
    nop
L0011EDA0:
    lw v1, 0xC0(sp)
L0011EDA4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011EDDC
    lw v1, 0xC8(sp)
    lw a0, 0xC4(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011EDD8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011EDD8:
    lw v1, 0xC8(sp)
L0011EDDC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011EE18
    addiu v0, zero, 0x1
    lw v1, 0xCC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011EE14
    sw v0, 0x4(v1)
    lw a0, 0xCC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011EE14:
    addiu v0, zero, 0x1
L0011EE18:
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
    addiu sp, sp, 0xF0
}
#pragma schedule on

