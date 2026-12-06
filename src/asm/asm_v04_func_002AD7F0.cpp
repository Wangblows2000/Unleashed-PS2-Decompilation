/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001F9310(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void Message_MsgGetPathPosFrom1DPos_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void func_002AD7F0(void) {
    addiu sp, sp, -0x100
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    addiu a0, sp, 0xF8
    swc1 $f20, 0x0(sp)
    daddu s0, a1, zero
    jal Message_MsgGetPathPosFrom1DPos_MakeSharedPtr
    mov.s $f20, $f12
    lwc1 $f0, 0x134(s2)
    addiu a0, sp, 0xC0
    addiu a1, s2, 0x190
    addiu a2, s2, 0x150
    jal func_000DB420
    swc1 $f0, 0x13C(s2)
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0xCC(sp)
    sb v0, 0x1A4(s2)
    sb zero, 0x1A3(s2)
    lui v0, 0x3F00
    lwc1 $f0, 0x134(s2)
    mtc1 v0, $f2
    add.s $f0, $f0, $f20
    swc1 $f0, 0x134(s2)
    lwc1 $f1, 0x138(s2)
    lwc1 $f0, 0x134(s2)
    sub.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1t L002AD89C
    daddu s1, zero, zero
    mtc1 zero, $f0
    nop
    c.le.s $f20, $f0
    bc1tl L002AD894
    addiu s1, zero, 0x1
    swc1 $f1, 0x134(s2)
    addiu s1, zero, 0x1
L002AD894:
    b L002AD8C8
    sb s1, 0x1A3(s2)
L002AD89C:
    c.lt.s $f0, $f2
    bc1fl L002AD8CC
    lwc1 $f0, 0x134(s2)
    mtc1 zero, $f0
    nop
    c.lt.s $f20, $f0
    bc1fl L002AD8C4
    addiu s1, zero, 0x1
    swc1 $f2, 0x134(s2)
    addiu s1, zero, 0x1
L002AD8C4:
    sb s1, 0x1A3(s2)
L002AD8C8:
    lwc1 $f0, 0x134(s2)
L002AD8CC:
    lw v0, 0xF8(sp)
    swc1 $f0, 0x10(v0)
    lw v1, 0xF8(sp)
    lw v0, 0xFC(sp)
    sw v1, 0xF0(sp)
    beqz v0, L002AD8F8
    sw v0, 0xF4(sp)
    lw v1, 0xF4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002AD8F8:
    lw a3, 0x118(s2)
    lui a1, 0x7D
    daddu a0, s0, zero
    addiu a1, a1, -0x26E0
    addiu a2, zero, 0x158
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xF0
    lw s0, 0xF4(sp)
    beql s0, zero, L002AD964
    lw v0, 0xF8(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD960
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD960
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002AD960:
    lw v0, 0xF8(sp)
L002AD964:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0xE0
    sw v1, 0xEC(sp)
    jal func_001F9760
    addiu a1, v0, 0x20
    lwc1 $f0, -0x7EE4(gp)
    abs.s $f1, $f20
    c.le.s $f1, $f0
    bc1tl L002ADA64
    addiu a0, sp, 0x50
    bnez s1, L002ADA60
    nop
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xDC(sp)
    mtc1 zero, $f0
    nop
    c.lt.s $f20, $f0
    bc1fl L002AD9F4
    addiu a0, sp, 0x90
    addiu a0, sp, 0xB0
    addiu a1, sp, 0xE0
    jal func_000ED2F0
    addiu a2, s2, 0x150
    addiu a0, sp, 0xA0
    addiu a1, sp, 0xD0
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    b L002ADA20
    sw v0, 0xBC(sp)
L002AD9F4:
    addiu a1, s2, 0x150
    jal func_000ED2F0
    addiu a2, sp, 0xE0
    addiu a0, sp, 0x80
    addiu a1, sp, 0xD0
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
L002ADA20:
    jal Vec3_Normalize
    addiu a0, sp, 0xD0
    lui a2, 0x88
    addiu a0, sp, 0x70
    addiu a1, sp, 0xD0
    jal func_001F9310
    addiu a2, a2, 0xF90
    addiu a0, sp, 0x60
    addiu a1, s2, 0x160
    jal func_000DB420
    addiu a2, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    sw v0, 0xDC(sp)
L002ADA60:
    addiu a0, sp, 0x50
L002ADA64:
    addiu a1, s2, 0x150
    jal func_000DB420
    addiu a2, sp, 0xE0
    lw s1, 0xFC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu s0, s2, 0x150
    sw v0, 0x5C(sp)
    beqz s1, L002ADACC
    sw v0, 0xEC(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002ADACC
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002ADACC
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L002ADACC:
    daddu v0, s0, zero
    ld ra, 0x40(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

