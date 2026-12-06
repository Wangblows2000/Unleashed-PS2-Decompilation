/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_00109540(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_0010BB70(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0010BD30(void);
extern "C" void Message_MsgGetPosition_MakeSharedPtr(void);
extern "C" void func_001F93A0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F96E0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9CF0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FD0F0(void);
extern "C" void func_00201C00(void);
extern "C" void func_00324D30(void);
extern "C" void func_003287D0(void);
#pragma schedule off
extern "C" asm void GimEvilSpew_SendDamageToTarget(void) {
    addiu sp, sp, -0x110
    lui v1, 0x85
    sd ra, 0x30(sp)
    addiu v1, v1, -0x5D40
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    addiu a0, sp, 0xC0
    lw v0, -0x5028(gp)
    sw v1, 0xCC(sp)
    jal func_001F9760
    addiu a1, v0, 0xF0
    addiu a0, sp, 0xB0
    jal func_001F9CF0
    addiu a1, s2, 0xC0
    addiu a0, sp, 0x60
    jal func_001F9D00
    addiu a1, s2, 0xC0
    addiu a0, sp, 0xA0
    addiu a1, sp, 0xC0
    jal func_000ED2F0
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    jal func_001F93A0
    sw v0, 0x6C(sp)
    lwc1 $f2, 0x1A4(s2)
    lui v1, 0x4000
    mtc1 v1, $f1
    nop
    add.s $f1, $f1, $f2
    c.lt.s $f0, $f1
    bc1tl L00327798
    addiu a0, sp, 0xB0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xAC(sp)
    sw v1, 0xBC(sp)
    b L00327AAC
    sw v1, 0xCC(sp)
L00327798:
    jal func_001F96E0
    addiu a1, sp, 0xA0
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1fl L003277CC
    lui v0, 0x85
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xAC(sp)
    sw v1, 0xBC(sp)
    b L00327AAC
    sw v1, 0xCC(sp)
L003277CC:
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    jal func_00109CA0
    sw v0, 0xCC(sp)
    daddu a0, s2, zero
    jal func_00109540
    addiu a1, zero, 0x1
    daddu a0, v0, zero
    addiu a1, sp, 0xF0
    jal func_001FD0F0
    daddu a2, zero, zero
    lw v0, 0xF0(sp)
    beql v0, zero, L00327A8C
    lw v0, 0xF8(sp)
    lw v0, 0xF8(sp)
    jal func_00201C00
    lw a0, 0x8(v0)
    jal func_0010BB70
    daddu a0, v0, zero
    lw a0, 0x1A0(s2)
    jal func_00324D30
    daddu s1, v0, zero
    sw v0, 0x10C(sp)
    addiu a0, sp, 0x90
    jal func_001F9D00
    addiu a1, s2, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x8C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x7C(sp)
    addiu a0, sp, 0xE8
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0x70
    lw v1, 0xE8(sp)
    lw v0, 0xEC(sp)
    sw v1, 0xE0(sp)
    beqz v0, L00327894
    sw v0, 0xE4(sp)
    lw v1, 0xE4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00327894:
    lui a1, 0x7D
    addiu a0, s2, 0x20
    addiu a1, a1, 0x4680
    addiu a2, zero, 0x424
    daddu a3, s1, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xE0
    lw s0, 0xE4(sp)
    beql s0, zero, L00327900
    lw s0, 0xEC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003278FC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003278FC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003278FC:
    lw s0, 0xEC(sp)
L00327900:
    beql s0, zero, L0032794C
    addiu a0, sp, 0x50
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00327948
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00327948
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00327948:
    addiu a0, sp, 0x50
L0032794C:
    addiu a1, sp, 0x70
    jal func_000ED2F0
    addiu a2, sp, 0x90
    addiu a0, sp, 0x40
    addiu a1, sp, 0x80
    jal func_000DB420
    addiu a2, sp, 0x50
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    sw zero, 0x84(sp)
    sw v0, 0x4C(sp)
    jal Vec3_Normalize
    sw v0, 0x5C(sp)
    addiu a0, sp, 0xD8
    addiu a1, sp, 0x10C
    addiu a2, sp, 0x70
    jal func_003287D0
    addiu a3, sp, 0x80
    lw v1, 0xD8(sp)
    lw v0, 0xDC(sp)
    sw v1, 0xD0(sp)
    beqz v0, L003279BC
    sw v0, 0xD4(sp)
    lw v1, 0xD4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003279BC:
    lui a1, 0x7D
    addiu a0, s2, 0x20
    daddu a3, s1, zero
    addiu a1, a1, 0x4680
    mtc1 zero, $f12
    addiu a2, zero, 0x42A
    jal func_0010BD30
    addiu t0, sp, 0xD0
    lw s0, 0xD4(sp)
    beql s0, zero, L00327A2C
    lw s0, 0xDC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00327A28
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00327A28
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00327A28:
    lw s0, 0xDC(sp)
L00327A2C:
    beqz s0, L00327A74
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00327A74
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00327A74
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00327A74:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    lw v0, 0xF8(sp)
L00327A8C:
    addiu v1, sp, 0xF4
    sw v1, 0x100(sp)
    addiu a0, sp, 0x108
    addiu a1, sp, 0xF0
    addiu a2, sp, 0x104
    sw v0, 0x104(sp)
    jal func_00109B10
    addiu a3, sp, 0x100
L00327AAC:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on
/* GimEvilSpew_SendDamageToTarget was func_003276F0 (address 0x003276F0); evidence: analysis/naming/names.csv */
