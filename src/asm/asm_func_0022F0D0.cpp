/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0010BD30(void);
extern "C" void func_0016F6D0(void);
extern "C" void Message_MsgGetPosition_MakeSharedPtr(void);
extern "C" void func_001ECFA0(void);
extern "C" void func_001F2890(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FA490(void);
extern "C" void std_exception_Destruct7(void);
extern "C" void Message_MsgGetVelocity_MakeSharedPtr(void);
extern "C" void Message_MsgGetOldPosition_MakeSharedPtr(void);
extern "C" void Message_MsgGetOldVelocity_MakeSharedPtr(void);
extern "C" void Message_MsgGetWallWalkVelocity_MakeSharedPtr(void);
extern "C" void Message_MsgHitForwardPath_MakeSharedPtr(void);
extern "C" void func_00238EF0(void);
extern "C" void func_00238FD0(void);
#pragma schedule off
extern "C" asm void func_0022F0D0(void) {
    addiu sp, sp, -0x310
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    lw s0, 0x0(a1)
    lw a0, -0x5028(gp)
    jal func_001ECFA0
    sb zero, 0x30F(sp)
    daddu s1, v0, zero
    addiu a0, sp, 0x270
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x27C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x28C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x26C(sp)
    addiu a0, sp, 0x2F8
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0x260
    lw v1, 0x2F8(sp)
    lw v0, 0x2FC(sp)
    sw v1, 0x2F0(sp)
    beqz v0, L0022F174
    sw v0, 0x2F4(sp)
    lw v1, 0x2F4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0022F174:
    lui a1, 0x7C
    addiu a0, s3, 0x20
    addiu a1, a1, 0x6410
    addiu a2, zero, 0xA2
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2F0
    lw s4, 0x2F4(sp)
    beql s4, zero, L0022F1E0
    lw s4, 0x2FC(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F1DC
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F1DC
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L0022F1DC:
    lw s4, 0x2FC(sp)
L0022F1E0:
    beql s4, zero, L0022F22C
    lbu v0, 0x139(s3)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F228
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F228
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L0022F228:
    lbu v0, 0x139(s3)
L0022F22C:
    beql v0, zero, L0022FA20
    lw a0, 0x120(s3)
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x25C(sp)
    addiu a0, sp, 0x2E8
    addiu a1, sp, 0x30E
    jal Message_MsgGetWallWalkVelocity_MakeSharedPtr
    addiu a2, sp, 0x250
    lw v1, 0x2E8(sp)
    lw v0, 0x2EC(sp)
    sw v1, 0x2E0(sp)
    beqz v0, L0022F27C
    sw v0, 0x2E4(sp)
    lw v1, 0x2E4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0022F27C:
    lui a1, 0x7C
    addiu a0, s3, 0x20
    addiu a1, a1, 0x6410
    addiu a2, zero, 0xA9
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2E0
    lw s4, 0x2E4(sp)
    beql s4, zero, L0022F2E8
    lw s4, 0x2EC(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F2E4
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F2E4
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L0022F2E4:
    lw s4, 0x2EC(sp)
L0022F2E8:
    beql s4, zero, L0022F334
    lbu v0, 0x30E(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F330
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F330
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L0022F330:
    lbu v0, 0x30E(sp)
L0022F334:
    beql v0, zero, L0022F520
    lui v0, 0x85
    addiu a0, sp, 0x180
    jal func_001F93C0
    addiu a1, sp, 0x250
    addiu a0, sp, 0x170
    addiu a1, sp, 0x250
    jal func_000DB420
    addiu a2, sp, 0x180
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x160
    mtc1 v0, $f12
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    jal func_0016F6D0
    addiu a1, sp, 0x250
    addiu a0, sp, 0x240
    addiu a1, sp, 0x260
    jal func_000ED2F0
    addiu a2, sp, 0x160
    lui v1, 0x85
    lui v0, 0x4040
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x150
    sw v1, 0x16C(sp)
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x250
    addiu a0, sp, 0x230
    addiu a1, sp, 0x260
    jal func_000ED300
    addiu a2, sp, 0x150
    lui v0, 0x85
    lw t0, -0x4FC4(gp)
    addiu v0, v0, -0x5D40
    daddu a0, s1, zero
    sw v0, 0x15C(sp)
    addiu a1, sp, 0x270
    addiu a2, sp, 0x240
    jal func_001F2890
    addiu a3, sp, 0x230
    beqz v0, L0022F50C
    nop
    lw s0, 0x120(s3)
    jal func_00238EF0
    daddu a0, s0, zero
    daddu a1, v0, zero
    jal func_001FA490
    addiu a0, sp, 0x110
    jal func_00238FD0
    daddu a0, s0, zero
    lw a2, 0x11C(s3)
    lwc1 $f12, 0x130(s3)
    lw a3, 0x134(s3)
    daddu t1, v0, zero
    addiu a0, sp, 0x300
    addiu a1, s3, 0x114
    jal std_exception_Destruct7
    addiu t0, sp, 0x110
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x22C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x21C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x20C(sp)
    lw a0, 0x300(sp)
    mtc1 zero, $f12
    daddu a1, zero, zero
    addiu a2, sp, 0x220
    addiu a3, sp, 0x210
    lw t9, 0x0(a0)
    lw t9, 0x3C(t9)
    jalr ra, t9
    addiu t0, sp, 0x200
    addiu a0, sp, 0x270
    jal func_001F9300
    addiu a1, sp, 0x250
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L0022F4B4
    lw s0, 0x304(sp)
    addiu v0, zero, 0x1
    sb v0, 0x30F(sp)
    lw s0, 0x304(sp)
L0022F4B4:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x20C(sp)
    sw v0, 0x21C(sp)
    beqz s0, L0022F50C
    sw v0, 0x22C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0022F50C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0022F50C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0022F50C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x23C(sp)
    b L0022FA10
    sw v0, 0x24C(sp)
L0022F520:
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1FC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1E0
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
    addiu a0, sp, 0x2D8
    jal Message_MsgGetVelocity_MakeSharedPtr
    addiu a1, sp, 0x1E0
    lw v1, 0x2D8(sp)
    lw v0, 0x2DC(sp)
    sw v1, 0x2D0(sp)
    beqz v0, L0022F59C
    sw v0, 0x2D4(sp)
    lw v1, 0x2D4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0022F59C:
    lui a1, 0x7C
    addiu a0, s3, 0x20
    addiu a1, a1, 0x6410
    addiu a2, zero, 0xC4
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2D0
    lw s4, 0x2D4(sp)
    beql s4, zero, L0022F608
    lw s4, 0x2DC(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F604
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F604
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L0022F604:
    lw s4, 0x2DC(sp)
L0022F608:
    beql s4, zero, L0022F654
    addiu a0, sp, 0x2C8
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F650
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F650
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L0022F650:
    addiu a0, sp, 0x2C8
L0022F654:
    jal Message_MsgGetOldPosition_MakeSharedPtr
    addiu a1, sp, 0x1D0
    lw v1, 0x2C8(sp)
    lw v0, 0x2CC(sp)
    sw v1, 0x2C0(sp)
    beqz v0, L0022F680
    sw v0, 0x2C4(sp)
    lw v1, 0x2C4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0022F680:
    lui a1, 0x7C
    addiu a0, s3, 0x20
    addiu a1, a1, 0x6410
    addiu a2, zero, 0xC5
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2C0
    lw s4, 0x2C4(sp)
    beql s4, zero, L0022F6EC
    lw s4, 0x2CC(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F6E8
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F6E8
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L0022F6E8:
    lw s4, 0x2CC(sp)
L0022F6EC:
    beql s4, zero, L0022F738
    addiu a0, sp, 0x2B8
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F734
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0022F734
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L0022F734:
    addiu a0, sp, 0x2B8
L0022F738:
    jal Message_MsgGetOldVelocity_MakeSharedPtr
    addiu a1, sp, 0x1C0
    lw v1, 0x2B8(sp)
    lw v0, 0x2BC(sp)
    sw v1, 0x2B0(sp)
    beqz v0, L0022F764
    sw v0, 0x2B4(sp)
    lw v1, 0x2B4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0022F764:
    lui a1, 0x7C
    daddu a3, s0, zero
    addiu a0, s3, 0x20
    addiu a1, a1, 0x6410
    addiu a2, zero, 0xC6
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2B0
    lw s0, 0x2B4(sp)
    beql s0, zero, L0022F7D0
    lw s0, 0x2BC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0022F7CC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0022F7CC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0022F7CC:
    lw s0, 0x2BC(sp)
L0022F7D0:
    beql s0, zero, L0022F81C
    addiu a0, sp, 0x100
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0022F818
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0022F818
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0022F818:
    addiu a0, sp, 0x100
L0022F81C:
    jal func_001F93C0
    addiu a1, sp, 0x1E0
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x1E0
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0xE0
    mtc1 v0, $f12
    sw v1, 0xFC(sp)
    sw v1, 0x10C(sp)
    jal func_0016F6D0
    addiu a1, sp, 0x1E0
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x1F0
    jal func_000ED2F0
    addiu a2, sp, 0xE0
    lui v1, 0x85
    lui v0, 0x4040
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0xD0
    sw v1, 0xEC(sp)
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x1E0
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x1F0
    jal func_000ED300
    addiu a2, sp, 0xD0
    lui v0, 0x85
    lw t0, -0x4FC4(gp)
    addiu v0, v0, -0x5D40
    daddu a0, s1, zero
    sw v0, 0xDC(sp)
    addiu a1, sp, 0x270
    addiu a2, sp, 0x1B0
    jal func_001F2890
    addiu a3, sp, 0x1A0
    beql v0, zero, L0022F8F0
    addiu a0, sp, 0xC0
    addiu a0, sp, 0x270
    jal func_001F9300
    addiu a1, sp, 0x1E0
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1t L0022F8EC
    nop
    addiu v0, zero, 0x1
    sb v0, 0x30F(sp)
L0022F8EC:
    addiu a0, sp, 0xC0
L0022F8F0:
    addiu a1, sp, 0x1F0
    jal func_000ED2F0
    addiu a2, sp, 0x1D0
    addiu a0, sp, 0x190
    jal func_001F93C0
    addiu a1, sp, 0xC0
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0xB0
    sw v1, 0xCC(sp)
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x190
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x1F0
    jal func_000ED2F0
    addiu a2, sp, 0xB0
    addiu a0, sp, 0x90
    addiu a1, sp, 0x1B0
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v1, 0x85
    lui v0, 0x4040
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x80
    mtc1 v0, $f12
    sw v1, 0x9C(sp)
    sw v1, 0xAC(sp)
    addiu a1, sp, 0x190
    jal func_0016F6D0
    sw v1, 0xBC(sp)
    addiu a0, sp, 0x70
    addiu a1, sp, 0x1F0
    jal func_000ED300
    addiu a2, sp, 0x80
    addiu a0, sp, 0x60
    addiu a1, sp, 0x1A0
    jal func_000DB420
    addiu a2, sp, 0x70
    lui v0, 0x85
    lw t0, -0x4FC4(gp)
    addiu v0, v0, -0x5D40
    daddu a0, s1, zero
    sw v0, 0x6C(sp)
    addiu a1, sp, 0x270
    sw v0, 0x7C(sp)
    addiu a2, sp, 0x1B0
    sw v0, 0x8C(sp)
    jal func_001F2890
    addiu a3, sp, 0x1A0
    beqz v0, L0022F9EC
    nop
    addiu a0, sp, 0x270
    jal func_001F9300
    addiu a1, sp, 0x190
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1t L0022F9EC
    nop
    addiu v0, zero, 0x1
    sb v0, 0x30F(sp)
L0022F9EC:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x19C(sp)
    sw v0, 0x1AC(sp)
    sw v0, 0x1BC(sp)
    sw v0, 0x1CC(sp)
    sw v0, 0x1DC(sp)
    sw v0, 0x1EC(sp)
    sw v0, 0x1FC(sp)
L0022FA10:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x25C(sp)
    lw a0, 0x120(s3)
L0022FA20:
    jal func_00238FD0
    nop
    sw v0, 0x308(sp)
    jal func_00238EF0
    lw a0, 0x120(s3)
    daddu a3, v0, zero
    addiu a0, sp, 0x2A8
    addiu a1, s3, 0x114
    addiu a2, s3, 0x11C
    addiu t0, sp, 0x30F
    jal Message_MsgHitForwardPath_MakeSharedPtr
    addiu t1, sp, 0x308
    lw v1, 0x2A8(sp)
    lw v0, 0x2AC(sp)
    sw v1, 0x2A0(sp)
    beqz v0, L0022FA74
    sw v0, 0x2A4(sp)
    lw v1, 0x2A4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0022FA74:
    lw a3, 0x0(s2)
    lui a1, 0x7C
    addiu a0, s3, 0x20
    addiu a1, a1, 0x6410
    mtc1 zero, $f12
    addiu a2, zero, 0xE2
    jal func_0010BD30
    addiu t0, sp, 0x2A0
    lw s0, 0x2A4(sp)
    beql s0, zero, L0022FAE4
    lw s0, 0x2AC(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0022FAE0
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0022FAE0
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0022FAE0:
    lw s0, 0x2AC(sp)
L0022FAE4:
    beqz s0, L0022FB2C
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0022FB2C
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0022FB2C
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0022FB2C:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x26C(sp)
    sw v1, 0x28C(sp)
    sw v1, 0x27C(sp)
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x310
}
#pragma schedule on

