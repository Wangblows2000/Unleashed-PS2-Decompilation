/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00218A10(void);
extern "C" void func_002825F0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_00287870(void);
extern "C" void func_002C5C30(void);
extern "C" void func_00340820(void);
extern "C" void func_003422C0(void);
extern "C" void func_00346C30(void);
extern "C" void func_00501290(void);
extern "C" void func_0068E490(void);
extern "C" void func_0068E520(void);
extern "C" void func_0068F0B0(void);
extern "C" void func_00691740(void);
#pragma schedule off
extern "C" asm void func_00690C40(void) {
    addiu sp, sp, -0x90
    addiu v0, zero, 0x8
    sd ra, 0x40(sp)
    addiu v1, sp, 0x88
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    beqz v1, L00690C84
    swc1 $f20, 0x0(sp)
L00690C68:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L00690C68
    nop
L00690C84:
    lui v1, 0x83
    lui v0, 0x83
    lw s0, -0x16A8(v1)
    lw a1, -0x16C0(v0)
    sw s0, 0x88(sp)
    addiu v1, zero, 0x3
    sw a1, 0x8C(sp)
    lbu a0, 0x21(s1)
    beql a0, v1, L00690F9C
    lw a0, 0x5C(s1)
    addiu v0, zero, 0x2
    beql a0, v0, L00690F10
    lw a0, 0x60(s1)
    addiu v0, zero, 0x1
    beql a0, v0, L00690E28
    daddu a0, s1, zero
    beql a0, zero, L00690CD4
    sw v0, 0x24(s1)
    b L00691020
    lw a3, 0x24(s1)
L00690CD4:
    lw v1, 0x60(s1)
    lui v0, 0x83
    lw a2, -0x16D8(v0)
    lw a1, 0x2C(v1)
    jal func_00218A10
    addiu a0, sp, 0x80
    jal func_002864C0
    addiu a0, sp, 0x80
    lui a2, 0x83
    daddu a1, v0, zero
    addiu a0, sp, 0x60
    jal func_00287870
    addiu a2, a2, -0x1660
    jal func_002864C0
    addiu a0, sp, 0x60
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x68
    lwc1 $f1, 0x68(sp)
    lui v0, 0x85
    lwc1 $f0, 0x6C(sp)
    addiu v0, v0, 0x380
    sw v0, 0x60(sp)
    addiu a0, sp, 0x60
    swc1 $f1, 0x78(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0x7C(sp)
    jal func_002864C0
    addiu a0, sp, 0x80
    lui a2, 0x83
    daddu a1, v0, zero
    addiu a0, sp, 0x50
    jal func_00287870
    addiu a2, a2, -0x1658
    jal func_002864C0
    addiu a0, sp, 0x50
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x58
    lwc1 $f1, 0x58(sp)
    lui v0, 0x85
    lwc1 $f0, 0x5C(sp)
    addiu v0, v0, 0x380
    sw v0, 0x50(sp)
    addiu a0, sp, 0x50
    swc1 $f1, 0x70(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0x74(sp)
    lw a0, 0x5C(s1)
    lwc1 $f20, 0x7C(sp)
    daddu a1, zero, zero
    jal func_003422C0
    daddu a2, zero, zero
    lwc1 $f0, 0x74(sp)
    addiu a1, zero, 0x1
    lwc1 $f1, 0x70(sp)
    lw a0, 0x5C(s1)
    lwc1 $f12, 0x78(sp)
    daddu a3, v0, zero
    sub.s $f15, $f0, $f20
    daddu a2, zero, zero
    daddu t0, a1, zero
    daddu t1, zero, zero
    sub.s $f14, $f1, $f12
    jal func_00340820
    mov.s $f13, $f20
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    addiu v1, zero, 0x1
L00690E00:
    addu v0, s1, v1
    sb zero, 0x20(v0)
    addiu v1, v1, 0x1
    slti v0, v1, 0x4
    nop
    bnez v0, L00690E00
    nop
    addiu v0, zero, 0x1
    b L0069101C
    sb v0, 0x21(s1)
L00690E28:
    jal func_0068F0B0
    nop
    addiu v1, v0, -0x1
    sltiu at, v1, 0x2
    beql at, zero, L00690EE8
    addiu v1, zero, 0x3
    addiu v1, zero, 0x2
    bnel v0, v1, L00690E58
    lw v1, 0x24(s1)
    addiu v0, zero, 0x1
    sw v0, 0x24(s1)
    lw v1, 0x24(s1)
L00690E58:
    addiu v0, zero, 0x1
    bnel v1, v0, L00690E84
    lui v0, 0x1
    lui v0, 0x3
    daddu a1, zero, zero
    ori a0, v0, 0x4A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L00690E9C
    lw v0, 0x24(s1)
L00690E84:
    daddu a1, zero, zero
    ori a0, v0, 0x4A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    lw v0, 0x24(s1)
L00690E9C:
    lui a2, 0x83
    lw a0, 0x60(s1)
    addiu a2, a2, -0x1650
    sll v0, v0, 2
    addu v0, v0, sp
    lw a1, 0x88(v0)
    jal func_0068E490
    addiu a3, zero, 0x1
    addiu v1, zero, 0x1
L00690EC0:
    addu v0, s1, v1
    sb zero, 0x20(v0)
    addiu v1, v1, 0x1
    slti v0, v1, 0x4
    nop
    bnez v0, L00690EC0
    nop
    addiu v0, zero, 0x2
    b L0069101C
    sb v0, 0x21(s1)
L00690EE8:
    bne v0, v1, L0069101C
    nop
    lui v0, 0x9
    daddu a1, zero, zero
    ori a0, v0, 0x4A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L0069101C
    nop
L00690F10:
    lui a2, 0x83
    addiu a2, a2, -0x1650
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_0068E520
    daddu s2, zero, zero
    addiu v1, zero, 0x2
    bnel v0, v1, L00690F3C
    lw a0, 0x60(s1)
    daddiu s2, zero, 0x1
    lw a0, 0x60(s1)
L00690F3C:
    lui a2, 0x83
    daddu a1, s0, zero
    addiu a2, a2, -0x1650
    daddu a3, zero, zero
    jal func_0068E520
    daddu t0, zero, zero
    addiu v1, zero, 0x2
    bnel v0, v1, L00690F68
    andi v0, s2, 0xFF
    daddiu s2, zero, 0x1
    andi v0, s2, 0xFF
L00690F68:
    bnez v0, L0069101C
    nop
    addiu v1, zero, 0x1
L00690F74:
    addu v0, s1, v1
    sb zero, 0x20(v0)
    addiu v1, v1, 0x1
    slti v0, v1, 0x4
    nop
    bnez v0, L00690F74
    nop
    addiu v0, zero, 0x3
    b L0069101C
    sb v0, 0x21(s1)
L00690F9C:
    jal func_00346C30
    addiu a1, zero, 0x1
    lw v1, 0x24(s1)
    beql v1, zero, L00690FEC
    lw a0, 0x2C(s1)
    addiu v0, zero, 0x1
    beql v1, v0, L00690FC4
    daddu v1, zero, zero
    b L0069101C
    nop
L00690FC4:
    addu v0, s1, v1
    sb zero, 0x20(v0)
    addiu v1, v1, 0x1
    slti v0, v1, 0x4
    nop
    bnez v0, L00690FC4
    nop
    addiu v0, zero, 0x6
    b L0069101C
    sb v0, 0x20(s1)
L00690FEC:
    jal func_00501290
    nop
    daddu v1, zero, zero
L00690FF8:
    addu v0, s1, v1
    sb zero, 0x20(v0)
    addiu v1, v1, 0x1
    slti v0, v1, 0x4
    nop
    bnez v0, L00690FF8
    nop
    addiu v0, zero, 0x4
    sb v0, 0x20(s1)
L0069101C:
    lw a3, 0x24(s1)
L00691020:
    daddu a0, s1, zero
    addiu a1, sp, 0x88
    jal func_00691740
    addiu a2, zero, 0x2
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

