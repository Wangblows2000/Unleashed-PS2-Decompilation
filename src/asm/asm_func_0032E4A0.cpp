/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001DA790(void);
extern "C" void Message_MsgGetPosition_MakeSharedPtr(void);
extern "C" void func_001ED750(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9CF0(void);
extern "C" void func_001F9E20(void);
extern "C" void func_001FA1B0(void);
extern "C" void Message_MsgGetVelocity_MakeSharedPtr(void);
extern "C" void Message_MsgGetOldPosition_MakeSharedPtr(void);
extern "C" void Message_MsgGetMaxVelocity_MakeSharedPtr(void);
extern "C" void Message_MsgGetSonicGearMinVelicity_MakeSharedPtr(void);
extern "C" void Message_MsgActionChain_MakeSharedPtr(void);
extern "C" void Message_MsgApplyImpulse_MakeSharedPtr2(void);
extern "C" void func_00516E40(void);
#pragma schedule off
extern "C" asm void func_0032E4A0(void) {
    addiu sp, sp, -0x270
    daddu a2, zero, zero
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw a0, -0x5028(gp)
    sw a1, 0x5C(sp)
    jal func_001ED750
    daddu a1, zero, zero
    daddu s0, v0, zero
    addiu a0, sp, 0x1E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1EC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1DC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1CC(sp)
    addiu a0, sp, 0x258
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0x1E0
    lw v1, 0x258(sp)
    lw v0, 0x25C(sp)
    sw v1, 0x250(sp)
    beqz v0, L0032E544
    sw v0, 0x254(sp)
    lw v1, 0x254(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0032E544:
    lui a1, 0x7D
    addiu a0, s1, 0x20
    addiu a1, a1, 0x4C40
    addiu a2, zero, 0x142
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x250
    lw s2, 0x254(sp)
    beql s2, zero, L0032E5B0
    lw s2, 0x25C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E5AC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E5AC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0032E5AC:
    lw s2, 0x25C(sp)
L0032E5B0:
    beql s2, zero, L0032E5FC
    addiu a0, sp, 0x248
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E5F8
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E5F8
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0032E5F8:
    addiu a0, sp, 0x248
L0032E5FC:
    jal Message_MsgGetOldPosition_MakeSharedPtr
    addiu a1, sp, 0x1D0
    lw v1, 0x248(sp)
    lw v0, 0x24C(sp)
    sw v1, 0x240(sp)
    beqz v0, L0032E628
    sw v0, 0x244(sp)
    lw v1, 0x244(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0032E628:
    lui a1, 0x7D
    addiu a0, s1, 0x20
    addiu a1, a1, 0x4C40
    addiu a2, zero, 0x143
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x240
    lw s2, 0x244(sp)
    beql s2, zero, L0032E694
    lw s2, 0x24C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E690
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E690
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0032E690:
    lw s2, 0x24C(sp)
L0032E694:
    beql s2, zero, L0032E6E0
    addiu a0, sp, 0x238
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E6DC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E6DC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0032E6DC:
    addiu a0, sp, 0x238
L0032E6E0:
    jal Message_MsgGetVelocity_MakeSharedPtr
    addiu a1, sp, 0x1C0
    lw v1, 0x238(sp)
    lw v0, 0x23C(sp)
    sw v1, 0x230(sp)
    beqz v0, L0032E70C
    sw v0, 0x234(sp)
    lw v1, 0x234(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0032E70C:
    lui a1, 0x7D
    addiu a0, s1, 0x20
    addiu a1, a1, 0x4C40
    addiu a2, zero, 0x145
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x230
    lw s2, 0x234(sp)
    beql s2, zero, L0032E778
    lw s2, 0x23C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E774
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E774
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0032E774:
    lw s2, 0x23C(sp)
L0032E778:
    beql s2, zero, L0032E7C4
    addiu a0, sp, 0x180
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E7C0
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E7C0
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0032E7C0:
    addiu a0, sp, 0x180
L0032E7C4:
    jal func_001F9E20
    addiu a1, s1, 0xC0
    addiu a0, sp, 0x160
    addiu a1, sp, 0x180
    jal func_001DA790
    addiu a2, sp, 0x1D0
    addiu a0, sp, 0x150
    addiu a1, sp, 0x1D0
    jal func_000DB420
    addiu a2, sp, 0x160
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x180
    sw v0, 0x15C(sp)
    addiu a2, sp, 0x1E0
    jal func_001DA790
    sw v0, 0x16C(sp)
    addiu a0, sp, 0x130
    addiu a1, sp, 0x1E0
    jal func_000DB420
    addiu a2, sp, 0x140
    lwc1 $f0, 0x1D8(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x120
    sw v0, 0x13C(sp)
    addiu a1, sp, 0x1E0
    abs.s $f21, $f0
    sw v0, 0x14C(sp)
    lwc1 $f0, 0x1E8(sp)
    addiu a2, sp, 0x1D0
    jal func_000ED2F0
    abs.s $f20, $f0
    add.s $f0, $f20, $f21
    addiu a0, sp, 0x110
    addiu a1, sp, 0x120
    div.s $f12, $f21, $f0
    nop
    nop
    jal func_0016F6D0
    nop
    addiu a0, sp, 0x100
    addiu a1, sp, 0x1D0
    jal func_000ED300
    addiu a2, sp, 0x110
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x1E0
    jal func_000DB420
    addiu a2, sp, 0x100
    lwc1 $f1, 0x1E4(sp)
    lui v0, 0x85
    lwc1 $f0, -0x7744(gp)
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    addiu a0, sp, 0xE0
    sw v0, 0x10C(sp)
    addiu a1, s1, 0xC0
    add.s $f0, $f1, $f0
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    addiu a2, sp, 0x1E0
    jal func_001DA790
    swc1 $f0, 0x1E4(sp)
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x1E0
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xC0
    sw v0, 0xDC(sp)
    jal func_001F9CF0
    sw v0, 0xEC(sp)
    jal func_001F93A0
    addiu a0, sp, 0x1C0
    mov.s $f20, $f0
    addiu a0, sp, 0x228
    addiu a1, sp, 0x5C
    addiu a2, sp, 0x26C
    sw zero, 0x26C(sp)
    jal Message_MsgGetSonicGearMinVelicity_MakeSharedPtr
    sw zero, 0x268(sp)
    lw v1, 0x228(sp)
    lw v0, 0x22C(sp)
    sw v1, 0x220(sp)
    beqz v0, L0032E938
    sw v0, 0x224(sp)
    lw v1, 0x224(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0032E938:
    lui a1, 0x7D
    addiu a0, s1, 0x20
    addiu a1, a1, 0x4C40
    addiu a2, zero, 0x160
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x220
    lw s2, 0x224(sp)
    beql s2, zero, L0032E9A4
    lw s2, 0x22C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E9A0
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E9A0
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0032E9A0:
    lw s2, 0x22C(sp)
L0032E9A4:
    beql s2, zero, L0032E9F0
    addiu a0, sp, 0x218
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E9EC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032E9EC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0032E9EC:
    addiu a0, sp, 0x218
L0032E9F0:
    jal Message_MsgGetMaxVelocity_MakeSharedPtr
    addiu a1, sp, 0x268
    lw v1, 0x218(sp)
    lw v0, 0x21C(sp)
    sw v1, 0x210(sp)
    beqz v0, L0032EA1C
    sw v0, 0x214(sp)
    lw v1, 0x214(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0032EA1C:
    lui a1, 0x7D
    addiu a0, s1, 0x20
    addiu a1, a1, 0x4C40
    addiu a2, zero, 0x162
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x210
    lw s2, 0x214(sp)
    beql s2, zero, L0032EA88
    lw s2, 0x21C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032EA84
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032EA84
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0032EA84:
    lw s2, 0x21C(sp)
L0032EA88:
    beql s2, zero, L0032EAD4
    lwc1 $f4, 0x268(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032EAD0
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032EAD0
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0032EAD0:
    lwc1 $f4, 0x268(sp)
L0032EAD4:
    c.le.s $f20, $f4
    bc1tl L0032EAE8
    lwc1 $f2, 0x1A4(s1)
    mov.s $f20, $f4
    lwc1 $f2, 0x1A4(s1)
L0032EAE8:
    addiu a0, sp, 0x80
    lwc1 $f1, 0x1A8(s1)
    addiu a1, s1, 0x184
    mtc1 zero, $f0
    nop
    adda.s $f0, $f2
    sub.s $f0, $f1, $f2
    sw zero, 0x1C0(sp)
    lwc1 $f3, 0x26C(sp)
    sub.s $f2, $f20, $f3
    sub.s $f1, $f4, $f3
    div.s $f1, $f2, $f1
    madd.s $f0, $f1, $f0
    lwc1 $f1, 0x1A0(s1)
    neg.s $f0, $f0
    swc1 $f1, 0x1C4(sp)
    jal func_00516E40
    swc1 $f0, 0x1C8(sp)
    addiu a0, sp, 0x90
    jal func_001FA1B0
    addiu a1, sp, 0x80
    addiu a0, sp, 0x70
    addiu a1, sp, 0x90
    jal func_001DA790
    addiu a2, sp, 0x1C0
    addiu a0, sp, 0x60
    addiu a1, sp, 0x1C0
    jal func_000DB420
    addiu a2, sp, 0x70
    lui v0, 0x85
    lui t1, 0x7D
    addiu v0, v0, -0x5D40
    lui t2, 0x7D
    sw v0, 0x6C(sp)
    lui t3, 0x7D
    sw v0, 0x7C(sp)
    addiu a0, sp, 0x208
    lwc1 $f0, 0x1AC(s1)
    addiu a1, sp, 0x1E0
    addiu a2, sp, 0x170
    addiu a3, sp, 0x1C0
    addiu t0, sp, 0x264
    addiu t1, t1, 0x4C28
    addiu t2, t2, 0x4C30
    addiu t3, t3, 0x4C38
    jal Message_MsgApplyImpulse_MakeSharedPtr2
    swc1 $f0, 0x264(sp)
    lw v1, 0x208(sp)
    lw v0, 0x20C(sp)
    sw v1, 0x200(sp)
    beqz v0, L0032EBC8
    sw v0, 0x204(sp)
    lw v1, 0x204(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0032EBC8:
    lui a1, 0x7D
    addiu a0, s1, 0x20
    addiu a1, a1, 0x4C40
    addiu a2, zero, 0x17F
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x200
    lw s2, 0x204(sp)
    beql s2, zero, L0032EC34
    lw s2, 0x20C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032EC30
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032EC30
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0032EC30:
    lw s2, 0x20C(sp)
L0032EC34:
    beql s2, zero, L0032EC80
    addiu v0, zero, 0x2
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032EC7C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0032EC7C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0032EC7C:
    addiu v0, zero, 0x2
L0032EC80:
    addiu a0, sp, 0x1F8
    sw v0, 0x260(sp)
    addiu a1, s1, 0x194
    addiu a2, s1, 0x198
    jal Message_MsgActionChain_MakeSharedPtr
    addiu a3, sp, 0x260
    lw v1, 0x1F8(sp)
    lw v0, 0x1FC(sp)
    sw v1, 0x1F0(sp)
    beqz v0, L0032ECBC
    sw v0, 0x1F4(sp)
    lw v1, 0x1F4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0032ECBC:
    lui a1, 0x7D
    addiu a0, s1, 0x20
    daddu a3, s0, zero
    addiu a1, a1, 0x4C40
    addiu a2, zero, 0x185
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x1F0
    lw s0, 0x1F4(sp)
    beql s0, zero, L0032ED28
    lw s0, 0x1FC(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0032ED24
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0032ED24
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0032ED24:
    lw s0, 0x1FC(sp)
L0032ED28:
    beqz s0, L0032ED70
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0032ED70
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0032ED70
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0032ED70:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x17C(sp)
    sw v1, 0x1CC(sp)
    sw v1, 0x1DC(sp)
    sw v1, 0x1EC(sp)
    ld ra, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x270
}
#pragma schedule on

