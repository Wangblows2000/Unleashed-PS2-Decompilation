/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void Matrix4_Multiply(void);
extern "C" void func_0051E640(void);
extern "C" void func_00522D50(void);
extern "C" void func_00523060(void);
extern "C" void func_00523300(void);
extern "C" void func_00523900(void);
extern "C" void func_0052F940(void);
extern "C" void func_00533220(void);
extern "C" void func_00536A60(void);
#pragma schedule off
extern "C" asm void func_00533680(void) {
    addiu sp, sp, -0x130
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, a1, zero
    sq s6, 0x60(sp)
    daddu s7, a0, zero
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, zero, zero
    sq s0, 0x0(sp)
    lw v1, 0x4(a1)
    lw s3, 0x8(a1)
    sw a2, 0xAC(sp)
    sw a3, 0xA8(sp)
    sw t0, 0xA4(sp)
    blez v1, L00533980
    sw t1, 0xA0(sp)
L005336D4:
    lui v1, 0x8A
    lui v0, 0x8A
    sw s2, -0x377C(v1)
    lw v1, 0x10(s3)
    sw v1, -0x3780(v0)
    lw a1, 0x0(fp)
    jal func_00523900
    daddu a0, zero, zero
    lui v0, 0x8A
    lui v1, 0x8A
    lw a0, -0x3790(v0)
    lui t0, 0x8A
    lui a2, 0x8A
    lui a3, 0x8A
    lui a1, 0x8A
    sw a0, -0x378C(v1)
    lui v0, 0x8A
    lw t2, 0x18(s3)
    lui a0, 0x8A
    lw t1, -0x3788(v0)
    lui v1, 0x8A
    addiu a0, a0, -0x3790
    sw t2, -0x3790(t0)
    lw t0, 0x14(s7)
    sll t2, t2, 3
    lui v0, 0x8A
    sw t1, -0x3784(a2)
    addu a2, t0, t2
    sw a2, -0x3774(a3)
    lw a2, 0x1C(s3)
    sw a2, -0x3788(a1)
    lw a1, 0x1C(s7)
    sll a2, a2, 3
    addu a1, a1, a2
    sw zero, -0x3758(v0)
    jal func_00522D50
    sw a1, -0x3770(v1)
    beqz v0, L00533968
    nop
    lui v1, 0x8A
    lui a0, 0x8A
    lw a1, -0x36CC(v1)
    lw a0, -0x36C8(a0)
    lui v1, 0x8A
    or a0, a1, a0
    sw a0, -0x36CC(v1)
    lw v1, 0xA4(sp)
    blez v1, L00533968
    daddu s1, zero, zero
    lw s0, 0xAC(sp)
    lw s6, 0xA8(sp)
    daddu s5, s0, zero
    nop
L005337A8:
    lw v1, 0xA0(sp)
    beqz v1, L005337C0
    nop
    b L005337D0
    daddu s4, s0, zero
    nop
L005337C0:
    lw s4, 0x0(s5)
    beqz s4, L00533948
    nop
    nop
L005337D0:
    lui v0, 0x8A
    sw s4, -0x3768(v0)
    lw v0, 0xA8(sp)
    bnel v0, zero, L005337E8
    lw v1, 0x0(s6)
    daddu v1, zero, zero
L005337E8:
    lui v0, 0x8A
    beqz v1, L0053380C
    sw v1, -0x3764(v0)
    lui v0, 0x8A
    lw v0, -0x3780(v0)
    sll v0, v0, 2
    addu v0, v1, v0
    b L00533810
    lw a0, 0x0(v0)
L0053380C:
    daddu a0, zero, zero
L00533810:
    jal func_00533220
    nop
    bnez v0, L00533948
    nop
    lui v0, 0x8A
    lw v0, -0x36EC(v0)
    bnez v0, L00533850
    nop
    lui a1, 0x77
    addiu a0, sp, 0xB0
    addiu a1, a1, -0x7410
    jal Matrix4_Multiply
    daddu a2, s4, zero
    jal func_00523300
    addiu a0, sp, 0xB0
    nop
L00533850:
    lui a1, 0x8A
    addiu a0, sp, 0xF0
    addiu a1, a1, -0x3920
    jal Matrix4_Multiply
    daddu a2, s4, zero
    addiu a0, zero, 0x1
    jal func_00536A60
    addiu a1, sp, 0xF0
    lui v0, 0x8A
    addiu a1, zero, 0x2
    lw v0, -0x36C8(v0)
    andi v1, v0, 0x1F
    beq v1, a1, L005338F8
    nop
    addiu v0, zero, 0x3
    beq v1, v0, L005338E0
    nop
    addiu v0, zero, 0x8
    beq v1, v0, L005338D0
    nop
    addiu v0, zero, 0x10
    beq v1, v0, L005338B8
    nop
    b L00533908
    nop
    nop
L005338B8:
    lw v0, -0x56EC(gp)
    jalr ra, v0
    daddu a0, s4, zero
    b L00533908
    nop
    nop
L005338D0:
    jal func_0051E640
    daddu a0, s4, zero
    b L00533908
    nop
L005338E0:
    daddu a1, v0, zero
    lw v0, -0x56EC(gp)
    jalr ra, v0
    daddu a0, s4, zero
    b L00533908
    nop
L005338F8:
    daddu a0, s4, zero
    jal func_0051E640
    addiu a1, zero, 0x3
    nop
L00533908:
    lui v0, 0x8A
    lw a0, -0x3770(v0)
    lw v1, 0x0(a0)
    lui v0, 0xFF
    and v0, v1, v0
    beqz v0, L00533940
    nop
    lw v1, 0x20(s3)
    lw v0, 0x24(s7)
    sll v1, v1, 3
    jal func_0052F940
    addu a1, v0, v1
    b L00533948
    nop
L00533940:
    jal func_00523060
    nop
L00533948:
    lw v1, 0xA4(sp)
    addiu s1, s1, 0x1
    addiu s0, s0, 0x40
    addiu s5, s5, 0x4
    slt v1, s1, v1
    bnez v1, L005337A8
    addiu s6, s6, 0x4
    nop
L00533968:
    lw v1, 0x4(fp)
    addiu s2, s2, 0x1
    slt v1, s2, v1
    bnez v1, L005336D4
    addiu s3, s3, 0x24
    nop
L00533980:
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
    addiu sp, sp, 0x130
}
#pragma schedule on

