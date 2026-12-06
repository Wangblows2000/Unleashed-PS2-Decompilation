/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001ED750(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F96E0(void);
extern "C" void func_001F9C80(void);
extern "C" void Message_MsgSetOutOfControl_MakeSharedPtr(void);
extern "C" void func_003989F0(void);
extern "C" void func_00433B10(void);
extern "C" void func_00433BD0(void);
extern "C" void func_004353B0(void);
extern "C" void func_004353D0(void);
extern "C" void func_00435A50(void);
#pragma schedule off
extern "C" asm void GimSonicIvy_SendExternalTakeOnAndOutOfControl(void) {
    addiu sp, sp, -0xA0
    daddu a1, zero, zero
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw a0, -0x5028(gp)
    jal func_001ED750
    daddu a2, zero, zero
    daddu s1, v0, zero
    jal func_00433BD0
    addiu a0, sp, 0x70
    jal func_00433B10
    addiu a0, sp, 0x60
    addiu a0, sp, 0x50
    jal func_001F9C80
    addiu a1, s2, 0xC0
    jal func_001F93A0
    addiu a0, sp, 0x70
    jal func_004353D0
    mov.s $f20, $f0
    lui v0, 0x3F80
    mtc1 v0, $f14
    nop
    div.s $f0, $f14, $f0
    nop
    mtc1 zero, $f13
    jal func_004353B0
    mul.s $f12, $f20, $f0
    swc1 $f0, 0x268(s2)
    lui v0, 0x4000
    mtc1 v0, $f3
    addiu a0, sp, 0x60
    lui v0, 0x3F80
    addiu a1, sp, 0x50
    lwc1 $f1, -0x75BC(gp)
    mtc1 v0, $f2
    lwc1 $f0, 0x268(s2)
    div.s $f1, $f2, $f1
    mul.s $f1, $f3, $f1
    div.s $f0, $f0, $f1
    nop
    nop
    jal func_001F96E0
    swc1 $f0, 0x26C(s2)
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1tl L00435190
    addiu v0, zero, 0x1
    sw zero, 0x264(s2)
    addiu v0, zero, 0x1
    b L00435198
    sw v0, 0x270(s2)
L00435190:
    sw v0, 0x264(s2)
    sw zero, 0x270(s2)
L00435198:
    addiu v0, zero, 0x1
    lui a1, 0x80
    addiu a0, sp, 0x98
    sw v0, 0x274(s2)
    jal func_003989F0
    addiu a1, a1, -0x6460
    lw v1, 0x98(sp)
    lw v0, 0x9C(sp)
    sw v1, 0x90(sp)
    beqz v0, L004351D4
    sw v0, 0x94(sp)
    lw v1, 0x94(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004351D4:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, -0x6450
    addiu a2, zero, 0x292
    daddu a3, s1, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x90
    lw s0, 0x94(sp)
    beql s0, zero, L00435240
    lw s0, 0x9C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0043523C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0043523C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0043523C:
    lw s0, 0x9C(sp)
L00435240:
    beql s0, zero, L0043528C
    daddu a0, s2, zero
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00435288
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00435288
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00435288:
    daddu a0, s2, zero
L0043528C:
    jal func_00435A50
    addiu a1, zero, 0x1
    lui a1, 0x80
    addiu a0, sp, 0x88
    jal Message_MsgSetOutOfControl_MakeSharedPtr
    addiu a1, a1, -0x6458
    lw v1, 0x88(sp)
    lw v0, 0x8C(sp)
    sw v1, 0x80(sp)
    beqz v0, L004352C8
    sw v0, 0x84(sp)
    lw v1, 0x84(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004352C8:
    lui a1, 0x80
    addiu a0, s2, 0x20
    daddu a3, s1, zero
    addiu a1, a1, -0x6450
    addiu a2, zero, 0x299
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x80
    lw s0, 0x84(sp)
    beql s0, zero, L00435334
    lw s0, 0x8C(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00435330
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00435330
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00435330:
    lw s0, 0x8C(sp)
L00435334:
    beqz s0, L0043537C
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0043537C
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0043537C
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0043537C:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x5C(sp)
    sw v1, 0x6C(sp)
    sw v1, 0x7C(sp)
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on
/* GimSonicIvy_SendExternalTakeOnAndOutOfControl was func_004350B0 (address 0x004350B0); evidence: analysis/naming/names.csv */
