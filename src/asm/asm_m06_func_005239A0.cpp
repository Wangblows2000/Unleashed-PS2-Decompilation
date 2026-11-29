/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_005233A0(void);
extern "C" void func_00523640(void);
extern "C" void func_00523B80(void);
extern "C" void func_005371C0(void);
#pragma schedule off
extern "C" asm void func_005239A0(void) {
    addiu sp, sp, -0x90
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    lw v1, 0x38(a0)
    beqz v1, L00523B54
    daddu s0, a3, zero
    lui v0, 0x8A
    lui v1, 0x8A
    sw s3, -0x376C(v0)
    addiu a1, zero, -0x1
    lui v0, 0x8A
    sw s2, -0x3768(v1)
    sw s1, -0x3764(v0)
    lui v1, 0x8A
    lui v0, 0x8A
    sw s0, -0x3760(v1)
    sw t0, -0x375C(v0)
    lui v1, 0x8A
    lui v0, 0x8A
    andi a0, t0, 0x2
    sw a1, -0x3790(v1)
    beqz a0, L00523A34
    sw a1, -0x3788(v0)
    addiu v1, zero, 0x1
    lui v0, 0x8A
    b L00523A3C
    sw v1, -0x3740(v0)
L00523A34:
    lui v0, 0x8A
    sw zero, -0x3740(v0)
L00523A3C:
    addiu a0, zero, 0x1A
    jal func_005371C0
    daddu a1, zero, zero
    lui v0, 0x8A
    lw v0, -0x36B0(v0)
    beqz v0, L00523AAC
    sw zero, -0x4250(gp)
    addiu v1, zero, -0x1
    lui v0, 0x8A
    sw v1, -0x36AC(v0)
    lui v0, 0x8A
    sw v1, -0x369C(v0)
    lui v0, 0x8A
    sw v1, -0x3698(v0)
    lui v0, 0x8A
    sw v1, -0x3694(v0)
    lui v0, 0x8A
    sw v1, -0x3690(v0)
    lui v0, 0x8A
    sw v1, -0x36A4(v0)
    lui v0, 0x8A
    sw v1, -0x36A0(v0)
    lui v0, 0x8A
    sw v1, -0x3684(v0)
    lui v0, 0x8A
    sw v1, -0x3680(v0)
    lui v0, 0x8A
    sw zero, -0x367C(v0)
L00523AAC:
    lw s5, 0x38(s3)
    andi s4, s0, 0x7
    lw s6, 0x3C(s3)
    andi s7, s0, 0x300
L00523ABC:
    lui v0, 0x8000
    beq s0, v0, L00523AE8
    nop
    lw v1, 0x0(s6)
    and v0, v1, s4
    beqz v0, L00523B40
    nop
    and v0, v1, s7
    beqz v0, L00523B40
    nop
    nop
L00523AE8:
    lw v1, 0x38(s3)
    lui v0, 0x8A
    subu v1, v1, s5
    sw v1, -0x3778(v0)
    lw v0, 0x0(s6)
    andi v0, v0, 0x200
    beqz v0, L00523B28
    nop
    daddu a0, s3, zero
    daddu a1, s6, zero
    daddu a2, s2, zero
    jal func_005233A0
    daddu a3, s1, zero
    b L00523B40
    nop
    nop
L00523B28:
    daddu a0, s3, zero
    daddu a1, s6, zero
    daddu a2, s2, zero
    jal func_00523640
    daddu a3, s1, zero
    nop
L00523B40:
    addiu s5, s5, -0x1
    bnez s5, L00523ABC
    addiu s6, s6, 0x14
    jal func_00523B80
    nop
L00523B54:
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
    addiu sp, sp, 0x90
}
#pragma schedule on

