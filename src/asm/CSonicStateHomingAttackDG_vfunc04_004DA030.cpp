/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0010BEE0(void);
extern "C" void func_00164070(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001761D0(void);
extern "C" void func_00176AD0(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_00183720(void);
extern "C" void func_00184230(void);
extern "C" void func_001856D0(void);
extern "C" void func_001856E0(void);
extern "C" void func_001859B0(void);
extern "C" void func_001871A0(void);
extern "C" void func_00188DC0(void);
extern "C" void func_001B4CA0(void);
extern "C" void Message_MsgGetVariable_MakeSharedPtr(void);
extern "C" void func_001E9430(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_002D62C0(void);
extern "C" void func_004DB420(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void CSonicStateHomingAttackDG_vfunc04(void) {
    addiu sp, sp, -0x300
    sd ra, 0x60(sp)
    sq s2, 0x50(sp)
    sq s1, 0x40(sp)
    daddu s2, a0, zero
    sq s0, 0x30(sp)
    swc1 $f28, 0x20(sp)
    swc1 $f27, 0x1C(sp)
    swc1 $f26, 0x18(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    addiu a0, sp, 0x130
    lui v0, 0x85
    sw zero, 0x2FC(sp)
    addiu v0, v0, -0x5D40
    sw zero, 0x2F8(sp)
    jal func_001F94C0
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x288
    jal Message_MsgGetVariable_MakeSharedPtr
    addiu a1, sp, 0x2F8
    lui a1, 0x80
    addiu a0, sp, 0x278
    jal func_000DCC90
    addiu a1, a1, 0x5538
    addiu a0, sp, 0x2F4
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x278
    lw v1, 0x2F4(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L004DA140
    addiu a0, sp, 0x278
    lw a0, 0x18(v1)
    beql a0, zero, L004DA0F0
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004DA0F8
    lw a0, 0x0(v0)
L004DA0F0:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004DA0F8:
    lui v0, 0x80
    jal func_00681890
    lw a1, 0x5530(v0)
    bnez v0, L004DA13C
    nop
    lw v0, 0x2F4(sp)
    addiu a0, sp, 0x70
    jal func_004DB420
    addiu a1, v0, 0x18
    lwc1 $f0, 0x70(sp)
    swc1 $f0, 0x8C(s2)
    lwc1 $f0, 0x74(sp)
    swc1 $f0, 0x90(s2)
    lw v0, 0x78(sp)
    sw v0, 0x94(s2)
    lwc1 $f0, 0x7C(sp)
    swc1 $f0, 0x98(s2)
L004DA13C:
    addiu a0, sp, 0x278
L004DA140:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x268
    jal func_000DCC90
    addiu a1, a1, 0x5548
    addiu a0, sp, 0x2F0
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x268
    lw v1, 0x2F0(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L004DA1CC
    addiu a0, sp, 0x268
    lw a0, 0x18(v1)
    beql a0, zero, L004DA19C
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004DA1A4
    lw a0, 0x0(v0)
L004DA19C:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004DA1A4:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004DA1C8
    nop
    lw v0, 0x2F0(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f28, $f0
L004DA1C8:
    addiu a0, sp, 0x268
L004DA1CC:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x258
    jal func_000DCC90
    addiu a1, a1, 0x5550
    addiu a0, sp, 0x2EC
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x258
    lw v1, 0x2EC(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L004DA258
    addiu a0, sp, 0x258
    lw a0, 0x18(v1)
    beql a0, zero, L004DA228
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004DA230
    lw a0, 0x0(v0)
L004DA228:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004DA230:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004DA254
    nop
    lw v0, 0x2EC(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f27, $f0
L004DA254:
    addiu a0, sp, 0x258
L004DA258:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x248
    jal func_000DCC90
    addiu a1, a1, 0x5558
    addiu a0, sp, 0x2E8
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x248
    lw v1, 0x2E8(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L004DA2E4
    addiu a0, sp, 0x248
    lw a0, 0x18(v1)
    beql a0, zero, L004DA2B4
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004DA2BC
    lw a0, 0x0(v0)
L004DA2B4:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004DA2BC:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004DA2E0
    nop
    lw v0, 0x2E8(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f26, $f0
L004DA2E0:
    addiu a0, sp, 0x248
L004DA2E4:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x238
    jal func_000DCC90
    addiu a1, a1, 0x5560
    addiu a0, sp, 0x2E4
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x238
    lw v1, 0x2E4(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L004DA370
    addiu a0, sp, 0x238
    lw a0, 0x18(v1)
    beql a0, zero, L004DA340
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004DA348
    lw a0, 0x0(v0)
L004DA340:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004DA348:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004DA36C
    nop
    lw v0, 0x2E4(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f25, $f0
L004DA36C:
    addiu a0, sp, 0x238
L004DA370:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x228
    jal func_000DCC90
    addiu a1, a1, 0x5570
    addiu a0, sp, 0x2E0
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x228
    lw v1, 0x2E0(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L004DA3FC
    addiu a0, sp, 0x228
    lw a0, 0x18(v1)
    beql a0, zero, L004DA3CC
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004DA3D4
    lw a0, 0x0(v0)
L004DA3CC:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004DA3D4:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004DA3F8
    nop
    lw v0, 0x2E0(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f24, $f0
L004DA3F8:
    addiu a0, sp, 0x228
L004DA3FC:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x218
    jal func_000DCC90
    addiu a1, a1, 0x5580
    addiu a0, sp, 0x2DC
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x218
    lw v1, 0x2DC(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L004DA488
    addiu a0, sp, 0x218
    lw a0, 0x18(v1)
    beql a0, zero, L004DA458
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004DA460
    lw a0, 0x0(v0)
L004DA458:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004DA460:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004DA484
    nop
    lw v0, 0x2DC(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f23, $f0
L004DA484:
    addiu a0, sp, 0x218
L004DA488:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x208
    jal func_000DCC90
    addiu a1, a1, 0x5590
    addiu a0, sp, 0x2D8
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x208
    lw v1, 0x2D8(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L004DA514
    addiu a0, sp, 0x208
    lw a0, 0x18(v1)
    beql a0, zero, L004DA4E4
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004DA4EC
    lw a0, 0x0(v0)
L004DA4E4:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004DA4EC:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004DA510
    nop
    lw v0, 0x2D8(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f22, $f0
L004DA510:
    addiu a0, sp, 0x208
L004DA514:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1F8
    jal func_000DCC90
    addiu a1, a1, 0x55A0
    addiu a0, sp, 0x2D4
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x1F8
    lw v1, 0x2D4(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L004DA5A0
    addiu a0, sp, 0x1F8
    lw a0, 0x18(v1)
    beql a0, zero, L004DA570
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004DA578
    lw a0, 0x0(v0)
L004DA570:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004DA578:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004DA59C
    nop
    lw v0, 0x2D4(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f21, $f0
L004DA59C:
    addiu a0, sp, 0x1F8
L004DA5A0:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1E8
    jal func_000DCC90
    addiu a1, a1, 0x55B8
    addiu a0, sp, 0x2D0
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x1E8
    lw v1, 0x2D0(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L004DA62C
    addiu a0, sp, 0x1E8
    lw a0, 0x18(v1)
    beql a0, zero, L004DA5FC
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L004DA604
    lw a0, 0x0(v0)
L004DA5FC:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L004DA604:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x2978(v0)
    bnez v0, L004DA628
    nop
    lw v0, 0x2D0(sp)
    jal func_001B4CA0
    addiu a0, v0, 0x18
    mov.s $f20, $f0
L004DA628:
    addiu a0, sp, 0x1E8
L004DA62C:
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1D8
    jal func_000DCC90
    addiu a1, a1, 0x5548
    addiu a0, s2, 0x28
    jal func_001761D0
    addiu a1, sp, 0x1D8
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L004DA684
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f28, 0x4(v0)
    lw a0, 0x0(s0)
L004DA684:
    beqz a0, L004DA69C
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L004DA69C:
    addiu a0, sp, 0x1D8
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1C8
    jal func_000DCC90
    addiu a1, a1, 0x5550
    addiu a0, s2, 0x28
    jal func_001761D0
    addiu a1, sp, 0x1C8
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L004DA6F8
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f27, 0x4(v0)
    lw a0, 0x0(s0)
L004DA6F8:
    beqz a0, L004DA710
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L004DA710:
    addiu a0, sp, 0x1C8
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1B8
    jal func_000DCC90
    addiu a1, a1, 0x5558
    addiu a0, s2, 0x28
    jal func_001761D0
    addiu a1, sp, 0x1B8
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L004DA76C
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f26, 0x4(v0)
    lw a0, 0x0(s0)
L004DA76C:
    beqz a0, L004DA784
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L004DA784:
    addiu a0, sp, 0x1B8
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1A8
    jal func_000DCC90
    addiu a1, a1, 0x5560
    addiu a0, s2, 0x28
    jal func_001761D0
    addiu a1, sp, 0x1A8
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L004DA7E0
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f25, 0x4(v0)
    lw a0, 0x0(s0)
L004DA7E0:
    beqz a0, L004DA7F8
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L004DA7F8:
    addiu a0, sp, 0x1A8
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x198
    jal func_000DCC90
    addiu a1, a1, 0x5570
    addiu a0, s2, 0x28
    jal func_001761D0
    addiu a1, sp, 0x198
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L004DA854
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f24, 0x4(v0)
    lw a0, 0x0(s0)
L004DA854:
    beqz a0, L004DA86C
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L004DA86C:
    addiu a0, sp, 0x198
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x188
    jal func_000DCC90
    addiu a1, a1, 0x5580
    addiu a0, s2, 0x28
    jal func_001761D0
    addiu a1, sp, 0x188
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L004DA8C8
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f23, 0x4(v0)
    lw a0, 0x0(s0)
L004DA8C8:
    beqz a0, L004DA8E0
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L004DA8E0:
    addiu a0, sp, 0x188
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x178
    jal func_000DCC90
    addiu a1, a1, 0x5590
    addiu a0, s2, 0x28
    jal func_001761D0
    addiu a1, sp, 0x178
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L004DA93C
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f22, 0x4(v0)
    lw a0, 0x0(s0)
L004DA93C:
    beqz a0, L004DA954
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L004DA954:
    addiu a0, sp, 0x178
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x168
    jal func_000DCC90
    addiu a1, a1, 0x55A0
    addiu a0, s2, 0x28
    jal func_001761D0
    addiu a1, sp, 0x168
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L004DA9B0
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f21, 0x4(v0)
    lw a0, 0x0(s0)
L004DA9B0:
    beqz a0, L004DA9C8
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L004DA9C8:
    addiu a0, sp, 0x168
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x158
    jal func_000DCC90
    addiu a1, a1, 0x55B8
    addiu a0, s2, 0x28
    jal func_001761D0
    addiu a1, sp, 0x158
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L004DAA24
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s0)
L004DAA24:
    beqz a0, L004DAA3C
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L004DAA3C:
    addiu a0, sp, 0x158
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v1, 0x288(sp)
    lw v0, 0x28C(sp)
    sw v1, 0x150(sp)
    beqz v0, L004DAA6C
    sw v0, 0x154(sp)
    lw v1, 0x154(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004DAA6C:
    lw v0, 0xD0(s1)
    lui a1, 0x80
    addiu a1, a1, 0x55D0
    addiu a2, zero, 0x51
    addiu a3, zero, 0x7
    addiu t0, sp, 0x150
    jal func_0010BEE0
    addiu a0, v0, 0x20
    lw s0, 0x154(sp)
    beql s0, zero, L004DAADC
    lw v0, 0x288(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L004DAAD8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L004DAAD8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L004DAAD8:
    lw v0, 0x288(sp)
L004DAADC:
    addiu a0, sp, 0x148
    addiu a1, sp, 0x130
    addiu a2, sp, 0x2FC
    lw v0, 0x10(v0)
    lw v0, 0x0(v0)
    jal func_001E9430
    sw v0, 0x84(s2)
    lw v1, 0x148(sp)
    lw v0, 0x14C(sp)
    sw v1, 0x140(sp)
    beqz v0, L004DAB1C
    sw v0, 0x144(sp)
    lw v1, 0x144(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004DAB1C:
    lw v0, 0xD0(s1)
    lui a1, 0x80
    lw a3, 0x84(s2)
    addiu a1, a1, 0x55D0
    addiu a2, zero, 0x55
    addiu t0, sp, 0x140
    jal InvokeTargetByIdWithFileLine
    addiu a0, v0, 0x20
    lw s0, 0x144(sp)
    beql s0, zero, L004DAB8C
    lw s0, 0x14C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L004DAB88
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L004DAB88
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L004DAB88:
    lw s0, 0x14C(sp)
L004DAB8C:
    beql s0, zero, L004DABD8
    lw v0, 0x84(s2)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L004DABD4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L004DABD4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L004DABD4:
    lw v0, 0x84(s2)
L004DABD8:
    beql v0, zero, L004DAC94
    addiu a0, sp, 0x120
    lw a0, 0x114(s1)
    addiu a1, sp, 0x2A8
    addiu a2, sp, 0x2A4
    jal func_00167510
    addiu a3, zero, 0xD4
    beql v0, zero, L004DAC0C
    lwc1 $f20, -0x45E8(gp)
    jal func_00167660
    lw a0, 0x2A8(sp)
    lwc1 $f1, 0x2A4(sp)
    mul.s $f20, $f1, $f0
L004DAC0C:
    addiu a0, sp, 0x100
    jal func_0016DE60
    daddu a1, s1, zero
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x130
    jal func_000ED2F0
    addiu a2, sp, 0x100
    addiu a0, sp, 0xE0
    jal func_001F93C0
    addiu a1, sp, 0xF0
    mov.s $f12, $f20
    addiu a0, sp, 0xD0
    jal func_0016F6D0
    addiu a1, sp, 0xE0
    daddu a0, s1, zero
    jal func_001832D0
    addiu a1, sp, 0xD0
    lui v0, 0x85
    addiu a0, s1, 0x3FC
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x5
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    jal func_002D62C0
    sw v0, 0x10C(sp)
    addiu a0, s1, 0x3FC
    jal func_002D62C0
    addiu a1, zero, 0x10
    daddu a0, s1, zero
    jal func_001856D0
    addiu a1, zero, 0x15
    b L004DAD84
    daddu a0, s1, zero
L004DAC94:
    jal func_0016E680
    daddu a1, s1, zero
    addiu a0, sp, 0xC0
    jal func_00183720
    daddu a1, s1, zero
    lw a0, 0x114(s1)
    addiu a1, sp, 0x2A0
    addiu a2, sp, 0x29C
    jal func_00167510
    addiu a3, zero, 0xE4
    beql v0, zero, L004DACD4
    lwc1 $f12, -0x45E8(gp)
    jal func_00167660
    lw a0, 0x2A0(sp)
    lwc1 $f1, 0x29C(sp)
    mul.s $f12, $f1, $f0
L004DACD4:
    addiu a0, sp, 0xB0
    jal func_0016F6D0
    addiu a1, sp, 0x120
    addiu a0, sp, 0xA0
    addiu a1, sp, 0xC0
    jal func_000ED300
    addiu a2, sp, 0xB0
    addiu a0, sp, 0x110
    jal func_001F93C0
    addiu a1, sp, 0xA0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    jal func_00184230
    sw v0, 0xCC(sp)
    lw a0, 0x114(s1)
    mov.s $f20, $f0
    addiu a1, sp, 0x298
    addiu a2, sp, 0x294
    jal func_00167510
    addiu a3, zero, 0xD4
    beql v0, zero, L004DAD48
    lwc1 $f12, -0x45E8(gp)
    jal func_00167660
    lw a0, 0x298(sp)
    lwc1 $f1, 0x294(sp)
    mul.s $f12, $f1, $f0
L004DAD48:
    c.le.s $f12, $f20
    bc1tl L004DAD54
    mov.s $f12, $f20
L004DAD54:
    addiu a0, sp, 0x90
    jal func_0016F6D0
    addiu a1, sp, 0x120
    daddu a0, s1, zero
    jal func_001832D0
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    daddu a0, s1, zero
L004DAD84:
    jal func_0016E2C0
    addiu a1, zero, 0x2
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_001871A0
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_001856E0
    addiu a1, zero, 0x1A
    daddu a0, s1, zero
    jal func_001856D0
    addiu a1, zero, 0x19
    lw a1, -0x4DA4(gp)
    jal func_00188DC0
    daddu a0, s1, zero
    addiu a0, sp, 0x80
    jal func_00183250
    daddu a1, s1, zero
    daddu a0, s1, zero
    jal func_001859B0
    addiu a1, sp, 0x80
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    lw t9, 0x0(s1)
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x2
    lw s0, 0x28C(sp)
    beqz s0, L004DAE44
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L004DAE44
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L004DAE44
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L004DAE44:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x13C(sp)
    ld ra, 0x60(sp)
    lwc1 $f28, 0x20(sp)
    lq s2, 0x50(sp)
    lwc1 $f27, 0x1C(sp)
    lq s1, 0x40(sp)
    lwc1 $f26, 0x18(sp)
    lq s0, 0x30(sp)
    lwc1 $f25, 0x14(sp)
    lwc1 $f24, 0x10(sp)
    lwc1 $f23, 0xC(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x300
}
#pragma schedule on
/* CSonicStateHomingAttackDG_vfunc04 was func_004DA030 (address 0x004DA030); evidence: analysis/naming/names.csv */
