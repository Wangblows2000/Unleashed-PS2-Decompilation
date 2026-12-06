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
extern "C" void func_001F9760(void);
extern "C" void func_001F9C80(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FD0F0(void);
extern "C" void func_00201C00(void);
extern "C" void Message_MsgGetCenterPosition_MakeSharedPtr(void);
extern "C" void Message_MsgIsGround_MakeSharedPtr(void);
extern "C" void Message_MsgSetPosition_MakeSharedPtr(void);
extern "C" void Message_MsgGetRotation_MakeSharedPtr(void);
extern "C" void Message_MsgSetRotation_MakeSharedPtr(void);
extern "C" void Message_MsgRideOnUpdate_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void func_00429450(void) {
    addiu sp, sp, -0x320
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    daddu s1, a2, zero
    addiu a0, sp, 0x2F0
    jal func_00109CA0
    sq s0, 0x0(sp)
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x27C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x25C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x24C(sp)
    daddu a0, s3, zero
    jal func_00109540
    daddu a1, zero, zero
    daddu a0, v0, zero
    addiu a1, sp, 0x2F0
    jal func_001FD0F0
    daddu a2, zero, zero
    lw v0, 0x2F0(sp)
    bnel v0, zero, L0042952C
    addiu a0, sp, 0x200
    addiu v0, sp, 0x2F4
    lui v1, 0x85
    sw v0, 0x308(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x2F8(sp)
    addiu a0, sp, 0x310
    sw v1, 0x24C(sp)
    addiu a1, sp, 0x2F0
    sw v1, 0x25C(sp)
    addiu a2, sp, 0x30C
    sw v1, 0x27C(sp)
    addiu a3, sp, 0x308
    jal func_00109B10
    sw v0, 0x30C(sp)
    b L00429E78
    ld ra, 0x70(sp)
L0042952C:
    jal func_001F9D00
    daddu a1, s1, zero
    addiu a0, sp, 0x1F0
    jal func_001F9D00
    daddu a1, s2, zero
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x200
    jal func_000ED2F0
    addiu a2, sp, 0x1F0
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x1E0
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    sw v0, 0x1DC(sp)
    sw v0, 0x1EC(sp)
    sw v0, 0x1FC(sp)
    jal func_001F9C80
    sw v0, 0x20C(sp)
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x250
    jal func_000DB420
    addiu a2, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x1BC(sp)
    jal func_001F9C80
    sw v0, 0x1CC(sp)
    addiu a0, sp, 0x190
    addiu a1, sp, 0x240
    jal func_000DB420
    addiu a2, sp, 0x1A0
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x174(sp)
    sw v1, 0x19C(sp)
    addiu a0, sp, 0x180
    sw v1, 0x1AC(sp)
    addiu a1, sp, 0x250
    sw v1, 0x17C(sp)
    addiu a2, sp, 0x240
    addiu a3, sp, 0x170
    sw zero, 0x170(sp)
    jal func_001F8E60
    sw zero, 0x178(sp)
    lwc1 $f1, 0x180(sp)
    lui v0, 0x85
    lwc1 $f0, 0x184(sp)
    addiu v0, v0, -0x5D40
    lw s4, 0x2F8(sp)
    addiu s6, sp, 0x2F4
    swc1 $f1, 0x260(sp)
    sw v0, 0x17C(sp)
    swc1 $f0, 0x264(sp)
    lwc1 $f1, 0x188(sp)
    lwc1 $f0, 0x18C(sp)
    swc1 $f1, 0x268(sp)
    beq s4, s6, L00429E3C
    swc1 $f0, 0x26C(sp)
    b L00429E28
    dsll32 v1, s4, 0
L00429638:
    dsra32 v0, v0, 0
    jal func_00201C00
    lw a0, 0x8(v0)
    jal func_0010BB70
    daddu a0, v0, zero
    daddu s0, v0, zero
    addiu a0, sp, 0x2E8
    addiu a1, sp, 0x314
    jal Message_MsgIsGround_MakeSharedPtr
    sw zero, 0x314(sp)
    lw v1, 0x2E8(sp)
    lw v0, 0x2EC(sp)
    sw v1, 0x2E0(sp)
    beqz v0, L00429684
    sw v0, 0x2E4(sp)
    lw v1, 0x2E4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00429684:
    lui a1, 0x80
    addiu a0, s3, 0x20
    addiu a1, a1, -0x7360
    addiu a2, zero, 0xB5
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2E0
    lw s5, 0x2E4(sp)
    beql s5, zero, L004296F0
    lw s5, 0x2EC(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004296EC
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004296EC
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L004296EC:
    lw s5, 0x2EC(sp)
L004296F0:
    beql s5, zero, L0042973C
    lw v0, 0x314(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429738
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429738
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00429738:
    lw v0, 0x314(sp)
L0042973C:
    beql v0, zero, L00429E1C
    dsll32 v0, s4, 0
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x230
    sw v0, 0x23C(sp)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    addiu a0, sp, 0x2D8
    jal Message_MsgGetCenterPosition_MakeSharedPtr
    addiu a1, sp, 0x230
    lw v1, 0x2D8(sp)
    lw v0, 0x2DC(sp)
    sw v1, 0x2D0(sp)
    beqz v0, L00429790
    sw v0, 0x2D4(sp)
    lw v1, 0x2D4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00429790:
    lui a1, 0x80
    addiu a0, s3, 0x20
    addiu a1, a1, -0x7360
    addiu a2, zero, 0xBD
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2D0
    lw s5, 0x2D4(sp)
    beql s5, zero, L004297FC
    lw s5, 0x2DC(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004297F8
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L004297F8
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L004297F8:
    lw s5, 0x2DC(sp)
L004297FC:
    beql s5, zero, L00429848
    addiu a0, sp, 0x160
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429844
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429844
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00429844:
    addiu a0, sp, 0x160
L00429848:
    jal func_001F9D00
    daddu a1, s2, zero
    lwc1 $f1, 0x234(sp)
    lwc1 $f0, 0x164(sp)
    c.lt.s $f1, $f0
    bc1t L00429868
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00429868:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L00429884
    sw v0, 0x16C(sp)
    b L00429E18
    sw v0, 0x23C(sp)
L00429884:
    sw v0, 0x23C(sp)
    addiu a0, sp, 0x220
    jal func_001F94C0
    sw v0, 0x22C(sp)
    addiu a0, sp, 0x2C8
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0x220
    lw v1, 0x2C8(sp)
    lw v0, 0x2CC(sp)
    sw v1, 0x2C0(sp)
    beqz v0, L004298C4
    sw v0, 0x2C4(sp)
    lw v1, 0x2C4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004298C4:
    lui a1, 0x80
    addiu a0, s3, 0x20
    addiu a1, a1, -0x7360
    addiu a2, zero, 0xC6
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2C0
    lw s5, 0x2C4(sp)
    beql s5, zero, L00429930
    lw s5, 0x2CC(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L0042992C
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L0042992C
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L0042992C:
    lw s5, 0x2CC(sp)
L00429930:
    beql s5, zero, L0042997C
    addiu a0, sp, 0x2B8
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429978
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429978
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00429978:
    addiu a0, sp, 0x2B8
L0042997C:
    jal Message_MsgGetRotation_MakeSharedPtr
    addiu a1, sp, 0x210
    lw v1, 0x2B8(sp)
    lw v0, 0x2BC(sp)
    sw v1, 0x2B0(sp)
    beqz v0, L004299A8
    sw v0, 0x2B4(sp)
    lw v1, 0x2B4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004299A8:
    lui a1, 0x80
    addiu a0, s3, 0x20
    addiu a1, a1, -0x7360
    addiu a2, zero, 0xC7
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2B0
    lw s5, 0x2B4(sp)
    beql s5, zero, L00429A14
    lw s5, 0x2BC(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429A10
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429A10
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00429A10:
    lw s5, 0x2BC(sp)
L00429A14:
    beql s5, zero, L00429A60
    addiu a0, sp, 0x150
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429A5C
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429A5C
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00429A5C:
    addiu a0, sp, 0x150
L00429A60:
    jal func_001F9D00
    daddu a1, s2, zero
    addiu a0, sp, 0x140
    addiu a1, sp, 0x220
    jal func_000ED2F0
    addiu a2, sp, 0x150
    addiu a0, sp, 0x130
    addiu a1, sp, 0x220
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x260
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
    jal func_001FA1B0
    sw v0, 0x15C(sp)
    addiu a0, sp, 0xE0
    addiu a1, sp, 0xF0
    jal func_001DA790
    addiu a2, sp, 0x220
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x220
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    sw v0, 0xDC(sp)
    jal func_001F9D00
    sw v0, 0xEC(sp)
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x220
    jal func_000ED300
    addiu a2, sp, 0xC0
    addiu a0, sp, 0xA0
    addiu a1, sp, 0xB0
    jal func_000ED300
    addiu a2, sp, 0x270
    addiu a0, sp, 0x90
    addiu a1, sp, 0x220
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x260
    sw v0, 0x9C(sp)
    addiu a2, sp, 0x210
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    jal func_001F8840
    sw v0, 0xCC(sp)
    lwc1 $f0, 0x88(sp)
    addiu a0, sp, 0x2A8
    lwc1 $f2, 0x80(sp)
    addiu a1, sp, 0x220
    lwc1 $f1, 0x84(sp)
    swc1 $f0, 0x218(sp)
    lwc1 $f0, 0x8C(sp)
    swc1 $f2, 0x210(sp)
    swc1 $f1, 0x214(sp)
    jal Message_MsgSetPosition_MakeSharedPtr
    swc1 $f0, 0x21C(sp)
    lw v1, 0x2A8(sp)
    lw v0, 0x2AC(sp)
    sw v1, 0x2A0(sp)
    beqz v0, L00429B8C
    sw v0, 0x2A4(sp)
    lw v1, 0x2A4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00429B8C:
    lui a1, 0x80
    addiu a0, s3, 0x20
    addiu a1, a1, -0x7360
    addiu a2, zero, 0xD2
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2A0
    lw s5, 0x2A4(sp)
    beql s5, zero, L00429BF8
    lw s5, 0x2AC(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429BF4
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429BF4
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00429BF4:
    lw s5, 0x2AC(sp)
L00429BF8:
    beql s5, zero, L00429C44
    addiu a0, sp, 0x298
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429C40
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429C40
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00429C40:
    addiu a0, sp, 0x298
L00429C44:
    jal Message_MsgSetRotation_MakeSharedPtr
    addiu a1, sp, 0x210
    lw v1, 0x298(sp)
    lw v0, 0x29C(sp)
    sw v1, 0x290(sp)
    beqz v0, L00429C70
    sw v0, 0x294(sp)
    lw v1, 0x294(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00429C70:
    lui a1, 0x80
    addiu a0, s3, 0x20
    addiu a1, a1, -0x7360
    addiu a2, zero, 0xD3
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x290
    lw s5, 0x294(sp)
    beql s5, zero, L00429CDC
    lw s5, 0x29C(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429CD8
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429CD8
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00429CD8:
    lw s5, 0x29C(sp)
L00429CDC:
    beqz s5, L00429D24
    nop
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429D24
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00429D24
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00429D24:
    lui v0, 0x85
    addiu a0, sp, 0x288
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    sw v0, 0x22C(sp)
    jal Message_MsgRideOnUpdate_MakeSharedPtr
    daddu a2, s1, zero
    lw v1, 0x288(sp)
    lw v0, 0x28C(sp)
    sw v1, 0x280(sp)
    beqz v0, L00429D64
    sw v0, 0x284(sp)
    lw v1, 0x284(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00429D64:
    lui a1, 0x80
    daddu a3, s0, zero
    addiu a0, s3, 0x20
    addiu a1, a1, -0x7360
    addiu a2, zero, 0xD7
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x280
    lw s0, 0x284(sp)
    beql s0, zero, L00429DD0
    lw s0, 0x28C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00429DCC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00429DCC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00429DCC:
    lw s0, 0x28C(sp)
L00429DD0:
    beqz s0, L00429E18
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00429E18
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00429E18
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00429E18:
    dsll32 v0, s4, 0
L00429E1C:
    dsra32 v0, v0, 0
    lw s4, 0x4(v0)
    dsll32 v1, s4, 0
L00429E28:
    dsll32 v0, s6, 0
    dsra32 v1, v1, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L00429638
    dsll32 v0, s4, 0
L00429E3C:
    addiu v0, sp, 0x2F4
    lui v1, 0x85
    sw v0, 0x2FC(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x2F8(sp)
    addiu a0, sp, 0x304
    sw v1, 0x24C(sp)
    addiu a1, sp, 0x2F0
    sw v1, 0x25C(sp)
    addiu a2, sp, 0x300
    sw v1, 0x27C(sp)
    addiu a3, sp, 0x2FC
    jal func_00109B10
    sw v0, 0x300(sp)
    ld ra, 0x70(sp)
L00429E78:
    lq s6, 0x60(sp)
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

