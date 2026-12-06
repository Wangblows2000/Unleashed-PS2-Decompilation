/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_0010BB70(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00192E40(void);
extern "C" void func_001DA790(void);
extern "C" void func_001ECFA0(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9310(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F96E0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FE690(void);
extern "C" void Bitset128_ConstructWithBit(void);
extern "C" void func_001FEE70(void);
extern "C" void func_00201C00(void);
extern "C" void func_00201E80(void);
extern "C" void func_00201E90(void);
extern "C" void func_002021B0(void);
extern "C" void func_002021F0(void);
extern "C" void func_00202200(void);
extern "C" void Message_MsgGetMaxPathLength_MakeSharedPtr(void);
extern "C" void Message_MsgGetPathPosFrom1DPos_MakeSharedPtr(void);
extern "C" void Message_MsgGetPathController_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void CPyramidCollision_vfunc01(void) {
    addiu sp, sp, -0x430
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    daddu fp, t0, zero
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    daddu s6, a2, zero
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, a3, zero
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    sb zero, 0x1A0(a0)
    sb zero, 0x1A1(a0)
    sb zero, 0x1A2(a0)
    sb zero, 0x1A3(a0)
    lw a0, 0x114(a0)
    jal func_00202200
    daddu a1, s6, zero
    lw a0, 0x114(s4)
    jal func_002021F0
    daddu a1, s3, zero
    jal func_00109CA0
    addiu a0, sp, 0x3E8
    lui v0, 0x85
    addiu a0, sp, 0x380
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    jal func_001F9760
    sw v0, 0x38C(sp)
    lui v0, 0x85
    lui v1, 0xD
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x370
    sw v0, 0x37C(sp)
    ori v0, v1, 0xBBA0
    mtc1 v0, $f0
    jal func_001F94C0
    cvt.s.w $f22, $f0
    lw a0, 0x114(s4)
    addiu a1, sp, 0x3E8
    jal func_002021B0
    daddu s7, zero, zero
    b L002ACB78
    lw s0, 0x3F0(sp)
L002AC9D0:
    dsra32 v0, v0, 0
    jal func_00201C00
    lw a0, 0x8(v0)
    beql v0, zero, L002ACB70
    dsll32 v0, s0, 0
    jal func_0010BB70
    daddu a0, v0, zero
    daddu s5, v0, zero
    lw v0, 0x11C(s4)
    beq s5, v0, L002ACB6C
    nop
    addiu a0, sp, 0x3E0
    jal func_00192E40
    addiu a1, sp, 0x380
    lw v1, 0x3E0(sp)
    lw v0, 0x3E4(sp)
    sw v1, 0x3C0(sp)
    beqz v0, L002ACA2C
    sw v0, 0x3C4(sp)
    lw v1, 0x3C4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002ACA2C:
    lui a1, 0x7D
    daddu a0, s2, zero
    addiu a1, a1, -0x26E0
    addiu a2, zero, 0x76
    daddu a3, s5, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x3C0
    lw s1, 0x3C4(sp)
    beql s1, zero, L002ACA98
    lw v0, 0x3E0(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002ACA94
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002ACA94
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L002ACA94:
    lw v0, 0x3E0(sp)
L002ACA98:
    lwc1 $f0, 0x20(v0)
    c.le.s $f22, $f0
    bc1tl L002ACB24
    lw s1, 0x3E4(sp)
    sw s5, 0x118(s4)
    mov.s $f22, $f0
    lw v0, 0x3E0(sp)
    addiu a0, sp, 0x290
    addiu a1, sp, 0x370
    lwc1 $f21, 0x20(v0)
    jal func_000DB420
    addiu a2, v0, 0x10
    lui v1, 0x85
    lw v0, 0x3E0(sp)
    addiu v1, v1, -0x5D40
    lui a1, 0x88
    sw v1, 0x29C(sp)
    addiu a0, sp, 0x280
    lwc1 $f20, 0x24(v0)
    addiu a1, a1, 0x5520
    addiu a2, sp, 0x370
    jal func_000DB420
    addiu s7, zero, 0x1
    lui v0, 0x85
    lui a1, 0x88
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x270
    sw v0, 0x28C(sp)
    addiu a1, a1, 0x5540
    jal func_000DB420
    addiu a2, sp, 0x370
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x27C(sp)
    lw s1, 0x3E4(sp)
L002ACB24:
    beqz s1, L002ACB6C
    nop
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002ACB6C
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002ACB6C
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L002ACB6C:
    dsll32 v0, s0, 0
L002ACB70:
    dsra32 v0, v0, 0
    lw s0, 0x4(v0)
L002ACB78:
    addiu v0, sp, 0x3EC
    dsll32 v1, s0, 0
    dsll32 v0, v0, 0
    dsra32 v1, v1, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L002AC9D0
    dsll32 v0, s0, 0
    bnel s7, zero, L002ACBDC
    lw a0, -0x5028(gp)
    addiu v0, sp, 0x3EC
    lui v1, 0x85
    sw v0, 0x418(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x3F0(sp)
    addiu a0, sp, 0x420
    sw v1, 0x37C(sp)
    addiu a1, sp, 0x3E8
    sw v1, 0x38C(sp)
    addiu a2, sp, 0x41C
    addiu a3, sp, 0x418
    jal func_00109B10
    sw v0, 0x41C(sp)
    mtc1 zero, $f0
    b L002AD768
    ld ra, 0xA0(sp)
L002ACBDC:
    jal func_001ECFA0
    nop
    daddu a1, v0, zero
    jal func_00201E80
    addiu a0, sp, 0x424
    lui v0, 0x85
    addiu a0, sp, 0x360
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x36C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x350
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x35C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x340
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x34C(sp)
    lwc1 $f0, -0x7BE8(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    sw v0, 0x26C(sp)
    addiu a0, sp, 0x250
    addiu a2, sp, 0x260
    sw zero, 0x260(sp)
    swc1 $f0, 0x264(sp)
    jal func_000ED300
    sw zero, 0x268(sp)
    addiu a0, sp, 0x240
    addiu a1, sp, 0x340
    jal func_000DB420
    addiu a2, sp, 0x250
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    sw v0, 0x24C(sp)
    sw v0, 0x25C(sp)
    jal func_001FE690
    sw v0, 0x26C(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x220
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x8
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    addiu a0, sp, 0x424
    addiu a1, sp, 0x350
    addiu a2, sp, 0x360
    addiu a3, sp, 0x340
    addiu t0, sp, 0x370
    jal func_00201E90
    daddu t1, v0, zero
    beql v0, zero, L002ACD10
    lui v0, 0x85
    addiu v0, sp, 0x3EC
    lui v1, 0x85
    sw v0, 0x40C(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x3F0(sp)
    addiu a0, sp, 0x414
    sw v1, 0x34C(sp)
    addiu a1, sp, 0x3E8
    sw v1, 0x35C(sp)
    addiu a2, sp, 0x410
    sw v1, 0x36C(sp)
    addiu a3, sp, 0x40C
    sw v1, 0x37C(sp)
    sw v1, 0x38C(sp)
    jal func_00109B10
    sw v0, 0x410(sp)
    mtc1 zero, $f0
    b L002AD764
    nop
L002ACD10:
    addiu a0, sp, 0x330
    addiu v0, v0, -0x5D40
    sw v0, 0x34C(sp)
    sw v0, 0x35C(sp)
    sw v0, 0x36C(sp)
    jal func_001F94C0
    sw v0, 0x33C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x320
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x32C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x310
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x31C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x300
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x30C(sp)
    jal Message_MsgGetMaxPathLength_MakeSharedPtr
    addiu a0, sp, 0x3D8
    jal Message_MsgGetPathPosFrom1DPos_MakeSharedPtr
    addiu a0, sp, 0x3D0
    lw v1, 0x3D8(sp)
    lw v0, 0x3DC(sp)
    sw v1, 0x3B8(sp)
    beqz v0, L002ACD9C
    sw v0, 0x3BC(sp)
    lw v1, 0x3BC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002ACD9C:
    lw a3, 0x118(s4)
    lui a1, 0x7D
    daddu a0, s2, zero
    addiu a1, a1, -0x26E0
    addiu a2, zero, 0xB0
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x3B8
    lw s0, 0x3BC(sp)
    beql s0, zero, L002ACE08
    lui v0, 0x3F00
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002ACE04
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002ACE04
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002ACE04:
    lui v0, 0x3F00
L002ACE08:
    lw v1, 0x3D8(sp)
    mtc1 v0, $f2
    nop
    sub.s $f1, $f20, $f2
    lwc1 $f3, 0x10(v1)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L002ACEF0
    swc1 $f3, 0x138(s4)
    lw v0, 0x3D0(sp)
    mov.s $f20, $f2
    swc1 $f2, 0x10(v0)
    lw v1, 0x3D0(sp)
    lw v0, 0x3D4(sp)
    sw v1, 0x3B0(sp)
    beqz v0, L002ACE60
    sw v0, 0x3B4(sp)
    lw v1, 0x3B4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002ACE60:
    lw a3, 0x118(s4)
    lui a1, 0x7D
    daddu a0, s2, zero
    addiu a1, a1, -0x26E0
    addiu a2, zero, 0xBB
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x3B0
    lw s0, 0x3B4(sp)
    beql s0, zero, L002ACECC
    lw v0, 0x3D0(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002ACEC8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002ACEC8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002ACEC8:
    lw v0, 0x3D0(sp)
L002ACECC:
    addiu a0, sp, 0x210
    addiu a1, sp, 0x370
    jal func_000DB420
    addiu a2, v0, 0x20
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x21C(sp)
    sb v0, 0x1A3(s4)
L002ACEF0:
    lui v0, 0x3F00
    mtc1 v0, $f1
    nop
    add.s $f0, $f1, $f20
    lwc1 $f2, 0x138(s4)
    c.le.s $f0, $f2
    bc1t L002ACFD0
    nop
    sub.s $f20, $f2, $f1
    lw v0, 0x3D0(sp)
    swc1 $f20, 0x10(v0)
    lw v1, 0x3D0(sp)
    lw v0, 0x3D4(sp)
    sw v1, 0x3A8(sp)
    beqz v0, L002ACF40
    sw v0, 0x3AC(sp)
    lw v1, 0x3AC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002ACF40:
    lw a3, 0x118(s4)
    lui a1, 0x7D
    daddu a0, s2, zero
    addiu a1, a1, -0x26E0
    addiu a2, zero, 0xC2
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x3A8
    lw s0, 0x3AC(sp)
    beql s0, zero, L002ACFAC
    lw v0, 0x3D0(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002ACFA8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002ACFA8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002ACFA8:
    lw v0, 0x3D0(sp)
L002ACFAC:
    addiu a0, sp, 0x200
    addiu a1, sp, 0x370
    jal func_000DB420
    addiu a2, v0, 0x20
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x20C(sp)
    sb v0, 0x1A3(s4)
L002ACFD0:
    lui a1, 0x88
    addiu a0, sp, 0x1F0
    addiu a1, a1, 0x5520
    jal func_000DB420
    addiu a2, sp, 0x370
    lwc1 $f0, -0x7BD8(gp)
    lui v0, 0x3F80
    sw v0, 0x2F4(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lw v0, 0x3D8(sp)
    add.s $f22, $f0, $f20
    sw zero, 0x2F0(sp)
    sw v1, 0x1FC(sp)
    sw v1, 0x2FC(sp)
    sw zero, 0x2F8(sp)
    lwc1 $f0, 0x10(v0)
    c.le.s $f22, $f0
    bc1f L002AD0DC
    swc1 $f0, 0x138(s4)
    lwc1 $f0, -0x7EE4(gp)
    lw v0, 0x3D0(sp)
    add.s $f0, $f0, $f20
    swc1 $f0, 0x10(v0)
    lw v1, 0x3D0(sp)
    lw v0, 0x3D4(sp)
    sw v1, 0x3A0(sp)
    beqz v0, L002AD054
    sw v0, 0x3A4(sp)
    lw v1, 0x3A4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002AD054:
    lw a3, 0x118(s4)
    lui a1, 0x7D
    daddu a0, s2, zero
    addiu a1, a1, -0x26E0
    addiu a2, zero, 0xCE
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x3A0
    lw s0, 0x3A4(sp)
    beql s0, zero, L002AD0C0
    lw v0, 0x3D0(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD0BC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD0BC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002AD0BC:
    lw v0, 0x3D0(sp)
L002AD0C0:
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x320
    jal func_000DB420
    addiu a2, v0, 0x20
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1EC(sp)
L002AD0DC:
    lwc1 $f1, -0x7BD8(gp)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f20, $f1
    c.lt.s $f1, $f0
    bc1tl L002AD1B8
    lwc1 $f0, 0x138(s4)
    lwc1 $f0, -0x7EE4(gp)
    lw v0, 0x3D0(sp)
    sub.s $f0, $f20, $f0
    swc1 $f0, 0x10(v0)
    lw v1, 0x3D0(sp)
    lw v0, 0x3D4(sp)
    sw v1, 0x398(sp)
    beqz v0, L002AD12C
    sw v0, 0x39C(sp)
    lw v1, 0x39C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002AD12C:
    lw a3, 0x118(s4)
    lui a1, 0x7D
    daddu a0, s2, zero
    addiu a1, a1, -0x26E0
    addiu a2, zero, 0xD3
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x398
    lw s0, 0x39C(sp)
    beql s0, zero, L002AD198
    lw v0, 0x3D0(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD194
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD194
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002AD194:
    lw v0, 0x3D0(sp)
L002AD198:
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x310
    jal func_000DB420
    addiu a2, v0, 0x20
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1DC(sp)
    lwc1 $f0, 0x138(s4)
L002AD1B8:
    c.le.s $f22, $f0
    bc1tl L002AD228
    lwc1 $f1, -0x7BD8(gp)
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x330
    jal func_000DB420
    addiu a2, sp, 0x310
    lui v0, 0x85
    addiu a0, sp, 0x330
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x370
    jal func_001F92F0
    sw v0, 0x1CC(sp)
    jal Vec3_Normalize
    addiu a0, sp, 0x330
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x330
    jal func_001F9310
    addiu a2, sp, 0x2F0
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x300
    jal func_000DB420
    addiu a2, sp, 0x1B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
    b L002AD308
    sw v0, 0x1BC(sp)
L002AD228:
    mtc1 zero, $f0
    nop
    sub.s $f1, $f20, $f1
    c.lt.s $f1, $f0
    bc1fl L002AD2A4
    addiu a0, sp, 0x160
    addiu a0, sp, 0x190
    addiu a1, sp, 0x330
    jal func_000DB420
    addiu a2, sp, 0x320
    lui v0, 0x85
    addiu a0, sp, 0x330
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x370
    jal func_001F92F0
    sw v0, 0x19C(sp)
    jal Vec3_Normalize
    addiu a0, sp, 0x330
    addiu a0, sp, 0x180
    addiu a1, sp, 0x2F0
    jal func_001F9310
    addiu a2, sp, 0x330
    addiu a0, sp, 0x170
    addiu a1, sp, 0x300
    jal func_000DB420
    addiu a2, sp, 0x180
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x17C(sp)
    b L002AD308
    sw v0, 0x18C(sp)
L002AD2A4:
    addiu a1, sp, 0x320
    jal func_000ED2F0
    addiu a2, sp, 0x310
    addiu a0, sp, 0x150
    addiu a1, sp, 0x330
    jal func_000DB420
    addiu a2, sp, 0x160
    lui v0, 0x85
    addiu a0, sp, 0x330
    addiu v0, v0, -0x5D40
    sw v0, 0x15C(sp)
    jal Vec3_Normalize
    sw v0, 0x16C(sp)
    addiu a0, sp, 0x140
    addiu a1, sp, 0x2F0
    jal func_001F9310
    addiu a2, sp, 0x330
    addiu a0, sp, 0x130
    addiu a1, sp, 0x300
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
L002AD308:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz fp, L002AD450
    sw v0, 0x2FC(sp)
    daddu a1, s6, zero
    jal func_001F8A30
    addiu a0, sp, 0x2B0
    lui a2, 0x88
    addiu a0, sp, 0x2A0
    addiu a1, sp, 0x2B0
    jal func_001DA790
    addiu a2, a2, 0xF30
    addiu a0, sp, 0x2A0
    jal func_001F96E0
    addiu a1, sp, 0x300
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L002AD448
    lui v0, 0x85
    lw s0, 0x3D4(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz s0, L002AD3AC
    sw v0, 0x2AC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD3AC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD3AC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002AD3AC:
    lw s0, 0x3DC(sp)
    beql s0, zero, L002AD3FC
    addiu v0, sp, 0x3EC
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD3F8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD3F8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002AD3F8:
    addiu v0, sp, 0x3EC
L002AD3FC:
    lui v1, 0x85
    sw v0, 0x400(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x3F0(sp)
    addiu a0, sp, 0x408
    sw v1, 0x30C(sp)
    addiu a1, sp, 0x3E8
    sw v1, 0x31C(sp)
    addiu a2, sp, 0x404
    sw v1, 0x32C(sp)
    addiu a3, sp, 0x400
    sw v1, 0x33C(sp)
    sw v1, 0x37C(sp)
    sw v1, 0x38C(sp)
    jal func_00109B10
    sw v0, 0x404(sp)
    mtc1 zero, $f0
    b L002AD764
    nop
L002AD448:
    addiu v0, v0, -0x5D40
    sw v0, 0x2AC(sp)
L002AD450:
    jal Message_MsgGetPathController_MakeSharedPtr
    addiu a0, sp, 0x3C8
    lw v1, 0x3C8(sp)
    lw v0, 0x3CC(sp)
    sw v1, 0x390(sp)
    beqz v0, L002AD47C
    sw v0, 0x394(sp)
    lw v1, 0x394(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002AD47C:
    lw a3, 0x118(s4)
    lui a1, 0x7D
    daddu a0, s2, zero
    addiu a1, a1, -0x26E0
    addiu a2, zero, 0xF3
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x390
    lw s0, 0x394(sp)
    beql s0, zero, L002AD4E8
    lw v1, 0x3C8(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD4E4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD4E4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002AD4E4:
    lw v1, 0x3C8(sp)
L002AD4E8:
    lui v0, 0x76
    addiu a3, zero, 0xA
    addiu v0, v0, -0x1BD0
    addiu a0, sp, 0x120
    addiu a1, s4, 0x150
    lw v1, 0x18(v1)
    addiu a2, sp, 0x370
    div v1, a3
    mfhi v1
    sw v1, 0x140(s4)
    lw v1, 0x3C8(sp)
    lw v1, 0x18(v1)
    div v1, a3
    mflo v1
    sw v1, 0x144(s4)
    lw v1, 0x140(s4)
    sll v1, v1, 2
    addu v0, v0, v1
    lw t0, 0x0(v0)
    andi v1, t0, 0x1
    andi v0, t0, 0x2
    sltu a3, zero, v1
    sltu v1, zero, v0
    sb a3, 0x1A0(s4)
    andi v0, t0, 0x4
    sb v1, 0x1A1(s4)
    sltu v0, zero, v0
    sb v0, 0x1A2(s4)
    jal func_000DB420
    swc1 $f21, 0x130(s4)
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x160
    sw v0, 0x12C(sp)
    addiu a2, sp, 0x300
    jal func_000DB420
    swc1 $f20, 0x134(s4)
    lwc1 $f0, -0x6AC8(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x100
    sw v0, 0x11C(sp)
    addiu a1, sp, 0x330
    jal func_0016F6D0
    neg.s $f12, $f0
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x370
    jal func_000ED300
    addiu a2, sp, 0x100
    addiu a0, sp, 0xE0
    addiu a1, s4, 0x170
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x330
    sw v0, 0xEC(sp)
    lwc1 $f0, -0x6AC4(gp)
    sw v0, 0xFC(sp)
    lwc1 $f12, -0x6AC8(gp)
    sw v0, 0x10C(sp)
    lwc1 $f1, 0x174(s4)
    add.s $f0, $f1, $f0
    jal func_0016F6D0
    swc1 $f0, 0x174(s4)
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x370
    jal func_000ED300
    addiu a2, sp, 0xD0
    addiu a0, sp, 0xB0
    addiu a1, s4, 0x180
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    lwc1 $f0, -0x6AC4(gp)
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    lwc1 $f1, 0x184(s4)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x184(s4)
    lw s0, 0x3CC(sp)
    beqz s0, L002AD684
    lwc1 $f20, 0x130(s4)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD684
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD684
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002AD684:
    lw s0, 0x3D4(sp)
    beql s0, zero, L002AD6D4
    lw s0, 0x3DC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD6D0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD6D0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002AD6D0:
    lw s0, 0x3DC(sp)
L002AD6D4:
    beql s0, zero, L002AD720
    addiu v0, sp, 0x3EC
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD71C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002AD71C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002AD71C:
    addiu v0, sp, 0x3EC
L002AD720:
    lui v1, 0x85
    sw v0, 0x3F4(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x3F0(sp)
    addiu a0, sp, 0x3FC
    sw v1, 0x30C(sp)
    addiu a1, sp, 0x3E8
    sw v1, 0x31C(sp)
    addiu a2, sp, 0x3F8
    sw v1, 0x32C(sp)
    addiu a3, sp, 0x3F4
    sw v1, 0x33C(sp)
    sw v1, 0x37C(sp)
    sw v1, 0x38C(sp)
    jal func_00109B10
    sw v0, 0x3F8(sp)
    mov.s $f0, $f20
L002AD764:
    ld ra, 0xA0(sp)
L002AD768:
    lwc1 $f22, 0x8(sp)
    lq fp, 0x90(sp)
    lwc1 $f21, 0x4(sp)
    lq s7, 0x80(sp)
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x430
}
#pragma schedule on
/* CPyramidCollision_vfunc01 was func_002AC900 (address 0x002AC900); evidence: analysis/naming/names.csv */
