/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void Message_MsgGetPosition_MakeSharedPtr(void);
extern "C" void func_001F94C0(void);
extern "C" void Message_MsgIsGround_MakeSharedPtr(void);
extern "C" void Message_MsgSetPosition_MakeSharedPtr(void);
extern "C" void func_0040CCE0(void);
#pragma schedule off
extern "C" asm void func_0040C7A0(void) {
    addiu sp, sp, -0xE0
    addiu v0, zero, 0x1
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    sw v0, 0xDC(sp)
    addiu a0, sp, 0xD0
    jal Message_MsgIsGround_MakeSharedPtr
    addiu a1, sp, 0xDC
    lw v1, 0xD0(sp)
    lw v0, 0xD4(sp)
    sw v1, 0xC8(sp)
    beqz v0, L0040C7F4
    sw v0, 0xCC(sp)
    lw v1, 0xCC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0040C7F4:
    lui a1, 0x7F
    addiu a0, s2, 0x20
    addiu a1, a1, 0x6EB0
    addiu a2, zero, 0x205
    daddu a3, s1, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xC8
    lw s0, 0xCC(sp)
    beql s0, zero, L0040C860
    lw s0, 0xD4(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0040C85C
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0040C85C
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0040C85C:
    lw s0, 0xD4(sp)
L0040C860:
    beql s0, zero, L0040C8AC
    lw v1, 0xDC(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0040C8A8
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0040C8A8
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0040C8A8:
    lw v1, 0xDC(sp)
L0040C8AC:
    beql v1, zero, L0040CB34
    ld ra, 0x30(sp)
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x9C(sp)
    addiu a0, sp, 0xC0
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0x90
    lw v1, 0xC0(sp)
    lw v0, 0xC4(sp)
    sw v1, 0xB8(sp)
    beqz v0, L0040C8F8
    sw v0, 0xBC(sp)
    lw v1, 0xBC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0040C8F8:
    lui a1, 0x7F
    addiu a0, s2, 0x20
    addiu a1, a1, 0x6EB0
    addiu a2, zero, 0x20E
    daddu a3, s1, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xB8
    lw s0, 0xBC(sp)
    beql s0, zero, L0040C964
    lw s0, 0xC4(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0040C960
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0040C960
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0040C960:
    lw s0, 0xC4(sp)
L0040C964:
    beql s0, zero, L0040C9B0
    addiu a0, sp, 0x80
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0040C9AC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0040C9AC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0040C9AC:
    addiu a0, sp, 0x80
L0040C9B0:
    jal func_0040CCE0
    daddu a1, s2, zero
    lbu v1, 0x28E(s2)
    addiu v0, zero, 0x1
    beql v1, v0, L0040CA08
    addiu a0, sp, 0x50
    beql v1, zero, L0040C9D8
    addiu a0, sp, 0x70
    b L0040CA34
    nop
L0040C9D8:
    addiu a1, sp, 0x90
    jal func_000ED300
    addiu a2, sp, 0x80
    addiu a0, sp, 0x60
    addiu a1, sp, 0x90
    jal func_000DB420
    addiu a2, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    b L0040CA34
    sw v0, 0x7C(sp)
L0040CA08:
    addiu a1, sp, 0x90
    jal func_000ED2F0
    addiu a2, sp, 0x80
    addiu a0, sp, 0x40
    addiu a1, sp, 0x90
    jal func_000DB420
    addiu a2, sp, 0x50
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4C(sp)
    sw v0, 0x5C(sp)
L0040CA34:
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x90
    jal Message_MsgSetPosition_MakeSharedPtr
    sw v0, 0x8C(sp)
    lw v1, 0xB0(sp)
    lw v0, 0xB4(sp)
    sw v1, 0xA8(sp)
    beqz v0, L0040CA70
    sw v0, 0xAC(sp)
    lw v1, 0xAC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0040CA70:
    lui a1, 0x7F
    addiu a0, s2, 0x20
    daddu a3, s1, zero
    addiu a1, a1, 0x6EB0
    addiu a2, zero, 0x218
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xA8
    lw s0, 0xAC(sp)
    beql s0, zero, L0040CADC
    lw s0, 0xB4(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0040CAD8
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0040CAD8
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0040CAD8:
    lw s0, 0xB4(sp)
L0040CADC:
    beqz s0, L0040CB24
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0040CB24
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0040CB24
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0040CB24:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x9C(sp)
    ld ra, 0x30(sp)
L0040CB34:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

