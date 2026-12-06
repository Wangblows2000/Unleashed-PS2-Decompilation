/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000F3E00(void);
extern "C" void List_InsertPtr(void);
extern "C" void func_00198740(void);
extern "C" void CPlayerSpeedPosture3DStandard_MakeSharedPtr_MakeFunction0(void);
extern "C" void CPlayerSpeedPosture3DAir_MakeSharedPtr_MakeFunction0(void);
extern "C" void CPlayerSpeedPosture3DVerticalAir_MakeSharedPtr_MakeFunction0(void);
extern "C" void TPostureBrake_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0(void);
extern "C" void TPostureStop_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPosture3DSliding_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureGrind_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureDrift_MakeSharedPtr_MakeFunction0(void);
extern "C" void CPlayerSpeedPostureReference_MakeSharedPtr_MakeFunction0(void);
extern "C" void CPlayerSpeedPostureStopAndIgnoreTerrain_MakeSharedPtr_MakeFunction0(void);
extern "C" void TPostureLightSpeedDash_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureQuickStepPath_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureGrindJump_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureGrindJumpConstant_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureGrindSideJump_MakeSharedPtr_MakeFunction0(void);
extern "C" void TPostureShoesSliding_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0(void);
extern "C" void TPostureWallJumpReady_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0(void);
extern "C" void TPostureWallWalkReady_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0(void);
extern "C" void TPostureExternalTakeObject_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPosture3DBobsleigh_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureForwardAutoRun_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureForwardAutoRunConst_MakeSharedPtr_MakeFunction0(void);
extern "C" void CPlayerSpeedPostureStop3D_MakeSharedPtr_MakeFunction0(void);
#pragma schedule off
extern "C" asm void Sonic_RegisterPostures(void) {
    addiu sp, sp, -0x450
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    jal func_00198740
    sq s0, 0x0(sp)
    addiu a0, zero, 0x18
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L0019797C
    nop
    jal CPlayerSpeedPosture3DStandard_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x310
    lw a1, -0x72D0(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x310
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L0019797C:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x3EC
    sw v0, 0x3E8(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x3E8
    addiu a3, sp, 0x44C
    jal List_InsertPtr
    sw s0, 0x44C(sp)
    beql s1, zero, L001979DC
    addiu a0, zero, 0x18
    lw v0, 0x310(sp)
    beqz v0, L001979D8
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L001979D8
    sw zero, 0x310(sp)
    addiu a0, sp, 0x314
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x310(sp)
L001979D8:
    addiu a0, zero, 0x18
L001979DC:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00197A10
    nop
    jal CPlayerSpeedPosture3DAir_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x2F0
    lw a1, -0x72CC(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x2F0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00197A10:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x3E4
    sw v0, 0x3E0(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x3E0
    addiu a3, sp, 0x448
    jal List_InsertPtr
    sw s0, 0x448(sp)
    beql s1, zero, L00197A70
    addiu a0, zero, 0x18
    lw v0, 0x2F0(sp)
    beqz v0, L00197A6C
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00197A6C
    sw zero, 0x2F0(sp)
    addiu a0, sp, 0x2F4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x2F0(sp)
L00197A6C:
    addiu a0, zero, 0x18
L00197A70:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00197AA4
    nop
    jal CPlayerSpeedPosture3DVerticalAir_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x2D0
    lw a1, -0x72C8(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x2D0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00197AA4:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x3DC
    sw v0, 0x3D8(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x3D8
    addiu a3, sp, 0x444
    jal List_InsertPtr
    sw s0, 0x444(sp)
    beql s1, zero, L00197B04
    addiu a0, zero, 0x18
    lw v0, 0x2D0(sp)
    beqz v0, L00197B00
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00197B00
    sw zero, 0x2D0(sp)
    addiu a0, sp, 0x2D4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x2D0(sp)
L00197B00:
    addiu a0, zero, 0x18
L00197B04:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00197B38
    nop
    jal TPostureBrake_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x2B0
    lw a1, -0x72C4(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x2B0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00197B38:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x3D4
    sw v0, 0x3D0(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x3D0
    addiu a3, sp, 0x440
    jal List_InsertPtr
    sw s0, 0x440(sp)
    beql s1, zero, L00197B98
    addiu a0, zero, 0x18
    lw v0, 0x2B0(sp)
    beqz v0, L00197B94
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00197B94
    sw zero, 0x2B0(sp)
    addiu a0, sp, 0x2B4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x2B0(sp)
L00197B94:
    addiu a0, zero, 0x18
L00197B98:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00197BCC
    nop
    jal TPostureStop_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x290
    lw a1, -0x72C0(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x290
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00197BCC:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x3CC
    sw v0, 0x3C8(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x3C8
    addiu a3, sp, 0x43C
    jal List_InsertPtr
    sw s0, 0x43C(sp)
    beql s1, zero, L00197C2C
    addiu a0, zero, 0x18
    lw v0, 0x290(sp)
    beqz v0, L00197C28
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00197C28
    sw zero, 0x290(sp)
    addiu a0, sp, 0x294
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x290(sp)
L00197C28:
    addiu a0, zero, 0x18
L00197C2C:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00197C60
    nop
    jal CSonicPosture3DSliding_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x270
    lw a1, -0x72A8(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x270
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00197C60:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x3C4
    sw v0, 0x3C0(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x3C0
    addiu a3, sp, 0x438
    jal List_InsertPtr
    sw s0, 0x438(sp)
    beql s1, zero, L00197CC0
    addiu a0, zero, 0x18
    lw v0, 0x270(sp)
    beqz v0, L00197CBC
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00197CBC
    sw zero, 0x270(sp)
    addiu a0, sp, 0x274
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x270(sp)
L00197CBC:
    addiu a0, zero, 0x18
L00197CC0:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00197CF4
    nop
    jal CSonicPostureGrind_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x250
    lw a1, -0x72A4(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x250
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00197CF4:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x3BC
    sw v0, 0x3B8(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x3B8
    addiu a3, sp, 0x434
    jal List_InsertPtr
    sw s0, 0x434(sp)
    beql s1, zero, L00197D54
    addiu a0, zero, 0x18
    lw v0, 0x250(sp)
    beqz v0, L00197D50
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00197D50
    sw zero, 0x250(sp)
    addiu a0, sp, 0x254
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x250(sp)
L00197D50:
    addiu a0, zero, 0x18
L00197D54:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00197D88
    nop
    jal CSonicPostureDrift_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x230
    lw a1, -0x72A0(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x230
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00197D88:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x3B4
    sw v0, 0x3B0(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x3B0
    addiu a3, sp, 0x430
    jal List_InsertPtr
    sw s0, 0x430(sp)
    beql s1, zero, L00197DE8
    addiu a0, zero, 0x18
    lw v0, 0x230(sp)
    beqz v0, L00197DE4
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00197DE4
    sw zero, 0x230(sp)
    addiu a0, sp, 0x234
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x230(sp)
L00197DE4:
    addiu a0, zero, 0x18
L00197DE8:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00197E1C
    nop
    jal CPlayerSpeedPostureReference_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x210
    lw a1, -0x72BC(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x210
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00197E1C:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x3AC
    sw v0, 0x3A8(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x3A8
    addiu a3, sp, 0x42C
    jal List_InsertPtr
    sw s0, 0x42C(sp)
    beql s1, zero, L00197E7C
    addiu a0, zero, 0x18
    lw v0, 0x210(sp)
    beqz v0, L00197E78
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00197E78
    sw zero, 0x210(sp)
    addiu a0, sp, 0x214
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x210(sp)
L00197E78:
    addiu a0, zero, 0x18
L00197E7C:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00197EB0
    nop
    jal CPlayerSpeedPostureStopAndIgnoreTerrain_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x1F0
    lw a1, -0x72B8(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x1F0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00197EB0:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x3A4
    sw v0, 0x3A0(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x3A0
    addiu a3, sp, 0x428
    jal List_InsertPtr
    sw s0, 0x428(sp)
    beql s1, zero, L00197F10
    addiu a0, zero, 0x18
    lw v0, 0x1F0(sp)
    beqz v0, L00197F0C
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00197F0C
    sw zero, 0x1F0(sp)
    addiu a0, sp, 0x1F4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x1F0(sp)
L00197F0C:
    addiu a0, zero, 0x18
L00197F10:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00197F44
    nop
    jal TPostureLightSpeedDash_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x1D0
    lw a1, -0x729C(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x1D0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00197F44:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x39C
    sw v0, 0x398(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x398
    addiu a3, sp, 0x424
    jal List_InsertPtr
    sw s0, 0x424(sp)
    beql s1, zero, L00197FA4
    addiu a0, zero, 0x18
    lw v0, 0x1D0(sp)
    beqz v0, L00197FA0
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00197FA0
    sw zero, 0x1D0(sp)
    addiu a0, sp, 0x1D4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x1D0(sp)
L00197FA0:
    addiu a0, zero, 0x18
L00197FA4:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00197FD8
    nop
    jal CSonicPostureQuickStepPath_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x1B0
    lw a1, -0x7298(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x1B0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00197FD8:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x394
    sw v0, 0x390(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x390
    addiu a3, sp, 0x420
    jal List_InsertPtr
    sw s0, 0x420(sp)
    beql s1, zero, L00198038
    addiu a0, zero, 0x18
    lw v0, 0x1B0(sp)
    beqz v0, L00198034
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00198034
    sw zero, 0x1B0(sp)
    addiu a0, sp, 0x1B4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x1B0(sp)
L00198034:
    addiu a0, zero, 0x18
L00198038:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L0019806C
    nop
    jal CSonicPostureGrindJump_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x190
    lw a1, -0x7294(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x190
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L0019806C:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x38C
    sw v0, 0x388(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x388
    addiu a3, sp, 0x41C
    jal List_InsertPtr
    sw s0, 0x41C(sp)
    beql s1, zero, L001980CC
    addiu a0, zero, 0x18
    lw v0, 0x190(sp)
    beqz v0, L001980C8
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L001980C8
    sw zero, 0x190(sp)
    addiu a0, sp, 0x194
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x190(sp)
L001980C8:
    addiu a0, zero, 0x18
L001980CC:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00198100
    nop
    jal CSonicPostureGrindJumpConstant_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x170
    lw a1, -0x7290(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x170
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00198100:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x384
    sw v0, 0x380(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x380
    addiu a3, sp, 0x418
    jal List_InsertPtr
    sw s0, 0x418(sp)
    beql s1, zero, L00198160
    addiu a0, zero, 0x18
    lw v0, 0x170(sp)
    beqz v0, L0019815C
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L0019815C
    sw zero, 0x170(sp)
    addiu a0, sp, 0x174
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x170(sp)
L0019815C:
    addiu a0, zero, 0x18
L00198160:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00198194
    nop
    jal CSonicPostureGrindSideJump_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x150
    lw a1, -0x728C(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x150
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00198194:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x37C
    sw v0, 0x378(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x378
    addiu a3, sp, 0x414
    jal List_InsertPtr
    sw s0, 0x414(sp)
    beql s1, zero, L001981F4
    addiu a0, zero, 0x18
    lw v0, 0x150(sp)
    beqz v0, L001981F0
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L001981F0
    sw zero, 0x150(sp)
    addiu a0, sp, 0x154
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x150(sp)
L001981F0:
    addiu a0, zero, 0x18
L001981F4:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00198228
    nop
    jal TPostureShoesSliding_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x130
    lw a1, -0x72B4(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x130
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00198228:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x374
    sw v0, 0x370(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x370
    addiu a3, sp, 0x410
    jal List_InsertPtr
    sw s0, 0x410(sp)
    beql s1, zero, L00198288
    addiu a0, zero, 0x18
    lw v0, 0x130(sp)
    beqz v0, L00198284
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00198284
    sw zero, 0x130(sp)
    addiu a0, sp, 0x134
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x130(sp)
L00198284:
    addiu a0, zero, 0x18
L00198288:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L001982BC
    nop
    jal TPostureWallJumpReady_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x110
    lw a1, -0x7288(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x110
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L001982BC:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x36C
    sw v0, 0x368(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x368
    addiu a3, sp, 0x40C
    jal List_InsertPtr
    sw s0, 0x40C(sp)
    beql s1, zero, L0019831C
    addiu a0, zero, 0x18
    lw v0, 0x110(sp)
    beqz v0, L00198318
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00198318
    sw zero, 0x110(sp)
    addiu a0, sp, 0x114
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x110(sp)
L00198318:
    addiu a0, zero, 0x18
L0019831C:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00198350
    nop
    jal TPostureWallWalkReady_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0xF0
    lw a1, -0x7284(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0xF0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00198350:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x364
    sw v0, 0x360(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x360
    addiu a3, sp, 0x408
    jal List_InsertPtr
    sw s0, 0x408(sp)
    beql s1, zero, L001983B0
    addiu a0, zero, 0x18
    lw v0, 0xF0(sp)
    beqz v0, L001983AC
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L001983AC
    sw zero, 0xF0(sp)
    addiu a0, sp, 0xF4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0xF0(sp)
L001983AC:
    addiu a0, zero, 0x18
L001983B0:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L001983E4
    nop
    jal TPostureExternalTakeObject_CPlayerSpeedPosture3DCommon_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0xD0
    lw a1, -0x72B0(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0xD0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L001983E4:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x35C
    sw v0, 0x358(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x358
    addiu a3, sp, 0x404
    jal List_InsertPtr
    sw s0, 0x404(sp)
    beql s1, zero, L00198444
    addiu a0, zero, 0x18
    lw v0, 0xD0(sp)
    beqz v0, L00198440
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00198440
    sw zero, 0xD0(sp)
    addiu a0, sp, 0xD4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0xD0(sp)
L00198440:
    addiu a0, zero, 0x18
L00198444:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00198478
    nop
    jal CSonicPosture3DBobsleigh_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0xB0
    lw a1, -0x7280(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0xB0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00198478:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x354
    sw v0, 0x350(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x350
    addiu a3, sp, 0x400
    jal List_InsertPtr
    sw s0, 0x400(sp)
    beql s1, zero, L001984D8
    addiu a0, zero, 0x18
    lw v0, 0xB0(sp)
    beqz v0, L001984D4
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L001984D4
    sw zero, 0xB0(sp)
    addiu a0, sp, 0xB4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0xB0(sp)
L001984D4:
    addiu a0, zero, 0x18
L001984D8:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L0019850C
    nop
    jal CSonicPostureForwardAutoRun_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x90
    lw a1, -0x727C(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x90
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L0019850C:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x34C
    sw v0, 0x348(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x348
    addiu a3, sp, 0x3FC
    jal List_InsertPtr
    sw s0, 0x3FC(sp)
    beql s1, zero, L0019856C
    addiu a0, zero, 0x18
    lw v0, 0x90(sp)
    beqz v0, L00198568
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00198568
    sw zero, 0x90(sp)
    addiu a0, sp, 0x94
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x90(sp)
L00198568:
    addiu a0, zero, 0x18
L0019856C:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L001985A0
    nop
    jal CSonicPostureForwardAutoRunConst_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x70
    lw a1, -0x7278(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x70
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L001985A0:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x344
    sw v0, 0x340(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x340
    addiu a3, sp, 0x3F8
    jal List_InsertPtr
    sw s0, 0x3F8(sp)
    beql s1, zero, L00198600
    addiu a0, zero, 0x18
    lw v0, 0x70(sp)
    beqz v0, L001985FC
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L001985FC
    sw zero, 0x70(sp)
    addiu a0, sp, 0x74
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x70(sp)
L001985FC:
    addiu a0, zero, 0x18
L00198600:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00198634
    nop
    jal CPlayerSpeedPostureStop3D_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x50
    lw a1, -0x72AC(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x50
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00198634:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x194
    addiu a0, sp, 0x33C
    sw v0, 0x338(sp)
    addiu a1, a1, 0x190
    addiu a2, sp, 0x338
    addiu a3, sp, 0x3F4
    jal List_InsertPtr
    sw s0, 0x3F4(sp)
    beql s1, zero, L00198694
    addiu a0, zero, 0x18
    lw v0, 0x50(sp)
    beqz v0, L00198690
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00198690
    sw zero, 0x50(sp)
    addiu a0, sp, 0x54
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x50(sp)
L00198690:
    addiu a0, zero, 0x18
L00198694:
    jal func_000D6BD0
    daddu s0, zero, zero
    beql v0, zero, L001986C0
    sw v0, 0x3F0(sp)
    daddu a0, v0, zero
    daddu a1, zero, zero
    addiu a2, sp, 0x30
    sw zero, 0x30(sp)
    jal func_000F3E00
    addiu s0, zero, 0x1
    sw v0, 0x3F0(sp)
L001986C0:
    lui a1, 0x88
    lui v0, 0x88
    addiu a0, sp, 0x334
    addiu v0, v0, 0x194
    addiu a1, a1, 0x190
    sw v0, 0x330(sp)
    addiu a2, sp, 0x330
    jal List_InsertPtr
    addiu a3, sp, 0x3F0
    beql s0, zero, L0019871C
    addiu v1, zero, 0x1
    lw v1, 0x30(sp)
    beqz v1, L00198718
    nop
    lw v1, 0x0(v1)
    beql v1, zero, L00198718
    sw zero, 0x30(sp)
    addiu a0, sp, 0x34
    addiu a2, zero, 0x1
    jalr ra, v1
    daddu a1, a0, zero
    sw zero, 0x30(sp)
L00198718:
    addiu v1, zero, 0x1
L0019871C:
    sb v1, -0x5104(gp)
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x450
}
#pragma schedule on
/* Sonic_RegisterPostures was func_00197930 (address 0x00197930); evidence: analysis/naming/names.csv */
