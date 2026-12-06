/* ASM FALLBACK: large function (over 1500 bytes); no C attempt made in this session, asm used under the fallback policy */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000F3E00(void);
extern "C" void List_InsertPtr(void);
extern "C" void CPlayerSpeedPostureInputOutOfControl_MakeSharedPtr_MakeFunction0(void);
extern "C" void CPlayerSpeedPostureInputOutOfStick_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureInput3DKeepRunning_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureInputPathKeepRun_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureInputWallJumpReady_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSonicPostureInputForwardAutoRun_MakeSharedPtr_MakeFunction0(void);
extern "C" void func_00491650(void);
extern "C" void CSSonicPostureInput3DStandard_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSSonicPostureInput3DFly_MakeSharedPtr_MakeFunction0(void);
extern "C" void CSSonicPostureInput3DFlyAttack_MakeSharedPtr_MakeFunction0(void);
#pragma schedule off
extern "C" asm void func_00491060(void) {
    addiu sp, sp, -0x1E0
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    jal func_00491650
    sq s0, 0x0(sp)
    addiu a0, zero, 0x18
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L004910AC
    nop
    jal CSSonicPostureInput3DStandard_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x150
    lw a1, -0x5B58(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x150
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L004910AC:
    lui v0, 0x8A
    lui a1, 0x8A
    addiu v0, v0, -0x7E0C
    addiu a0, sp, 0x1B4
    sw v0, 0x1B0(sp)
    addiu a1, a1, -0x7E10
    addiu a2, sp, 0x1B0
    addiu a3, sp, 0x1DC
    jal List_InsertPtr
    sw s0, 0x1DC(sp)
    beql s1, zero, L0049110C
    addiu a0, zero, 0x18
    lw v0, 0x150(sp)
    beqz v0, L00491108
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00491108
    sw zero, 0x150(sp)
    addiu a0, sp, 0x154
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x150(sp)
L00491108:
    addiu a0, zero, 0x18
L0049110C:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00491140
    nop
    jal CPlayerSpeedPostureInputOutOfControl_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x130
    lw a1, -0x5B54(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x130
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00491140:
    lui v0, 0x8A
    lui a1, 0x8A
    addiu v0, v0, -0x7E0C
    addiu a0, sp, 0x1AC
    sw v0, 0x1A8(sp)
    addiu a1, a1, -0x7E10
    addiu a2, sp, 0x1A8
    addiu a3, sp, 0x1D8
    jal List_InsertPtr
    sw s0, 0x1D8(sp)
    beql s1, zero, L004911A0
    addiu a0, zero, 0x18
    lw v0, 0x130(sp)
    beqz v0, L0049119C
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L0049119C
    sw zero, 0x130(sp)
    addiu a0, sp, 0x134
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x130(sp)
L0049119C:
    addiu a0, zero, 0x18
L004911A0:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L004911D4
    nop
    jal CPlayerSpeedPostureInputOutOfStick_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x110
    lw a1, -0x5B50(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x110
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L004911D4:
    lui v0, 0x8A
    lui a1, 0x8A
    addiu v0, v0, -0x7E0C
    addiu a0, sp, 0x1A4
    sw v0, 0x1A0(sp)
    addiu a1, a1, -0x7E10
    addiu a2, sp, 0x1A0
    addiu a3, sp, 0x1D4
    jal List_InsertPtr
    sw s0, 0x1D4(sp)
    beql s1, zero, L00491234
    addiu a0, zero, 0x18
    lw v0, 0x110(sp)
    beqz v0, L00491230
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00491230
    sw zero, 0x110(sp)
    addiu a0, sp, 0x114
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x110(sp)
L00491230:
    addiu a0, zero, 0x18
L00491234:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00491268
    nop
    jal CSonicPostureInput3DKeepRunning_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0xF0
    lw a1, -0x5B4C(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0xF0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00491268:
    lui v0, 0x8A
    lui a1, 0x8A
    addiu v0, v0, -0x7E0C
    addiu a0, sp, 0x19C
    sw v0, 0x198(sp)
    addiu a1, a1, -0x7E10
    addiu a2, sp, 0x198
    addiu a3, sp, 0x1D0
    jal List_InsertPtr
    sw s0, 0x1D0(sp)
    beql s1, zero, L004912C8
    addiu a0, zero, 0x18
    lw v0, 0xF0(sp)
    beqz v0, L004912C4
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L004912C4
    sw zero, 0xF0(sp)
    addiu a0, sp, 0xF4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0xF0(sp)
L004912C4:
    addiu a0, zero, 0x18
L004912C8:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L004912FC
    nop
    jal CSonicPostureInputPathKeepRun_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0xD0
    lw a1, -0x5B48(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0xD0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L004912FC:
    lui v0, 0x8A
    lui a1, 0x8A
    addiu v0, v0, -0x7E0C
    addiu a0, sp, 0x194
    sw v0, 0x190(sp)
    addiu a1, a1, -0x7E10
    addiu a2, sp, 0x190
    addiu a3, sp, 0x1CC
    jal List_InsertPtr
    sw s0, 0x1CC(sp)
    beql s1, zero, L0049135C
    addiu a0, zero, 0x18
    lw v0, 0xD0(sp)
    beqz v0, L00491358
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00491358
    sw zero, 0xD0(sp)
    addiu a0, sp, 0xD4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0xD0(sp)
L00491358:
    addiu a0, zero, 0x18
L0049135C:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00491390
    nop
    jal CSonicPostureInputWallJumpReady_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0xB0
    lw a1, -0x5B44(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0xB0
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00491390:
    lui v0, 0x8A
    lui a1, 0x8A
    addiu v0, v0, -0x7E0C
    addiu a0, sp, 0x18C
    sw v0, 0x188(sp)
    addiu a1, a1, -0x7E10
    addiu a2, sp, 0x188
    addiu a3, sp, 0x1C8
    jal List_InsertPtr
    sw s0, 0x1C8(sp)
    beql s1, zero, L004913F0
    addiu a0, zero, 0x18
    lw v0, 0xB0(sp)
    beqz v0, L004913EC
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L004913EC
    sw zero, 0xB0(sp)
    addiu a0, sp, 0xB4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0xB0(sp)
L004913EC:
    addiu a0, zero, 0x18
L004913F0:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L00491424
    nop
    jal CSonicPostureInputForwardAutoRun_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x90
    lw a1, -0x5B40(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x90
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L00491424:
    lui v0, 0x8A
    lui a1, 0x8A
    addiu v0, v0, -0x7E0C
    addiu a0, sp, 0x184
    sw v0, 0x180(sp)
    addiu a1, a1, -0x7E10
    addiu a2, sp, 0x180
    addiu a3, sp, 0x1C4
    jal List_InsertPtr
    sw s0, 0x1C4(sp)
    beql s1, zero, L00491484
    addiu a0, zero, 0x18
    lw v0, 0x90(sp)
    beqz v0, L00491480
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00491480
    sw zero, 0x90(sp)
    addiu a0, sp, 0x94
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x90(sp)
L00491480:
    addiu a0, zero, 0x18
L00491484:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L004914B8
    nop
    jal CSSonicPostureInput3DFly_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x70
    lw a1, -0x5B3C(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x70
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L004914B8:
    lui v0, 0x8A
    lui a1, 0x8A
    addiu v0, v0, -0x7E0C
    addiu a0, sp, 0x17C
    sw v0, 0x178(sp)
    addiu a1, a1, -0x7E10
    addiu a2, sp, 0x178
    addiu a3, sp, 0x1C0
    jal List_InsertPtr
    sw s0, 0x1C0(sp)
    beql s1, zero, L00491518
    addiu a0, zero, 0x18
    lw v0, 0x70(sp)
    beqz v0, L00491514
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L00491514
    sw zero, 0x70(sp)
    addiu a0, sp, 0x74
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x70(sp)
L00491514:
    addiu a0, zero, 0x18
L00491518:
    jal func_000D6BD0
    daddu s1, zero, zero
    daddu s0, v0, zero
    beqz s0, L0049154C
    nop
    jal CSSonicPostureInput3DFlyAttack_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x50
    lw a1, -0x5B38(gp)
    daddu a0, s0, zero
    addiu a2, sp, 0x50
    jal func_000F3E00
    addiu s1, zero, 0x1
    daddu s0, v0, zero
L0049154C:
    lui v0, 0x8A
    lui a1, 0x8A
    addiu v0, v0, -0x7E0C
    addiu a0, sp, 0x174
    sw v0, 0x170(sp)
    addiu a1, a1, -0x7E10
    addiu a2, sp, 0x170
    addiu a3, sp, 0x1BC
    jal List_InsertPtr
    sw s0, 0x1BC(sp)
    beql s1, zero, L004915AC
    addiu a0, zero, 0x18
    lw v0, 0x50(sp)
    beqz v0, L004915A8
    nop
    lw v0, 0x0(v0)
    beql v0, zero, L004915A8
    sw zero, 0x50(sp)
    addiu a0, sp, 0x54
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x50(sp)
L004915A8:
    addiu a0, zero, 0x18
L004915AC:
    jal func_000D6BD0
    daddu s0, zero, zero
    beql v0, zero, L004915D8
    sw v0, 0x1B8(sp)
    daddu a0, v0, zero
    daddu a1, zero, zero
    addiu a2, sp, 0x30
    sw zero, 0x30(sp)
    jal func_000F3E00
    addiu s0, zero, 0x1
    sw v0, 0x1B8(sp)
L004915D8:
    lui a1, 0x8A
    lui v0, 0x8A
    addiu a0, sp, 0x16C
    addiu v0, v0, -0x7E0C
    addiu a1, a1, -0x7E10
    sw v0, 0x168(sp)
    addiu a2, sp, 0x168
    jal List_InsertPtr
    addiu a3, sp, 0x1B8
    beql s0, zero, L00491634
    addiu v1, zero, 0x1
    lw v1, 0x30(sp)
    beqz v1, L00491630
    nop
    lw v1, 0x0(v1)
    beql v1, zero, L00491630
    sw zero, 0x30(sp)
    addiu a0, sp, 0x34
    addiu a2, zero, 0x1
    jalr ra, v1
    daddu a1, a0, zero
    sw zero, 0x30(sp)
L00491630:
    addiu v1, zero, 0x1
L00491634:
    sb v1, -0x4720(gp)
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1E0
}
#pragma schedule on

