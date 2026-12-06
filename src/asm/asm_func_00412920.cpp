/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void Message_MsgGetPosition_MakeSharedPtr(void);
extern "C" void func_001ED750(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94F0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA0A0(void);
extern "C" void Message_MsgStartEvilAction_MakeSharedPtr(void);
extern "C" void func_003D7DB0(void);
#pragma schedule off
extern "C" asm void func_00412920(void) {
    addiu sp, sp, -0x140
    addiu v0, zero, 0x1
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    daddu s0, a0, zero
    sb v0, 0x21A(a0)
    jal Message_MsgStartEvilAction_MakeSharedPtr
    addiu a0, sp, 0x138
    lw v1, 0x138(sp)
    lw v0, 0x13C(sp)
    sw v1, 0x130(sp)
    beqz v0, L00412974
    sw v0, 0x134(sp)
    lw v1, 0x134(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00412974:
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED750
    daddu a2, zero, zero
    lui a1, 0x7F
    daddu a3, v0, zero
    addiu a0, s0, 0x20
    addiu a1, a1, 0x73B0
    addiu a2, zero, 0x239
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x130
    lw s1, 0x134(sp)
    beql s1, zero, L004129F0
    lw s1, 0x13C(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004129EC
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L004129EC
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L004129EC:
    lw s1, 0x13C(sp)
L004129F0:
    beqz s1, L00412A38
    nop
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00412A38
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00412A38
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00412A38:
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x11C(sp)
    addiu a0, sp, 0x128
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0x110
    lw v1, 0x128(sp)
    lw v0, 0x12C(sp)
    sw v1, 0x120(sp)
    beqz v0, L00412A7C
    sw v0, 0x124(sp)
    lw v1, 0x124(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00412A7C:
    lw a3, 0x0(s2)
    lui a1, 0x7F
    addiu a0, s0, 0x20
    addiu a1, a1, 0x73B0
    addiu a2, zero, 0x23C
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x120
    lw s1, 0x124(sp)
    beql s1, zero, L00412AE8
    lw s1, 0x12C(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00412AE4
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00412AE4
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00412AE4:
    lw s1, 0x12C(sp)
L00412AE8:
    beql s1, zero, L00412B34
    addiu a0, sp, 0x110
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00412B30
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00412B30
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00412B30:
    addiu a0, sp, 0x110
L00412B34:
    jal func_001F94F0
    addiu a1, s0, 0x250
    mov.s $f20, $f0
    addiu a0, sp, 0x110
    jal func_001F94F0
    addiu a1, s0, 0x260
    c.lt.s $f20, $f0
    bc1fl L00412B60
    addiu v0, zero, 0x1
    b L00412B64
    sb zero, 0x21B(s0)
L00412B60:
    sb v0, 0x21B(s0)
L00412B64:
    jal func_001FA0A0
    addiu a0, sp, 0xD0
    lw a1, 0x23C(s0)
    addiu a0, s0, 0x1B8
    addiu a2, sp, 0xD0
    jal func_003D7DB0
    addiu a3, s0, 0xC0
    addiu a0, sp, 0x80
    jal func_001F9D00
    addiu a1, sp, 0xD0
    addiu a1, s0, 0xC0
    jal func_001F9D00
    addiu a0, sp, 0x70
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x7F10
    sw zero, 0x90(sp)
    sw v0, 0x9C(sp)
    addiu s0, sp, 0x90
    lui v0, 0x85
    sw zero, 0xA0(sp)
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xBC(sp)
    lui v0, 0x85
    addiu a0, s0, 0x30
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xCC(sp)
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
    sw v0, 0x9C(sp)
    sw v1, 0xCC(sp)
    addiu v0, zero, 0x1
    sw v1, 0xBC(sp)
    sw v1, 0x11C(sp)
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x140
}
#pragma schedule on

