/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0013EAD0(void);
extern "C" void SQTable_Construct(void);
#pragma schedule off
extern "C" asm void func_001366E0(void) {
    addiu sp, sp, -0x90
    lui v0, 0x100
    sd ra, 0x60(sp)
    ori v0, v0, 0x1
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    daddu s1, a3, zero
    sw zero, 0x4(a0)
    daddu s0, t0, zero
    sw zero, 0x8(a0)
    sw zero, 0xC(a0)
    sw zero, 0x10(a0)
    sw zero, 0x14(a0)
    sw zero, 0x18(a0)
    sw zero, 0x24(a0)
    sw zero, 0x28(a0)
    sw zero, 0x2C(a0)
    sw zero, 0x30(a0)
    sw zero, 0x34(a0)
    sw zero, 0x38(a0)
    sw zero, 0x3C(a0)
    sw zero, 0x40(a0)
    sw zero, 0x44(a0)
    sw zero, 0x48(a0)
    sw zero, 0x4C(a0)
    sw zero, 0x50(a0)
    sw zero, 0x54(a0)
    sw zero, 0x58(a0)
    sw zero, 0x5C(a0)
    sw zero, 0x60(a0)
    sw zero, 0x64(a0)
    sw zero, 0x68(a0)
    sw zero, 0x6C(a0)
    sw zero, 0x70(a0)
    sw zero, 0x74(a0)
    sw v0, 0x78(a0)
    sw zero, 0x7C(a0)
    sw v0, 0x80(a0)
    sw zero, 0x84(a0)
    sw v0, 0x88(a0)
    sw zero, 0x8C(a0)
    sw v0, 0x90(a0)
    sw zero, 0x94(a0)
    sw zero, 0x9C(a0)
    sw zero, 0xA0(a0)
    sw zero, 0xA4(a0)
    sw zero, 0xAC(a0)
    sw zero, 0xB0(a0)
    sw zero, 0xB4(a0)
    sw zero, 0xB8(a0)
    sw zero, 0xBC(a0)
    sw zero, 0xC0(a0)
    sw zero, 0xD4(a0)
    sw zero, 0xD8(a0)
    sw zero, 0xDC(a0)
    sw zero, 0x98(a0)
    jal func_0013EAD0
    addiu a0, zero, 0x2C
    daddu s5, v0, zero
    beql s5, zero, L00136804
    lui v0, 0xA00
    daddu a0, s5, zero
    daddu a1, s3, zero
    jal SQTable_Construct
    daddu a2, zero, zero
    lui v0, 0xA00
L00136804:
    sw zero, 0x18(s5)
    ori v1, v0, 0x20
    sw s5, 0x84(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0013682C
    sw v1, 0x80(sp)
    lw v0, 0x4(s5)
    addiu v0, v0, 0x1
    sw v0, 0x4(s5)
L0013682C:
    lwc1 $f1, 0x7C(s4)
    lw a0, 0x78(s4)
    lwc1 $f0, 0x84(sp)
    lw v1, 0x80(sp)
    lui v0, 0x800
    swc1 $f1, 0x8C(sp)
    swc1 $f0, 0x7C(s4)
    and v0, v1, v0
    beqz v0, L00136864
    sw v1, 0x78(s4)
    lw v1, 0x7C(s4)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00136864:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0013689C
    lw v1, 0x80(sp)
    lw a0, 0x8C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00136898
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00136898:
    lw v1, 0x80(sp)
L0013689C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001368D4
    addiu a0, zero, 0x2C
    lw a0, 0x84(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001368D0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001368D0:
    addiu a0, zero, 0x2C
L001368D4:
    jal func_0013EAD0
    nop
    daddu s5, v0, zero
    beql s5, zero, L001368FC
    lui v0, 0xA00
    daddu a0, s5, zero
    daddu a1, s3, zero
    jal SQTable_Construct
    daddu a2, zero, zero
    lui v0, 0xA00
L001368FC:
    sw zero, 0x18(s5)
    ori v1, v0, 0x20
    sw s5, 0x7C(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00136924
    sw v1, 0x78(sp)
    lw v0, 0x4(s5)
    addiu v0, v0, 0x1
    sw v0, 0x4(s5)
L00136924:
    lwc1 $f1, 0x84(s4)
    lw a0, 0x80(s4)
    lwc1 $f0, 0x7C(sp)
    lw v1, 0x78(sp)
    lui v0, 0x800
    swc1 $f1, 0x88(sp)
    swc1 $f0, 0x84(s4)
    and v0, v1, v0
    beqz v0, L0013695C
    sw v1, 0x80(s4)
    lw v1, 0x84(s4)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0013695C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00136994
    lw v1, 0x78(sp)
    lw a0, 0x88(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00136990
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00136990:
    lw v1, 0x78(sp)
L00136994:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001369CC
    sw s3, 0xD0(s4)
    lw a0, 0x7C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001369C8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001369C8:
    sw s3, 0xD0(s4)
L001369CC:
    addiu v1, zero, 0x1
    sw zero, 0xC4(s4)
    daddu v0, s4, zero
    sb v1, 0xCC(s4)
    sw s2, 0xA8(s4)
    sw zero, 0x1C(s4)
    sw zero, 0xC8(s4)
    sw zero, 0x0(s4)
    sb zero, 0x20(s4)
    sw s1, 0xE0(s4)
    sw s0, 0xE4(s4)
    sb zero, 0x21(s4)
    ld ra, 0x60(sp)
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

