/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001ED750(void);
extern "C" void Message_MsgScenarioStageFinishAction_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void MnResult_SendMsgScenarioStageFinishAction(void) {
    addiu sp, sp, -0x40
    addiu v0, zero, 0x1
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    sw v0, 0x3C(sp)
    lw a0, 0x54(a0)
    beql a0, zero, L00331CF8
    addiu v0, zero, 0x2
    beq a0, v0, L00331CF8
    nop
    addiu v1, zero, 0x2
    beq a0, v1, L00331CF8
    nop
    addiu v0, zero, 0x3
    beql a0, v0, L00331CF8
    daddu v0, zero, zero
    b L00331CF8
    daddu v0, v1, zero
    daddu v0, zero, zero
    b L00331CF8
    nop
    addiu v0, zero, 0x2
    b L00331CF8
    nop
    daddu v0, v1, zero
L00331CF8:
    sw v0, 0x38(sp)
    addiu a0, sp, 0x30
    addiu a1, sp, 0x3C
    jal Message_MsgScenarioStageFinishAction_MakeSharedPtr
    addiu a2, sp, 0x38
    lw v1, 0x30(sp)
    lw v0, 0x34(sp)
    sw v1, 0x28(sp)
    beqz v0, L00331D30
    sw v0, 0x2C(sp)
    lw v1, 0x2C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00331D30:
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED750
    daddu a2, zero, zero
    lui a1, 0x7D
    addiu a0, s0, 0x20
    addiu a1, a1, 0x4F90
    addiu a2, zero, 0x3A9
    daddu a3, v0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x28
    lw s0, 0x2C(sp)
    beql s0, zero, L00331DAC
    lw s0, 0x34(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00331DA8
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00331DA8
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00331DA8:
    lw s0, 0x34(sp)
L00331DAC:
    beql s0, zero, L00331DF8
    ld ra, 0x10(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00331DF4
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00331DF4
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00331DF4:
    ld ra, 0x10(sp)
L00331DF8:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on
/* MnResult_SendMsgScenarioStageFinishAction was func_00331C90 (address 0x00331C90); evidence: analysis/naming/names.csv */
