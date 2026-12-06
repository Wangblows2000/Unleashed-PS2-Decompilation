/* ASM FALLBACK: 3 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00164070(void);
extern "C" void func_00168080(void);
extern "C" void func_0016D9A0(void);
extern "C" void func_001D1710(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void CCharacterProxy_Construct(void);
extern "C" void func_0025BDC0(void);
extern "C" void func_00266320(void);
extern "C" void CBoostCameraPlugin_Construct(void);
extern "C" void func_002B2FB0(void);
extern "C" void func_002B3CC0(void);
extern "C" void func_002D7800(void);
extern "C" void func_002D78D0(void);
extern "C" void Message_MsgGetForwardPathRunningInfo_MakeSharedPtr(void);
extern "C" void func_00517E30(void);
extern "C" void func_00552A30(void);
extern "C" void hkpSphereShape_Construct(void);
extern "C" void func_0067AFC8(void);
#pragma schedule off
extern "C" asm void CPlayer3DForwardCamera_vfunc04(void) {
    addiu sp, sp, -0x1F0
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x170
    jal func_00266320
    daddu a1, s0, zero
    lw v1, 0x174(sp)
    addiu v0, zero, 0x4
    bnel v1, v0, L002D733C
    sw zero, 0xFC(s1)
    lw v0, 0x180(sp)
    sw v0, 0xFC(s1)
L002D733C:
    lw v0, 0xFC(s1)
    bgezl v0, L002D7350
    lw v1, -0x67E0(gp)
    sw zero, 0xFC(s1)
    lw v1, -0x67E0(gp)
L002D7350:
    lw v0, 0xFC(s1)
    slt at, v0, v1
    bnel at, zero, L002D7368
    addiu a0, zero, 0xA0
    sw zero, 0xFC(s1)
    addiu a0, zero, 0xA0
L002D7368:
    jal func_000D6BD0
    nop
    beql v0, zero, L002D7384
    daddu a1, v0, zero
    jal CBoostCameraPlugin_Construct
    daddu a0, v0, zero
    daddu a1, v0, zero
L002D7384:
    jal func_002D78D0
    addiu a0, sp, 0x1C8
    addiu a0, sp, 0x1C8
    jal func_002B3CC0
    addiu a1, s1, 0x60
    addiu a0, sp, 0x1C8
    jal func_002B2FB0
    addiu a1, zero, -0x1
    lw v0, 0x60(s1)
    sw v0, 0x1E0(sp)
    lw v0, 0x64(s1)
    beqz v0, L002D73C8
    sw v0, 0x1E4(sp)
    lw v1, 0x1E4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002D73C8:
    addiu a0, s0, 0xE0
    jal func_00168080
    addiu a1, sp, 0x1E0
    lw s2, 0x1E4(sp)
    beql s2, zero, L002D7424
    addiu a0, zero, 0x1B0
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002D7420
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002D7420
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002D7420:
    addiu a0, zero, 0x1B0
L002D7424:
    jal func_000D6BD0
    nop
    daddu s2, v0, zero
    beql s2, zero, L002D749C
    daddu a1, s2, zero
    lw a0, -0x5018(gp)
    addiu a1, zero, 0x20
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x20
    daddu a2, v0, zero
    beqz a2, L002D7468
    sh v1, 0x4(v0)
    lwc1 $f12, -0x6820(gp)
    jal hkpSphereShape_Construct
    daddu a0, a2, zero
    daddu a2, v0, zero
L002D7468:
    beqz s0, L002D7474
    daddu a1, s0, zero
    addiu a1, s0, 0x20
L002D7474:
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
L002D749C:
    jal func_002D7800
    addiu a0, sp, 0x1C0
    addiu a0, sp, 0x1C0
    jal func_001D1710
    addiu a1, s1, 0x68
    addiu a0, sp, 0x1C0
    jal func_0016D9A0
    addiu a1, zero, -0x1
    jal func_0067AFC8
    lwc1 $f12, -0x7E68(gp)
    lw v1, 0x68(s1)
    lui v0, 0x3F80
    daddu a1, zero, zero
    swc1 $f0, 0x60(v1)
    sw zero, 0x80(s1)
    sw v0, 0x84(s1)
    sw zero, 0x88(s1)
    lw a0, -0x5028(gp)
    jal func_001ED790
    daddu a2, zero, zero
    lw s2, 0x344(s0)
    daddu s3, v0, zero
    addiu a0, sp, 0x1D8
    addiu a1, sp, 0x1EC
    addiu a2, s1, 0x90
    addiu a3, s1, 0xB0
    addiu t0, s1, 0xA0
    jal Message_MsgGetForwardPathRunningInfo_MakeSharedPtr
    addiu t1, s1, 0xC0
    lw v1, 0x1D8(sp)
    lw v0, 0x1DC(sp)
    sw v1, 0x1D0(sp)
    beqz v0, L002D7534
    sw v0, 0x1D4(sp)
    lw v1, 0x1D4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002D7534:
    lui a1, 0x7D
    daddu a3, s2, zero
    addiu a0, s0, 0x20
    addiu a1, a1, -0xDE0
    addiu a2, zero, 0xD3
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x1D0
    lw s2, 0x1D4(sp)
    beql s2, zero, L002D75A0
    lw s2, 0x1DC(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002D759C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002D759C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002D759C:
    lw s2, 0x1DC(sp)
L002D75A0:
    beqz s2, L002D75E8
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002D75E8
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002D75E8
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002D75E8:
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, 0x2A18
    sw zero, 0x130(sp)
    sw v0, 0x13C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x15C(sp)
    beqz s3, L002D7628
    nop
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0xD4(t9)
    jalr ra, t9
    addiu a1, sp, 0x130
L002D7628:
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x12C(sp)
    lui v0, 0x85
    sw zero, 0x100(sp)
    addiu v0, v0, 0x998
    sw v0, 0x10C(sp)
    addiu v0, sp, 0x120
    beqz s3, L002D766C
    sw v0, 0x110(sp)
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0xB8(t9)
    jalr ra, t9
    addiu a1, sp, 0x100
L002D766C:
    lw a2, 0x110(sp)
    addiu a0, sp, 0xC0
    jal func_000DB420
    addiu a1, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xD0
    sw v0, 0xCC(sp)
    jal func_000DB420
    addiu a2, s1, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x164
    sw v0, 0xBC(sp)
    jal func_00517E30
    sw v0, 0xAC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x14C
    jal func_00517E30
    sw v0, 0x9C(sp)
    addiu a0, sp, 0xF0
    addiu a1, sp, 0xA0
    jal func_000ED2F0
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x158
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    jal func_00517E30
    sw v0, 0xEC(sp)
    addiu a0, sp, 0xD0
    addiu a1, sp, 0xF0
    jal func_001F9310
    addiu a2, sp, 0xE0
    jal Vec3_Normalize
    addiu a0, sp, 0xD0
    addiu a0, sp, 0x150
    jal func_001F9300
    addiu a1, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xE0
    mov.s $f20, $f0
    sw v0, 0x8C(sp)
    addiu a2, sp, 0x80
    sw zero, 0x80(sp)
    sw zero, 0x84(sp)
    jal func_000DB420
    sw zero, 0x88(sp)
    mtc1 zero, $f0
    lui v0, 0x85
    c.lt.s $f0, $f20
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    bc1f L002D777C
    sw v0, 0x8C(sp)
    lui v1, 0xBF80
    addiu v0, zero, -0x1
    sw v1, 0xF0(s1)
    b L002D778C
    sw v0, 0xF4(s1)
L002D777C:
    lui v1, 0x3F80
    addiu v0, zero, 0x1
    sw v1, 0xF0(s1)
    sw v0, 0xF4(s1)
L002D778C:
    lui v0, 0x85
    sw zero, 0xF8(s1)
    addiu v0, v0, -0x5D40
    addiu a2, s0, 0x164
    addiu a0, sp, 0x60
    sw v0, 0xDC(sp)
    addiu a1, s1, 0x110
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    jal func_0025BDC0
    sw zero, 0x100(s1)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5D40
    addiu v1, v1, -0x59D0
    sw a0, 0x6C(sp)
    sw v1, 0x10C(sp)
    sw v1, 0x13C(sp)
    sw a0, 0x12C(sp)
    sw a0, 0x15C(sp)
    sw a0, 0x19C(sp)
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1F0
}
#pragma schedule on
/* CPlayer3DForwardCamera_vfunc04 was func_002D72F0 (address 0x002D72F0); evidence: analysis/naming/names.csv */
