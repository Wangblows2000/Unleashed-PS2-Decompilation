/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001DA790(void);
extern "C" void Message_MsgGetPosition_MakeSharedPtr(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001F9E20(void);
extern "C" void func_0032D540(void);
extern "C" void func_003D7DA0(void);
extern "C" void func_003D7DB0(void);
#pragma schedule off
extern "C" asm void func_0032CA00(void) {
    addiu sp, sp, -0x170
    addiu v0, zero, 0x2710
    sd ra, 0x60(sp)
    mtc1 v0, $f0
    sq s4, 0x50(sp)
    lui v0, 0x85
    sq s3, 0x40(sp)
    addiu v0, v0, -0x5D40
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    addiu a0, sp, 0xF0
    sq s0, 0x10(sp)
    daddu s2, zero, zero
    swc1 $f20, 0x0(sp)
    daddu s1, zero, zero
    cvt.s.w $f20, $f0
    jal func_001F94C0
    sw v0, 0xFC(sp)
    addiu v0, zero, 0x2
    addiu a0, sp, 0x160
    sw v0, 0x16C(sp)
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0xF0
    lw v1, 0x160(sp)
    lw v0, 0x164(sp)
    sw v1, 0x158(sp)
    beqz v0, L0032CA84
    sw v0, 0x15C(sp)
    lw v1, 0x15C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0032CA84:
    lw a3, 0x204(s3)
    lui a1, 0x7D
    addiu a0, s3, 0x20
    addiu a1, a1, 0x4A20
    addiu a2, zero, 0x154
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x158
    lw s0, 0x15C(sp)
    beql s0, zero, L0032CAF0
    lw s0, 0x164(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032CAEC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032CAEC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0032CAEC:
    lw s0, 0x164(sp)
L0032CAF0:
    beql s0, zero, L0032CB3C
    addiu a0, sp, 0xB0
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032CB38
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032CB38
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0032CB38:
    addiu a0, sp, 0xB0
L0032CB3C:
    jal func_001F9E20
    addiu a1, s3, 0xC0
    addiu a0, sp, 0xA0
    addiu a1, sp, 0xB0
    jal func_001DA790
    addiu a2, sp, 0xF0
    addiu a0, sp, 0x90
    addiu a1, sp, 0xF0
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    daddu s0, zero, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    sll v1, s0, 2
L0032CB7C:
    lui v0, 0x7D
    addu v1, v1, s0
    addiu v0, v0, 0x4960
    sll v1, v1, 2
    addiu a0, s3, 0x1A0
    jal func_003D7DA0
    addu a1, v0, v1
    daddu s4, v0, zero
    addiu a0, s3, 0x1A0
    daddu a1, s4, zero
    addiu a2, sp, 0x100
    jal func_003D7DB0
    daddu a3, zero, zero
    addiu a0, sp, 0x80
    jal func_001F9D00
    addiu a1, sp, 0x100
    addiu a0, sp, 0x70
    addiu a1, sp, 0xF0
    jal func_000ED2F0
    addiu a2, sp, 0x80
    jal func_001F93A0
    addiu a0, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    c.lt.s $f0, $f20
    sw v0, 0x7C(sp)
    bc1f L0032CBF8
    sw v0, 0x8C(sp)
    mov.s $f20, $f0
    daddu s2, s4, zero
    daddu s1, s0, zero
L0032CBF8:
    addiu s0, s0, 0x1
    slti v0, s0, 0x5
    bnel v0, zero, L0032CB7C
    sll v1, s0, 2
    sw s2, 0x208(s3)
    addiu a0, sp, 0x150
    addiu a1, sp, 0x16C
    jal func_0032D540
    sb s1, 0x202(s3)
    lw v1, 0x150(sp)
    lw v0, 0x154(sp)
    sw v1, 0x148(sp)
    beqz v0, L0032CC40
    sw v0, 0x14C(sp)
    lw v1, 0x14C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0032CC40:
    lw a3, 0x204(s3)
    lui a1, 0x7D
    addiu a0, s3, 0x20
    addiu a1, a1, 0x4A20
    addiu a2, zero, 0x16F
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x148
    lw s0, 0x14C(sp)
    beql s0, zero, L0032CCAC
    lw s0, 0x154(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032CCA8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032CCA8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0032CCA8:
    lw s0, 0x154(sp)
L0032CCAC:
    beqz s0, L0032CCF4
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032CCF4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032CCF4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0032CCF4:
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0xFC(sp)
    ld ra, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x170
}
#pragma schedule on

