/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000FD0C0(void);
extern "C" void func_000FDA10(void);
extern "C" void func_000FE1A0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001ED790(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_001F8840(void);
extern "C" void func_001F8AC0(void);
extern "C" void func_001F8B90(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_00250AF0(void);
extern "C" void Message_MsgPlayPlayer_MakeSharedPtr(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void func_0038B210(void) {
    addiu sp, sp, -0x190
    daddu a2, zero, zero
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    lw a0, -0x5028(gp)
    jal func_001ED7D0
    daddu a1, zero, zero
    bnel v0, zero, L0038B430
    addiu a0, sp, 0x188
    lui a1, 0x7F
    addiu a0, s1, 0x8
    jal func_00681890
    addiu a1, a1, -0x1C50
    bnez v0, L0038B42C
    nop
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED790
    addiu a2, zero, 0x1
    daddu s0, v0, zero
    beql s0, zero, L0038B574
    ld ra, 0x30(sp)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x170
    jal func_001F9D00
    addiu a1, v0, 0x120
    addiu a0, sp, 0x130
    jal func_001FA490
    addiu a1, s2, 0x150
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x130
    lwc1 $f0, -0x7E9C(gp)
    sw v0, 0x12C(sp)
    lui v0, 0x40A0
    addiu a2, sp, 0x120
    sw v0, 0x128(sp)
    swc1 $f0, 0x120(sp)
    jal func_001FA590
    sw zero, 0x124(sp)
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x59B0
    addiu a1, sp, 0x110
    sw v0, 0xFC(sp)
    lwc1 $f0, 0x174(sp)
    lui v0, 0x85
    sw zero, 0xF0(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    jal func_001F9760
    swc1 $f0, 0x114(sp)
    lw t9, 0x1C(s0)
    daddu a0, s0, zero
    lw t9, 0x108(t9)
    jalr ra, t9
    addiu a1, sp, 0xF0
    addiu a0, sp, 0xE0
    jal func_001F8B90
    addiu a1, sp, 0x130
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x40
    sw v0, 0x4C(sp)
    addiu a2, zero, 0x7FFF
    lui v0, 0x3F80
    sw zero, 0x40(sp)
    sw v0, 0x44(sp)
    jal func_001F8AC0
    sw zero, 0x48(sp)
    addiu a0, sp, 0x60
    addiu a1, sp, 0xE0
    jal func_001F8840
    addiu a2, sp, 0x50
    lwc1 $f0, 0x68(sp)
    lui v0, 0x85
    lwc1 $f2, 0x60(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f1, 0x64(sp)
    sw v0, 0x4C(sp)
    swc1 $f0, 0xE8(sp)
    lui v0, 0x85
    swc1 $f0, 0xD8(sp)
    addiu v0, v0, -0x59E0
    lwc1 $f0, 0x6C(sp)
    sw zero, 0xC0(sp)
    sw v0, 0xCC(sp)
    swc1 $f2, 0xE0(sp)
    swc1 $f2, 0xD0(sp)
    daddu a0, s0, zero
    swc1 $f1, 0xE4(sp)
    swc1 $f1, 0xD4(sp)
    swc1 $f0, 0xEC(sp)
    swc1 $f0, 0xDC(sp)
    lw t9, 0x1C(s0)
    lw t9, 0x114(t9)
    jalr ra, t9
    addiu a1, sp, 0xC0
    lw v1, 0x80(s2)
    addiu v0, zero, 0xC
    mtc1 zero, $f0
    bne v1, v0, L0038B3CC
    nop
    lui v0, 0x4334
    mtc1 v0, $f0
L0038B3CC:
    lui v0, 0x85
    sw zero, 0xA0(sp)
    addiu v0, v0, 0x5130
    daddu a0, s0, zero
    sw v0, 0xAC(sp)
    swc1 $f0, 0xB4(sp)
    addiu v0, zero, 0x2
    sw v0, 0xB0(sp)
    lw t9, 0x1C(s0)
    lw t9, 0x220(t9)
    jalr ra, t9
    addiu a1, sp, 0xA0
    lui v1, 0x85
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu v1, v1, -0x59D0
    sw v1, 0xAC(sp)
    sw v1, 0xCC(sp)
    sw v1, 0xFC(sp)
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    b L0038B570
    sw v0, 0x17C(sp)
L0038B42C:
    addiu a0, sp, 0x188
L0038B430:
    daddu a1, s1, zero
    addiu a2, s1, 0x4
    jal Message_MsgPlayPlayer_MakeSharedPtr
    addiu a3, s1, 0x8
    lw v1, 0x188(sp)
    lw v0, 0x18C(sp)
    sw v1, 0x180(sp)
    beqz v0, L0038B464
    sw v0, 0x184(sp)
    lw v1, 0x184(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0038B464:
    lw a3, 0xC4(s2)
    lui a1, 0x7F
    addiu a0, s2, 0x20
    addiu a1, a1, -0x1C30
    addiu a2, zero, 0x482
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x180
    lw s0, 0x184(sp)
    beql s0, zero, L0038B4D0
    lw s0, 0x18C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038B4CC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038B4CC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0038B4CC:
    lw s0, 0x18C(sp)
L0038B4D0:
    beql s0, zero, L0038B51C
    lw v1, 0x0(s1)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038B518
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038B518
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0038B518:
    lw v1, 0x0(s1)
L0038B51C:
    addiu v0, zero, 0x4
    bne v1, v0, L0038B570
    nop
    addiu a0, s2, 0x124
    jal func_000FDA10
    addiu a1, zero, 0x2
    daddu a1, v0, zero
    jal func_000FE1A0
    addiu a0, sp, 0x70
    lw v0, 0x88(sp)
    slti at, v0, 0x81
    bnel at, zero, L0038B568
    addiu a0, sp, 0x70
    lw a0, -0x4EAC(gp)
    beqz a0, L0038B564
    nop
    jal func_00250AF0
    addiu a1, sp, 0x70
L0038B564:
    addiu a0, sp, 0x70
L0038B568:
    jal func_000FD0C0
    addiu a1, zero, -0x1
L0038B570:
    ld ra, 0x30(sp)
L0038B574:
    addiu v0, zero, 0x1
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x190
}
#pragma schedule on

