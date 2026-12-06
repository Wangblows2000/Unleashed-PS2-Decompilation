/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000F3E00(void);
extern "C" void List_InsertPtr(void);
extern "C" void CSonicPostureGrind_MakeSharedPtr_MakeFunction0(void);
extern "C" void CPlayerSpeedPostureReference_MakeSharedPtr_MakeFunction0(void);
extern "C" void CPlayerSpeedPostureStopAndIgnoreTerrain_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureGrindJump_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureGrindJumpConstant_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureGrindSideJump_MakeSharedPtr_MakeFunction0(void);
extern "C" void func_002043D0(void);
extern "C" void CPlayerSpeedPosture2DStandard_MakeSharedPtr_MakeFunction0(void);
extern "C" void CPlayerSpeedPosture2DVerticalAir_MakeSharedPtr_MakeFunction0(void);
extern "C" void TPostureBrake_CPlayerSpeedPosture2DCommon_MakeSharedPtr_MakeFunction0(void);
extern "C" void TPostureStop_CPlayerSpeedPosture2DCommon_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPosture2DSliding_MakeSharedPtr_MakeFunction0(void);
extern "C" void TPostureLightSpeedDash_CPlayerSpeedPosture2DCommon_MakeSharedPtr_MakeFunction0(void);
extern "C" void TPostureShoesSliding_CPlayerSpeedPosture2DCommon_MakeSharedPtr_MakeFunction0(void);
extern "C" void TPostureWallJumpReady_CPlayerSpeedPosture2DCommon_MakeSharedPtr_MakeFunction0(void);
extern "C" void TPostureWallWalkReady_CPlayerSpeedPosture2DCommon_MakeSharedPtr_MakeFunction0(void);
extern "C" void TPostureExternalTakeObject_CPlayerSpeedPosture2DCommon_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPosture2DBobsleigh_MakeSharedPtr_MakeFunction0(void);
extern "C" void CPlayerSpeedPostureStop2D_MakeSharedPtr_MakeFunction0(void);
#pragma schedule off
extern "C" asm void func_002036F0(void) {
    addiu sp, sp, -0x3F0
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    jal func_002043D0
    sq s0, 0x0(sp)
    addiu a0, zero, 0x18
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L0020373C
    nop
    jal CPlayerSpeedPosture2DStandard_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x2D0
    lw a1, -0x6D34(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x2D0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L0020373C:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x394
    sw v0, 0x390(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x390
    addiu a3, sp, 0x3EC
    jal List_InsertPtr
    sw s0, 0x3EC(sp)
    beql s1, zero, L0020379C
    addiu a0, zero, 0x18
    lw v0, 0x2D0(sp)
    beqz v0, L00203798
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00203798
    sw zero, 0x2D0(sp)
    addiu a0, sp, 0x2D4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x2D0(sp)
L00203798:
    addiu a0, zero, 0x18
L0020379C:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L002037D0
    nop
    jal CPlayerSpeedPosture2DStandard_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x2B0
    lw a1, -0x6D30(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x2B0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L002037D0:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x38C
    sw v0, 0x388(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x388
    addiu a3, sp, 0x3E8
    jal List_InsertPtr
    sw s0, 0x3E8(sp)
    beql s1, zero, L00203830
    addiu a0, zero, 0x18
    lw v0, 0x2B0(sp)
    beqz v0, L0020382C
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L0020382C
    sw zero, 0x2B0(sp)
    addiu a0, sp, 0x2B4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x2B0(sp)
L0020382C:
    addiu a0, zero, 0x18
L00203830:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00203864
    nop
    jal CPlayerSpeedPosture2DVerticalAir_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x290
    lw a1, -0x6D2C(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x290
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00203864:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x384
    sw v0, 0x380(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x380
    addiu a3, sp, 0x3E4
    jal List_InsertPtr
    sw s0, 0x3E4(sp)
    beql s1, zero, L002038C4
    addiu a0, zero, 0x18
    lw v0, 0x290(sp)
    beqz v0, L002038C0
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L002038C0
    sw zero, 0x290(sp)
    addiu a0, sp, 0x294
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x290(sp)
L002038C0:
    addiu a0, zero, 0x18
L002038C4:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L002038F8
    nop
    jal TPostureBrake_CPlayerSpeedPosture2DCommon_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x270
    lw a1, -0x6D28(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x270
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L002038F8:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x37C
    sw v0, 0x378(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x378
    addiu a3, sp, 0x3E0
    jal List_InsertPtr
    sw s0, 0x3E0(sp)
    beql s1, zero, L00203958
    addiu a0, zero, 0x18
    lw v0, 0x270(sp)
    beqz v0, L00203954
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00203954
    sw zero, 0x270(sp)
    addiu a0, sp, 0x274
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x270(sp)
L00203954:
    addiu a0, zero, 0x18
L00203958:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L0020398C
    nop
    jal TPostureStop_CPlayerSpeedPosture2DCommon_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x250
    lw a1, -0x6D24(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x250
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L0020398C:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x374
    sw v0, 0x370(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x370
    addiu a3, sp, 0x3DC
    jal List_InsertPtr
    sw s0, 0x3DC(sp)
    beql s1, zero, L002039EC
    addiu a0, zero, 0x18
    lw v0, 0x250(sp)
    beqz v0, L002039E8
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L002039E8
    sw zero, 0x250(sp)
    addiu a0, sp, 0x254
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x250(sp)
L002039E8:
    addiu a0, zero, 0x18
L002039EC:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00203A20
    nop
    jal CSonicPosture2DSliding_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x230
    lw a1, -0x6D0C(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x230
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00203A20:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x36C
    sw v0, 0x368(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x368
    addiu a3, sp, 0x3D8
    jal List_InsertPtr
    sw s0, 0x3D8(sp)
    beql s1, zero, L00203A80
    addiu a0, zero, 0x18
    lw v0, 0x230(sp)
    beqz v0, L00203A7C
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00203A7C
    sw zero, 0x230(sp)
    addiu a0, sp, 0x234
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x230(sp)
L00203A7C:
    addiu a0, zero, 0x18
L00203A80:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00203AB4
    nop
    jal CSonicPostureGrind_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x210
    lw a1, -0x6D08(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x210
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00203AB4:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x364
    sw v0, 0x360(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x360
    addiu a3, sp, 0x3D4
    jal List_InsertPtr
    sw s0, 0x3D4(sp)
    beql s1, zero, L00203B14
    addiu a0, zero, 0x18
    lw v0, 0x210(sp)
    beqz v0, L00203B10
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00203B10
    sw zero, 0x210(sp)
    addiu a0, sp, 0x214
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x210(sp)
L00203B10:
    addiu a0, zero, 0x18
L00203B14:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00203B48
    nop
    jal CPlayerSpeedPostureReference_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x1F0
    lw a1, -0x6D20(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x1F0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00203B48:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x35C
    sw v0, 0x358(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x358
    addiu a3, sp, 0x3D0
    jal List_InsertPtr
    sw s0, 0x3D0(sp)
    beql s1, zero, L00203BA8
    addiu a0, zero, 0x18
    lw v0, 0x1F0(sp)
    beqz v0, L00203BA4
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00203BA4
    sw zero, 0x1F0(sp)
    addiu a0, sp, 0x1F4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x1F0(sp)
L00203BA4:
    addiu a0, zero, 0x18
L00203BA8:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00203BDC
    nop
    jal CPlayerSpeedPostureStopAndIgnoreTerrain_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x1D0
    lw a1, -0x6D1C(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x1D0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00203BDC:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x354
    sw v0, 0x350(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x350
    addiu a3, sp, 0x3CC
    jal List_InsertPtr
    sw s0, 0x3CC(sp)
    beql s1, zero, L00203C3C
    addiu a0, zero, 0x18
    lw v0, 0x1D0(sp)
    beqz v0, L00203C38
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00203C38
    sw zero, 0x1D0(sp)
    addiu a0, sp, 0x1D4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x1D0(sp)
L00203C38:
    addiu a0, zero, 0x18
L00203C3C:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00203C70
    nop
    jal TPostureLightSpeedDash_CPlayerSpeedPosture2DCommon_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x1B0
    lw a1, -0x6D04(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x1B0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00203C70:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x34C
    sw v0, 0x348(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x348
    addiu a3, sp, 0x3C8
    jal List_InsertPtr
    sw s0, 0x3C8(sp)
    beql s1, zero, L00203CD0
    addiu a0, zero, 0x18
    lw v0, 0x1B0(sp)
    beqz v0, L00203CCC
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00203CCC
    sw zero, 0x1B0(sp)
    addiu a0, sp, 0x1B4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x1B0(sp)
L00203CCC:
    addiu a0, zero, 0x18
L00203CD0:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00203D04
    nop
    jal CSonicPostureGrindJump_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x190
    lw a1, -0x6D00(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x190
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00203D04:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x344
    sw v0, 0x340(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x340
    addiu a3, sp, 0x3C4
    jal List_InsertPtr
    sw s0, 0x3C4(sp)
    beql s1, zero, L00203D64
    addiu a0, zero, 0x18
    lw v0, 0x190(sp)
    beqz v0, L00203D60
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00203D60
    sw zero, 0x190(sp)
    addiu a0, sp, 0x194
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x190(sp)
L00203D60:
    addiu a0, zero, 0x18
L00203D64:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00203D98
    nop
    jal CSonicPostureGrindJumpConstant_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x170
    lw a1, -0x6CFC(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x170
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00203D98:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x33C
    sw v0, 0x338(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x338
    addiu a3, sp, 0x3C0
    jal List_InsertPtr
    sw s0, 0x3C0(sp)
    beql s1, zero, L00203DF8
    addiu a0, zero, 0x18
    lw v0, 0x170(sp)
    beqz v0, L00203DF4
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00203DF4
    sw zero, 0x170(sp)
    addiu a0, sp, 0x174
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x170(sp)
L00203DF4:
    addiu a0, zero, 0x18
L00203DF8:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00203E2C
    nop
    jal CSonicPostureGrindSideJump_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x150
    lw a1, -0x6CF8(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x150
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00203E2C:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x334
    sw v0, 0x330(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x330
    addiu a3, sp, 0x3BC
    jal List_InsertPtr
    sw s0, 0x3BC(sp)
    beql s1, zero, L00203E8C
    addiu a0, zero, 0x18
    lw v0, 0x150(sp)
    beqz v0, L00203E88
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00203E88
    sw zero, 0x150(sp)
    addiu a0, sp, 0x154
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x150(sp)
L00203E88:
    addiu a0, zero, 0x18
L00203E8C:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00203EC0
    nop
    jal TPostureShoesSliding_CPlayerSpeedPosture2DCommon_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x130
    lw a1, -0x6D18(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x130
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00203EC0:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x32C
    sw v0, 0x328(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x328
    addiu a3, sp, 0x3B8
    jal List_InsertPtr
    sw s0, 0x3B8(sp)
    beql s1, zero, L00203F20
    addiu a0, zero, 0x18
    lw v0, 0x130(sp)
    beqz v0, L00203F1C
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00203F1C
    sw zero, 0x130(sp)
    addiu a0, sp, 0x134
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x130(sp)
L00203F1C:
    addiu a0, zero, 0x18
L00203F20:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00203F54
    nop
    jal TPostureWallJumpReady_CPlayerSpeedPosture2DCommon_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x110
    lw a1, -0x6CF4(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x110
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00203F54:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x324
    sw v0, 0x320(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x320
    addiu a3, sp, 0x3B4
    jal List_InsertPtr
    sw s0, 0x3B4(sp)
    beql s1, zero, L00203FB4
    addiu a0, zero, 0x18
    lw v0, 0x110(sp)
    beqz v0, L00203FB0
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00203FB0
    sw zero, 0x110(sp)
    addiu a0, sp, 0x114
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x110(sp)
L00203FB0:
    addiu a0, zero, 0x18
L00203FB4:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00203FE8
    nop
    jal TPostureWallWalkReady_CPlayerSpeedPosture2DCommon_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0xF0
    lw a1, -0x6CF0(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0xF0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00203FE8:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x31C
    sw v0, 0x318(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x318
    addiu a3, sp, 0x3B0
    jal List_InsertPtr
    sw s0, 0x3B0(sp)
    beql s1, zero, L00204048
    addiu a0, zero, 0x18
    lw v0, 0xF0(sp)
    beqz v0, L00204044
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00204044
    sw zero, 0xF0(sp)
    addiu a0, sp, 0xF4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0xF0(sp)
L00204044:
    addiu a0, zero, 0x18
L00204048:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L0020407C
    nop
    jal TPostureExternalTakeObject_CPlayerSpeedPosture2DCommon_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0xD0
    lw a1, -0x6D14(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0xD0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L0020407C:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x314
    sw v0, 0x310(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x310
    addiu a3, sp, 0x3AC
    jal List_InsertPtr
    sw s0, 0x3AC(sp)
    beql s1, zero, L002040DC
    addiu a0, zero, 0x18
    lw v0, 0xD0(sp)
    beqz v0, L002040D8
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L002040D8
    sw zero, 0xD0(sp)
    addiu a0, sp, 0xD4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0xD0(sp)
L002040D8:
    addiu a0, zero, 0x18
L002040DC:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00204110
    nop
    jal CSonicPosture2DBobsleigh_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0xB0
    lw a1, -0x6CEC(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0xB0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00204110:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x30C
    sw v0, 0x308(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x308
    addiu a3, sp, 0x3A8
    jal List_InsertPtr
    sw s0, 0x3A8(sp)
    beql s1, zero, L00204170
    addiu a0, zero, 0x18
    lw v0, 0xB0(sp)
    beqz v0, L0020416C
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L0020416C
    sw zero, 0xB0(sp)
    addiu a0, sp, 0xB4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0xB0(sp)
L0020416C:
    addiu a0, zero, 0x18
L00204170:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L002041A4
    nop
    jal CPlayerSpeedPosture2DStandard_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x90
    lw a1, -0x6CE8(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x90
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L002041A4:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x304
    sw v0, 0x300(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x300
    addiu a3, sp, 0x3A4
    jal List_InsertPtr
    sw s0, 0x3A4(sp)
    beql s1, zero, L00204204
    addiu a0, zero, 0x18
    lw v0, 0x90(sp)
    beqz v0, L00204200
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00204200
    sw zero, 0x90(sp)
    addiu a0, sp, 0x94
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x90(sp)
L00204200:
    addiu a0, zero, 0x18
L00204204:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00204238
    nop
    jal CPlayerSpeedPosture2DStandard_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x70
    lw a1, -0x6CE4(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x70
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00204238:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x2FC
    sw v0, 0x2F8(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x2F8
    addiu a3, sp, 0x3A0
    jal List_InsertPtr
    sw s0, 0x3A0(sp)
    beql s1, zero, L00204298
    addiu a0, zero, 0x18
    lw v0, 0x70(sp)
    beqz v0, L00204294
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00204294
    sw zero, 0x70(sp)
    addiu a0, sp, 0x74
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x70(sp)
L00204294:
    addiu a0, zero, 0x18
L00204298:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L002042CC
    nop
    jal CPlayerSpeedPostureStop2D_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x50
    lw a1, -0x6D10(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x50
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L002042CC:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0xCA4
    addiu a0, sp, 0x2F4
    sw v0, 0x2F0(sp)
    addiu a1, a1, 0xCA0
    addiu a2, sp, 0x2F0
    addiu a3, sp, 0x39C
    jal List_InsertPtr
    sw s0, 0x39C(sp)
    beql s1, zero, L0020432C
    addiu a0, zero, 0x18
    lw v0, 0x50(sp)
    beqz v0, L00204328
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00204328
    sw zero, 0x50(sp)
    addiu a0, sp, 0x54
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x50(sp)
L00204328:
    addiu a0, zero, 0x18
L0020432C:
    jal func_000D6BD0
    daddu s0, zero, zero
    beql v0, zero, L00204358
    sw v0, 0x398(sp)
    daddu a0, v0, zero
    daddu a1, zero, zero
    addiu a2, sp, 0x30
    sw zero, 0x30(sp)
    jal func_000F3E00
    addiu s0, zero, 0x1
    sw v0, 0x398(sp)
L00204358:
    lui a1, 0x88
    lui v0, 0x88
    addiu a0, sp, 0x2EC
    addiu v0, v0, 0xCA4
    addiu a1, a1, 0xCA0
    sw v0, 0x2E8(sp)
    addiu a2, sp, 0x2E8
    jal List_InsertPtr
    addiu a3, sp, 0x398
    beql s0, zero, L002043B4
    addiu v1, zero, 0x1
    lw v1, 0x30(sp)
    beqz v1, L002043B0
    nop
    lw v1, 0x0(v1)
    beql v1, zero, L002043B0
    sw zero, 0x30(sp)
    addiu a0, sp, 0x34
    addiu a2, zero, 0x1
    jalr ra, v1
    daddu a1, a0, zero
    sw zero, 0x30(sp)
L002043B0:
    addiu v1, zero, 0x1
L002043B4:
    sb v1, -0x4F38(gp)
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x3F0
}
#pragma schedule on

