/* ASM FALLBACK: C attempts did not reproduce the original (bool range tests and stack slot order) */
#include "common.h"
extern "C" void func_000ED2F0(void);
extern "C" void func_00109540(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_0010BD30(void);
extern "C" void Message_MsgDead_MakeSharedPtr(void);
extern "C" void func_001ED750(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FD0F0(void);
extern "C" void GimSonicST2Wall_SendMsgChangeCamera(void);
extern "C" void func_003D7DF0(void);
extern "C" void func_003D8380(void);
#pragma schedule off
extern "C" asm void func_003D1580(void) {
    addiu sp, sp, -0x130
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    jal func_003D8380
    addiu a0, s0, 0x1E8
    mtc1 zero, $f1
    nop
    c.lt.s $f1, $f0
    bc1t L003D15B4
    addiu a0, zero, 0x1
    daddu a0, zero, zero
L003D15B4:
    beql a0, zero, L003D15DC
    andi v1, a0, 0xFF
    lui v1, 0x4370
    mtc1 v1, $f1
    nop
    c.le.s $f0, $f1
    bc1t L003D15D8
    addiu a0, zero, 0x1
    daddu a0, zero, zero
L003D15D8:
    andi v1, a0, 0xFF
L003D15DC:
    bnel v1, zero, L003D1634
    addiu a0, sp, 0x108
    lui v1, 0x4370
    mtc1 v1, $f1
    nop
    c.le.s $f1, $f0
    bc1t L003D1600
    addiu a0, zero, 0x1
    daddu a0, zero, zero
L003D1600:
    beql a0, zero, L003D1628
    andi v1, a0, 0xFF
    lui v1, 0x43AA
    mtc1 v1, $f1
    nop
    c.lt.s $f0, $f1
    bc1t L003D1624
    addiu a0, zero, 0x1
    daddu a0, zero, zero
L003D1624:
    andi v1, a0, 0xFF
L003D1628:
    beql v1, zero, L003D188C
    ld ra, 0x20(sp)
    addiu a0, sp, 0x108
L003D1634:
    jal func_00109CA0
    nop
    jal func_00109CA0
    addiu a0, sp, 0xF8
    daddu a0, s0, zero
    jal func_00109540
    daddu a1, zero, zero
    daddu a0, v0, zero
    addiu a1, sp, 0x108
    jal func_001FD0F0
    daddu a2, zero, zero
    daddu a0, s0, zero
    jal func_00109540
    addiu a1, zero, 0x1
    daddu a0, v0, zero
    addiu a1, sp, 0xF8
    jal func_001FD0F0
    daddu a2, zero, zero
    lw v0, 0x108(sp)
    beql v0, zero, L003D1844
    lw v0, 0x100(sp)
    lw v0, 0xF8(sp)
    beqz v0, L003D1840
    nop
    lui a1, 0x7C
    addiu a0, sp, 0xA0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lui a1, 0x7C
    addiu a0, sp, 0x60
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lw a1, -0x60D8(gp)
    addiu a0, s0, 0x1B0
    addiu a2, sp, 0xA0
    jal func_003D7DF0
    addiu a3, s0, 0xC0
    lw a1, -0x60D4(gp)
    addiu a0, s0, 0x1B0
    addiu a2, sp, 0x60
    jal func_003D7DF0
    addiu a3, s0, 0xC0
    addiu a0, sp, 0x50
    jal func_001F9D00
    addiu a1, sp, 0xA0
    addiu a0, sp, 0x40
    jal func_001F9D00
    addiu a1, sp, 0x60
    addiu a0, sp, 0x30
    addiu a1, sp, 0x50
    jal func_000ED2F0
    addiu a2, sp, 0x40
    jal func_001F93A0
    addiu a0, sp, 0x30
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x3C(sp)
    lwc1 $f1, 0x1AC(s0)
    c.lt.s $f0, $f1
    bc1f L003D1830
    nop
    jal Message_MsgDead_MakeSharedPtr
    addiu a0, sp, 0xF0
    lw v1, 0xF0(sp)
    lw v0, 0xF4(sp)
    sw v1, 0xE8(sp)
    beqz v0, L003D1754
    sw v0, 0xEC(sp)
    lw v1, 0xEC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003D1754:
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED750
    daddu a2, zero, zero
    lui a1, 0x7F
    daddu a3, v0, zero
    addiu a0, s0, 0x20
    addiu a1, a1, 0x3120
    mtc1 zero, $f12
    addiu a2, zero, 0x1C6
    jal func_0010BD30
    addiu t0, sp, 0xE8
    lw s1, 0xEC(sp)
    beql s1, zero, L003D17D4
    lw s1, 0xF4(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L003D17D0
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L003D17D0
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L003D17D0:
    lw s1, 0xF4(sp)
L003D17D4:
    beql s1, zero, L003D1820
    daddu a0, s0, zero
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L003D181C
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L003D181C
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L003D181C:
    daddu a0, s0, zero
L003D1820:
    jal GimSonicST2Wall_SendMsgChangeCamera
    nop
    addiu v0, zero, 0x1
    sw v0, 0x210(s0)
L003D1830:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4C(sp)
    sw v0, 0x5C(sp)
L003D1840:
    lw v0, 0x100(sp)
L003D1844:
    addiu v1, sp, 0xFC
    sw v1, 0x124(sp)
    addiu a0, sp, 0x12C
    addiu a1, sp, 0xF8
    addiu a2, sp, 0x128
    sw v0, 0x128(sp)
    jal func_00109B10
    addiu a3, sp, 0x124
    lw v0, 0x110(sp)
    addiu v1, sp, 0x10C
    sw v1, 0x118(sp)
    addiu a0, sp, 0x120
    addiu a1, sp, 0x108
    addiu a2, sp, 0x11C
    sw v0, 0x11C(sp)
    jal func_00109B10
    addiu a3, sp, 0x118
    ld ra, 0x20(sp)
L003D188C:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x130
}
#pragma schedule on

