/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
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
extern "C" void func_001F8840(void);
extern "C" void func_001F8E60(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9C80(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA0B0(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FD0F0(void);
extern "C" void func_001FE260(void);
extern "C" void func_00201C00(void);
extern "C" void Message_MsgIsGround_MakeSharedPtr(void);
extern "C" void Message_MsgSetPosition_MakeSharedPtr(void);
extern "C" void Message_MsgGetRotation_MakeSharedPtr(void);
extern "C" void Message_MsgSetRotation_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void func_004D1A10(void) {
    addiu sp, sp, -0x320
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    addiu a0, sp, 0x260
    lw s1, 0x10(a1)
    lw s3, 0x14(a1)
    jal func_001FA490
    addiu a1, s2, 0xC0
    daddu a0, s2, zero
    jal func_00109540
    daddu a1, zero, zero
    daddu s0, v0, zero
    jal func_00109CA0
    addiu a0, sp, 0x2F0
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x25C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x23C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x22C(sp)
    lw a2, 0x1A0(s2)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lui v1, 0x80
    addiu v1, v1, 0x454C
    addiu a0, sp, 0x260
    sw v0, 0x1FC(sp)
    addiu a1, sp, 0x1F0
    sll v0, a2, 2
    sw zero, 0x1F0(sp)
    addu v0, v0, a2
    sw zero, 0x1F8(sp)
    sll v0, v0, 2
    addu v0, v1, v0
    lwc1 $f0, 0x0(v0)
    jal func_001FA0B0
    swc1 $f0, 0x1F4(sp)
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x260
    jal func_001FE260
    sw v0, 0x1FC(sp)
    daddu a0, s0, zero
    addiu a1, sp, 0x2F0
    jal func_001FD0F0
    daddu a2, zero, zero
    lw v0, 0x2F0(sp)
    bnel v0, zero, L004D1B54
    addiu a0, sp, 0x1E0
    addiu v0, sp, 0x2F4
    lui v1, 0x85
    sw v0, 0x308(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x2F8(sp)
    addiu a0, sp, 0x310
    sw v1, 0x22C(sp)
    addiu a1, sp, 0x2F0
    sw v1, 0x23C(sp)
    addiu a2, sp, 0x30C
    sw v1, 0x25C(sp)
    addiu a3, sp, 0x308
    jal func_00109B10
    sw v0, 0x30C(sp)
    b L004D228C
    addiu v0, zero, 0x1
L004D1B54:
    jal func_001F9D00
    daddu a1, s3, zero
    addiu a0, sp, 0x1D0
    jal func_001F9D00
    daddu a1, s1, zero
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x1E0
    jal func_000ED2F0
    addiu a2, sp, 0x1D0
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x250
    jal func_000DB420
    addiu a2, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x1BC(sp)
    sw v0, 0x1CC(sp)
    sw v0, 0x1DC(sp)
    jal func_001F9C80
    sw v0, 0x1EC(sp)
    addiu a0, sp, 0x190
    addiu a1, sp, 0x230
    jal func_000DB420
    addiu a2, sp, 0x1A0
    lui v0, 0x85
    daddu a1, s3, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x180
    sw v0, 0x19C(sp)
    jal func_001F9C80
    sw v0, 0x1AC(sp)
    addiu a0, sp, 0x170
    addiu a1, sp, 0x220
    jal func_000DB420
    addiu a2, sp, 0x180
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x154(sp)
    sw v1, 0x17C(sp)
    addiu a0, sp, 0x160
    sw v1, 0x18C(sp)
    addiu a1, sp, 0x230
    sw v1, 0x15C(sp)
    addiu a2, sp, 0x220
    addiu a3, sp, 0x150
    sw zero, 0x150(sp)
    jal func_001F8E60
    sw zero, 0x158(sp)
    lwc1 $f1, 0x160(sp)
    lui v0, 0x85
    lwc1 $f0, 0x164(sp)
    addiu v0, v0, -0x5D40
    lw s3, 0x2F8(sp)
    addiu s4, sp, 0x2F4
    swc1 $f1, 0x240(sp)
    sw v0, 0x15C(sp)
    swc1 $f0, 0x244(sp)
    lwc1 $f1, 0x168(sp)
    lwc1 $f0, 0x16C(sp)
    swc1 $f1, 0x248(sp)
    b L004D2238
    swc1 $f0, 0x24C(sp)
L004D1C58:
    dsra32 v0, v0, 0
    jal func_00201C00
    lw a0, 0x8(v0)
    beql v0, zero, L004D2230
    dsll32 v0, s3, 0
    jal func_0010BB70
    daddu a0, v0, zero
    daddu s0, v0, zero
    jal func_0010BB70
    addiu a0, s2, 0x20
    beq s0, v0, L004D222C
    nop
    addiu a0, sp, 0x2E8
    addiu a1, sp, 0x314
    jal Message_MsgIsGround_MakeSharedPtr
    sw zero, 0x314(sp)
    lw v1, 0x2E8(sp)
    lw v0, 0x2EC(sp)
    sw v1, 0x2E0(sp)
    beqz v0, L004D1CBC
    sw v0, 0x2E4(sp)
    lw v1, 0x2E4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004D1CBC:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, 0x45B0
    addiu a2, zero, 0x4CC
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2E0
    lw s5, 0x2E4(sp)
    beql s5, zero, L004D1D28
    lw s5, 0x2EC(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D1D24
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D1D24
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L004D1D24:
    lw s5, 0x2EC(sp)
L004D1D28:
    beql s5, zero, L004D1D74
    lw v0, 0x314(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D1D70
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D1D70
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L004D1D70:
    lw v0, 0x314(sp)
L004D1D74:
    beqz v0, L004D222C
    nop
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x21C(sp)
    addiu a0, sp, 0x2D8
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0x210
    lw v1, 0x2D8(sp)
    lw v0, 0x2DC(sp)
    sw v1, 0x2D0(sp)
    beqz v0, L004D1DC0
    sw v0, 0x2D4(sp)
    lw v1, 0x2D4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004D1DC0:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, 0x45B0
    addiu a2, zero, 0x4D5
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2D0
    lw s5, 0x2D4(sp)
    beql s5, zero, L004D1E2C
    lw s5, 0x2DC(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D1E28
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D1E28
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L004D1E28:
    lw s5, 0x2DC(sp)
L004D1E2C:
    beql s5, zero, L004D1E78
    addiu a0, sp, 0x2C8
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D1E74
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D1E74
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L004D1E74:
    addiu a0, sp, 0x2C8
L004D1E78:
    jal Message_MsgGetRotation_MakeSharedPtr
    addiu a1, sp, 0x200
    lw v1, 0x2C8(sp)
    lw v0, 0x2CC(sp)
    sw v1, 0x2C0(sp)
    beqz v0, L004D1EA4
    sw v0, 0x2C4(sp)
    lw v1, 0x2C4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004D1EA4:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, 0x45B0
    addiu a2, zero, 0x4D6
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2C0
    lw s5, 0x2C4(sp)
    beql s5, zero, L004D1F10
    lw s5, 0x2CC(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D1F0C
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D1F0C
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L004D1F0C:
    lw s5, 0x2CC(sp)
L004D1F10:
    beql s5, zero, L004D1F5C
    addiu a0, sp, 0x140
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D1F58
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D1F58
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L004D1F58:
    addiu a0, sp, 0x140
L004D1F5C:
    jal func_001F9D00
    daddu a1, s1, zero
    addiu a0, sp, 0x130
    addiu a1, sp, 0x210
    jal func_000ED2F0
    addiu a2, sp, 0x140
    addiu a0, sp, 0x120
    addiu a1, sp, 0x210
    jal func_000DB420
    addiu a2, sp, 0x130
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x240
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    jal func_001FA1B0
    sw v0, 0x14C(sp)
    addiu a0, sp, 0xD0
    addiu a1, sp, 0xE0
    jal func_001DA790
    addiu a2, sp, 0x210
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x210
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0xCC(sp)
    jal func_001F9D00
    sw v0, 0xDC(sp)
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x210
    jal func_000ED300
    addiu a2, sp, 0xB0
    addiu a0, sp, 0x90
    addiu a1, sp, 0xA0
    jal func_000ED300
    addiu a2, sp, 0x250
    addiu a0, sp, 0x80
    addiu a1, sp, 0x210
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x240
    sw v0, 0x8C(sp)
    addiu a2, sp, 0x200
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    jal func_001F8840
    sw v0, 0xBC(sp)
    lwc1 $f0, 0x78(sp)
    addiu a0, sp, 0x2B8
    lwc1 $f2, 0x70(sp)
    addiu a1, sp, 0x210
    lwc1 $f1, 0x74(sp)
    swc1 $f0, 0x208(sp)
    lwc1 $f0, 0x7C(sp)
    swc1 $f2, 0x200(sp)
    swc1 $f1, 0x204(sp)
    jal Message_MsgSetPosition_MakeSharedPtr
    swc1 $f0, 0x20C(sp)
    lw v1, 0x2B8(sp)
    lw v0, 0x2BC(sp)
    sw v1, 0x2B0(sp)
    beqz v0, L004D2088
    sw v0, 0x2B4(sp)
    lw v1, 0x2B4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004D2088:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, 0x45B0
    addiu a2, zero, 0x4E1
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2B0
    lw s5, 0x2B4(sp)
    beql s5, zero, L004D20F4
    lw s5, 0x2BC(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D20F0
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D20F0
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L004D20F0:
    lw s5, 0x2BC(sp)
L004D20F4:
    beql s5, zero, L004D2140
    addiu a0, sp, 0x2A8
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D213C
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004D213C
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L004D213C:
    addiu a0, sp, 0x2A8
L004D2140:
    jal Message_MsgSetRotation_MakeSharedPtr
    addiu a1, sp, 0x200
    lw v1, 0x2A8(sp)
    lw v0, 0x2AC(sp)
    sw v1, 0x2A0(sp)
    beqz v0, L004D216C
    sw v0, 0x2A4(sp)
    lw v1, 0x2A4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004D216C:
    lui a1, 0x80
    daddu a3, s0, zero
    addiu a0, s2, 0x20
    addiu a1, a1, 0x45B0
    addiu a2, zero, 0x4E2
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2A0
    lw s0, 0x2A4(sp)
    beql s0, zero, L004D21D8
    lw s0, 0x2AC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L004D21D4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L004D21D4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L004D21D4:
    lw s0, 0x2AC(sp)
L004D21D8:
    beqz s0, L004D2220
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L004D2220
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L004D2220
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L004D2220:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x21C(sp)
L004D222C:
    dsll32 v0, s3, 0
L004D2230:
    dsra32 v0, v0, 0
    lw s3, 0x4(v0)
L004D2238:
    dsll32 v1, s3, 0
    dsll32 v0, s4, 0
    dsra32 v1, v1, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L004D1C58
    dsll32 v0, s3, 0
    addiu v0, sp, 0x2F4
    lui v1, 0x85
    sw v0, 0x2FC(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x2F8(sp)
    addiu a0, sp, 0x304
    sw v1, 0x22C(sp)
    addiu a1, sp, 0x2F0
    sw v1, 0x23C(sp)
    addiu a2, sp, 0x300
    sw v1, 0x25C(sp)
    addiu a3, sp, 0x2FC
    jal func_00109B10
    sw v0, 0x300(sp)
    addiu v0, zero, 0x1
L004D228C:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x320
}
#pragma schedule on

