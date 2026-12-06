/* ASM FALLBACK: 4 C attempts did not reproduce the original (list local stack slot and loop entry differ) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_00109540(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_0010BB70(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F96E0(void);
extern "C" void func_001F9CF0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FD0F0(void);
extern "C" void func_00201C00(void);
extern "C" void Message_MsgGetVelocity_MakeSharedPtr(void);
extern "C" void Message_MsgGetOldPosition_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void func_0032C620(void) {
    addiu sp, sp, -0x110
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s2, a0, zero
    sq s1, 0x10(sp)
    addiu a0, sp, 0xE0
    jal func_00109CA0
    sq s0, 0x0(sp)
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xBC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xAC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x9C(sp)
    daddu a0, s2, zero
    jal func_00109540
    daddu a1, zero, zero
    daddu a0, v0, zero
    addiu a1, sp, 0xE0
    jal func_001FD0F0
    daddu a2, zero, zero
    lw v0, 0xE0(sp)
    beql v0, zero, L0032C9A8
    addiu v0, sp, 0xE4
    lw v1, 0xE8(sp)
    b L0032C95C
    addiu v0, sp, 0xE4
L0032C6B0:
    jal func_00201C00
    lw a0, 0x8(v1)
    jal func_0010BB70
    daddu a0, v0, zero
    daddu s1, v0, zero
    addiu a0, sp, 0xD8
    jal Message_MsgGetVelocity_MakeSharedPtr
    addiu a1, sp, 0xB0
    lw v1, 0xD8(sp)
    lw v0, 0xDC(sp)
    sw v1, 0xD0(sp)
    beqz v0, L0032C6F4
    sw v0, 0xD4(sp)
    lw v1, 0xD4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0032C6F4:
    lui a1, 0x7D
    addiu a0, s2, 0x20
    addiu a1, a1, 0x4A20
    addiu a2, zero, 0x130
    daddu a3, s1, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xD0
    lw s0, 0xD4(sp)
    beql s0, zero, L0032C760
    lw s0, 0xDC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032C75C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032C75C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0032C75C:
    lw s0, 0xDC(sp)
L0032C760:
    beql s0, zero, L0032C7AC
    addiu a0, sp, 0x80
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032C7A8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032C7A8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0032C7A8:
    addiu a0, sp, 0x80
L0032C7AC:
    jal func_001F9CF0
    addiu a1, s2, 0xC0
    addiu a0, sp, 0x80
    jal func_001F96E0
    addiu a1, sp, 0xB0
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1f L0032C7D8
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L0032C7D8:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    bnez v1, L0032C9A4
    sw v0, 0x8C(sp)
    addiu a0, sp, 0xC8
    jal Message_MsgGetOldPosition_MakeSharedPtr
    addiu a1, sp, 0xA0
    lw v1, 0xC8(sp)
    lw v0, 0xCC(sp)
    sw v1, 0xC0(sp)
    beqz v0, L0032C81C
    sw v0, 0xC4(sp)
    lw v1, 0xC4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0032C81C:
    lui a1, 0x7D
    addiu a0, s2, 0x20
    addiu a1, a1, 0x4A20
    addiu a2, zero, 0x137
    daddu a3, s1, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xC0
    lw s0, 0xC4(sp)
    beql s0, zero, L0032C888
    lw s0, 0xCC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032C884
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032C884
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0032C884:
    lw s0, 0xCC(sp)
L0032C888:
    beql s0, zero, L0032C8D4
    addiu a0, sp, 0x70
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032C8D0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032C8D0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0032C8D0:
    addiu a0, sp, 0x70
L0032C8D4:
    jal func_001F9D00
    addiu a1, s2, 0xC0
    addiu a0, sp, 0x60
    addiu a1, sp, 0xA0
    jal func_000ED2F0
    addiu a2, sp, 0x70
    addiu a0, sp, 0x50
    addiu a1, sp, 0x90
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xC0
    sw v0, 0x5C(sp)
    sw v0, 0x6C(sp)
    jal func_001F9CF0
    sw v0, 0x7C(sp)
    addiu a0, sp, 0x40
    jal func_001F96E0
    addiu a1, sp, 0x90
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1t L0032C940
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L0032C940:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    bnez v1, L0032C9A4
    sw v0, 0x4C(sp)
    b L0032C964
    sw s1, 0x204(s2)
L0032C95C:
    bne v1, v0, L0032C6B0
    nop
L0032C964:
    addiu v0, sp, 0xE4
    lui v1, 0x85
    sw v0, 0xFC(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0xE8(sp)
    addiu a0, sp, 0x104
    sw v1, 0x9C(sp)
    addiu a1, sp, 0xE0
    sw v1, 0xAC(sp)
    addiu a2, sp, 0x100
    sw v1, 0xBC(sp)
    addiu a3, sp, 0xFC
    jal func_00109B10
    sw v0, 0x100(sp)
    b L0032C9E0
    addiu v0, zero, 0x1
L0032C9A4:
    addiu v0, sp, 0xE4
L0032C9A8:
    lui v1, 0x85
    sw v0, 0xF0(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0xE8(sp)
    addiu a0, sp, 0xF8
    sw v1, 0x9C(sp)
    addiu a1, sp, 0xE0
    sw v1, 0xAC(sp)
    addiu a2, sp, 0xF4
    sw v1, 0xBC(sp)
    addiu a3, sp, 0xF0
    jal func_00109B10
    sw v0, 0xF4(sp)
    daddu v0, zero, zero
L0032C9E0:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

