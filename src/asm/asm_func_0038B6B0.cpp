/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00299560(void);
extern "C" void Message_MsgGetMoveIdle_MakeSharedPtr(void);
extern "C" void Message_MsgPlayActorMotionCheck_MakeSharedPtr(void);
extern "C" void Message_MsgIsAbsoluteStop_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void func_0038B6B0(void) {
    addiu sp, sp, -0x70
    addiu v0, zero, 0x3
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x0(a1)
    beq v1, v0, L0038B948
    daddu s1, a0, zero
    addiu v0, zero, 0x2
    beql v1, v0, L0038B834
    sb zero, 0x6E(sp)
    addiu v0, zero, 0x1
    beql v1, v0, L0038B73C
    addiu a0, sp, 0x60
    beql v1, zero, L0038B6F8
    lw v1, 0x78(s1)
    b L0038BA48
    daddu v0, zero, zero
L0038B6F8:
    bnel v1, zero, L0038B708
    lbu v1, 0x1D5(s1)
    b L0038BA4C
    ld ra, 0x20(sp)
L0038B708:
    bnel v1, v0, L0038B718
    lw v0, -0x5288(gp)
    b L0038BA48
    nop
L0038B718:
    lw a0, 0x6F8(v0)
    beqz a0, L0038BA44
    nop
    jal func_00299560
    nop
    beqz v0, L0038BA44
    nop
    b L0038BA48
    addiu v0, zero, 0x1
L0038B73C:
    addiu a1, sp, 0x6F
    jal Message_MsgGetMoveIdle_MakeSharedPtr
    sb zero, 0x6F(sp)
    lw v1, 0x60(sp)
    lw v0, 0x64(sp)
    sw v1, 0x58(sp)
    beqz v0, L0038B76C
    sw v0, 0x5C(sp)
    lw v1, 0x5C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0038B76C:
    lw a3, 0xC4(s1)
    lui a1, 0x7F
    addiu a0, s1, 0x20
    addiu a1, a1, -0x1C30
    addiu a2, zero, 0x4B9
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x58
    lw s0, 0x5C(sp)
    beql s0, zero, L0038B7D8
    lw s0, 0x64(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038B7D4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038B7D4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0038B7D4:
    lw s0, 0x64(sp)
L0038B7D8:
    beql s0, zero, L0038B824
    lbu v0, 0x6F(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038B820
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038B820
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0038B820:
    lbu v0, 0x6F(sp)
L0038B824:
    beqz v0, L0038BA44
    nop
    b L0038BA48
    addiu v0, zero, 0x1
L0038B834:
    lw v0, 0x4(a1)
    sll v0, v0, 2
    addu v0, v0, s1
    lw s0, 0xA4(v0)
    bnel s0, zero, L0038B854
    addiu a0, sp, 0x50
    b L0038BA48
    addiu v0, zero, 0x1
L0038B854:
    jal Message_MsgPlayActorMotionCheck_MakeSharedPtr
    addiu a1, sp, 0x6E
    lw v1, 0x50(sp)
    lw v0, 0x54(sp)
    sw v1, 0x48(sp)
    beqz v0, L0038B880
    sw v0, 0x4C(sp)
    lw v1, 0x4C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0038B880:
    lui a1, 0x7F
    addiu a0, s1, 0x20
    daddu a3, s0, zero
    addiu a1, a1, -0x1C30
    addiu a2, zero, 0x4C8
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x48
    lw s0, 0x4C(sp)
    beql s0, zero, L0038B8EC
    lw s0, 0x54(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038B8E8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038B8E8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0038B8E8:
    lw s0, 0x54(sp)
L0038B8EC:
    beql s0, zero, L0038B938
    lbu v0, 0x6E(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038B934
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038B934
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0038B934:
    lbu v0, 0x6E(sp)
L0038B938:
    beqz v0, L0038BA44
    nop
    b L0038BA48
    addiu v0, zero, 0x1
L0038B948:
    addiu a0, sp, 0x40
    addiu a1, sp, 0x6D
    jal Message_MsgIsAbsoluteStop_MakeSharedPtr
    sb zero, 0x6D(sp)
    lw v1, 0x40(sp)
    lw v0, 0x44(sp)
    sw v1, 0x38(sp)
    beqz v0, L0038B97C
    sw v0, 0x3C(sp)
    lw v1, 0x3C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0038B97C:
    lw a3, 0xC4(s1)
    lui a1, 0x7F
    addiu a0, s1, 0x20
    addiu a1, a1, -0x1C30
    addiu a2, zero, 0x4D2
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x38
    lw s0, 0x3C(sp)
    beql s0, zero, L0038B9E8
    lw s0, 0x44(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038B9E4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038B9E4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0038B9E4:
    lw s0, 0x44(sp)
L0038B9E8:
    beql s0, zero, L0038BA34
    lbu v0, 0x6D(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038BA30
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0038BA30
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0038BA30:
    lbu v0, 0x6D(sp)
L0038BA34:
    beqz v0, L0038BA44
    nop
    b L0038BA48
    addiu v0, zero, 0x1
L0038BA44:
    daddu v0, zero, zero
L0038BA48:
    ld ra, 0x20(sp)
L0038BA4C:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

