/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0051E810(void);
extern "C" void func_0051E9E0(void);
extern "C" void func_00523B80(void);
extern "C" void func_0052BC00(void);
extern "C" void func_0052C2E0(void);
extern "C" void func_0052C660(void);
extern "C" void func_005371C0(void);
#pragma schedule off
extern "C" asm void func_0052CA90(void) {
    addiu sp, sp, -0x90
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, t0, zero
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    lw v1, 0x38(a0)
    beqz v1, L0052CC70
    daddu s0, a3, zero
    jal func_0052BC00
    daddu a0, s4, zero
    bnel v0, zero, L0052CC74
    ld ra, 0x80(sp)
    lui v0, 0x8A
    lui v1, 0x8A
    sw s3, -0x376C(v0)
    addiu a0, zero, 0x1A
    lui v0, 0x8A
    sw s2, -0x3768(v1)
    sw s1, -0x3764(v0)
    lui v1, 0x8A
    lui v0, 0x8A
    sw s0, -0x3760(v1)
    sw s4, -0x375C(v0)
    addiu v1, zero, -0x1
    lui v0, 0x8A
    daddu a1, zero, zero
    sw v1, -0x3790(v0)
    lui v0, 0x8A
    jal func_005371C0
    sw v1, -0x3788(v0)
    lui v0, 0x8A
    lw v0, -0x36B0(v0)
    beqz v0, L0052CB90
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
L0052CB90:
    andi v0, s4, 0x100
    beql v0, zero, L0052CBAC
    andi v0, s4, 0x1000
    jal func_0051E9E0
    nop
    b L0052CBC0
    lw s4, 0x38(s3)
L0052CBAC:
    beqz v0, L0052CBBC
    nop
    jal func_0051E810
    nop
L0052CBBC:
    lw s4, 0x38(s3)
L0052CBC0:
    andi s6, s0, 0x7
    lw s5, 0x3C(s3)
    andi s7, s0, 0x300
L0052CBCC:
    lui v0, 0x8000
    beq s0, v0, L0052CBF8
    nop
    lw v1, 0x0(s5)
    and v0, v1, s6
    beqz v0, L0052CC50
    nop
    and v0, v1, s7
    beqz v0, L0052CC50
    nop
    nop
L0052CBF8:
    lw v1, 0x38(s3)
    lui v0, 0x8A
    subu v1, v1, s4
    sw v1, -0x3778(v0)
    lw v0, 0x0(s5)
    andi v0, v0, 0x200
    beqz v0, L0052CC38
    nop
    daddu a0, s3, zero
    daddu a1, s5, zero
    daddu a2, s2, zero
    jal func_0052C2E0
    daddu a3, s1, zero
    b L0052CC50
    nop
    nop
L0052CC38:
    daddu a0, s3, zero
    daddu a1, s5, zero
    daddu a2, s2, zero
    jal func_0052C660
    daddu a3, s1, zero
    nop
L0052CC50:
    addiu s4, s4, -0x1
    bnez s4, L0052CBCC
    addiu s5, s5, 0x14
    lui v1, 0x8A
    lui v0, 0x8A
    sw zero, -0x36E8(v1)
    jal func_00523B80
    sw zero, -0x36DC(v0)
L0052CC70:
    ld ra, 0x80(sp)
L0052CC74:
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

