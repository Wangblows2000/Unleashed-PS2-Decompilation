/* ASM FALLBACK: Squirrel refcounted SQObjectPtr/native-closure inlining not reproduced in C */
#include "common.h"
extern "C" void func_0013EAD0(void);
extern "C" void func_0013EB80(void);
extern "C" void func_001458A0(void);
extern "C" void func_00149E70(void);
extern "C" void func_0014ADD0(void);
extern "C" void func_0014B7D0(void);
#pragma schedule off
extern "C" asm void func_00145AF0(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    addiu a0, zero, 0x2C
    sq s1, 0x10(sp)
    daddu s3, zero, zero
    jal func_0013EAD0
    sq s0, 0x0(sp)
    daddu s2, v0, zero
    beql s2, zero, L00145DC4
    sw zero, 0x18(s2)
    daddu a0, s2, zero
    daddu a1, s5, zero
    jal func_0014ADD0
    daddu a2, zero, zero
    sw zero, 0x18(s2)
    b L00145DC4
    nop
L00145B50:
    jal func_0013EAD0
    addiu a0, zero, 0x48
    daddu s1, v0, zero
    beql s1, zero, L00145BE0
    lw v0, 0x8(s0)
    lui v0, 0x85
    lui a0, 0x85
    addiu v0, v0, -0x4E20
    lui v1, 0x85
    sw v0, 0x0(s1)
    addiu a0, a0, -0x4F60
    sw zero, 0x4(s1)
    lui v0, 0x100
    sw zero, 0x8(s1)
    addiu v1, v1, -0x4ED0
    sw a0, 0x0(s1)
    ori v0, v0, 0x1
    sw v1, 0x0(s1)
    addiu a0, s5, 0x3C
    sw zero, 0x1C(s1)
    daddu a1, s1, zero
    sw zero, 0x20(s1)
    sw zero, 0x24(s1)
    sw zero, 0x28(s1)
    sw zero, 0x2C(s1)
    sw zero, 0x30(s1)
    sw v0, 0x34(s1)
    sw zero, 0x38(s1)
    sw v0, 0x40(s1)
    sw zero, 0x44(s1)
    sw s6, 0x3C(s1)
    sw zero, 0xC(s1)
    sw zero, 0x10(s1)
    jal func_00149E70
    sw s5, 0x14(s1)
    lw v0, 0x8(s0)
L00145BE0:
    daddu a0, s5, zero
    sw v0, 0x18(s1)
    lw a1, 0x0(s0)
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x94(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00145C18
    sw a0, 0x90(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00145C18:
    lwc1 $f1, 0x44(s1)
    lw a0, 0x40(s1)
    lwc1 $f0, 0x94(sp)
    lw v1, 0x90(sp)
    lui v0, 0x800
    swc1 $f1, 0x9C(sp)
    swc1 $f0, 0x44(s1)
    and v0, v1, v0
    beqz v0, L00145C50
    sw v1, 0x40(s1)
    lw v1, 0x44(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00145C50:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L00145C88
    lw v1, 0x90(sp)
    lw a0, 0x9C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00145C84
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00145C84:
    lw v1, 0x90(sp)
L00145C88:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00145CC0
    lw a1, 0xC(s0)
    lw a0, 0x94(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00145CBC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00145CBC:
    lw a1, 0xC(s0)
L00145CC0:
    beql a1, zero, L00145CE4
    lw a1, 0x0(s0)
    jal func_001458A0
    addiu a0, s1, 0x1C
    bnez v0, L00145CE0
    nop
    b L00145DDC
    daddu v0, zero, zero
L00145CE0:
    lw a1, 0x0(s0)
L00145CE4:
    daddu a0, s5, zero
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x8C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L00145D14
    sw a0, 0x88(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L00145D14:
    lui v0, 0x800
    sw s1, 0x84(sp)
    ori v1, v0, 0x200
    and v0, v1, v0
    beqz v0, L00145D38
    sw v1, 0x80(sp)
    lw v0, 0x4(s1)
    addiu v0, v0, 0x1
    sw v0, 0x4(s1)
L00145D38:
    daddu a0, s2, zero
    addiu a1, sp, 0x88
    jal func_0014B7D0
    addiu a2, sp, 0x80
    lw v1, 0x80(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00145D88
    lw v1, 0x88(sp)
    lw v1, 0x84(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00145D84
    sw v0, 0x4(v1)
    lw a0, 0x84(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00145D84:
    lw v1, 0x88(sp)
L00145D88:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00145DC4
    addiu s3, s3, 0x1
    lw v1, 0x8C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00145DC0
    sw v0, 0x4(v1)
    lw a0, 0x8C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00145DC0:
    addiu s3, s3, 0x1
L00145DC4:
    sll v0, s3, 4
    addu s0, s4, v0
    lw v0, 0x0(s0)
    bnel v0, zero, L00145B50
    lw s6, 0x4(s0)
    daddu v0, s2, zero
L00145DDC:
    ld ra, 0x70(sp)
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

