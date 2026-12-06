/* ASM FALLBACK: 4 C attempts did not reproduce the original (float compare result materialisation) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void Message_MsgGetPosition_MakeSharedPtr(void);
extern "C" void func_001ED750(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94F0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA490(void);
extern "C" void Message_MsgStartEvilAction_MakeSharedPtr(void);
extern "C" void func_003D7DB0(void);
#pragma schedule off
extern "C" asm void func_004F4E20(void) {
    addiu sp, sp, -0x160
    addiu v0, zero, 0x1
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    daddu s0, a0, zero
    sw v0, 0x210(a0)
    jal Message_MsgStartEvilAction_MakeSharedPtr
    addiu a0, sp, 0x158
    lw v1, 0x158(sp)
    lw v0, 0x15C(sp)
    sw v1, 0x150(sp)
    beqz v0, L004F4E74
    sw v0, 0x154(sp)
    lw v1, 0x154(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004F4E74:
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED750
    daddu a2, zero, zero
    lui a1, 0x81
    daddu a3, v0, zero
    addiu a0, s0, 0x20
    addiu a1, a1, 0x4D40
    addiu a2, zero, 0x1F3
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x150
    lw s1, 0x154(sp)
    beql s1, zero, L004F4EF0
    lw s1, 0x15C(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004F4EEC
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004F4EEC
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L004F4EEC:
    lw s1, 0x15C(sp)
L004F4EF0:
    beqz s1, L004F4F38
    nop
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004F4F38
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004F4F38
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L004F4F38:
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x148
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0x130
    lw v1, 0x148(sp)
    lw v0, 0x14C(sp)
    sw v1, 0x140(sp)
    beqz v0, L004F4F7C
    sw v0, 0x144(sp)
    lw v1, 0x144(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004F4F7C:
    lw a3, 0x0(s2)
    lui a1, 0x81
    addiu a0, s0, 0x20
    addiu a1, a1, 0x4D40
    addiu a2, zero, 0x1F7
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x140
    lw s1, 0x144(sp)
    beql s1, zero, L004F4FE8
    lw s1, 0x14C(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004F4FE4
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004F4FE4
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L004F4FE4:
    lw s1, 0x14C(sp)
L004F4FE8:
    beql s1, zero, L004F5034
    addiu a0, sp, 0xA0
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004F5030
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004F5030
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L004F5030:
    addiu a0, sp, 0xA0
L004F5034:
    jal func_001F9D00
    addiu a1, s0, 0x2B0
    addiu a0, sp, 0x130
    jal func_001F94F0
    addiu a1, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x2F0
    mov.s $f20, $f0
    jal func_001F9D00
    sw v0, 0xAC(sp)
    addiu a0, sp, 0x130
    jal func_001F94F0
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    c.lt.s $f20, $f0
    bc1f L004F508C
    sw v0, 0x9C(sp)
    b L004F5090
    daddu v0, zero, zero
L004F508C:
    addiu v0, zero, 0x1
L004F5090:
    lui a1, 0x7C
    sw v0, 0x218(s0)
    addiu a0, sp, 0xF0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lw a1, 0x220(s0)
    addiu a0, s0, 0x1AC
    addiu a2, sp, 0xF0
    jal func_003D7DB0
    addiu a3, s0, 0xC0
    addiu a0, sp, 0x80
    jal func_001F9D00
    addiu a1, sp, 0xF0
    addiu a1, s0, 0xC0
    jal func_001F9D00
    addiu a0, sp, 0x70
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, 0x7F10
    sw zero, 0xB0(sp)
    sw v0, 0xBC(sp)
    addiu s0, sp, 0xB0
    lui v0, 0x85
    sw zero, 0xC0(sp)
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xDC(sp)
    lui v0, 0x85
    addiu a0, s0, 0x30
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xEC(sp)
    addiu a0, sp, 0x60
    addiu a1, s0, 0x20
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu a1, s0, 0x30
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x50
    sw v0, 0x6C(sp)
    jal func_000DB420
    addiu a2, sp, 0x70
    lui v0, 0x85
    lw a0, -0x5028(gp)
    addiu v0, v0, -0x5D40
    daddu a1, zero, zero
    sw v0, 0x5C(sp)
    daddu a2, zero, zero
    sw v0, 0x7C(sp)
    jal func_001ED790
    sw v0, 0x8C(sp)
    lw t9, 0x1C(v0)
    daddu a0, v0, zero
    lw t9, 0x264(t9)
    jalr ra, t9
    daddu a1, s0, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x5D40
    addiu v0, v0, -0x59D0
    sw v0, 0xBC(sp)
    sw v1, 0xEC(sp)
    addiu v0, zero, 0x1
    sw v1, 0xDC(sp)
    sw v1, 0x13C(sp)
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x160
}
#pragma schedule on

