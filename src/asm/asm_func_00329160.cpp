/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F6370(void);
extern "C" void func_000F6AF0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00164070(void);
extern "C" void func_001640A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9A20(void);
extern "C" void Message_MsgGetVelocity_MakeSharedPtr(void);
extern "C" void Message_MsgGetGroundInfo_MakeSharedPtr(void);
extern "C" void Message_MsgGet2DPathPNT_MakeSharedPtr(void);
extern "C" void Message_MsgGetCameraTargetPosition_MakeSharedPtr(void);
extern "C" void Message_MsgGetFrontDirection_MakeSharedPtr(void);
extern "C" void func_003289C0(void);
extern "C" void Message_MsgGetUpDirection_MakeSharedPtr(void);
extern "C" void func_00517E30(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_00329160(void) {
    addiu sp, sp, -0x320
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    jal func_001640A0
    daddu a0, s2, zero
    lw s0, 0x344(s1)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x2A0
    mov.s $f20, $f0
    jal func_001F94C0
    sw v0, 0x2AC(sp)
    addiu a0, sp, 0x308
    jal Message_MsgGetCameraTargetPosition_MakeSharedPtr
    addiu a1, sp, 0x2A0
    lw v1, 0x308(sp)
    lw v0, 0x30C(sp)
    sw v1, 0x300(sp)
    beqz v0, L003291E0
    sw v0, 0x304(sp)
    lw v1, 0x304(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003291E0:
    lui a1, 0x7D
    addiu a0, s1, 0x20
    addiu a1, a1, 0x4820
    addiu a2, zero, 0xDA
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x300
    lw s3, 0x304(sp)
    beql s3, zero, L0032924C
    lw s3, 0x30C(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00329248
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00329248
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00329248:
    lw s3, 0x30C(sp)
L0032924C:
    beqz s3, L00329294
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00329294
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00329294
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00329294:
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x29C(sp)
    addiu a0, sp, 0x2F8
    jal Message_MsgGetVelocity_MakeSharedPtr
    addiu a1, sp, 0x290
    lw v1, 0x2F8(sp)
    lw v0, 0x2FC(sp)
    sw v1, 0x2F0(sp)
    beqz v0, L003292D8
    sw v0, 0x2F4(sp)
    lw v1, 0x2F4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003292D8:
    lui a1, 0x7D
    addiu a0, s1, 0x20
    addiu a1, a1, 0x4820
    addiu a2, zero, 0xDE
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2F0
    lw s3, 0x2F4(sp)
    beql s3, zero, L00329344
    lw s3, 0x2FC(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00329340
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00329340
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00329340:
    lw s3, 0x2FC(sp)
L00329344:
    beqz s3, L0032938C
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0032938C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0032938C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L0032938C:
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x28C(sp)
    addiu a0, sp, 0x2E8
    jal Message_MsgGetFrontDirection_MakeSharedPtr
    addiu a1, sp, 0x280
    lw v1, 0x2E8(sp)
    lw v0, 0x2EC(sp)
    sw v1, 0x2E0(sp)
    beqz v0, L003293D0
    sw v0, 0x2E4(sp)
    lw v1, 0x2E4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003293D0:
    lui a1, 0x7D
    addiu a0, s1, 0x20
    addiu a1, a1, 0x4820
    addiu a2, zero, 0xE2
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2E0
    lw s3, 0x2E4(sp)
    beql s3, zero, L0032943C
    lw s3, 0x2EC(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00329438
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00329438
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00329438:
    lw s3, 0x2EC(sp)
L0032943C:
    beqz s3, L00329484
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00329484
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00329484
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00329484:
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x27C(sp)
    addiu a0, sp, 0x2D8
    jal Message_MsgGetUpDirection_MakeSharedPtr
    addiu a1, sp, 0x270
    lw v1, 0x2D8(sp)
    lw v0, 0x2DC(sp)
    sw v1, 0x2D0(sp)
    beqz v0, L003294C8
    sw v0, 0x2D4(sp)
    lw v1, 0x2D4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003294C8:
    lui a1, 0x7D
    addiu a0, s1, 0x20
    addiu a1, a1, 0x4820
    addiu a2, zero, 0xE6
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2D0
    lw s3, 0x2D4(sp)
    beql s3, zero, L00329534
    lw s3, 0x2DC(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00329530
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00329530
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00329530:
    lw s3, 0x2DC(sp)
L00329534:
    beql s3, zero, L00329580
    addiu a0, sp, 0x310
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0032957C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0032957C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L0032957C:
    addiu a0, sp, 0x310
L00329580:
    jal Message_MsgGetGroundInfo_MakeSharedPtr
    nop
    lw v1, 0x310(sp)
    lw v0, 0x314(sp)
    sw v1, 0x2C8(sp)
    beqz v0, L003295AC
    sw v0, 0x2CC(sp)
    lw v1, 0x2CC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003295AC:
    lui a1, 0x7D
    addiu a0, s1, 0x20
    addiu a1, a1, 0x4820
    addiu a2, zero, 0xEA
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2C8
    lw s3, 0x2CC(sp)
    beqz s3, L00329614
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00329614
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00329614
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00329614:
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x264(sp)
    sw v1, 0x26C(sp)
    addiu a0, sp, 0x250
    sw v1, 0x25C(sp)
    sw zero, 0x260(sp)
    jal func_001F94C0
    sw zero, 0x268(sp)
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x24C(sp)
    addiu a0, sp, 0x2C0
    addiu a1, sp, 0x31C
    addiu a2, s2, 0xA0
    addiu a3, sp, 0x250
    jal Message_MsgGet2DPathPNT_MakeSharedPtr
    addiu t0, sp, 0x240
    lw v1, 0x2C0(sp)
    lw v0, 0x2C4(sp)
    sw v1, 0x2B8(sp)
    beqz v0, L0032968C
    sw v0, 0x2BC(sp)
    lw v1, 0x2BC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0032968C:
    lui a1, 0x7D
    daddu a3, s0, zero
    addiu a0, s1, 0x20
    addiu a1, a1, 0x4820
    addiu a2, zero, 0xF8
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x2B8
    lw s0, 0x2BC(sp)
    beql s0, zero, L003296F8
    lw s0, 0x2C4(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003296F4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003296F4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003296F4:
    lw s0, 0x2C4(sp)
L003296F8:
    beql s0, zero, L00329744
    addiu a0, sp, 0x250
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00329740
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00329740
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00329740:
    addiu a0, sp, 0x250
L00329744:
    jal func_001F9300
    addiu a1, s2, 0xB0
    mov.s $f21, $f0
    addiu a0, sp, 0x240
    jal func_001F9300
    addiu a1, s2, 0xC0
    mul.s $f1, $f21, $f0
    lui v0, 0xBE80
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L003297A8
    addiu a0, sp, 0x190
    addiu a0, sp, 0x1B0
    jal func_0016FF70
    addiu a1, sp, 0x240
    addiu a0, sp, 0x1A0
    addiu a1, s2, 0xC0
    jal func_000DB420
    addiu a2, sp, 0x1B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
    b L003297C0
    sw v0, 0x1BC(sp)
L003297A8:
    addiu a1, s2, 0xC0
    jal func_000DB420
    addiu a2, sp, 0x240
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x19C(sp)
L003297C0:
    addiu a0, sp, 0x180
    addiu a1, s2, 0xB0
    jal func_000DB420
    addiu a2, sp, 0x250
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xC0
    sw v0, 0x18C(sp)
    addiu a2, s2, 0xB0
    sw v0, 0x24C(sp)
    jal func_001F9310
    sw v0, 0x25C(sp)
    addiu a0, sp, 0x170
    addiu a1, sp, 0x290
    jal func_000ED2F0
    addiu a2, s2, 0xE0
    lwc1 $f1, -0x65C0(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L00329824
    mov.s $f0, $f1
L00329824:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L00329838
    mov.s $f12, $f0
L00329838:
    addiu a0, sp, 0x160
    jal func_0016F6D0
    addiu a1, sp, 0x170
    addiu a0, s2, 0xE0
    jal func_001F92E0
    addiu a1, sp, 0x160
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x290
    sw v0, 0x16C(sp)
    addiu a2, s2, 0xE0
    jal func_000DB420
    sw v0, 0x17C(sp)
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    jal func_001640A0
    sw v0, 0x15C(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x140
    jal func_0016F6D0
    addiu a1, sp, 0x290
    addiu a0, s2, 0xF0
    jal func_001F92E0
    addiu a1, sp, 0x140
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2A0
    sw v0, 0x14C(sp)
    jal func_000ED2F0
    addiu a2, s2, 0xF0
    lwc1 $f1, -0x65BC(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L003298DC
    mov.s $f0, $f1
L003298DC:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L003298F0
    mov.s $f12, $f0
L003298F0:
    addiu a0, sp, 0x120
    jal func_0016F6D0
    addiu a1, sp, 0x130
    addiu a0, s2, 0xF0
    jal func_001F92E0
    addiu a1, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2A0
    sw v0, 0x12C(sp)
    addiu a2, s2, 0xF0
    jal func_000DB420
    sw v0, 0x13C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2A0
    sw v0, 0x11C(sp)
    jal func_001F9760
    sw v0, 0x22C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x14C
    jal func_00517E30
    sw v0, 0x21C(sp)
    addiu a0, sp, 0x290
    jal func_001F9300
    addiu a1, sp, 0x270
    mov.s $f12, $f0
    addiu a0, sp, 0x100
    jal func_0016F6E0
    addiu a1, sp, 0x270
    addiu a0, sp, 0x200
    addiu a1, sp, 0x290
    jal func_000ED2F0
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, -0x5D40
    jal func_001F93B0
    sw v0, 0x10C(sp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.lt.s $f1, $f0
    bc1fl L003299E4
    addiu a0, sp, 0x280
    addiu a0, sp, 0xF0
    jal func_001F93C0
    addiu a1, sp, 0x200
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x280
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    addiu a0, sp, 0x280
L003299E4:
    jal func_001F9300
    addiu a1, s2, 0xC0
    mtc1 zero, $f1
    nop
    c.lt.s $f1, $f0
    bc1fl L00329A20
    addiu a0, sp, 0xC0
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x280
    jal func_000DB420
    addiu a2, s2, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00329A48
    sw v0, 0xDC(sp)
L00329A20:
    jal func_0016FF70
    addiu a1, s2, 0xC0
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x280
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
L00329A48:
    addiu a0, sp, 0x290
    jal func_001F9300
    addiu a1, sp, 0x280
    mtc1 zero, $f4
    nop
    c.le.s $f4, $f0
    bc1tl L00329A68
    mov.s $f4, $f0
L00329A68:
    lwc1 $f2, 0x70(s2)
    lwc1 $f3, 0x74(s2)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    lwc1 $f0, -0x65B8(gp)
    madd.s $f12, $f4, $f3
    c.lt.s $f12, $f0
    bc1fl L00329A90
    mov.s $f12, $f0
L00329A90:
    addiu a0, sp, 0x1F0
    jal func_0016F6D0
    addiu a1, sp, 0x280
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x1F0
    jal func_000ED2F0
    addiu a2, s2, 0x90
    lwc1 $f1, -0x65B4(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L00329ACC
    mov.s $f0, $f1
L00329ACC:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L00329AE0
    mov.s $f12, $f0
L00329AE0:
    addiu a0, sp, 0x90
    jal func_0016F6D0
    addiu a1, sp, 0xA0
    addiu a0, s2, 0x90
    jal func_001F92E0
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x90
    sw v0, 0x9C(sp)
    jal func_001F92E0
    sw v0, 0xAC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x270
    sw v0, 0x1FC(sp)
    jal func_000ED2F0
    addiu a2, s2, 0xD0
    lwc1 $f1, -0x65B0(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L00329B50
    mov.s $f0, $f1
L00329B50:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L00329B64
    mov.s $f12, $f0
L00329B64:
    addiu a0, sp, 0x70
    jal func_0016F6D0
    addiu a1, sp, 0x80
    addiu a0, s2, 0xD0
    jal func_001F92E0
    addiu a1, sp, 0x70
    lui v0, 0x85
    addiu a0, s2, 0xD0
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    jal Vec3_Normalize
    sw v0, 0x8C(sp)
    lwc1 $f12, 0x6C(s2)
    addiu a0, sp, 0x60
    jal func_0016F6D0
    addiu a1, s2, 0xD0
    addiu a0, sp, 0x220
    jal func_001F92E0
    addiu a1, sp, 0x60
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    jal func_001F94C0
    sw v0, 0x1EC(sp)
    lwc1 $f0, 0x60(s2)
    lwc1 $f1, -0x7E84(gp)
    lwc1 $f12, 0x230(sp)
    swc1 $f0, 0x1E0(sp)
    lwc1 $f0, 0x64(s2)
    lwc1 $f13, 0x238(sp)
    mul.s $f0, $f1, $f0
    jal func_0067B4B8
    swc1 $f0, 0x1E4(sp)
    lwc1 $f1, 0x1E4(sp)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x1E4(sp)
    lwc1 $f12, 0x84(s2)
    jal func_001F9A20
    addiu a0, sp, 0x1E4
    lwc1 $f0, 0x1E0(sp)
    lui v0, 0x3F80
    mtc1 v0, $f4
    swc1 $f0, 0x80(s2)
    lwc1 $f0, -0x65AC(gp)
    mul.s $f0, $f0, $f20
    c.lt.s $f4, $f0
    bc1fl L00329C28
    mov.s $f4, $f0
L00329C28:
    lwc1 $f1, 0x84(s2)
    lwc1 $f0, 0x1E4(sp)
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f4
    bc1t L00329C4C
    sub.s $f3, $f0, $f1
    b L00329C54
    lwc1 $f1, 0x84(s2)
L00329C4C:
    mov.s $f2, $f4
    lwc1 $f1, 0x84(s2)
L00329C54:
    addiu a0, sp, 0x1D0
    mtc1 zero, $f0
    addiu a1, s2, 0x80
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    jal func_003289C0
    swc1 $f0, 0x84(s2)
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x1D0
    jal func_000ED300
    addiu a2, sp, 0x220
    lwc1 $f0, 0x5C(s2)
    daddu a0, s2, zero
    swc1 $f0, 0x1C4(sp)
    jal func_000F6AF0
    swc1 $f0, 0x224(sp)
    daddu a0, s1, zero
    addiu a1, sp, 0x1C0
    mov.s $f12, $f0
    addiu a2, sp, 0x260
    jal func_000F6370
    addiu a3, sp, 0x220
    lw s0, 0x314(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x1CC(sp)
    sw v1, 0x1DC(sp)
    sw v1, 0x1EC(sp)
    sw v1, 0x20C(sp)
    sw v1, 0x21C(sp)
    sw v1, 0x22C(sp)
    sw v1, 0x23C(sp)
    beqz s0, L00329D1C
    sw v1, 0x26C(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00329D1C
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00329D1C
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00329D1C:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x27C(sp)
    sw v1, 0x28C(sp)
    sw v1, 0x29C(sp)
    sw v1, 0x2AC(sp)
    ld ra, 0x50(sp)
    lwc1 $f21, 0x4(sp)
    lq s3, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x320
}
#pragma schedule on

