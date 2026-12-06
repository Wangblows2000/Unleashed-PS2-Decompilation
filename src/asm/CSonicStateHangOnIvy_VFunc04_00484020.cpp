/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED300(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00164070(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00183250(void);
extern "C" void func_001859B0(void);
extern "C" void func_00188BD0(void);
extern "C" void func_00190210(void);
extern "C" void func_001DCE50(void);
extern "C" void func_001DD5C0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9C80(void);
extern "C" void func_001F9C90(void);
extern "C" void Message_MsgGetExternalTakeOnInfo_MakeSharedPtr(void);
extern "C" void CPlayerSpeedStateHangOnBase_Enter(void);
extern "C" void Message_MsgExternalTakeGetVelocity_MakeSharedPtr(void);
extern "C" void Message_MsgExternalTakeAddVelocity_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void CSonicStateHangOnIvy_VFunc04(void) {
    addiu sp, sp, -0x140
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    daddu s0, v0, zero
    jal func_001DD5C0
    daddu a0, s0, zero
    beql v0, zero, L00484060
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_001DCE50
    daddu a1, zero, zero
    daddu a0, s0, zero
L00484060:
    jal func_00188BD0
    nop
    sw v0, 0x68(s1)
    addiu a0, sp, 0x138
    jal Message_MsgGetExternalTakeOnInfo_MakeSharedPtr
    addiu a1, s1, 0x70
    lw v1, 0x138(sp)
    lw v0, 0x13C(sp)
    sw v1, 0x130(sp)
    beqz v0, L0048409C
    sw v0, 0x134(sp)
    lw v1, 0x134(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0048409C:
    lw v0, 0xD0(s0)
    lui a1, 0x80
    lw a3, 0x68(s1)
    addiu a1, a1, -0x19D0
    addiu a2, zero, 0x31
    addiu t0, sp, 0x130
    jal InvokeTargetByIdWithFileLine
    addiu a0, v0, 0x20
    lw s2, 0x134(sp)
    beql s2, zero, L0048410C
    lw s2, 0x13C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00484108
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00484108
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00484108:
    lw s2, 0x13C(sp)
L0048410C:
    beql s2, zero, L00484158
    addiu a0, sp, 0xD0
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00484154
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00484154
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00484154:
    addiu a0, sp, 0xD0
L00484158:
    jal func_001F9C80
    addiu a1, s1, 0x70
    addiu a0, sp, 0xC0
    jal func_001F93C0
    addiu a1, sp, 0xD0
    addiu a0, sp, 0xB0
    addiu a1, s1, 0xB0
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x70
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    jal func_001F9C90
    sw v0, 0xDC(sp)
    addiu a0, sp, 0x90
    jal func_001F93C0
    addiu a1, sp, 0xA0
    addiu a0, sp, 0x80
    addiu a1, s1, 0xD0
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    jal func_001F94C0
    sw v0, 0x10C(sp)
    addiu a0, sp, 0x128
    jal Message_MsgExternalTakeGetVelocity_MakeSharedPtr
    addiu a1, sp, 0x100
    lw v1, 0x128(sp)
    lw v0, 0x12C(sp)
    sw v1, 0x120(sp)
    beqz v0, L00484208
    sw v0, 0x124(sp)
    lw v1, 0x124(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00484208:
    lw v0, 0xD0(s0)
    lui a1, 0x80
    lw a3, 0x68(s1)
    addiu a1, a1, -0x19D0
    addiu a2, zero, 0x37
    addiu t0, sp, 0x120
    jal InvokeTargetByIdWithFileLine
    addiu a0, v0, 0x20
    lw s2, 0x124(sp)
    beql s2, zero, L00484278
    lw s2, 0x12C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00484274
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00484274
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00484274:
    lw s2, 0x12C(sp)
L00484278:
    beql s2, zero, L004842C4
    addiu a0, sp, 0x70
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004842C0
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004842C0
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004842C0:
    addiu a0, sp, 0x70
L004842C4:
    jal func_00183250
    daddu a1, s0, zero
    addiu a0, s1, 0xB0
    jal func_001F9300
    addiu a1, sp, 0x70
    mov.s $f12, $f0
    addiu a0, sp, 0x60
    jal func_0016F6D0
    addiu a1, s1, 0xB0
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x100
    jal func_000ED300
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xF0
    sw v0, 0x6C(sp)
    jal Message_MsgExternalTakeAddVelocity_MakeSharedPtr
    sw v0, 0x7C(sp)
    lw v1, 0x118(sp)
    lw v0, 0x11C(sp)
    sw v1, 0x110(sp)
    beqz v0, L00484338
    sw v0, 0x114(sp)
    lw v1, 0x114(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00484338:
    lw v0, 0xD0(s0)
    lui a1, 0x80
    lw a3, 0x68(s1)
    addiu a1, a1, -0x19D0
    addiu a2, zero, 0x39
    addiu t0, sp, 0x110
    jal InvokeTargetByIdWithFileLine
    addiu a0, v0, 0x20
    lw s2, 0x114(sp)
    beql s2, zero, L004843A8
    lw s2, 0x11C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004843A4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004843A4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004843A4:
    lw s2, 0x11C(sp)
L004843A8:
    beql s2, zero, L004843F4
    daddu a0, s0, zero
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004843F0
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004843F0
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004843F0:
    daddu a0, s0, zero
L004843F4:
    jal func_0016E2C0
    addiu a1, zero, 0x2F
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x6
    sw zero, 0xC0(s1)
    addiu v0, zero, 0x1
    sb v0, 0xC4(s1)
    addiu a0, sp, 0x50
    jal func_00190210
    daddu a1, s0, zero
    addiu a0, sp, 0xE0
    jal func_001F93C0
    addiu a1, sp, 0x50
    lui v0, 0x85
    addiu a0, s1, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xE0
    jal func_001F9300
    sw v0, 0x5C(sp)
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1fl L00484488
    daddu a0, s0, zero
    addiu a0, sp, 0x40
    jal func_0016FF70
    addiu a1, s1, 0xD0
    daddu a0, s0, zero
    jal func_001859B0
    addiu a1, sp, 0x40
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L004844A0
    sw v0, 0x4C(sp)
L00484488:
    jal func_001859B0
    addiu a1, s1, 0xD0
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, s1, 0xB0
L004844A0:
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    jal CPlayerSpeedStateHangOnBase_Enter
    sw v0, 0xEC(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xFC(sp)
    sw v1, 0x10C(sp)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x140
}
#pragma schedule on
/* CSonicStateHangOnIvy_VFunc04 was func_00484020 (address 0x00484020); evidence: analysis/naming/names.csv */
