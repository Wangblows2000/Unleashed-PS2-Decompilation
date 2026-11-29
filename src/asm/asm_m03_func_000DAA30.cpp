/* ASM FALLBACK: C attempts did not reproduce delay-slot scheduling of the original */
#include "common.h"
extern "C" void func_000D6700(void);
extern "C" void func_000DA7C0(void);
extern "C" void func_000DAC00(void);
#pragma schedule off
extern "C" asm void func_000DAA30(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, 0x14(a0)
    bnez v0, L000DAA5C
    daddu s3, a0, zero
    b L000DAB20
    addiu v0, zero, 0x1
L000DAA5C:
    lw s0, 0x0(v0)
    lw v1, 0x4(v0)
    lw v0, 0x4(s3)
    addu s1, s0, v1
    sltu at, v0, s1
    beqz at, L000DAAC8
    daddu s2, zero, zero
    daddu s1, v0, zero
    b L000DAACC
    sltu v0, s0, s1
    lw v0, 0x14(s3)
L000DAA88:
    daddu a0, s3, zero
    daddu t1, s0, zero
    lw a2, 0x34(v0)
    lw a3, 0x38(v0)
    lw t0, 0x3C(v0)
    jal func_000DA7C0
    addiu a1, v0, 0x8
    lw v1, 0x14(s3)
    addiu s0, s0, 0x1
    lw v0, 0x0(v1)
    addiu v0, v0, 0x1
    sw v0, 0x0(v1)
    lw v1, 0x14(s3)
    lw v0, 0x34(v1)
    addiu v0, v0, 0x14
    sw v0, 0x34(v1)
L000DAAC8:
    sltu v0, s0, s1
L000DAACC:
    bnel v0, zero, L000DAA88
    lw v0, 0x14(s3)
    lw a0, 0x14(s3)
    lw v0, 0x4(s3)
    lw v1, 0x0(a0)
    sltu v0, v1, v0
    bnez v0, L000DAB0C
    nop
    beql a0, zero, L000DAB0C
    addiu s2, zero, 0x1
    beqz a0, L000DAB08
    nop
    jal func_000D6700
    nop
    sw zero, 0x14(s3)
L000DAB08:
    addiu s2, zero, 0x1
L000DAB0C:
    beql s2, zero, L000DAB20
    daddu v0, s2, zero
    jal func_000DAC00
    daddu a0, s3, zero
    daddu v0, s2, zero
L000DAB20:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

