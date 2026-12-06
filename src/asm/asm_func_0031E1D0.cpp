/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000FEA60(void);
extern "C" void func_0010BB70(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00194480(void);
extern "C" void func_00194770(void);
extern "C" void func_001DA790(void);
extern "C" void func_001EF220(void);
extern "C" void func_001EF2D0(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F93A0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F96E0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_001FA450(void);
extern "C" void func_001FD8A0(void);
extern "C" void func_001FE260(void);
extern "C" void func_001FE690(void);
extern "C" void Bitset128_ConstructWithBit(void);
extern "C" void func_001FEF90(void);
extern "C" void func_00201C00(void);
extern "C" void func_002527B0(void);
extern "C" void func_002F71D0(void);
extern "C" void GimPyramidCatch_SendMsgSetCatchingInfo(void);
extern "C" void Message_MsgSetYouAreCatched_MakeSharedPtr(void);
extern "C" void Message_MsgSetYouAreReleased_MakeSharedPtr(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_0031E1D0(void) {
    addiu sp, sp, -0x3F0
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a3, zero
    sq s2, 0x30(sp)
    daddu s3, t0, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    lw v1, 0x140(a0)
    beq v1, a2, L0031EB8C
    daddu s0, a1, zero
    beqz a2, L0031E334
    sw a2, 0x140(s1)
    jal Message_MsgSetYouAreCatched_MakeSharedPtr
    addiu a0, sp, 0x3B0
    lw v1, 0x3B0(sp)
    lw v0, 0x3B4(sp)
    sw v1, 0x3A8(sp)
    beqz v0, L0031E23C
    sw v0, 0x3AC(sp)
    lw v1, 0x3AC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0031E23C:
    lw a3, 0x154(s1)
    lui a1, 0x7D
    addiu a0, s0, 0x20
    addiu a1, a1, 0x3730
    addiu a2, zero, 0x112
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x3A8
    lw s3, 0x3AC(sp)
    beqz s3, L0031E2A4
    andi s2, v0, 0xFF
    ld v1, 0x0(s3)
    daddiu v1, v1, -0x1
    bnez v1, L0031E2A4
    sd v1, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v1, 0x8(s3)
    daddiu v1, v1, -0x1
    bnez v1, L0031E2A4
    sd v1, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L0031E2A4:
    lw s3, 0x3B4(sp)
    beqz s3, L0031E2F0
    nop
    ld v1, 0x0(s3)
    daddiu v1, v1, -0x1
    bnez v1, L0031E2F0
    sd v1, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v1, 0x8(s3)
    daddiu v1, v1, -0x1
    bnez v1, L0031E2F0
    sd v1, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L0031E2F0:
    beql s2, zero, L0031EB8C
    sw zero, 0x140(s1)
    daddu s2, zero, zero
    sll v0, s2, 3
L0031E300:
    lw a2, 0x150(s1)
    addu v0, v0, s2
    addiu a1, zero, 0x1
    sll v0, v0, 4
    addu v0, s0, v0
    jal func_002F71D0
    addiu a0, v0, 0x1E60
    addiu s2, s2, 0x1
    slti v1, s2, 0xC
    bnel v1, zero, L0031E300
    sll v0, s2, 3
    b L0031EB90
    ld ra, 0x60(sp)
L0031E334:
    lui v0, 0x85
    addiu a0, sp, 0x380
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x38C(sp)
    addiu a0, sp, 0x370
    jal func_001F9D00
    addiu a1, s1, 0x170
    lui v0, 0x85
    addiu a0, sp, 0x360
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x36C(sp)
    jal func_001EF220
    daddu a0, s0, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x350
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x35C(sp)
    addiu v0, zero, 0x3
    sw zero, 0x3E8(sp)
    addiu s2, zero, 0x1
    beq s4, v0, L0031E598
    sb zero, 0x3EF(sp)
    addiu v0, zero, 0x2
    beql s4, v0, L0031E54C
    addiu v0, zero, 0x2
    beq s4, s2, L0031E548
    nop
    beql s4, zero, L0031E3C0
    lwc1 $f2, 0x1370(s0)
    b L0031E638
    nop
L0031E3C0:
    lui v1, 0x85
    lwc1 $f1, 0x1374(s0)
    addiu v1, v1, -0x5D40
    lwc1 $f0, -0x7C18(gp)
    lui v0, 0x4040
    addiu a0, sp, 0x200
    addiu a1, s0, 0x80
    swc1 $f1, 0x384(sp)
    sw zero, 0x380(sp)
    swc1 $f2, 0x388(sp)
    addiu a2, sp, 0x210
    lw a3, 0x1410(s0)
    sw a3, 0x3E8(sp)
    swc1 $f0, 0x214(sp)
    sw v1, 0x21C(sp)
    sw v0, 0x218(sp)
    jal func_001DA790
    sw zero, 0x210(sp)
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x370
    jal func_000DB420
    addiu a2, sp, 0x200
    lui v0, 0x85
    addiu a0, s1, 0x170
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x370
    sw v0, 0x1FC(sp)
    sw v0, 0x20C(sp)
    jal func_001F9D70
    sw v0, 0x21C(sp)
    lui v0, 0x85
    daddu v1, s2, zero
    addiu v0, v0, -0x5D40
    sb v1, 0x3EF(sp)
    addiu a0, sp, 0x340
    jal func_001F94C0
    sw v0, 0x34C(sp)
    daddu a0, s0, zero
    jal func_002527B0
    addiu a1, sp, 0x340
    beqz v0, L0031E538
    nop
    lwc1 $f3, 0x340(sp)
    lui v0, 0x85
    lwc1 $f2, 0x370(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f1, 0x348(sp)
    sw v0, 0x33C(sp)
    lwc1 $f0, 0x378(sp)
    addiu a0, sp, 0x330
    sub.s $f2, $f3, $f2
    sw zero, 0x334(sp)
    sub.s $f0, $f1, $f0
    swc1 $f2, 0x330(sp)
    jal func_001F93A0
    swc1 $f0, 0x338(sp)
    lwc1 $f2, 0x1370(s0)
    lwc1 $f1, -0x7CAC(gp)
    div.s $f3, $f0, $f2
    nop
    nop
    c.lt.s $f3, $f1
    bc1fl L0031E4C8
    lwc1 $f1, 0x344(sp)
    b L0031E52C
    sw zero, 0x384(sp)
L0031E4C8:
    lui v0, 0xC1C4
    lwc1 $f0, 0x374(sp)
    mtc1 v0, $f2
    nop
    mul.s $f2, $f2, $f3
    sub.s $f1, $f1, $f0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    msub.s $f0, $f2, $f3
    div.s $f1, $f0, $f3
    nop
    lwc1 $f0, 0x164(s1)
    c.le.s $f1, $f0
    bc1tl L0031E510
    lui v0, 0xC080
    b L0031E528
    mov.s $f1, $f0
L0031E510:
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L0031E52C
    swc1 $f1, 0x384(sp)
    mov.s $f1, $f0
L0031E528:
    swc1 $f1, 0x384(sp)
L0031E52C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x33C(sp)
L0031E538:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0031E638
    sw v0, 0x34C(sp)
L0031E548:
    addiu v0, zero, 0x2
L0031E54C:
    bnel s3, v0, L0031E568
    lui v0, 0x3F80
    lui v0, 0xBF80
    sw zero, 0x380(sp)
    sw v0, 0x384(sp)
    b L0031E574
    sw zero, 0x388(sp)
L0031E568:
    sw zero, 0x380(sp)
    sw v0, 0x384(sp)
    sw zero, 0x388(sp)
L0031E574:
    addiu v1, zero, 0x1
    bnel s4, v1, L0031E58C
    lw v0, 0x1410(s0)
    sw zero, 0x3E8(sp)
    b L0031E638
    sb zero, 0x3EF(sp)
L0031E58C:
    sw v0, 0x3E8(sp)
    b L0031E638
    sb v1, 0x3EF(sp)
L0031E598:
    lwc1 $f1, 0x1378(s0)
    daddu a0, s0, zero
    lwc1 $f0, 0x137C(s0)
    swc1 $f0, 0x384(sp)
    sw zero, 0x380(sp)
    jal func_001EF220
    swc1 $f1, 0x388(sp)
    daddu a2, v0, zero
    addiu a0, sp, 0x320
    jal func_000ED2F0
    addiu a1, s1, 0x130
    lwc1 $f0, 0x328(sp)
    lwc1 $f13, 0x320(sp)
    jal func_0067B4B8
    neg.s $f12, $f0
    lwc1 $f1, -0x7C50(gp)
    addiu a0, sp, 0x1B0
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    jal func_001FA2C0
    addiu a1, v0, 0x4000
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x1B0
    jal func_001DA790
    addiu a2, sp, 0x380
    addiu a0, sp, 0x190
    addiu a1, sp, 0x360
    jal func_000DB420
    addiu a2, sp, 0x1A0
    lui a0, 0x85
    addiu v0, zero, 0x1
    addiu a0, a0, -0x5D40
    daddu s2, zero, zero
    sw a0, 0x19C(sp)
    sw a0, 0x1AC(sp)
    lw v1, 0x1414(s0)
    sw v1, 0x3E8(sp)
    sb v0, 0x3EF(sp)
    sw a0, 0x32C(sp)
L0031E638:
    beql s2, zero, L0031E69C
    lwc1 $f3, 0x14A4(s0)
    jal func_001EF2D0
    daddu a0, s0, zero
    daddu a1, v0, zero
    jal func_001F8A30
    addiu a0, sp, 0x150
    addiu a0, sp, 0x140
    addiu a1, sp, 0x150
    jal func_001DA790
    addiu a2, sp, 0x380
    addiu a0, sp, 0x130
    addiu a1, sp, 0x360
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    jal func_001EF2D0
    sw v0, 0x14C(sp)
    daddu a1, v0, zero
    jal func_001F8A30
    addiu a0, sp, 0x2E0
    lwc1 $f3, 0x14A4(s0)
L0031E69C:
    lwc1 $f2, -0x7C9C(gp)
    lwc1 $f0, -0x7CAC(gp)
    lwc1 $f1, 0x374(sp)
    add.s $f2, $f2, $f3
    add.s $f0, $f0, $f2
    c.lt.s $f1, $f0
    bc1fl L0031E6C4
    lwc1 $f0, -0x7D94(gp)
    swc1 $f0, 0x374(sp)
    lwc1 $f0, -0x7D94(gp)
L0031E6C4:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    daddu a0, s0, zero
    sw v0, 0x12C(sp)
    swc1 $f0, 0x124(sp)
    sw zero, 0x120(sp)
    jal func_001EF220
    sw zero, 0x128(sp)
    daddu a1, v0, zero
    addiu a0, sp, 0x2D0
    jal func_000ED300
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x2C0
    addiu v0, v0, -0x5D40
    sw v0, 0x12C(sp)
    jal func_001F94C0
    sw v0, 0x2CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2BC(sp)
    addiu a0, sp, 0x2A0
    addiu a1, sp, 0x370
    jal func_000ED2F0
    addiu a2, sp, 0x2D0
    jal Vec3_Normalize
    addiu a0, sp, 0x2A0
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    jal func_001F94C0
    sw v0, 0x29C(sp)
    addiu a0, sp, 0x3C8
    addiu a1, sp, 0x3E0
    jal func_00194770
    addiu a2, sp, 0x3DC
    lui v0, 0x3F80
    mtc1 v0, $f12
    nop
    c.lt.s $f20, $f12
    bc1fl L0031E7CC
    addiu a0, sp, 0xE0
    addiu v0, zero, 0x1
    beq s4, v0, L0031E7C8
    nop
    addiu a0, sp, 0x110
    jal func_0016F6D0
    addiu a1, sp, 0x2A0
    addiu a0, sp, 0x100
    addiu a1, sp, 0x370
    jal func_000ED2F0
    addiu a2, sp, 0x110
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x290
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    b L0031E7E4
    sw v0, 0x11C(sp)
L0031E7C8:
    addiu a0, sp, 0xE0
L0031E7CC:
    addiu a1, sp, 0x290
    jal func_000DB420
    addiu a2, sp, 0x2D0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
L0031E7E4:
    jal func_001FE690
    addiu a0, sp, 0xD0
    daddu s2, v0, zero
    addiu a0, sp, 0xC0
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x8
    lw a0, -0x4FC4(gp)
    daddu a1, s2, zero
    jal func_001FEF90
    daddu a2, v0, zero
    lwc1 $f12, 0x290(sp)
    lwc1 $f13, 0x294(sp)
    lwc1 $f14, 0x298(sp)
    jal func_001FA450
    addiu a0, sp, 0x250
    lw a0, 0x16C(s1)
    lui a1, 0x7C
    jal func_001FE260
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x3B8
    addiu a1, sp, 0x3D8
    jal func_00194770
    addiu a2, sp, 0x3D4
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x22C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x23C(sp)
    lw a0, 0x16C(s1)
    addiu a1, sp, 0x3B8
    addiu a2, sp, 0x290
    addiu a3, sp, 0x370
    addiu t0, zero, 0x1
    jal func_001FD8A0
    daddu s2, zero, zero
    lw v0, 0x3B8(sp)
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    bnez v0, L0031E9E0
    nop
    lw v0, 0x3C0(sp)
    b L0031E9D0
    sw v0, 0x3E4(sp)
L0031E8A4:
    beql s3, zero, L0031E9C8
    addiu a0, sp, 0x3E4
    jal func_00201C00
    daddu a0, s3, zero
    beql v0, zero, L0031E8DC
    lw v0, 0x3E4(sp)
    daddu a0, s3, zero
    jal func_00201C00
    lw s3, 0x154(s1)
    jal func_0010BB70
    daddu a0, v0, zero
    beq v0, s3, L0031E9C4
    nop
    lw v0, 0x3E4(sp)
L0031E8DC:
    addiu a0, sp, 0x80
    addiu a1, sp, 0x220
    addiu s2, v0, 0x10
    jal func_000DB420
    daddu a2, s2, zero
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x230
    sw v0, 0x8C(sp)
    jal func_000DB420
    addiu a2, s2, 0x10
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x230
    sw v0, 0x7C(sp)
    addiu a2, sp, 0x290
    lw v0, 0x20(s2)
    sw v0, 0x240(sp)
    lwc1 $f0, 0x24(s2)
    jal func_000ED2F0
    swc1 $f0, 0x244(sp)
    addiu a0, sp, 0x2A0
    jal func_001F96E0
    addiu a1, sp, 0xB0
    lwc1 $f1, -0x7DBC(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    c.lt.s $f0, $f1
    bc1f L0031E970
    sw v0, 0xBC(sp)
    addiu a0, s1, 0x170
    jal func_001F9D70
    addiu a1, sp, 0x290
    b L0031E9B0
    daddu a0, s1, zero
L0031E970:
    lwc1 $f12, -0x7C9C(gp)
    addiu a0, sp, 0xA0
    jal func_0016F6D0
    addiu a1, sp, 0x2A0
    addiu a0, sp, 0x90
    addiu a1, sp, 0x230
    jal func_000ED2F0
    addiu a2, sp, 0xA0
    addiu a0, s1, 0x170
    jal func_001F9D70
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    daddu a0, s1, zero
L0031E9B0:
    daddu a1, s0, zero
    jal GimPyramidCatch_SendMsgSetCatchingInfo
    addiu a2, s1, 0x170
    b L0031E9E0
    addiu s2, zero, 0x1
L0031E9C4:
    addiu a0, sp, 0x3E4
L0031E9C8:
    jal func_000FEA60
    nop
L0031E9D0:
    lw v1, 0x3E4(sp)
    addiu v0, sp, 0x3BC
    bnel v1, v0, L0031E8A4
    lw s3, 0x30(v1)
L0031E9E0:
    bnel s2, zero, L0031EA08
    lw a1, 0x3BC(sp)
    addiu a0, s1, 0x170
    jal func_001F9D70
    addiu a1, sp, 0x370
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal GimPyramidCatch_SendMsgSetCatchingInfo
    addiu a2, s1, 0x170
    lw a1, 0x3BC(sp)
L0031EA08:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x23C(sp)
    beqz a1, L0031EA24
    sw v0, 0x22C(sp)
    jal func_00194480
    addiu a0, sp, 0x3B8
L0031EA24:
    lw a1, 0x3CC(sp)
    beqz a1, L0031EA38
    nop
    jal func_00194480
    addiu a0, sp, 0x3C8
L0031EA38:
    lui v0, 0x85
    addiu a0, sp, 0x3A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x360
    sw v0, 0x29C(sp)
    addiu a2, sp, 0x3E8
    sw v0, 0x2AC(sp)
    addiu a3, sp, 0x3EF
    sw v0, 0x2BC(sp)
    sw v0, 0x2CC(sp)
    jal Message_MsgSetYouAreReleased_MakeSharedPtr
    sw v0, 0x2DC(sp)
    lw v1, 0x3A0(sp)
    lw v0, 0x3A4(sp)
    sw v1, 0x398(sp)
    beqz v0, L0031EA8C
    sw v0, 0x39C(sp)
    lw v1, 0x39C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0031EA8C:
    lw a3, 0x154(s1)
    lui a1, 0x7D
    addiu a0, s0, 0x20
    addiu a1, a1, 0x3730
    addiu a2, zero, 0x204
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x398
    lw s2, 0x39C(sp)
    beql s2, zero, L0031EAF8
    lw s2, 0x3A4(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0031EAF4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0031EAF4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0031EAF4:
    lw s2, 0x3A4(sp)
L0031EAF8:
    beql s2, zero, L0031EB44
    daddu s2, zero, zero
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0031EB40
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0031EB40
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0031EB40:
    daddu s2, zero, zero
L0031EB44:
    sll v0, s2, 3
L0031EB48:
    lw a2, 0x150(s1)
    addu v0, v0, s2
    daddu a1, zero, zero
    sll v0, v0, 4
    addu v0, s0, v0
    jal func_002F71D0
    addiu a0, v0, 0x1E60
    addiu s2, s2, 0x1
    slti v1, s2, 0xC
    bnel v1, zero, L0031EB48
    sll v0, s2, 3
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x35C(sp)
    sw v1, 0x36C(sp)
    sw v1, 0x37C(sp)
    sw v1, 0x38C(sp)
L0031EB8C:
    ld ra, 0x60(sp)
L0031EB90:
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x3F0
}
#pragma schedule on

