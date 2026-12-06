/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000F68B0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00168CE0(void);
extern "C" void func_00168D00(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F9760(void);
extern "C" void Message_MsgGetHorzVelocity_MakeSharedPtr(void);
extern "C" void Message_MsgGetMaxSpeed_MakeSharedPtr(void);
extern "C" void Message_MsgGetPlayerGimmickUsageCondition_MakeSharedPtr(void);
extern "C" void Message_MsgGetHomingTargetID_MakeSharedPtr(void);
extern "C" void Message_MsgIsBoostSpin_MakeSharedPtr(void);
extern "C" void Message_MsgIsDrift_MakeSharedPtr(void);
extern "C" void Message_MsgIsBoost_MakeSharedPtr(void);
extern "C" void Message_MsgChaosEnergyLevel_MakeSharedPtr(void);
extern "C" void func_0067AB60(void);
extern "C" void func_00688688(void);
extern "C" void func_00689188(void);
#pragma schedule off
extern "C" asm void CSonicFovAnimPlugin_vfunc02(void) {
    addiu sp, sp, -0x100
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00168CE0
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    jal func_00168D00
    daddu a0, s2, zero
    lw s0, 0x344(s1)
    lwc1 $f20, 0x14(s2)
    mov.s $f21, $f0
    jal Message_MsgGetHorzVelocity_MakeSharedPtr
    addiu a0, sp, 0xF0
    lw v1, 0xF0(sp)
    lw v0, 0xF4(sp)
    sw v1, 0xB0(sp)
    beqz v0, L003CCBC4
    sw v0, 0xB4(sp)
    lw v1, 0xB4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003CCBC4:
    lui a1, 0x7F
    addiu a0, s1, 0x20
    addiu a1, a1, 0x2A90
    addiu a2, zero, 0xF8
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xB0
    lw s3, 0xB4(sp)
    beql s3, zero, L003CCC30
    lw v0, 0xF0(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCC2C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCC2C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003CCC2C:
    lw v0, 0xF0(sp)
L003CCC30:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x60
    sw v1, 0x6C(sp)
    jal func_001F9760
    addiu a1, v0, 0x10
    jal func_001F93A0
    addiu a0, sp, 0x60
    lw s3, 0xF4(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mov.s $f23, $f0
    beqz s3, L003CCCA8
    sw v0, 0x6C(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCCA8
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCCA8
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003CCCA8:
    jal Message_MsgGetMaxSpeed_MakeSharedPtr
    addiu a0, sp, 0xE8
    lw v1, 0xE8(sp)
    lw v0, 0xEC(sp)
    sw v1, 0xA8(sp)
    beqz v0, L003CCCD4
    sw v0, 0xAC(sp)
    lw v1, 0xAC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003CCCD4:
    lui a1, 0x7F
    addiu a0, s1, 0x20
    addiu a1, a1, 0x2A90
    addiu a2, zero, 0x102
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xA8
    lw s3, 0xAC(sp)
    beql s3, zero, L003CCD40
    lw v0, 0xE8(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCD3C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCD3C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003CCD3C:
    lw v0, 0xE8(sp)
L003CCD40:
    lw s3, 0xEC(sp)
    beqz s3, L003CCD8C
    lwc1 $f22, 0x14(v0)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCD8C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCD8C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003CCD8C:
    c.le.s $f22, $f23
    bc1fl L003CCDA0
    addiu a0, sp, 0xA0
    mov.s $f22, $f23
    addiu a0, sp, 0xA0
L003CCDA0:
    jal Message_MsgChaosEnergyLevel_MakeSharedPtr
    addiu a1, sp, 0xFC
    lw v1, 0xA0(sp)
    lw v0, 0xA4(sp)
    sw v1, 0x98(sp)
    beqz v0, L003CCDCC
    sw v0, 0x9C(sp)
    lw v1, 0x9C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003CCDCC:
    lui a1, 0x7F
    addiu a0, s1, 0x20
    addiu a1, a1, 0x2A90
    addiu a2, zero, 0x10A
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x98
    lw s3, 0x9C(sp)
    beql s3, zero, L003CCE38
    lw s3, 0xA4(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCE34
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCE34
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003CCE34:
    lw s3, 0xA4(sp)
L003CCE38:
    beql s3, zero, L003CCE84
    addiu a0, sp, 0xD8
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCE80
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCE80
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003CCE80:
    addiu a0, sp, 0xD8
L003CCE84:
    jal Message_MsgGetPlayerGimmickUsageCondition_MakeSharedPtr
    nop
    lw v1, 0xD8(sp)
    lw v0, 0xDC(sp)
    sw v1, 0x90(sp)
    beqz v0, L003CCEB0
    sw v0, 0x94(sp)
    lw v1, 0x94(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003CCEB0:
    lui a1, 0x7F
    addiu a0, s1, 0x20
    addiu a1, a1, 0x2A90
    addiu a2, zero, 0x112
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x90
    lw s3, 0x94(sp)
    beql s3, zero, L003CCF1C
    addiu a0, sp, 0xD0
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCF18
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCF18
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003CCF18:
    addiu a0, sp, 0xD0
L003CCF1C:
    jal Message_MsgGetHomingTargetID_MakeSharedPtr
    nop
    lw v1, 0xD0(sp)
    lw v0, 0xD4(sp)
    sw v1, 0x88(sp)
    beqz v0, L003CCF48
    sw v0, 0x8C(sp)
    lw v1, 0x8C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003CCF48:
    lui a1, 0x7F
    addiu a0, s1, 0x20
    addiu a1, a1, 0x2A90
    addiu a2, zero, 0x116
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x88
    lw s3, 0x8C(sp)
    beql s3, zero, L003CCFB4
    lw v0, 0xD0(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCFB0
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CCFB0
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003CCFB0:
    lw v0, 0xD0(sp)
L003CCFB4:
    addiu a0, sp, 0xC8
    lbu v0, 0x14(v0)
    jal Message_MsgIsBoostSpin_MakeSharedPtr
    sb v0, 0xE3(sp)
    lw v1, 0xC8(sp)
    lw v0, 0xCC(sp)
    sw v1, 0x80(sp)
    beqz v0, L003CCFE8
    sw v0, 0x84(sp)
    lw v1, 0x84(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003CCFE8:
    lui a1, 0x7F
    addiu a0, s1, 0x20
    addiu a1, a1, 0x2A90
    addiu a2, zero, 0x11B
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x80
    lw s3, 0x84(sp)
    beql s3, zero, L003CD054
    lw v0, 0xC8(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CD050
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CD050
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003CD050:
    lw v0, 0xC8(sp)
L003CD054:
    addiu a0, sp, 0xC0
    lbu v0, 0x10(v0)
    jal Message_MsgIsDrift_MakeSharedPtr
    sb v0, 0xE2(sp)
    lw v1, 0xC0(sp)
    lw v0, 0xC4(sp)
    sw v1, 0x78(sp)
    beqz v0, L003CD088
    sw v0, 0x7C(sp)
    lw v1, 0x7C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003CD088:
    lui a1, 0x7F
    addiu a0, s1, 0x20
    addiu a1, a1, 0x2A90
    addiu a2, zero, 0x120
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x78
    lw s3, 0x7C(sp)
    beql s3, zero, L003CD0F4
    lw v0, 0xC0(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CD0F0
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CD0F0
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003CD0F0:
    lw v0, 0xC0(sp)
L003CD0F4:
    addiu a0, sp, 0xB8
    lbu v0, 0x10(v0)
    jal Message_MsgIsBoost_MakeSharedPtr
    sb v0, 0xE0(sp)
    lw v1, 0xB8(sp)
    lw v0, 0xBC(sp)
    sw v1, 0x70(sp)
    beqz v0, L003CD128
    sw v0, 0x74(sp)
    lw v1, 0x74(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003CD128:
    lui a1, 0x7F
    daddu a3, s0, zero
    addiu a0, s1, 0x20
    addiu a1, a1, 0x2A90
    addiu a2, zero, 0x125
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x70
    lw s0, 0x74(sp)
    beql s0, zero, L003CD194
    lw v0, 0xB8(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003CD190
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003CD190
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003CD190:
    lw v0, 0xB8(sp)
L003CD194:
    lw a2, 0xD8(sp)
    lbu a3, 0x10(v0)
    lbu v1, 0x10(a2)
    lbu v0, 0x11(a2)
    sb a3, 0xE1(sp)
    sb v0, 0xE5(sp)
    lbu v0, 0x12(a2)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    bnez v0, L003CD1CC
    sb v1, 0xE4(sp)
    lbu v0, 0x13(a2)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
L003CD1CC:
    lw s0, 0xBC(sp)
    beqz s0, L003CD218
    sb v0, 0xE6(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003CD218
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003CD218
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003CD218:
    lw s0, 0xC4(sp)
    beql s0, zero, L003CD268
    lw s0, 0xCC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003CD264
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003CD264
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003CD264:
    lw s0, 0xCC(sp)
L003CD268:
    beql s0, zero, L003CD2B4
    lw s0, 0xD4(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003CD2B0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003CD2B0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003CD2B0:
    lw s0, 0xD4(sp)
L003CD2B4:
    beql s0, zero, L003CD300
    lw s0, 0xDC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003CD2FC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003CD2FC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003CD2FC:
    lw s0, 0xDC(sp)
L003CD300:
    beqz s0, L003CD348
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003CD348
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003CD348
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003CD348:
    mtc1 zero, $f1
    nop
    c.le.s $f22, $f1
    bc1f L003CD364
    nop
    b L003CD3A8
    lui v0, 0x42B4
L003CD364:
    nop
    nop
    div.s $f1, $f23, $f22
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.lt.s $f0, $f1
    bc1fl L003CD388
    mov.s $f0, $f1
L003CD388:
    mtc1 zero, $f1
    nop
    c.le.s $f1, $f0
    bc1tl L003CD3A4
    mov.s $f1, $f0
    b L003CD3A4
    nop
L003CD3A4:
    lui v0, 0x42B4
L003CD3A8:
    mtc1 v0, $f0
    nop
    mul.s $f1, $f0, $f1
    lwc1 $f0, -0x7E84(gp)
    jal func_00688688
    mul.s $f12, $f0, $f1
    jal func_0067AB60
    daddu a0, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    lui t2, 0x89
    lui t1, 0x89
    lui v1, 0x3F80
    lui a2, 0x89
    lui a0, 0x89
    daddu v0, zero, zero
    addiu t2, t2, 0x1230
    addiu t1, t1, 0x11D0
    mtc1 zero, $f5
    addiu a2, a2, 0x11F0
    mtc1 v1, $f1
    addiu a0, a0, 0x1210
    addu v1, v0, sp
L003CD404:
    lbu v1, 0xE0(v1)
    beql v1, zero, L003CD464
    sll v1, v0, 3
    sll v1, v0, 3
    sll a1, v0, 2
    addu a3, s2, v1
    addu v1, t2, a1
    lwc1 $f2, 0x0(v1)
    swc1 $f2, 0x1C(a3)
    addu v1, t1, a1
    lwc1 $f2, 0x20(a3)
    lwc1 $f3, 0x0(v1)
    adda.s $f5, $f2
    madd.s $f2, $f21, $f3
    c.lt.s $f1, $f2
    bc1f L003CD44C
    addiu a1, a3, 0x20
    mov.s $f2, $f1
L003CD44C:
    c.le.s $f5, $f2
    bc1t L003CD45C
    nop
    mov.s $f2, $f5
L003CD45C:
    b L003CD510
    swc1 $f2, 0x0(a1)
L003CD464:
    addu t0, s2, v1
    lwc1 $f2, 0x1C(t0)
    c.lt.s $f5, $f2
    bc1f L003CD4C0
    addiu a3, t0, 0x1C
    sub.s $f2, $f2, $f21
    sll v1, v0, 2
    addu v1, t1, v1
    swc1 $f2, 0x0(a3)
    lwc1 $f2, 0x20(t0)
    lwc1 $f3, 0x0(v1)
    adda.s $f5, $f2
    madd.s $f2, $f21, $f3
    c.lt.s $f1, $f2
    bc1f L003CD4A8
    addiu a1, t0, 0x20
    mov.s $f2, $f1
L003CD4A8:
    c.le.s $f5, $f2
    bc1t L003CD4B8
    nop
    mov.s $f2, $f5
L003CD4B8:
    b L003CD510
    swc1 $f2, 0x0(a1)
L003CD4C0:
    sll a3, v0, 2
    addu v1, a2, a3
    lwc1 $f4, 0x0(v1)
    lwc1 $f2, 0x20(t0)
    addu v1, a0, a3
    lwc1 $f3, 0x0(v1)
    adda.s $f5, $f4
    sub.s $f3, $f3, $f4
    madd.s $f3, $f0, $f3
    adda.s $f5, $f2
    msub.s $f2, $f3, $f21
    c.lt.s $f1, $f2
    bc1f L003CD4FC
    addiu a1, t0, 0x20
    mov.s $f2, $f1
L003CD4FC:
    c.le.s $f5, $f2
    bc1t L003CD50C
    nop
    mov.s $f2, $f5
L003CD50C:
    swc1 $f2, 0x0(a1)
L003CD510:
    addiu v0, v0, 0x1
    slti v1, v0, 0x7
    bnel v1, zero, L003CD404
    addu v1, v0, sp
    lw a0, 0xFC(sp)
    lui v1, 0x76
    lui v0, 0x76
    addiu v1, v1, 0x1DA0
    lwc1 $f2, -0x6154(gp)
    addiu v0, v0, 0x1DB0
    sll a0, a0, 2
    addu v1, v1, a0
    addu v0, v0, a0
    lwc1 $f5, 0x0(v1)
    mul.s $f2, $f2, $f21
    mtc1 zero, $f3
    lwc1 $f4, 0x0(v0)
    adda.s $f3, $f5
    c.lt.s $f1, $f2
    sub.s $f3, $f4, $f5
    bc1f L003CD56C
    madd.s $f4, $f0, $f3
    mov.s $f2, $f1
L003CD56C:
    lwc1 $f0, 0x18(s2)
    mtc1 zero, $f3
    nop
    c.le.s $f3, $f2
    bc1t L003CD58C
    sub.s $f4, $f4, $f0
    b L003CD594
    lwc1 $f2, 0x18(s2)
L003CD58C:
    mov.s $f3, $f2
    lwc1 $f2, 0x18(s2)
L003CD594:
    lui v1, 0x89
    mtc1 zero, $f0
    daddu a1, zero, zero
    addiu v1, v1, 0x11B0
    adda.s $f0, $f2
    madd.s $f4, $f4, $f3
    swc1 $f4, 0x18(s2)
L003CD5B0:
    sll a0, a1, 3
    sll v0, a1, 2
    addu a0, s2, a0
    addu v0, v1, v0
    lwc1 $f3, 0x20(a0)
    addiu a1, a1, 0x1
    lwc1 $f0, 0x0(v0)
    sub.s $f2, $f1, $f3
    slti v0, a1, 0x7
    mula.s $f3, $f0
    bnez v0, L003CD5B0
    madd.s $f4, $f4, $f2
    lwc1 $f0, -0x7E84(gp)
    daddu a0, s1, zero
    mov.s $f13, $f20
    jal func_000F68B0
    mul.s $f12, $f0, $f4
    ld ra, 0x50(sp)
    lwc1 $f23, 0xC(sp)
    lq s3, 0x40(sp)
    lwc1 $f22, 0x8(sp)
    lq s2, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    addiu v0, zero, 0x1
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on
/* CSonicFovAnimPlugin_vfunc02 was func_003CCB50 (address 0x003CCB50); evidence: analysis/naming/names.csv */
