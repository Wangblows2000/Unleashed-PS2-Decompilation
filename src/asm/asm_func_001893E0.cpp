/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_0016DE50(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E770(void);
extern "C" void func_0016E8B0(void);
extern "C" void func_0016EA40(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00183250(void);
extern "C" void func_00189010(void);
extern "C" void func_00189370(void);
extern "C" void func_00189FD0(void);
extern "C" void func_00192860(void);
extern "C" void Message_MsgGetReactionPlateInfo_MakeSharedPtr(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_00206EC0(void);
extern "C" void func_0027DA80(void);
#pragma schedule off
extern "C" asm void func_001893E0(void) {
    addiu sp, sp, -0x130
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    daddu s0, a1, zero
    bnez s0, L0018941C
    daddu s1, a3, zero
    jal func_00189FD0
    daddu a1, zero, zero
    b L00189794
    ld ra, 0x40(sp)
L0018941C:
    lw t9, 0x0(a0)
    lw t9, 0x70(t9)
    jalr ra, t9
    nop
    jal Message_MsgGetReactionPlateInfo_MakeSharedPtr
    addiu a0, sp, 0x128
    lw v1, 0x128(sp)
    lw v0, 0x12C(sp)
    sw v1, 0x118(sp)
    beqz v0, L00189458
    sw v0, 0x11C(sp)
    lw v1, 0x11C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00189458:
    lui a1, 0x7B
    daddu a3, s0, zero
    daddu a0, s3, zero
    addiu a1, a1, 0x1930
    addiu a2, zero, 0x10D6
    jal func_0016E8B0
    addiu t0, sp, 0x118
    lw s0, 0x11C(sp)
    beql s0, zero, L001894C4
    lw a0, 0x6B0(s3)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001894C0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001894C0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001894C0:
    lw a0, 0x6B0(s3)
L001894C4:
    jal func_0027DA80
    nop
    bnel v0, zero, L001895A4
    addiu a0, sp, 0xB0
    lui v0, 0x85
    daddu a1, s2, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xE0
    jal func_001F9760
    sw v0, 0xEC(sp)
    lui v0, 0x85
    daddu a1, s1, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xD0
    jal func_001F9760
    sw v0, 0xDC(sp)
    addiu a0, sp, 0xC0
    daddu a1, s3, zero
    addiu a2, sp, 0xE0
    jal func_00189370
    addiu a3, sp, 0xD0
    daddu a0, s3, zero
    jal func_0016DE50
    addiu a1, sp, 0xC0
    lui v0, 0x85
    lw s0, 0x128(sp)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x70
    sw v0, 0xCC(sp)
    daddu a1, s3, zero
    sw v0, 0xDC(sp)
    jal func_0016DE60
    sw v0, 0xEC(sp)
    addiu a1, s0, 0x20
    addiu a0, sp, 0x60
    jal func_000ED2F0
    addiu a2, sp, 0x70
    addiu a0, sp, 0x90
    jal func_001F93C0
    addiu a1, sp, 0x60
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    sw v0, 0x6C(sp)
    jal func_00183250
    sw v0, 0x7C(sp)
    addiu a0, sp, 0x80
    jal func_001F9300
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    swc1 $f0, 0x6B4(s3)
    addiu a0, sp, 0xB0
L001895A4:
    jal func_00189010
    daddu a1, s3, zero
    addiu a0, sp, 0xA0
    jal func_0016FF70
    addiu a1, sp, 0xB0
    addiu a0, sp, 0x50
    addiu a1, s3, 0x290
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    lw a1, -0x73CC(gp)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x108
    sw v0, 0x5C(sp)
    sw v0, 0xAC(sp)
    jal func_000DCC90
    sw v0, 0xBC(sp)
    addiu a0, sp, 0x100
    daddu a1, s3, zero
    jal func_0016EA40
    addiu a2, sp, 0x108
    addiu a0, sp, 0x120
    jal func_00192860
    addiu a1, sp, 0x100
    lw s0, 0x104(sp)
    beql s0, zero, L00189654
    addiu a0, sp, 0x108
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00189650
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00189650
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00189650:
    addiu a0, sp, 0x108
L00189654:
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0x128(sp)
    lw a0, 0x120(sp)
    lw a2, 0x10(v0)
    lwc1 $f12, 0x30(v0)
    lw a3, 0x38(v0)
    lwc1 $f13, 0x34(v0)
    jal func_00206EC0
    addiu a1, v0, 0x20
    lw v1, 0x120(sp)
    lw v0, 0x124(sp)
    sw v1, 0xF8(sp)
    beqz v0, L001896A0
    sw v0, 0xFC(sp)
    lw v1, 0xFC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001896A0:
    daddu a0, s3, zero
    jal func_0016E770
    addiu a1, sp, 0xF8
    lw s0, 0xFC(sp)
    beql s0, zero, L001896FC
    lw s0, 0x124(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L001896F8
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L001896F8
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001896F8:
    lw s0, 0x124(sp)
L001896FC:
    beql s0, zero, L00189748
    lw s0, 0x12C(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00189744
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00189744
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00189744:
    lw s0, 0x12C(sp)
L00189748:
    beqz s0, L00189790
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00189790
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00189790
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00189790:
    ld ra, 0x40(sp)
L00189794:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x130
}
#pragma schedule on

