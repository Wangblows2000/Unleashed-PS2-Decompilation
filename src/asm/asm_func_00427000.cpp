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
extern "C" void func_001ED750(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_001F8840(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA300(void);
extern "C" void func_001FD0F0(void);
extern "C" void func_00201C00(void);
extern "C" void Message_MsgGetCenterPosition_MakeSharedPtr(void);
extern "C" void Message_MsgIsGround_MakeSharedPtr(void);
extern "C" void Message_MsgSetPosition_MakeSharedPtr(void);
extern "C" void Message_MsgGetRotation_MakeSharedPtr(void);
extern "C" void Message_MsgSetRotation_MakeSharedPtr(void);
extern "C" void Message_MsgSetPositionPeculiarForSonic_MakeSharedPtr(void);
extern "C" void Message_MsgSetPositionOnDodaiForEvil_MakeSharedPtr(void);
extern "C" void Message_MsgRideOnUpdate_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void func_00427000(void) {
    addiu sp, sp, -0x300
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, a2, zero
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f20, 0x0(sp)
    addiu a0, sp, 0x2D0
    jal func_00109CA0
    mov.s $f20, $f12
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x21C(sp)
    daddu a0, s2, zero
    jal func_00109540
    daddu a1, zero, zero
    daddu a0, v0, zero
    addiu a1, sp, 0x2D0
    jal func_001FD0F0
    daddu a2, zero, zero
    lw v0, 0x2D0(sp)
    bnel v0, zero, L004270B4
    addiu a0, sp, 0x1D0
    addiu v0, sp, 0x2D4
    lui v1, 0x85
    sw v0, 0x2E8(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x2D8(sp)
    addiu a0, sp, 0x2F0
    sw v1, 0x21C(sp)
    addiu a1, sp, 0x2D0
    addiu a2, sp, 0x2EC
    addiu a3, sp, 0x2E8
    jal func_00109B10
    sw v0, 0x2EC(sp)
    b L00427D44
    ld ra, 0x80(sp)
L004270B4:
    jal func_001F9D00
    daddu a1, s5, zero
    addiu a0, sp, 0x1C0
    jal func_001F9D00
    daddu a1, s1, zero
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x1D0
    jal func_000ED2F0
    addiu a2, sp, 0x1C0
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x210
    jal func_000DB420
    addiu a2, sp, 0x1B0
    lui v0, 0x85
    lw s3, 0x2D8(sp)
    addiu v0, v0, -0x5D40
    addiu s6, sp, 0x2D4
    sw v0, 0x1AC(sp)
    sw v0, 0x1BC(sp)
    sw v0, 0x1CC(sp)
    b L00427CF8
    sw v0, 0x1DC(sp)
L0042710C:
    dsra32 v0, v0, 0
    jal func_00201C00
    lw a0, 0x8(v0)
    beql v0, zero, L00427CF0
    dsll32 v0, s3, 0
    jal func_0010BB70
    daddu a0, v0, zero
    daddu s0, v0, zero
    addiu a0, sp, 0x2C8
    addiu a1, sp, 0x2F4
    jal Message_MsgIsGround_MakeSharedPtr
    sw zero, 0x2F4(sp)
    lw v1, 0x2C8(sp)
    lw v0, 0x2CC(sp)
    sw v1, 0x2C0(sp)
    beqz v0, L00427160
    sw v0, 0x2C4(sp)
    lw v1, 0x2C4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00427160:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, -0x7670
    addiu a2, zero, 0x76
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2C0
    lw s4, 0x2C4(sp)
    beql s4, zero, L004271CC
    lw s4, 0x2CC(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L004271C8
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L004271C8
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L004271C8:
    lw s4, 0x2CC(sp)
L004271CC:
    beql s4, zero, L00427218
    lw v0, 0x2F4(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427214
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427214
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00427214:
    lw v0, 0x2F4(sp)
L00427218:
    beqz v0, L00427CEC
    nop
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x200
    sw v0, 0x20C(sp)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    addiu a0, sp, 0x2B8
    jal Message_MsgGetCenterPosition_MakeSharedPtr
    addiu a1, sp, 0x200
    lw v1, 0x2B8(sp)
    lw v0, 0x2BC(sp)
    sw v1, 0x2B0(sp)
    beqz v0, L0042726C
    sw v0, 0x2B4(sp)
    lw v1, 0x2B4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0042726C:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, -0x7670
    addiu a2, zero, 0x7F
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2B0
    lw s4, 0x2B4(sp)
    beql s4, zero, L004272D8
    lw s4, 0x2BC(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L004272D4
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L004272D4
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L004272D4:
    lw s4, 0x2BC(sp)
L004272D8:
    beql s4, zero, L00427324
    addiu a0, sp, 0x190
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427320
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427320
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00427320:
    addiu a0, sp, 0x190
L00427324:
    jal func_001F9D00
    daddu a1, s1, zero
    lwc1 $f1, 0x204(sp)
    lwc1 $f0, 0x194(sp)
    c.lt.s $f1, $f0
    bc1t L00427344
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00427344:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L00427360
    sw v0, 0x19C(sp)
    b L00427CEC
    sw v0, 0x20C(sp)
L00427360:
    sw v0, 0x20C(sp)
    addiu a0, sp, 0x1F0
    jal func_001F94C0
    sw v0, 0x1FC(sp)
    addiu a0, sp, 0x2A8
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0x1F0
    lw v1, 0x2A8(sp)
    lw v0, 0x2AC(sp)
    sw v1, 0x2A0(sp)
    beqz v0, L004273A0
    sw v0, 0x2A4(sp)
    lw v1, 0x2A4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004273A0:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, -0x7670
    addiu a2, zero, 0x89
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2A0
    lw s4, 0x2A4(sp)
    beql s4, zero, L0042740C
    lw s4, 0x2AC(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427408
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427408
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00427408:
    lw s4, 0x2AC(sp)
L0042740C:
    beql s4, zero, L00427458
    addiu a0, sp, 0x298
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427454
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427454
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00427454:
    addiu a0, sp, 0x298
L00427458:
    jal Message_MsgGetRotation_MakeSharedPtr
    addiu a1, sp, 0x1E0
    lw v1, 0x298(sp)
    lw v0, 0x29C(sp)
    sw v1, 0x290(sp)
    beqz v0, L00427484
    sw v0, 0x294(sp)
    lw v1, 0x294(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00427484:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, -0x7670
    addiu a2, zero, 0x8A
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x290
    lw s4, 0x294(sp)
    beql s4, zero, L004274F0
    lw s4, 0x29C(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L004274EC
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L004274EC
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L004274EC:
    lw s4, 0x29C(sp)
L004274F0:
    beql s4, zero, L0042753C
    addiu a0, sp, 0x180
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427538
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427538
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00427538:
    addiu a0, sp, 0x180
L0042753C:
    jal func_001F9D00
    daddu a1, s1, zero
    addiu a0, sp, 0x170
    addiu a1, sp, 0x1F0
    jal func_000ED2F0
    addiu a2, sp, 0x180
    addiu a0, sp, 0x160
    addiu a1, sp, 0x1F0
    jal func_000DB420
    addiu a2, sp, 0x170
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    sw v0, 0x16C(sp)
    mov.s $f12, $f20
    sw v0, 0x17C(sp)
    jal func_001FA300
    sw v0, 0x18C(sp)
    addiu a0, sp, 0x110
    addiu a1, sp, 0x120
    jal func_001DA790
    addiu a2, sp, 0x1F0
    addiu a0, sp, 0x100
    addiu a1, sp, 0x1F0
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x10C(sp)
    jal func_001F9D00
    sw v0, 0x11C(sp)
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x1F0
    jal func_000ED300
    addiu a2, sp, 0xF0
    addiu a0, sp, 0xD0
    addiu a1, sp, 0xE0
    jal func_000ED300
    addiu a2, sp, 0x210
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x1F0
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x94(sp)
    sw v1, 0xCC(sp)
    addiu a0, sp, 0xA0
    sw v1, 0xDC(sp)
    addiu a1, sp, 0x90
    sw v1, 0xEC(sp)
    mov.s $f12, $f20
    sw v1, 0xFC(sp)
    sw v1, 0x9C(sp)
    sw zero, 0x90(sp)
    jal func_001F8B20
    sw zero, 0x98(sp)
    addiu a0, sp, 0xB0
    addiu a1, sp, 0xA0
    jal func_001F8840
    addiu a2, sp, 0x1E0
    lwc1 $f1, 0xB0(sp)
    lui v0, 0x85
    lwc1 $f0, 0xB4(sp)
    addiu v0, v0, -0x5D40
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    swc1 $f1, 0x1E0(sp)
    sw v0, 0x9C(sp)
    swc1 $f0, 0x1E4(sp)
    daddu a2, zero, zero
    lwc1 $f1, 0xB8(sp)
    lwc1 $f0, 0xBC(sp)
    swc1 $f1, 0x1E8(sp)
    jal func_001ED750
    swc1 $f0, 0x1EC(sp)
    bnel s0, v0, L00427A34
    addiu a0, sp, 0x248
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L00427868
    addiu a0, sp, 0x268
    addiu a0, sp, 0x288
    jal Message_MsgSetRotation_MakeSharedPtr
    addiu a1, sp, 0x1E0
    lw v1, 0x288(sp)
    lw v0, 0x28C(sp)
    sw v1, 0x280(sp)
    beqz v0, L004276C8
    sw v0, 0x284(sp)
    lw v1, 0x284(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004276C8:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, -0x7670
    addiu a2, zero, 0x97
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x280
    lw s4, 0x284(sp)
    beql s4, zero, L00427734
    lw s4, 0x28C(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427730
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427730
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00427730:
    lw s4, 0x28C(sp)
L00427734:
    beql s4, zero, L00427780
    addiu a0, sp, 0x278
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0042777C
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0042777C
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L0042777C:
    addiu a0, sp, 0x278
L00427780:
    jal Message_MsgSetPositionPeculiarForSonic_MakeSharedPtr
    addiu a1, sp, 0x1F0
    lw v1, 0x278(sp)
    lw v0, 0x27C(sp)
    sw v1, 0x270(sp)
    beqz v0, L004277AC
    sw v0, 0x274(sp)
    lw v1, 0x274(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004277AC:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, -0x7670
    addiu a2, zero, 0x98
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x270
    lw s4, 0x274(sp)
    beql s4, zero, L00427818
    lw s4, 0x27C(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427814
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427814
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00427814:
    lw s4, 0x27C(sp)
L00427818:
    beqz s4, L00427BF8
    nop
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427BF8
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427BF8
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
    b L00427BF8
    nop
L00427868:
    jal Message_MsgSetPositionOnDodaiForEvil_MakeSharedPtr
    addiu a1, sp, 0x1F0
    lw v1, 0x268(sp)
    lw v0, 0x26C(sp)
    sw v1, 0x260(sp)
    beqz v0, L00427894
    sw v0, 0x264(sp)
    lw v1, 0x264(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00427894:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, -0x7670
    addiu a2, zero, 0x9B
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x260
    lw s4, 0x264(sp)
    beql s4, zero, L00427900
    lw s4, 0x26C(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L004278FC
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L004278FC
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L004278FC:
    lw s4, 0x26C(sp)
L00427900:
    beql s4, zero, L0042794C
    addiu a0, sp, 0x258
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427948
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427948
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00427948:
    addiu a0, sp, 0x258
L0042794C:
    jal Message_MsgSetRotation_MakeSharedPtr
    addiu a1, sp, 0x1E0
    lw v1, 0x258(sp)
    lw v0, 0x25C(sp)
    sw v1, 0x250(sp)
    beqz v0, L00427978
    sw v0, 0x254(sp)
    lw v1, 0x254(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00427978:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, -0x7670
    addiu a2, zero, 0x9C
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x250
    lw s4, 0x254(sp)
    beql s4, zero, L004279E4
    lw s4, 0x25C(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L004279E0
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L004279E0
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L004279E0:
    lw s4, 0x25C(sp)
L004279E4:
    beqz s4, L00427BF8
    nop
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427BF8
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427BF8
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
    b L00427BF8
    nop
L00427A34:
    jal Message_MsgSetPosition_MakeSharedPtr
    addiu a1, sp, 0x1F0
    lw v1, 0x248(sp)
    lw v0, 0x24C(sp)
    sw v1, 0x240(sp)
    beqz v0, L00427A60
    sw v0, 0x244(sp)
    lw v1, 0x244(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00427A60:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, -0x7670
    addiu a2, zero, 0xA0
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x240
    lw s4, 0x244(sp)
    beql s4, zero, L00427ACC
    lw s4, 0x24C(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427AC8
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427AC8
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00427AC8:
    lw s4, 0x24C(sp)
L00427ACC:
    beql s4, zero, L00427B18
    addiu a0, sp, 0x238
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427B14
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427B14
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00427B14:
    addiu a0, sp, 0x238
L00427B18:
    jal Message_MsgSetRotation_MakeSharedPtr
    addiu a1, sp, 0x1E0
    lw v1, 0x238(sp)
    lw v0, 0x23C(sp)
    sw v1, 0x230(sp)
    beqz v0, L00427B44
    sw v0, 0x234(sp)
    lw v1, 0x234(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00427B44:
    lui a1, 0x80
    addiu a0, s2, 0x20
    addiu a1, a1, -0x7670
    addiu a2, zero, 0xA1
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x230
    lw s4, 0x234(sp)
    beql s4, zero, L00427BB0
    lw s4, 0x23C(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427BAC
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427BAC
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00427BAC:
    lw s4, 0x23C(sp)
L00427BB0:
    beqz s4, L00427BF8
    nop
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427BF8
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00427BF8
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00427BF8:
    lui v0, 0x85
    addiu a0, sp, 0x228
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x1FC(sp)
    jal Message_MsgRideOnUpdate_MakeSharedPtr
    daddu a2, s5, zero
    lw v1, 0x228(sp)
    lw v0, 0x22C(sp)
    sw v1, 0x220(sp)
    beqz v0, L00427C38
    sw v0, 0x224(sp)
    lw v1, 0x224(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00427C38:
    lui a1, 0x80
    daddu a3, s0, zero
    addiu a0, s2, 0x20
    addiu a1, a1, -0x7670
    addiu a2, zero, 0xA6
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x220
    lw s0, 0x224(sp)
    beql s0, zero, L00427CA4
    lw s0, 0x22C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00427CA0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00427CA0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00427CA0:
    lw s0, 0x22C(sp)
L00427CA4:
    beqz s0, L00427CEC
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00427CEC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00427CEC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00427CEC:
    dsll32 v0, s3, 0
L00427CF0:
    dsra32 v0, v0, 0
    lw s3, 0x4(v0)
L00427CF8:
    dsll32 v1, s3, 0
    dsll32 v0, s6, 0
    dsra32 v1, v1, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L0042710C
    dsll32 v0, s3, 0
    addiu v0, sp, 0x2D4
    lui v1, 0x85
    sw v0, 0x2DC(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x2D8(sp)
    addiu a0, sp, 0x2E4
    sw v1, 0x21C(sp)
    addiu a1, sp, 0x2D0
    addiu a2, sp, 0x2E0
    addiu a3, sp, 0x2DC
    jal func_00109B10
    sw v0, 0x2E0(sp)
    ld ra, 0x80(sp)
L00427D44:
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x300
}
#pragma schedule on

