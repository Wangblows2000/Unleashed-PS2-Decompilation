/* ASM FALLBACK: 5 C attempts did not reproduce the original (stack slot of returned shared_ptr) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00161CB0(void);
extern "C" void func_001620C0(void);
extern "C" void func_00163B50(void);
extern "C" void GimSonicShrineRobo_CStateIdle_MakeSharedPtr_MakeFunction0(void);
extern "C" void GimSonicShrineRobo_CStateAttack_MakeSharedPtr_MakeFunction0(void);
extern "C" void GimSonicShrineRobo_CStateAvoid_MakeSharedPtr_MakeFunction0(void);
extern "C" void GimSonicShrineRobo_CStateDamage_MakeSharedPtr_MakeFunction0(void);
extern "C" void GimSonicShrineRobo_CStateDounced_MakeSharedPtr_MakeFunction0(void);
extern "C" void GimSonicShrineRobo_CStateDead_MakeSharedPtr_MakeFunction0(void);
extern "C" void GimSonicShrineRobo_CStateGrapple_MakeSharedPtr_MakeFunction0(void);
#pragma schedule off
extern "C" asm void GimSonicShrineRobo_CreateStates(void) {
    addiu sp, sp, -0x190
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    sq s0, 0x0(sp)
    lw t9, 0x504(s1)
    addiu a0, s1, 0x504
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a1, s1, zero
    lui v0, 0x80
    addiu a0, sp, 0x180
    lw s0, -0x2E20(v0)
    jal func_000DCC90
    daddu a1, s0, zero
    jal GimSonicShrineRobo_CStateIdle_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0xF0
    addiu a0, s1, 0x504
    addiu a1, sp, 0x180
    jal func_00161CB0
    addiu a2, sp, 0xF0
    lw v0, 0xF0(sp)
    beql v0, zero, L004705D4
    addiu a0, sp, 0x180
    lw v0, 0x0(v0)
    beql v0, zero, L004705D0
    sw zero, 0xF0(sp)
    addiu a0, sp, 0xF4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0xF0(sp)
L004705D0:
    addiu a0, sp, 0x180
L004705D4:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x80
    lw a1, -0x2E10(v0)
    jal func_000DCC90
    addiu a0, sp, 0x170
    jal GimSonicShrineRobo_CStateAttack_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0xD0
    addiu a0, s1, 0x504
    addiu a1, sp, 0x170
    jal func_00161CB0
    addiu a2, sp, 0xD0
    lw v0, 0xD0(sp)
    beql v0, zero, L00470634
    addiu a0, sp, 0x170
    lw v0, 0x0(v0)
    beql v0, zero, L00470630
    sw zero, 0xD0(sp)
    addiu a0, sp, 0xD4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0xD0(sp)
L00470630:
    addiu a0, sp, 0x170
L00470634:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x80
    lw a1, -0x2E00(v0)
    jal func_000DCC90
    addiu a0, sp, 0x160
    jal GimSonicShrineRobo_CStateAvoid_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0xB0
    addiu a0, s1, 0x504
    addiu a1, sp, 0x160
    jal func_00161CB0
    addiu a2, sp, 0xB0
    lw v0, 0xB0(sp)
    beql v0, zero, L00470694
    addiu a0, sp, 0x160
    lw v0, 0x0(v0)
    beql v0, zero, L00470690
    sw zero, 0xB0(sp)
    addiu a0, sp, 0xB4
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0xB0(sp)
L00470690:
    addiu a0, sp, 0x160
L00470694:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x80
    lw a1, -0x2DE0(v0)
    jal func_000DCC90
    addiu a0, sp, 0x150
    jal GimSonicShrineRobo_CStateDamage_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x90
    addiu a0, s1, 0x504
    addiu a1, sp, 0x150
    jal func_00161CB0
    addiu a2, sp, 0x90
    lw v0, 0x90(sp)
    beql v0, zero, L004706F4
    addiu a0, sp, 0x150
    lw v0, 0x0(v0)
    beql v0, zero, L004706F0
    sw zero, 0x90(sp)
    addiu a0, sp, 0x94
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x90(sp)
L004706F0:
    addiu a0, sp, 0x150
L004706F4:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x80
    lw a1, -0x2DD0(v0)
    jal func_000DCC90
    addiu a0, sp, 0x140
    jal GimSonicShrineRobo_CStateDounced_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x70
    addiu a0, s1, 0x504
    addiu a1, sp, 0x140
    jal func_00161CB0
    addiu a2, sp, 0x70
    lw v0, 0x70(sp)
    beql v0, zero, L00470754
    addiu a0, sp, 0x140
    lw v0, 0x0(v0)
    beql v0, zero, L00470750
    sw zero, 0x70(sp)
    addiu a0, sp, 0x74
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x70(sp)
L00470750:
    addiu a0, sp, 0x140
L00470754:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x80
    lw a1, -0x2DC0(v0)
    jal func_000DCC90
    addiu a0, sp, 0x130
    jal GimSonicShrineRobo_CStateDead_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x50
    addiu a0, s1, 0x504
    addiu a1, sp, 0x130
    jal func_00161CB0
    addiu a2, sp, 0x50
    lw v0, 0x50(sp)
    beql v0, zero, L004707B4
    addiu a0, sp, 0x130
    lw v0, 0x0(v0)
    beql v0, zero, L004707B0
    sw zero, 0x50(sp)
    addiu a0, sp, 0x54
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x50(sp)
L004707B0:
    addiu a0, sp, 0x130
L004707B4:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x80
    lw a1, -0x2DF0(v0)
    jal func_000DCC90
    addiu a0, sp, 0x120
    jal GimSonicShrineRobo_CStateGrapple_MakeSharedPtr_MakeFunction0
    addiu a0, sp, 0x30
    addiu a0, s1, 0x504
    addiu a1, sp, 0x120
    jal func_00161CB0
    addiu a2, sp, 0x30
    lw v0, 0x30(sp)
    beql v0, zero, L00470814
    addiu a0, sp, 0x120
    lw v0, 0x0(v0)
    beql v0, zero, L00470810
    sw zero, 0x30(sp)
    addiu a0, sp, 0x34
    addiu a2, zero, 0x1
    jalr ra, v0
    daddu a1, a0, zero
    sw zero, 0x30(sp)
L00470810:
    addiu a0, sp, 0x120
L00470814:
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_00163B50
    addiu a0, s1, 0x504
    daddu a1, s0, zero
    jal func_000DCC90
    addiu a0, sp, 0x110
    addiu a1, s1, 0x504
    addiu a0, sp, 0x108
    mtc1 zero, $f12
    jal func_001620C0
    addiu a2, sp, 0x110
    lw s0, 0x10C(sp)
    beql s0, zero, L00470894
    addiu a0, sp, 0x110
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00470890
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00470890
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00470890:
    addiu a0, sp, 0x110
L00470894:
    jal func_000D2760
    addiu a1, zero, -0x1
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x190
}
#pragma schedule on
/* GimSonicShrineRobo_CreateStates was func_00470550 (address 0x00470550); evidence: analysis/naming/names.csv */
