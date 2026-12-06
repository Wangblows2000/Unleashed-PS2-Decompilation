/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_00164070(void);
extern "C" void func_00168080(void);
extern "C" void func_0016D9A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001D1710(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void CCharacterProxy_Construct(void);
extern "C" void func_00266320(void);
extern "C" void func_0027E7D0(void);
extern "C" void func_0027E7F0(void);
extern "C" void CBoostCameraPlugin_Construct(void);
extern "C" void func_002A9BE0(void);
extern "C" void func_002B2A60(void);
extern "C" void func_002B2F00(void);
extern "C" void func_002B2FB0(void);
extern "C" void func_002B3B00(void);
extern "C" void func_002B3BD0(void);
extern "C" void func_002B3C00(void);
extern "C" void func_002B3CC0(void);
extern "C" void func_002B3CF0(void);
extern "C" void CSonicFovAnimPlugin_Construct(void);
extern "C" void func_00517E30(void);
extern "C" void func_00552A30(void);
extern "C" void hkpSphereShape_Construct(void);
extern "C" void func_0067AFC8(void);
#pragma schedule off
extern "C" asm void CPlayer3DNormalCamera3_vfunc04(void) {
    addiu sp, sp, -0x340
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    daddu s1, v0, zero
    addiu a0, sp, 0x2C0
    jal func_00266320
    daddu a1, s1, zero
    lw v1, 0x2C4(sp)
    addiu v0, zero, 0x2
    bnel v1, v0, L002B3384
    sw zero, 0xD4(s2)
    lw v0, 0x2D0(sp)
    sw v0, 0xD4(s2)
L002B3384:
    jal func_000D6BD0
    addiu a0, zero, 0xA0
    beql v0, zero, L002B33A0
    daddu a1, v0, zero
    jal CBoostCameraPlugin_Construct
    daddu a0, v0, zero
    daddu a1, v0, zero
L002B33A0:
    jal func_002B3CF0
    addiu a0, sp, 0x328
    addiu a0, sp, 0x328
    jal func_002B3CC0
    addiu a1, s2, 0x60
    addiu a0, sp, 0x328
    jal func_002B2FB0
    addiu a1, zero, -0x1
    lw v0, 0x60(s2)
    sw v0, 0x338(sp)
    lw v0, 0x64(s2)
    beqz v0, L002B33E4
    sw v0, 0x33C(sp)
    lw v1, 0x33C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002B33E4:
    addiu a0, s1, 0xE0
    jal func_00168080
    addiu a1, sp, 0x338
    lw s0, 0x33C(sp)
    beql s0, zero, L002B3440
    addiu a0, zero, 0x54
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002B343C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002B343C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002B343C:
    addiu a0, zero, 0x54
L002B3440:
    jal func_000D6BD0
    nop
    beql v0, zero, L002B345C
    daddu a1, v0, zero
    jal CSonicFovAnimPlugin_Construct
    daddu a0, v0, zero
    daddu a1, v0, zero
L002B345C:
    jal func_002B3C00
    addiu a0, sp, 0x320
    addiu a0, sp, 0x320
    jal func_002B3BD0
    addiu a1, s2, 0x68
    addiu a0, sp, 0x320
    jal func_002B2F00
    addiu a1, zero, -0x1
    lw v0, 0x68(s2)
    sw v0, 0x330(sp)
    lw v0, 0x6C(s2)
    beqz v0, L002B34A0
    sw v0, 0x334(sp)
    lw v1, 0x334(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002B34A0:
    addiu a0, s1, 0xE0
    jal func_00168080
    addiu a1, sp, 0x330
    lw s0, 0x334(sp)
    beql s0, zero, L002B34FC
    addiu a0, zero, 0x1B0
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002B34F8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002B34F8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002B34F8:
    addiu a0, zero, 0x1B0
L002B34FC:
    jal func_000D6BD0
    nop
    daddu s0, v0, zero
    beql s0, zero, L002B3574
    daddu a1, s0, zero
    lw a0, -0x5018(gp)
    addiu a1, zero, 0x20
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x20
    daddu a2, v0, zero
    beqz a2, L002B3540
    sh v1, 0x4(v0)
    lwc1 $f12, -0x6A80(gp)
    jal hkpSphereShape_Construct
    daddu a0, a2, zero
    daddu a2, v0, zero
L002B3540:
    beqz s1, L002B354C
    daddu a1, s1, zero
    addiu a1, s1, 0x20
L002B354C:
    lui a3, 0x7C
    lw t1, -0x4F9C(gp)
    addiu a3, a3, 0x2DD0
    lui t0, 0x7C
    daddu a0, s0, zero
    addiu t0, t0, 0x2DC0
    jal CCharacterProxy_Construct
    daddu t2, a3, zero
    daddu s0, v0, zero
    daddu a1, s0, zero
L002B3574:
    jal func_002B3B00
    addiu a0, sp, 0x318
    addiu a0, sp, 0x318
    jal func_001D1710
    addiu a1, s2, 0x70
    addiu a0, sp, 0x318
    jal func_0016D9A0
    addiu a1, zero, -0x1
    jal func_0067AFC8
    lwc1 $f12, -0x7E68(gp)
    lw v0, 0x70(s2)
    daddu a1, zero, zero
    swc1 $f0, 0x60(v0)
    lw a0, -0x5028(gp)
    jal func_001ED790
    daddu a2, zero, zero
    daddu s0, v0, zero
    addiu a0, sp, 0x2B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2BC(sp)
    lui v0, 0x85
    sw zero, 0x290(sp)
    addiu v0, v0, 0x2918
    sw v0, 0x29C(sp)
    addiu v0, sp, 0x2B0
    beqz s0, L002B35FC
    sw v0, 0x2A0(sp)
    lw t9, 0x1C(s0)
    daddu a0, s0, zero
    lw t9, 0xB4(t9)
    jalr ra, t9
    addiu a1, sp, 0x290
L002B35FC:
    lw a2, 0x2A0(sp)
    addiu a0, sp, 0x1F0
    jal func_000DB420
    addiu a1, sp, 0x2B0
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    sw v0, 0x1FC(sp)
    jal func_001F94C0
    sw v0, 0x28C(sp)
    lui v0, 0x85
    sw zero, 0x260(sp)
    addiu v0, v0, 0x998
    sw v0, 0x26C(sp)
    addiu v0, sp, 0x280
    beqz s0, L002B3654
    sw v0, 0x270(sp)
    lw t9, 0x1C(s0)
    daddu a0, s0, zero
    lw t9, 0xB8(t9)
    jalr ra, t9
    addiu a1, sp, 0x260
L002B3654:
    lw a2, 0x270(sp)
    addiu a0, sp, 0x1E0
    jal func_000DB420
    addiu a1, sp, 0x280
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    sw v0, 0x1EC(sp)
    jal func_001F94C0
    sw v0, 0x25C(sp)
    lui v0, 0x85
    sw zero, 0x230(sp)
    addiu v0, v0, 0x2908
    sw v0, 0x23C(sp)
    addiu v0, sp, 0x250
    beqz s0, L002B36AC
    sw v0, 0x240(sp)
    lw t9, 0x1C(s0)
    daddu a0, s0, zero
    lw t9, 0xC4(t9)
    jalr ra, t9
    addiu a1, sp, 0x230
L002B36AC:
    lw a2, 0x240(sp)
    addiu a0, sp, 0x1D0
    jal func_000DB420
    addiu a1, sp, 0x250
    lui v0, 0x85
    sw zero, 0x210(sp)
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x210
    sw v0, 0x1DC(sp)
    lui v0, 0x85
    sb zero, 0x220(sp)
    addiu v0, v0, -0x5090
    beqz s0, L002B36F4
    sw v0, 0x21C(sp)
    lw t9, 0x1C(s0)
    lw t9, 0xB0(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002B36F4:
    lbu v0, 0x220(sp)
    beql v0, zero, L002B370C
    sw zero, 0x90(s2)
    jal func_002A9BE0
    lw a0, 0x60(s2)
    sw zero, 0x90(s2)
L002B370C:
    lui v0, 0x3F80
    sw v0, 0x94(s2)
    addiu a0, s2, 0xA0
    jal func_001F94C0
    sw zero, 0x98(s2)
    sw zero, 0xB4(s2)
    addiu a0, s2, 0xC0
    jal func_001F94C0
    sb zero, 0xD0(s2)
    lwc1 $f1, -0x7E84(gp)
    addiu a0, sp, 0x1C0
    lwc1 $f0, -0x6928(gp)
    addiu a1, s2, 0x80
    addiu a2, sp, 0x2B0
    mul.s $f0, $f1, $f0
    jal func_000DB420
    swc1 $f0, 0xB8(s2)
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x250
    lwc1 $f12, -0x6950(gp)
    jal func_0016F6D0
    sw v0, 0x1CC(sp)
    addiu a0, sp, 0x1A0
    addiu a1, s2, 0x80
    jal func_000ED2F0
    addiu a2, sp, 0x1B0
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x190
    sw v0, 0x19C(sp)
    lwc1 $f12, -0x69FC(gp)
    lui v0, 0x3F80
    sw zero, 0x190(sp)
    sw v0, 0x194(sp)
    jal func_0016F6D0
    sw zero, 0x198(sp)
    addiu a0, sp, 0x200
    addiu a1, sp, 0x1A0
    jal func_000ED300
    addiu a2, sp, 0x180
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xE0
    sw v0, 0x18C(sp)
    addiu a2, sp, 0x200
    sw v0, 0x19C(sp)
    sw v0, 0x1AC(sp)
    jal func_000DB420
    sw v0, 0x1BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xF0
    sw v0, 0x17C(sp)
    jal func_000DB420
    addiu a2, s2, 0x80
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x200
    sw v0, 0x16C(sp)
    jal func_000ED2F0
    addiu a2, s2, 0x80
    jal func_001F93A0
    addiu a0, sp, 0x150
    lui v0, 0x85
    addiu a0, sp, 0x140
    swc1 $f0, 0xD8(s2)
    addiu v0, v0, -0x5D40
    sw v0, 0x15C(sp)
    addiu a1, s2, 0xE0
    jal func_000ED2F0
    addiu a2, s2, 0xF0
    addiu a0, sp, 0x130
    addiu a1, s2, 0x100
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x110
    sw v0, 0x13C(sp)
    addiu a2, s2, 0x80
    jal func_000DB420
    sw v0, 0x14C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x120
    sw v0, 0x12C(sp)
    jal func_000DB420
    addiu a2, sp, 0x2B0
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xE0
    sw v0, 0x11C(sp)
    jal func_001F9760
    sw v0, 0x10C(sp)
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xF0
    jal func_001F9760
    sw v0, 0xFC(sp)
    addiu a0, sp, 0x100
    jal func_002B2A60
    addiu a1, sp, 0xF0
    lui v0, 0x85
    daddu a0, s2, zero
    swc1 $f0, 0x130(s2)
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    jal func_000F6AF0
    sw v0, 0x10C(sp)
    lui v1, 0x3F80
    mtc1 v1, $f1
    nop
    c.eq.s $f1, $f0
    bc1fl L002B3A54
    sw zero, 0x154(s2)
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x14C
    jal func_00517E30
    sw v0, 0xEC(sp)
    jal func_000F6AF0
    daddu a0, s2, zero
    lui v0, 0x3F80
    addiu a0, sp, 0xD0
    mtc1 v0, $f1
    addiu a1, sp, 0xE0
    jal func_0016F6D0
    sub.s $f12, $f1, $f0
    jal func_000F6AF0
    daddu a0, s2, zero
    mov.s $f12, $f0
    addiu a0, sp, 0xC0
    jal func_0016F6D0
    addiu a1, sp, 0x200
    addiu a0, sp, 0xB0
    addiu a1, sp, 0xD0
    jal func_000ED300
    addiu a2, sp, 0xC0
    daddu a0, s1, zero
    jal func_0027E7F0
    addiu a1, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x164
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    jal func_00517E30
    sw v0, 0xAC(sp)
    jal func_000F6AF0
    daddu a0, s2, zero
    lui v0, 0x3F80
    addiu a0, sp, 0x90
    mtc1 v0, $f1
    addiu a1, sp, 0xA0
    jal func_0016F6D0
    sub.s $f12, $f1, $f0
    lwc1 $f1, -0x69FC(gp)
    lui v0, 0x85
    lwc1 $f0, -0x69F8(gp)
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    addiu a0, sp, 0x70
    lui v0, 0x3F80
    addiu a1, sp, 0x80
    sub.s $f12, $f1, $f0
    sw v0, 0x84(sp)
    sw zero, 0x80(sp)
    jal func_0016F6D0
    sw zero, 0x88(sp)
    addiu a0, sp, 0x60
    addiu a1, s2, 0x80
    jal func_000ED300
    addiu a2, sp, 0x70
    jal func_000F6AF0
    daddu a0, s2, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x50
    jal func_0016F6D0
    addiu a1, sp, 0x60
    addiu a0, sp, 0x40
    addiu a1, sp, 0x90
    jal func_000ED300
    addiu a2, sp, 0x50
    daddu a0, s1, zero
    jal func_0027E7D0
    addiu a1, sp, 0x40
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    sw v1, 0x5C(sp)
    sw v1, 0x6C(sp)
    sw v1, 0x7C(sp)
    sw v1, 0x8C(sp)
    sw v1, 0x9C(sp)
    sw v1, 0xAC(sp)
    sw zero, 0x154(s2)
L002B3A54:
    lui a0, 0x85
    sw zero, 0x158(s2)
    lui v1, 0x85
    sw zero, 0x15C(s2)
    addiu a0, a0, -0x5D40
    sw zero, 0x160(s2)
    addiu v1, v1, -0x59D0
    sw zero, 0x164(s2)
    sw zero, 0x168(s2)
    sw zero, 0x16C(s2)
    lwc1 $f0, 0x2B4(sp)
    swc1 $f0, 0x170(s2)
    sb zero, 0x174(s2)
    sw zero, 0x178(s2)
    sw zero, 0x17C(s2)
    sw zero, 0x180(s2)
    lbu a1, 0x220(sp)
    sb a1, 0x184(s2)
    sw zero, 0x188(s2)
    sw zero, 0x18C(s2)
    sw zero, 0x190(s2)
    sw zero, 0x194(s2)
    sb zero, 0x198(s2)
    sw zero, 0x19C(s2)
    sw zero, 0x1A0(s2)
    sw a0, 0x20C(sp)
    sw v1, 0x21C(sp)
    sw v1, 0x23C(sp)
    sw a0, 0x25C(sp)
    sw v1, 0x26C(sp)
    sw v1, 0x29C(sp)
    sw a0, 0x28C(sp)
    sw a0, 0x2BC(sp)
    sw a0, 0x2EC(sp)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x340
}
#pragma schedule on
/* CPlayer3DNormalCamera3_vfunc04 was func_002B3340 (address 0x002B3340); evidence: analysis/naming/names.csv */
