/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_00109540(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_0010BB70(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0010BD30(void);
extern "C" void func_00192810(void);
extern "C" void func_00193B70(void);
extern "C" void func_00193BA0(void);
extern "C" void Message_MsgGetPosition_MakeSharedPtr(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FD0F0(void);
extern "C" void func_00201C00(void);
extern "C" void func_002A5FC0(void);
extern "C" void func_002DA830(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_0045EA30(void) {
    addiu sp, sp, -0x120
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s2, a0, zero
    sq s1, 0x10(sp)
    addiu a0, sp, 0xF8
    jal func_00109CA0
    sq s0, 0x0(sp)
    daddu a0, s2, zero
    jal func_00109540
    daddu a1, zero, zero
    daddu a0, v0, zero
    addiu a1, sp, 0xF8
    jal func_001FD0F0
    daddu a2, zero, zero
    lw v0, 0xF8(sp)
    beql v0, zero, L0045ED78
    lw v0, 0x100(sp)
    lw v0, 0x100(sp)
    jal func_00201C00
    lw a0, 0x8(v0)
    jal func_0010BB70
    daddu a0, v0, zero
    daddu s1, v0, zero
    addiu a0, sp, 0xC0
    jal func_001F9D00
    addiu a1, s2, 0xC0
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xB0
    sw v0, 0xBC(sp)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xAC(sp)
    lw s0, -0x4D90(gp)
    jal func_00193BA0
    addiu a0, sp, 0x90
    dsll32 s0, s0, 0
    addiu a0, sp, 0x40
    jal func_00193BA0
    dsra32 s0, s0, 0
    jal func_00193B70
    addiu a0, sp, 0x40
    dsll32 v0, s0, 0
    dsra32 v0, v0, 0
    sltiu v0, v0, 0x80
    bnel v0, zero, L0045EB28
    dsll32 a1, s0, 0
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F90
    jal func_0067B560
    nop
    dsll32 a1, s0, 0
L0045EB28:
    addiu a0, sp, 0x40
    dsra32 a1, a1, 0
    jal func_00192810
    addiu a2, zero, 0x1
    lq v0, 0x40(sp)
    addiu a0, sp, 0x90
    jal func_002A5FC0
    sq v0, 0x90(sp)
    sw v0, 0x11C(sp)
    addiu a0, sp, 0xF0
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0xA0
    lw v1, 0xF0(sp)
    lw v0, 0xF4(sp)
    sw v1, 0xE8(sp)
    beqz v0, L0045EB7C
    sw v0, 0xEC(sp)
    lw v1, 0xEC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0045EB7C:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, -0x4080
    addiu a2, zero, 0xCB
    daddu a3, s1, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xE8
    lw s0, 0xEC(sp)
    beql s0, zero, L0045EBE8
    lw s0, 0xF4(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0045EBE4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0045EBE4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0045EBE4:
    lw s0, 0xF4(sp)
L0045EBE8:
    beql s0, zero, L0045EC34
    addiu a0, sp, 0x80
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0045EC30
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0045EC30
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0045EC30:
    addiu a0, sp, 0x80
L0045EC34:
    addiu a1, sp, 0xA0
    jal func_000ED2F0
    addiu a2, sp, 0xC0
    addiu a0, sp, 0x70
    jal func_001F93C0
    addiu a1, sp, 0x80
    addiu a0, sp, 0x60
    addiu a1, sp, 0xB0
    jal func_000DB420
    addiu a2, sp, 0x70
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x11C
    sw v0, 0x6C(sp)
    addiu a2, sp, 0xC0
    sw v0, 0x7C(sp)
    addiu a3, sp, 0xB0
    jal func_002DA830
    sw v0, 0x8C(sp)
    lw v1, 0xE0(sp)
    lw v0, 0xE4(sp)
    sw v1, 0xD8(sp)
    beqz v0, L0045ECA8
    sw v0, 0xDC(sp)
    lw v1, 0xDC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0045ECA8:
    lui a1, 0x80
    addiu a0, s2, 0x20
    daddu a3, s1, zero
    addiu a1, a1, -0x4080
    mtc1 zero, $f12
    addiu a2, zero, 0xCF
    jal func_0010BD30
    addiu t0, sp, 0xD8
    lw s0, 0xDC(sp)
    beql s0, zero, L0045ED18
    lw s0, 0xE4(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0045ED14
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0045ED14
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0045ED14:
    lw s0, 0xE4(sp)
L0045ED18:
    beqz s0, L0045ED60
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0045ED60
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0045ED60
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0045ED60:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    lw v0, 0x100(sp)
L0045ED78:
    addiu v1, sp, 0xFC
    sw v1, 0x108(sp)
    addiu a0, sp, 0x110
    addiu a1, sp, 0xF8
    addiu a2, sp, 0x10C
    sw v0, 0x10C(sp)
    jal func_00109B10
    addiu a3, sp, 0x108
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

