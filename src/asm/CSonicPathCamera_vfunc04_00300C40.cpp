/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D7590(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_00164070(void);
extern "C" void func_00164410(void);
extern "C" void func_00168080(void);
extern "C" void func_0016D9A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001D1710(void);
extern "C" void func_001ED790(void);
extern "C" void func_001EDAF0(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void CCharacterProxy_Construct(void);
extern "C" void func_002383A0(void);
extern "C" void func_002384D0(void);
extern "C" void func_00238B10(void);
extern "C" void func_00266320(void);
extern "C" void func_0027E7D0(void);
extern "C" void func_0027E7F0(void);
extern "C" void CBoostCameraPlugin_Construct(void);
extern "C" void func_002A9BE0(void);
extern "C" void func_002B2FB0(void);
extern "C" void func_002B3CC0(void);
extern "C" void func_003003E0(void);
extern "C" void func_00301590(void);
extern "C" void func_00301660(void);
extern "C" void func_00517E30(void);
extern "C" void func_00552A30(void);
extern "C" void hkpSphereShape_Construct(void);
extern "C" void func_0067AFC8(void);
#pragma schedule off
extern "C" asm void CSonicPathCamera_vfunc04(void) {
    addiu sp, sp, -0x400
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x380
    jal func_00266320
    daddu a1, s0, zero
    lw v1, 0x384(sp)
    addiu v0, zero, 0x7
    bnel v1, v0, L00300C8C
    addiu v0, zero, -0x1
    lw v0, 0x390(sp)
    b L00300C90
    sw v0, 0x60(s1)
L00300C8C:
    sw v0, 0x60(s1)
L00300C90:
    jal func_000D6BD0
    addiu a0, zero, 0xA0
    beql v0, zero, L00300CAC
    daddu a1, v0, zero
    jal CBoostCameraPlugin_Construct
    daddu a0, v0, zero
    daddu a1, v0, zero
L00300CAC:
    jal func_00301660
    addiu a0, sp, 0x3D8
    addiu a0, sp, 0x3D8
    jal func_002B3CC0
    addiu a1, s1, 0x80
    addiu a0, sp, 0x3D8
    jal func_002B2FB0
    addiu a1, zero, -0x1
    lw v0, 0x80(s1)
    sw v0, 0x3F0(sp)
    lw v0, 0x84(s1)
    beqz v0, L00300CF0
    sw v0, 0x3F4(sp)
    lw v1, 0x3F4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00300CF0:
    addiu a0, s0, 0xE0
    jal func_00168080
    addiu a1, sp, 0x3F0
    lw s2, 0x3F4(sp)
    beql s2, zero, L00300D4C
    addiu a0, zero, 0x1B0
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00300D48
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00300D48
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00300D48:
    addiu a0, zero, 0x1B0
L00300D4C:
    jal func_000D6BD0
    nop
    daddu s2, v0, zero
    beql s2, zero, L00300DC4
    daddu a1, s2, zero
    lw a0, -0x5018(gp)
    addiu a1, zero, 0x20
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x20
    daddu a2, v0, zero
    beqz a2, L00300D90
    sh v1, 0x4(v0)
    lwc1 $f12, -0x65FC(gp)
    jal hkpSphereShape_Construct
    daddu a0, a2, zero
    daddu a2, v0, zero
L00300D90:
    beqz s0, L00300D9C
    daddu a1, s0, zero
    addiu a1, s0, 0x20
L00300D9C:
    lui a3, 0x7C
    lw t1, -0x4F9C(gp)
    addiu a3, a3, 0x2DD0
    lui t0, 0x7C
    daddu a0, s2, zero
    addiu t0, t0, 0x2DC0
    jal CCharacterProxy_Construct
    daddu t2, a3, zero
    daddu s2, v0, zero
    daddu a1, s2, zero
L00300DC4:
    jal func_00301590
    addiu a0, sp, 0x3D0
    addiu a0, sp, 0x3D0
    jal func_001D1710
    addiu a1, s1, 0x88
    addiu a0, sp, 0x3D0
    jal func_0016D9A0
    addiu a1, zero, -0x1
    jal func_0067AFC8
    lwc1 $f12, -0x7E68(gp)
    lw v0, 0x88(s1)
    daddu a1, zero, zero
    swc1 $f0, 0x60(v0)
    lw a0, -0x5028(gp)
    jal func_001ED790
    daddu a2, zero, zero
    daddu s2, v0, zero
    addiu a0, sp, 0x370
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x37C(sp)
    lui v0, 0x85
    sw zero, 0x350(sp)
    addiu v0, v0, 0x2918
    sw v0, 0x35C(sp)
    addiu v0, sp, 0x370
    beqz s2, L00300E4C
    sw v0, 0x360(sp)
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0xB4(t9)
    jalr ra, t9
    addiu a1, sp, 0x350
L00300E4C:
    lw a2, 0x360(sp)
    addiu a0, sp, 0x200
    jal func_000DB420
    addiu a1, sp, 0x370
    lui v0, 0x85
    addiu a0, sp, 0x340
    addiu v0, v0, -0x5D40
    sw v0, 0x20C(sp)
    jal func_001F94C0
    sw v0, 0x34C(sp)
    lui v0, 0x85
    sw zero, 0x320(sp)
    addiu v0, v0, 0x998
    sw v0, 0x32C(sp)
    addiu v0, sp, 0x340
    beqz s2, L00300EA4
    sw v0, 0x330(sp)
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0xB8(t9)
    jalr ra, t9
    addiu a1, sp, 0x320
L00300EA4:
    lw a2, 0x330(sp)
    addiu a0, sp, 0x1F0
    jal func_000DB420
    addiu a1, sp, 0x340
    lui v0, 0x85
    addiu a0, sp, 0x310
    addiu v0, v0, -0x5D40
    sw v0, 0x1FC(sp)
    jal func_001F94C0
    sw v0, 0x31C(sp)
    lui v0, 0x85
    sw zero, 0x2F0(sp)
    addiu v0, v0, 0x2908
    sw v0, 0x2FC(sp)
    addiu v0, sp, 0x310
    beqz s2, L00300EFC
    sw v0, 0x300(sp)
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0xC4(t9)
    jalr ra, t9
    addiu a1, sp, 0x2F0
L00300EFC:
    lw a2, 0x300(sp)
    addiu a0, sp, 0x1E0
    jal func_000DB420
    addiu a1, sp, 0x310
    lui v0, 0x85
    sw zero, 0x2D0(sp)
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2D0
    sw v0, 0x1EC(sp)
    lui v0, 0x85
    sb zero, 0x2E0(sp)
    addiu v0, v0, -0x5090
    beqz s2, L00300F44
    sw v0, 0x2DC(sp)
    lw t9, 0x1C(s2)
    lw t9, 0xB0(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00300F44:
    lui v0, 0x85
    addiu a0, sp, 0x2B0
    addiu v0, v0, 0x1D80
    sw zero, 0x2A0(sp)
    sw v0, 0x2AC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2BC(sp)
    beql s2, zero, L00300F88
    lbu v0, 0x2E0(sp)
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0xD0(t9)
    jalr ra, t9
    addiu a1, sp, 0x2A0
    lbu v0, 0x2E0(sp)
L00300F88:
    beql v0, zero, L00300F9C
    lw a2, 0x60(s1)
    jal func_002A9BE0
    lw a0, 0x80(s1)
    lw a2, 0x60(s1)
L00300F9C:
    bltzl a2, L0030107C
    lw v0, 0x64(s1)
    lw a1, -0x5028(gp)
    jal func_001EDAF0
    addiu a0, sp, 0x3E8
    lw v0, 0x3E8(sp)
    sw v0, 0x64(s1)
    lw s2, 0x3EC(sp)
    lw v0, 0x68(s1)
    beql s2, v0, L00301030
    lw s2, 0x3EC(sp)
    beql s2, zero, L00300FE0
    lw s3, 0x68(s1)
    ld v0, 0x0(s2)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s2)
    lw s3, 0x68(s1)
L00300FE0:
    beql s3, zero, L0030102C
    sw s2, 0x68(s1)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00301028
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00301028
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00301028:
    sw s2, 0x68(s1)
L0030102C:
    lw s2, 0x3EC(sp)
L00301030:
    beqz s2, L00301078
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00301078
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00301078
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00301078:
    lw v0, 0x64(s1)
L0030107C:
    beql v0, zero, L0030108C
    sb zero, 0x6C(s1)
    addiu v0, zero, 0x1
    sb v0, 0x6C(s1)
L0030108C:
    sw zero, 0x70(s1)
    addiu v0, zero, 0x1
    lbu v1, 0x6C(s1)
    bnel v1, v0, L00301150
    sw zero, 0xA0(s1)
    lw a0, 0x64(s1)
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_00238B10
    addiu a1, sp, 0x370
    lw a0, 0x64(s1)
    jal func_002384D0
    mov.s $f12, $f0
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x29C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x28C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x27C(sp)
    lw a0, 0x64(s1)
    addiu a1, sp, 0x290
    addiu a2, sp, 0x280
    jal func_002383A0
    addiu a3, sp, 0x270
    addiu a0, sp, 0x270
    addiu a1, sp, 0x3FC
    jal func_000D7590
    addiu a2, sp, 0x3F8
    lwc1 $f0, 0x3F8(sp)
    lui v0, 0x3BB4
    mtc1 v0, $f1
    lui v0, 0x85
    cvt.s.w $f0, $f0
    addiu v0, v0, -0x5D40
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x70(s1)
    sw v0, 0x27C(sp)
    sw v0, 0x28C(sp)
    sw v0, 0x29C(sp)
    sw zero, 0xA0(s1)
L00301150:
    lui v0, 0x3F80
    sw v0, 0xA4(s1)
    addiu a0, s1, 0xB0
    jal func_001F94C0
    sw zero, 0xA8(s1)
    lwc1 $f0, 0x374(sp)
    addiu a0, s1, 0xD0
    swc1 $f0, 0xC0(s1)
    sw zero, 0xC4(s1)
    sb zero, 0xE0(s1)
    jal func_001F94C0
    sw zero, 0xE4(s1)
    lwc1 $f1, -0x7E84(gp)
    addiu a0, sp, 0x1D0
    lwc1 $f0, -0x6604(gp)
    addiu a1, s1, 0x90
    addiu a2, sp, 0x370
    mul.s $f0, $f1, $f0
    swc1 $f0, 0xC8(s1)
    jal func_000DB420
    sb zero, 0xE8(s1)
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    sw v0, 0x1DC(sp)
    jal func_001F94C0
    sw v0, 0x26C(sp)
    lui a1, 0x7C
    addiu a0, sp, 0x220
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x70(s1)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x220
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x260
    sw v0, 0x1CC(sp)
    addiu a2, sp, 0x1C0
    lui v0, 0x3F80
    sw zero, 0x1C0(sp)
    sw v0, 0x1C8(sp)
    jal func_000DB420
    sw zero, 0x1C4(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x220
    sw v0, 0x1BC(sp)
    addiu a2, sp, 0x260
    jal func_001FA590
    sw v0, 0x1CC(sp)
    addiu a0, sp, 0x190
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0x1A0
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x260
    lwc1 $f12, -0x6638(gp)
    sw v0, 0x19C(sp)
    jal func_0016F6D0
    sw v0, 0x1AC(sp)
    addiu a0, sp, 0x170
    addiu a1, s1, 0x90
    jal func_000ED2F0
    addiu a2, sp, 0x180
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x160
    sw v0, 0x16C(sp)
    lwc1 $f12, -0x6674(gp)
    lui v0, 0x3F80
    sw zero, 0x160(sp)
    sw v0, 0x164(sp)
    jal func_0016F6D0
    sw zero, 0x168(sp)
    addiu a0, sp, 0x210
    addiu a1, sp, 0x170
    jal func_000ED300
    addiu a2, sp, 0x150
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xF0
    sw v0, 0x15C(sp)
    addiu a2, sp, 0x210
    sw v0, 0x16C(sp)
    sw v0, 0x17C(sp)
    jal func_000DB420
    sw v0, 0x18C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x100
    sw v0, 0x14C(sp)
    jal func_000DB420
    addiu a2, s1, 0x90
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x210
    sw v0, 0x13C(sp)
    jal func_000ED2F0
    addiu a2, s1, 0x90
    jal func_001F93A0
    addiu a0, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x110
    swc1 $f0, 0xEC(s1)
    addiu v0, v0, -0x5D40
    sw v0, 0x12C(sp)
    addiu a1, s1, 0xF0
    jal func_001F9760
    sw v0, 0x11C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x100
    jal func_001F9760
    sw v0, 0x10C(sp)
    addiu a0, sp, 0x110
    jal func_003003E0
    addiu a1, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0x3E0
    swc1 $f0, 0x110(s1)
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    daddu a1, s1, zero
    jal func_00164410
    sw v0, 0x11C(sp)
    lw v1, 0x3E0(sp)
    lw s3, 0x3E4(sp)
    xor s2, v1, zero
    beqz s3, L003013D0
    sltiu s2, s2, 0x1
    ld v1, 0x0(s3)
    daddiu v1, v1, -0x1
    bnez v1, L003013D0
    sd v1, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v1, 0x8(s3)
    daddiu v1, v1, -0x1
    bnez v1, L003013D0
    sd v1, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003013D0:
    beql s2, zero, L0030152C
    sb zero, 0x74(s1)
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x14C
    jal func_00517E30
    sw v0, 0xFC(sp)
    jal func_000F6AF0
    daddu a0, s1, zero
    lui v0, 0x3F80
    addiu a0, sp, 0xE0
    mtc1 v0, $f1
    addiu a1, sp, 0xF0
    jal func_0016F6D0
    sub.s $f12, $f1, $f0
    jal func_000F6AF0
    daddu a0, s1, zero
    mov.s $f12, $f0
    addiu a0, sp, 0xD0
    jal func_0016F6D0
    addiu a1, sp, 0x210
    addiu a0, sp, 0xC0
    addiu a1, sp, 0xE0
    jal func_000ED300
    addiu a2, sp, 0xD0
    daddu a0, s0, zero
    jal func_0027E7F0
    addiu a1, sp, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x164
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    jal func_00517E30
    sw v0, 0xBC(sp)
    jal func_000F6AF0
    daddu a0, s1, zero
    lui v0, 0x3F80
    addiu a0, sp, 0xA0
    mtc1 v0, $f1
    addiu a1, sp, 0xB0
    jal func_0016F6D0
    sub.s $f12, $f1, $f0
    lwc1 $f1, -0x6674(gp)
    lui v0, 0x85
    lwc1 $f0, -0x6670(gp)
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    addiu a0, sp, 0x80
    lui v0, 0x3F80
    addiu a1, sp, 0x90
    sub.s $f12, $f1, $f0
    sw v0, 0x94(sp)
    sw zero, 0x90(sp)
    jal func_0016F6D0
    sw zero, 0x98(sp)
    addiu a0, sp, 0x70
    addiu a1, s1, 0x90
    jal func_000ED300
    addiu a2, sp, 0x80
    jal func_000F6AF0
    daddu a0, s1, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x60
    jal func_0016F6D0
    addiu a1, sp, 0x70
    addiu a0, sp, 0x50
    addiu a1, sp, 0xA0
    jal func_000ED300
    addiu a2, sp, 0x60
    daddu a0, s0, zero
    jal func_0027E7D0
    addiu a1, sp, 0x50
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x5C(sp)
    sw v1, 0x6C(sp)
    sw v1, 0x7C(sp)
    sw v1, 0x8C(sp)
    sw v1, 0x9C(sp)
    sw v1, 0xAC(sp)
    sw v1, 0xBC(sp)
    sb zero, 0x74(s1)
L0030152C:
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5D40
    sw zero, 0x78(s1)
    addiu v1, v1, -0x59D0
    sw a0, 0x21C(sp)
    sw a0, 0x26C(sp)
    sw a0, 0x2BC(sp)
    sw v1, 0x2AC(sp)
    sw v1, 0x2DC(sp)
    sw v1, 0x2FC(sp)
    sw a0, 0x31C(sp)
    sw v1, 0x32C(sp)
    sw v1, 0x35C(sp)
    sw a0, 0x34C(sp)
    sw a0, 0x37C(sp)
    sw a0, 0x3AC(sp)
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x400
}
#pragma schedule on
/* CSonicPathCamera_vfunc04 was func_00300C40 (address 0x00300C40); evidence: analysis/naming/names.csv */
