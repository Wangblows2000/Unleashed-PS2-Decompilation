/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void TObject_Construct(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void CSonicEffectBoost_Construct(void);
extern "C" void CSonicEffectStompingFollow_Construct(void);
extern "C" void func_002D6770(void);
extern "C" void CSonicEffectRun_Construct(void);
extern "C" void CSonicEffectBrakeS_Construct(void);
extern "C" void CSonicEffectDrift_Construct(void);
extern "C" void CSonicEffectLightSpeedDash_Construct(void);
extern "C" void CSonicEffectHomingAttack_Construct(void);
extern "C" void CSonicEffectGrindSpark_Construct(void);
extern "C" void CSonicEffectRubHandSpark_Construct(void);
extern "C" void CSonicEffectSpin_Construct(void);
extern "C" void CSonicEffectTraceLine_Construct(void);
extern "C" void CSonicEffectBoostOnWater_Construct(void);
extern "C" void CSonicEffectRipple_Construct(void);
extern "C" void CSonicEffectWalk_Construct(void);
extern "C" void CSonicEffectDriftSpark_Construct(void);
extern "C" void CSonicEffectInvincible_Construct(void);
extern "C" void CSonicEffectWaterWalk_Construct(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_002D5A90(void) {
    addiu sp, sp, -0x190
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a1, 0x10(a0)
    daddu s0, a0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x2C
    beql v0, zero, L002D5AC8
    sw v0, 0x184(sp)
    daddu a0, v0, zero
    jal CSonicEffectBoost_Construct
    daddu a1, s0, zero
    sw v0, 0x184(sp)
L002D5AC8:
    addiu a0, sp, 0x188
    daddu a1, s0, zero
    addiu a2, sp, 0x180
    jal func_002D6770
    sw zero, 0x180(sp)
    jal func_000D6BD0
    addiu a0, zero, 0x2C
    beql v0, zero, L002D5AFC
    sw v0, 0x174(sp)
    daddu a0, v0, zero
    jal CSonicEffectBoostOnWater_Construct
    daddu a1, s0, zero
    sw v0, 0x174(sp)
L002D5AFC:
    addiu a0, sp, 0x178
    addiu v0, zero, 0x1
    daddu a1, s0, zero
    sw v0, 0x170(sp)
    jal func_002D6770
    addiu a2, sp, 0x170
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beqz v0, L002D5BB8
    daddu s1, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L002D5B7C
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L002D5B6C
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x5B10
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L002D5B6C:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L002D5B7C:
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a1, v0, zero
    jal TObject_Construct
    daddu a0, s1, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x3060
    addiu v0, v0, 0x3190
    sw v1, 0x1C(s1)
    sw s0, 0x20(s1)
    lhu v1, 0x4(s1)
    ori v1, v1, 0x8
    sh v1, 0x4(s1)
    sw v0, 0x1C(s1)
L002D5BB8:
    addiu v0, zero, 0xA
    addiu a0, sp, 0x168
    sw v0, 0x160(sp)
    daddu a1, s0, zero
    addiu a2, sp, 0x160
    jal func_002D6770
    sw s1, 0x164(sp)
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beqz v0, L002D5C78
    daddu s1, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L002D5C3C
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L002D5C2C
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x5B10
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L002D5C2C:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L002D5C3C:
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a1, v0, zero
    jal TObject_Construct
    daddu a0, s1, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x3060
    addiu v0, v0, 0x3010
    sw v1, 0x1C(s1)
    sw s0, 0x20(s1)
    lhu v1, 0x4(s1)
    ori v1, v1, 0x8
    sh v1, 0x4(s1)
    sw v0, 0x1C(s1)
L002D5C78:
    addiu v0, zero, 0x2
    addiu a0, sp, 0x158
    sw v0, 0x150(sp)
    daddu a1, s0, zero
    addiu a2, sp, 0x150
    jal func_002D6770
    sw s1, 0x154(sp)
    jal func_000D6BD0
    addiu a0, zero, 0x30
    beql v0, zero, L002D5CB4
    sw v0, 0x144(sp)
    daddu a0, v0, zero
    jal CSonicEffectStompingFollow_Construct
    daddu a1, s0, zero
    sw v0, 0x144(sp)
L002D5CB4:
    addiu a0, sp, 0x148
    addiu v0, zero, 0x3
    daddu a1, s0, zero
    sw v0, 0x140(sp)
    jal func_002D6770
    addiu a2, sp, 0x140
    jal func_000D6BD0
    addiu a0, zero, 0x2C
    beql v0, zero, L002D5CEC
    sw v0, 0x134(sp)
    daddu a0, v0, zero
    jal CSonicEffectWalk_Construct
    daddu a1, s0, zero
    sw v0, 0x134(sp)
L002D5CEC:
    addiu a0, sp, 0x138
    addiu v0, zero, 0xB
    daddu a1, s0, zero
    sw v0, 0x130(sp)
    jal func_002D6770
    addiu a2, sp, 0x130
    jal func_000D6BD0
    addiu a0, zero, 0x30
    beql v0, zero, L002D5D24
    sw v0, 0x124(sp)
    daddu a0, v0, zero
    jal CSonicEffectRun_Construct
    daddu a1, s0, zero
    sw v0, 0x124(sp)
L002D5D24:
    addiu a0, sp, 0x128
    addiu v0, zero, 0xC
    daddu a1, s0, zero
    sw v0, 0x120(sp)
    jal func_002D6770
    addiu a2, sp, 0x120
    jal func_000D6BD0
    addiu a0, zero, 0x80
    beql v0, zero, L002D5D5C
    sw v0, 0x114(sp)
    daddu a0, v0, zero
    jal CSonicEffectDrift_Construct
    daddu a1, s0, zero
    sw v0, 0x114(sp)
L002D5D5C:
    addiu a0, sp, 0x118
    addiu v0, zero, 0xD
    daddu a1, s0, zero
    sw v0, 0x110(sp)
    jal func_002D6770
    addiu a2, sp, 0x110
    jal func_000D6BD0
    addiu a0, zero, 0x2C
    beql v0, zero, L002D5D94
    sw v0, 0x104(sp)
    daddu a0, v0, zero
    jal CSonicEffectDriftSpark_Construct
    daddu a1, s0, zero
    sw v0, 0x104(sp)
L002D5D94:
    addiu a0, sp, 0x108
    addiu v0, zero, 0xE
    daddu a1, s0, zero
    sw v0, 0x100(sp)
    jal func_002D6770
    addiu a2, sp, 0x100
    jal func_000D6BD0
    addiu a0, zero, 0x30
    beql v0, zero, L002D5DCC
    sw v0, 0xF4(sp)
    daddu a0, v0, zero
    jal CSonicEffectBrakeS_Construct
    daddu a1, s0, zero
    sw v0, 0xF4(sp)
L002D5DCC:
    addiu a0, sp, 0xF8
    addiu v0, zero, 0xF
    daddu a1, s0, zero
    sw v0, 0xF0(sp)
    jal func_002D6770
    addiu a2, sp, 0xF0
    jal func_000D6BD0
    addiu a0, zero, 0x2C
    beql v0, zero, L002D5E04
    sw v0, 0xE4(sp)
    daddu a0, v0, zero
    jal CSonicEffectLightSpeedDash_Construct
    daddu a1, s0, zero
    sw v0, 0xE4(sp)
L002D5E04:
    addiu a0, sp, 0xE8
    addiu v0, zero, 0x4
    daddu a1, s0, zero
    sw v0, 0xE0(sp)
    jal func_002D6770
    addiu a2, sp, 0xE0
    jal func_000D6BD0
    addiu a0, zero, 0x2C
    beql v0, zero, L002D5E3C
    sw v0, 0xD4(sp)
    daddu a0, v0, zero
    jal CSonicEffectHomingAttack_Construct
    daddu a1, s0, zero
    sw v0, 0xD4(sp)
L002D5E3C:
    addiu a0, sp, 0xD8
    addiu v0, zero, 0x5
    daddu a1, s0, zero
    sw v0, 0xD0(sp)
    jal func_002D6770
    addiu a2, sp, 0xD0
    jal func_000D6BD0
    addiu a0, zero, 0x2C
    beql v0, zero, L002D5E74
    sw v0, 0xC4(sp)
    daddu a0, v0, zero
    jal CSonicEffectGrindSpark_Construct
    daddu a1, s0, zero
    sw v0, 0xC4(sp)
L002D5E74:
    addiu a0, sp, 0xC8
    addiu v0, zero, 0x8
    daddu a1, s0, zero
    sw v0, 0xC0(sp)
    jal func_002D6770
    addiu a2, sp, 0xC0
    jal func_000D6BD0
    addiu a0, zero, 0x34
    beql v0, zero, L002D5EAC
    sw v0, 0xB4(sp)
    daddu a0, v0, zero
    jal CSonicEffectRubHandSpark_Construct
    daddu a1, s0, zero
    sw v0, 0xB4(sp)
L002D5EAC:
    addiu a0, sp, 0xB8
    addiu v0, zero, 0x9
    daddu a1, s0, zero
    sw v0, 0xB0(sp)
    jal func_002D6770
    addiu a2, sp, 0xB0
    jal func_000D6BD0
    addiu a0, zero, 0x2C
    beql v0, zero, L002D5EE4
    sw v0, 0xA4(sp)
    daddu a0, v0, zero
    jal CSonicEffectSpin_Construct
    daddu a1, s0, zero
    sw v0, 0xA4(sp)
L002D5EE4:
    addiu a0, sp, 0xA8
    addiu v0, zero, 0x6
    daddu a1, s0, zero
    sw v0, 0xA0(sp)
    jal func_002D6770
    addiu a2, sp, 0xA0
    jal func_000D6BD0
    addiu a0, zero, 0x90
    beql v0, zero, L002D5F1C
    sw v0, 0x94(sp)
    daddu a0, v0, zero
    jal CSonicEffectTraceLine_Construct
    daddu a1, s0, zero
    sw v0, 0x94(sp)
L002D5F1C:
    addiu a0, sp, 0x98
    addiu v0, zero, 0x10
    daddu a1, s0, zero
    sw v0, 0x90(sp)
    jal func_002D6770
    addiu a2, sp, 0x90
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L002D5F54
    sw v0, 0x84(sp)
    daddu a0, v0, zero
    jal CSonicEffectRipple_Construct
    daddu a1, s0, zero
    sw v0, 0x84(sp)
L002D5F54:
    addiu a0, sp, 0x88
    addiu v0, zero, 0x11
    daddu a1, s0, zero
    sw v0, 0x80(sp)
    jal func_002D6770
    addiu a2, sp, 0x80
    jal func_000D6BD0
    addiu a0, zero, 0x2C
    beql v0, zero, L002D5F8C
    sw v0, 0x74(sp)
    daddu a0, v0, zero
    jal CSonicEffectInvincible_Construct
    daddu a1, s0, zero
    sw v0, 0x74(sp)
L002D5F8C:
    addiu a0, sp, 0x78
    addiu v0, zero, 0x12
    daddu a1, s0, zero
    sw v0, 0x70(sp)
    jal func_002D6770
    addiu a2, sp, 0x70
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beqz v0, L002D6048
    daddu s1, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L002D600C
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L002D5FFC
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x5B10
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L002D5FFC:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L002D600C:
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a1, v0, zero
    jal TObject_Construct
    daddu a0, s1, zero
    lui v1, 0x85
    lui v0, 0x86
    addiu v1, v1, 0x3060
    addiu v0, v0, -0x4150
    sw v1, 0x1C(s1)
    sw s0, 0x20(s1)
    lhu v1, 0x4(s1)
    ori v1, v1, 0x8
    sh v1, 0x4(s1)
    sw v0, 0x1C(s1)
L002D6048:
    addiu v0, zero, 0x13
    addiu a0, sp, 0x68
    sw v0, 0x60(sp)
    daddu a1, s0, zero
    addiu a2, sp, 0x60
    jal func_002D6770
    sw s1, 0x64(sp)
    jal func_000D6BD0
    addiu a0, zero, 0x2C
    beql v0, zero, L002D6084
    sw v0, 0x54(sp)
    daddu a0, v0, zero
    jal CSonicEffectWaterWalk_Construct
    daddu a1, s0, zero
    sw v0, 0x54(sp)
L002D6084:
    addiu a0, sp, 0x58
    addiu v0, zero, 0x7
    daddu a1, s0, zero
    sw v0, 0x50(sp)
    jal func_002D6770
    addiu a2, sp, 0x50
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beqz v0, L002D6140
    daddu s1, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L002D6104
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L002D60F4
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x5B10
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L002D60F4:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L002D6104:
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a1, v0, zero
    jal TObject_Construct
    daddu a0, s1, zero
    lui v1, 0x85
    lui v0, 0x86
    addiu v1, v1, 0x3060
    addiu v0, v0, -0x2DB0
    sw v1, 0x1C(s1)
    sw s0, 0x20(s1)
    lhu v1, 0x4(s1)
    ori v1, v1, 0x8
    sh v1, 0x4(s1)
    sw v0, 0x1C(s1)
L002D6140:
    addiu v0, zero, 0x14
    addiu a0, sp, 0x48
    sw v0, 0x40(sp)
    daddu a1, s0, zero
    addiu a2, sp, 0x40
    jal func_002D6770
    sw s1, 0x44(sp)
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beqz v0, L002D6200
    daddu s1, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L002D61C4
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L002D61B4
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x5B10
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L002D61B4:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L002D61C4:
    jal func_000E5540
    addiu a1, zero, 0x11
    daddu a1, v0, zero
    jal TObject_Construct
    daddu a0, s1, zero
    lui v1, 0x85
    lui v0, 0x86
    addiu v1, v1, 0x3060
    addiu v0, v0, 0x1EE0
    sw v1, 0x1C(s1)
    sw s0, 0x20(s1)
    lhu v1, 0x4(s1)
    ori v1, v1, 0x8
    sh v1, 0x4(s1)
    sw v0, 0x1C(s1)
L002D6200:
    addiu v0, zero, 0x15
    daddu a1, s0, zero
    addiu a0, sp, 0x38
    sw v0, 0x30(sp)
    addiu a2, sp, 0x30
    jal func_002D6770
    sw s1, 0x34(sp)
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x190
}
#pragma schedule on

