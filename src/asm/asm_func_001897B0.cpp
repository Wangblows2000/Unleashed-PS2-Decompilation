/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E770(void);
extern "C" void func_0016E8B0(void);
extern "C" void func_0016EA40(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00183250(void);
extern "C" void func_00189010(void);
extern "C" void func_00189FD0(void);
extern "C" void func_00192860(void);
extern "C" void Message_MsgGetReactionPlateInfo_MakeSharedPtr(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_00206EC0(void);
extern "C" void func_0027DA80(void);
#pragma schedule off
extern "C" asm void func_001897B0(void) {
    addiu sp, sp, -0xE0
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a1, zero
    bnez s0, L001897DC
    daddu s1, a0, zero
    jal func_00189FD0
    daddu a1, zero, zero
    b L00189AE0
    ld ra, 0x20(sp)
L001897DC:
    jal Message_MsgGetReactionPlateInfo_MakeSharedPtr
    addiu a0, sp, 0xD8
    lw v1, 0xD8(sp)
    lw v0, 0xDC(sp)
    sw v1, 0xC8(sp)
    beqz v0, L00189808
    sw v0, 0xCC(sp)
    lw v1, 0xCC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00189808:
    lui a1, 0x7B
    daddu a3, s0, zero
    daddu a0, s1, zero
    addiu a1, a1, 0x1930
    addiu a2, zero, 0x10F8
    jal func_0016E8B0
    addiu t0, sp, 0xC8
    lw s0, 0xCC(sp)
    beql s0, zero, L00189874
    lw a0, 0x6B0(s1)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00189870
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00189870
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00189870:
    lw a0, 0x6B0(s1)
L00189874:
    jal func_0027DA80
    nop
    bnel v0, zero, L001898F0
    addiu a0, sp, 0x90
    lw s0, 0xD8(sp)
    addiu a0, sp, 0x50
    jal func_0016DE60
    daddu a1, s1, zero
    addiu a1, s0, 0x20
    addiu a0, sp, 0x40
    jal func_000ED2F0
    addiu a2, sp, 0x50
    addiu a0, sp, 0x70
    jal func_001F93C0
    addiu a1, sp, 0x40
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x4C(sp)
    jal func_00183250
    sw v0, 0x5C(sp)
    addiu a0, sp, 0x60
    jal func_001F9300
    addiu a1, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    swc1 $f0, 0x6B4(s1)
    addiu a0, sp, 0x90
L001898F0:
    jal func_00189010
    daddu a1, s1, zero
    addiu a0, sp, 0x80
    jal func_0016FF70
    addiu a1, sp, 0x90
    addiu a0, sp, 0x30
    addiu a1, s1, 0x290
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    lw a1, -0x73CC(gp)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xB8
    sw v0, 0x3C(sp)
    sw v0, 0x8C(sp)
    jal func_000DCC90
    sw v0, 0x9C(sp)
    addiu a0, sp, 0xB0
    daddu a1, s1, zero
    jal func_0016EA40
    addiu a2, sp, 0xB8
    addiu a0, sp, 0xD0
    jal func_00192860
    addiu a1, sp, 0xB0
    lw s0, 0xB4(sp)
    beql s0, zero, L001899A0
    addiu a0, sp, 0xB8
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0018999C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0018999C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0018999C:
    addiu a0, sp, 0xB8
L001899A0:
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0xD8(sp)
    lw a0, 0xD0(sp)
    lw a2, 0x10(v0)
    lwc1 $f12, 0x30(v0)
    lw a3, 0x38(v0)
    lwc1 $f13, 0x34(v0)
    jal func_00206EC0
    addiu a1, v0, 0x20
    lw v1, 0xD0(sp)
    lw v0, 0xD4(sp)
    sw v1, 0xA8(sp)
    beqz v0, L001899EC
    sw v0, 0xAC(sp)
    lw v1, 0xAC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001899EC:
    daddu a0, s1, zero
    jal func_0016E770
    addiu a1, sp, 0xA8
    lw s0, 0xAC(sp)
    beql s0, zero, L00189A48
    lw s0, 0xD4(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00189A44
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00189A44
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00189A44:
    lw s0, 0xD4(sp)
L00189A48:
    beql s0, zero, L00189A94
    lw s0, 0xDC(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00189A90
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00189A90
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00189A90:
    lw s0, 0xDC(sp)
L00189A94:
    beqz s0, L00189ADC
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00189ADC
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00189ADC
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00189ADC:
    ld ra, 0x20(sp)
L00189AE0:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

