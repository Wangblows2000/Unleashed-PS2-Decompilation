/* ASM FALLBACK: large function (over 1500 bytes); no C attempt made in this session, asm used under the fallback policy */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00109540(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_0010BB70(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001DA790(void);
extern "C" void Message_MsgGetPosition_MakeSharedPtr(void);
extern "C" void func_001F8E60(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9CF0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FD0F0(void);
extern "C" void func_00201C00(void);
extern "C" void Message_MsgIsGround_MakeSharedPtr(void);
extern "C" void Message_MsgSetPosition_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void func_003CFF00(void) {
    addiu sp, sp, -0x260
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    daddu s0, a2, zero
    jal func_00109CA0
    addiu a0, sp, 0x230
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1FC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1EC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1BC(sp)
    daddu a0, s1, zero
    jal func_00109540
    daddu a1, zero, zero
    daddu a0, v0, zero
    addiu a1, sp, 0x230
    jal func_001FD0F0
    daddu a2, zero, zero
    lw v0, 0x230(sp)
    bnel v0, zero, L003CFFEC
    addiu a0, sp, 0x190
    addiu v0, sp, 0x234
    lui v1, 0x85
    sw v0, 0x248(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x238(sp)
    addiu a0, sp, 0x250
    sw v1, 0x1BC(sp)
    addiu a1, sp, 0x230
    sw v1, 0x1CC(sp)
    addiu a2, sp, 0x24C
    sw v1, 0x1EC(sp)
    addiu a3, sp, 0x248
    sw v1, 0x1FC(sp)
    jal func_00109B10
    sw v0, 0x24C(sp)
    b L003D04F4
    ld ra, 0x50(sp)
L003CFFEC:
    jal func_001F9D00
    daddu a1, s2, zero
    addiu a0, sp, 0x180
    addiu a1, sp, 0x1F0
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0x18C(sp)
    jal func_001F9D00
    sw v0, 0x19C(sp)
    addiu a0, sp, 0x160
    addiu a1, sp, 0x1E0
    jal func_000DB420
    addiu a2, sp, 0x170
    lui v0, 0x85
    daddu a1, s2, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x150
    sw v0, 0x16C(sp)
    jal func_001F9CF0
    sw v0, 0x17C(sp)
    addiu a0, sp, 0x140
    addiu a1, sp, 0x1C0
    jal func_000DB420
    addiu a2, sp, 0x150
    lui v0, 0x85
    daddu a1, s0, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x130
    sw v0, 0x14C(sp)
    jal func_001F9CF0
    sw v0, 0x15C(sp)
    addiu a0, sp, 0x120
    addiu a1, sp, 0x1B0
    jal func_000DB420
    addiu a2, sp, 0x130
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x108(sp)
    sw v1, 0x12C(sp)
    addiu a0, sp, 0x110
    sw v1, 0x13C(sp)
    addiu a1, sp, 0x1C0
    sw v1, 0x10C(sp)
    addiu a2, sp, 0x1B0
    addiu a3, sp, 0x100
    sw zero, 0x100(sp)
    jal func_001F8E60
    sw zero, 0x104(sp)
    lwc1 $f1, 0x110(sp)
    lui v0, 0x85
    lwc1 $f0, 0x114(sp)
    addiu v0, v0, -0x5D40
    lw s2, 0x238(sp)
    addiu s3, sp, 0x234
    swc1 $f1, 0x1D0(sp)
    sw v0, 0x10C(sp)
    swc1 $f0, 0x1D4(sp)
    lwc1 $f1, 0x118(sp)
    lwc1 $f0, 0x11C(sp)
    swc1 $f1, 0x1D8(sp)
    b L003D049C
    swc1 $f0, 0x1DC(sp)
L003D00F8:
    dsra32 v0, v0, 0
    jal func_00201C00
    lw a0, 0x8(v0)
    beql v0, zero, L003D0494
    dsll32 v0, s2, 0
    jal func_0010BB70
    daddu a0, v0, zero
    daddu s0, v0, zero
    addiu a0, sp, 0x228
    addiu a1, sp, 0x254
    jal Message_MsgIsGround_MakeSharedPtr
    sw zero, 0x254(sp)
    lw v1, 0x228(sp)
    lw v0, 0x22C(sp)
    sw v1, 0x220(sp)
    beqz v0, L003D014C
    sw v0, 0x224(sp)
    lw v1, 0x224(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003D014C:
    lui a1, 0x7F
    addiu a0, s1, 0x20
    addiu a1, a1, 0x2FC0
    addiu a2, zero, 0x12E
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x220
    lw s4, 0x224(sp)
    beql s4, zero, L003D01B8
    lw s4, 0x22C(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L003D01B4
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L003D01B4
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L003D01B4:
    lw s4, 0x22C(sp)
L003D01B8:
    beql s4, zero, L003D0204
    lw v0, 0x254(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L003D0200
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L003D0200
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L003D0200:
    lw v0, 0x254(sp)
L003D0204:
    beqz v0, L003D0490
    nop
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1AC(sp)
    addiu a0, sp, 0x218
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0x1A0
    lw v1, 0x218(sp)
    lw v0, 0x21C(sp)
    sw v1, 0x210(sp)
    beqz v0, L003D0250
    sw v0, 0x214(sp)
    lw v1, 0x214(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003D0250:
    lui a1, 0x7F
    addiu a0, s1, 0x20
    addiu a1, a1, 0x2FC0
    addiu a2, zero, 0x136
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x210
    lw s4, 0x214(sp)
    beql s4, zero, L003D02BC
    lw s4, 0x21C(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L003D02B8
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L003D02B8
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L003D02B8:
    lw s4, 0x21C(sp)
L003D02BC:
    beql s4, zero, L003D0308
    addiu a0, sp, 0xF0
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L003D0304
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L003D0304
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L003D0304:
    addiu a0, sp, 0xF0
L003D0308:
    addiu a1, sp, 0x1A0
    jal func_000ED2F0
    addiu a2, sp, 0x1F0
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x1A0
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1D0
    sw v0, 0xEC(sp)
    jal func_001FA1B0
    sw v0, 0xFC(sp)
    addiu a0, sp, 0x90
    addiu a1, sp, 0xA0
    jal func_001DA790
    addiu a2, sp, 0x1A0
    addiu a0, sp, 0x80
    addiu a1, sp, 0x1A0
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1A0
    sw v0, 0x8C(sp)
    addiu a2, sp, 0x1F0
    jal func_000ED300
    sw v0, 0x9C(sp)
    addiu a0, sp, 0x60
    addiu a1, sp, 0x1A0
    jal func_000DB420
    addiu a2, sp, 0x70
    lui v0, 0x85
    addiu a0, sp, 0x208
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1A0
    sw v0, 0x6C(sp)
    jal Message_MsgSetPosition_MakeSharedPtr
    sw v0, 0x7C(sp)
    lw v1, 0x208(sp)
    lw v0, 0x20C(sp)
    sw v1, 0x200(sp)
    beqz v0, L003D03D0
    sw v0, 0x204(sp)
    lw v1, 0x204(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003D03D0:
    lui a1, 0x7F
    daddu a3, s0, zero
    addiu a0, s1, 0x20
    addiu a1, a1, 0x2FC0
    addiu a2, zero, 0x13E
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x200
    lw s0, 0x204(sp)
    beql s0, zero, L003D043C
    lw s0, 0x20C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003D0438
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003D0438
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003D0438:
    lw s0, 0x20C(sp)
L003D043C:
    beqz s0, L003D0484
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003D0484
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003D0484
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003D0484:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
L003D0490:
    dsll32 v0, s2, 0
L003D0494:
    dsra32 v0, v0, 0
    lw s2, 0x4(v0)
L003D049C:
    dsll32 v1, s2, 0
    dsll32 v0, s3, 0
    dsra32 v1, v1, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L003D00F8
    dsll32 v0, s2, 0
    addiu v0, sp, 0x234
    lui v1, 0x85
    sw v0, 0x23C(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x238(sp)
    addiu a0, sp, 0x244
    sw v1, 0x1BC(sp)
    addiu a1, sp, 0x230
    sw v1, 0x1CC(sp)
    addiu a2, sp, 0x240
    sw v1, 0x1EC(sp)
    addiu a3, sp, 0x23C
    sw v1, 0x1FC(sp)
    jal func_00109B10
    sw v0, 0x240(sp)
    ld ra, 0x50(sp)
L003D04F4:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x260
}
#pragma schedule on

