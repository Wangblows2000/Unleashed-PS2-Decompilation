/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED300(void);
extern "C" void func_000FEA60(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_0010BB70(void);
extern "C" void func_001660F0(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E8B0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00182E80(void);
extern "C" void func_001835D0(void);
extern "C" void func_00184920(void);
extern "C" void func_001DE9F0(void);
extern "C" void func_001DEA50(void);
extern "C" void func_001E6A50(void);
extern "C" void func_001E7D50(void);
extern "C" void Message_MsgGetHomingAttackPriority_MakeSharedPtr(void);
extern "C" void func_001E9430(void);
extern "C" void func_001E9950(void);
extern "C" void func_001E9E30(void);
extern "C" void func_001E9E70(void);
extern "C" void func_001EA3C0(void);
extern "C" void func_001EA400(void);
extern "C" void func_001EA830(void);
extern "C" void func_001EAAA0(void);
extern "C" void func_001EAB60(void);
extern "C" void func_001EAB80(void);
extern "C" void func_001EADF0(void);
extern "C" void func_001EAE70(void);
extern "C" void MslRbTree_EraseSubtree(void);
extern "C" void func_001EB170(void);
extern "C" void func_001EB1F0(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94F0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA410(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA500(void);
extern "C" void func_00201C00(void);
extern "C" void func_002021B0(void);
extern "C" void func_00202230(void);
extern "C" void __dynamic_cast(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_001DDBD0(void) {
    addiu sp, sp, -0x5D0
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    sq s0, 0x10(sp)
    lui a2, 0x7C
    swc1 $f20, 0x0(sp)
    daddu s1, a3, zero
    sw zero, 0x0(a1)
    daddu s0, t0, zero
    sw zero, 0x4(a1)
    addiu a0, sp, 0x210
    sw zero, 0x8(a1)
    addiu a2, a2, 0x2DD0
    jal func_000DB420
    addiu a1, s3, 0x10
    lui v0, 0x85
    daddu a1, s2, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1C0
    sw v0, 0x21C(sp)
    jal func_001F93C0
    sw zero, 0x5CC(sp)
    lwc1 $f13, 0x1C8(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x1C0(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1A0
    sw v0, 0x1AC(sp)
    mov.s $f12, $f0
    lui v0, 0x3F80
    sw zero, 0x1A0(sp)
    sw v0, 0x1A4(sp)
    jal func_001F8B20
    sw zero, 0x1A8(sp)
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    daddu a1, s4, zero
    jal func_0016DE60
    sw v0, 0x1AC(sp)
    addiu a0, sp, 0xD0
    jal func_001FA1B0
    addiu a1, sp, 0x1B0
    addiu a0, sp, 0x120
    jal func_001FA410
    addiu a1, sp, 0x110
    addiu a0, sp, 0x160
    addiu a1, sp, 0x120
    jal func_001FA500
    addiu a2, sp, 0xD0
    addiu a0, sp, 0x1D0
    jal func_001FA490
    addiu a1, sp, 0x160
    lui v0, 0x85
    daddu a2, s0, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x90
    sw v0, 0x11C(sp)
    jal func_001FA500
    addiu a1, sp, 0x1D0
    lw a0, 0x0(s1)
    jal func_00202230
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0x528
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x590
    sw v0, 0x1CC(sp)
    jal func_001EAB60
    addiu a2, sp, 0x58C
    jal func_00109CA0
    addiu a0, sp, 0x518
    lw a0, 0x0(s1)
    jal func_002021B0
    addiu a1, sp, 0x518
    jal func_001EA3C0
    addiu a0, s4, 0xF80
    addiu a0, sp, 0x3E0
    jal func_0016DE60
    daddu a1, s4, zero
    addiu a0, sp, 0x3D0
    jal func_001835D0
    daddu a1, s4, zero
    addiu a0, sp, 0x3C0
    jal func_001F93C0
    addiu a1, sp, 0x3D0
    lui v0, 0x3F80
    addiu a0, sp, 0x3B0
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x3C0
    addiu a0, sp, 0x3A0
    addiu a1, sp, 0x3E0
    jal func_000ED300
    addiu a2, sp, 0x3B0
    lui v0, 0x85
    addiu a0, sp, 0x4A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x588
    lwc1 $f20, 0x3A4(sp)
    sw v0, 0x3AC(sp)
    sw v0, 0x3BC(sp)
    addiu a2, sp, 0x584
    sw v0, 0x3CC(sp)
    sw v0, 0x3DC(sp)
    jal func_001EAE70
    sw v0, 0x3EC(sp)
    addiu a0, sp, 0x4F8
    addiu a1, sp, 0x5C4
    addiu a2, sp, 0x5CC
    sw zero, 0x5C4(sp)
    jal Message_MsgGetHomingAttackPriority_MakeSharedPtr
    addiu s6, sp, 0x51C
    lw v1, 0x4F8(sp)
    lw v0, 0x4FC(sp)
    sw v1, 0x510(sp)
    beqz v0, L001DDDE0
    sw v0, 0x514(sp)
    lw v1, 0x514(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001DDDE0:
    lw s0, 0x4FC(sp)
    beqz s0, L001DDE2C
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DDE2C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DDE2C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001DDE2C:
    lui v0, 0x85
    addiu a0, sp, 0x480
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x48C(sp)
    addiu a0, sp, 0x4F0
    addiu a1, sp, 0x480
    jal func_001E9430
    addiu a2, sp, 0x5CC
    lw v1, 0x4F0(sp)
    lw v0, 0x4F4(sp)
    sw v1, 0x508(sp)
    beqz v0, L001DDE74
    sw v0, 0x50C(sp)
    lw v1, 0x50C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001DDE74:
    lw s0, 0x4F4(sp)
    beql s0, zero, L001DE198
    lw s0, 0x520(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DDEC0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DDEC0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001DDEC0:
    lw s0, 0x520(sp)
    b L001DE198
    nop
L001DDECC:
    dsra32 v0, v0, 0
    jal func_00201C00
    lw a0, 0x8(v0)
    beql v0, zero, L001DE190
    dsll32 v0, s0, 0
    jal func_0010BB70
    daddu a0, v0, zero
    daddu s2, v0, zero
    lui a2, 0x7C
    dsll32 v0, s0, 0
    lui a3, 0x7A
    dsra32 v0, v0, 0
    lw a0, 0x510(sp)
    lw s1, 0x8(v0)
    addiu a1, zero, 0xC
    addiu a2, a2, -0x2248
    addiu a3, a3, 0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    sw s1, 0x14(v0)
    lui a2, 0x7C
    dsll32 v0, s0, 0
    lui a3, 0x7A
    dsra32 v0, v0, 0
    lw a0, 0x508(sp)
    lw s1, 0x8(v0)
    addiu a1, zero, 0xC
    addiu a2, a2, -0x21F8
    addiu a3, a3, 0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    sw s1, 0x14(v0)
    lw v1, 0x510(sp)
    lw v0, 0x514(sp)
    sw v1, 0x4E8(sp)
    beqz v0, L001DDF70
    sw v0, 0x4EC(sp)
    lw v1, 0x4EC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001DDF70:
    lui a1, 0x7C
    daddu a0, s4, zero
    addiu a1, a1, -0x2300
    addiu a2, zero, 0x11A0
    daddu a3, s2, zero
    jal func_0016E8B0
    addiu t0, sp, 0x4E8
    lw s1, 0x4EC(sp)
    beqz s1, L001DDFD8
    andi s5, v0, 0xFF
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DDFD8
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DDFD8
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L001DDFD8:
    beqz s5, L001DE18C
    nop
    lw v1, 0x508(sp)
    lw v0, 0x50C(sp)
    sw v1, 0x4E0(sp)
    beqz v0, L001DE004
    sw v0, 0x4E4(sp)
    lw v1, 0x4E4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001DE004:
    lui a1, 0x7C
    daddu a0, s4, zero
    addiu a1, a1, -0x2300
    addiu a2, zero, 0x11A0
    daddu a3, s2, zero
    jal func_0016E8B0
    addiu t0, sp, 0x4E0
    lw s1, 0x4E4(sp)
    beqz s1, L001DE06C
    andi s5, v0, 0xFF
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DE06C
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DE06C
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L001DE06C:
    beqz s5, L001DE18C
    nop
    lw v0, 0x5C4(sp)
    bltz v0, L001DE18C
    nop
    dsll32 v1, s0, 0
    lw v0, 0x5C4(sp)
    dsra32 v1, v1, 0
    addiu a0, sp, 0x598
    lw v1, 0x8(v1)
    addiu a1, sp, 0x4A0
    addiu a2, sp, 0x4D8
    sw v0, 0x4D8(sp)
    jal func_001EADF0
    sw v1, 0x4DC(sp)
    addiu a0, sp, 0x4B8
    addiu a1, sp, 0x528
    jal func_001EAAA0
    addiu a2, sp, 0x5C4
    dsll32 v0, s0, 0
    sw s2, 0x494(sp)
    dsra32 v0, v0, 0
    lw v1, 0x5C4(sp)
    lw a2, 0x8(v0)
    addiu a0, sp, 0x380
    addiu a1, sp, 0x480
    lui v0, 0x85
    sw v1, 0x490(sp)
    addiu v0, v0, -0x5D40
    sw a2, 0x470(sp)
    sw v0, 0x38C(sp)
    sw a2, 0x370(sp)
    jal func_001F9760
    sb zero, 0x498(sp)
    lw a3, 0x490(sp)
    dsll32 v0, s0, 0
    lw a1, 0x494(sp)
    dsra32 v0, v0, 0
    lbu v1, 0x498(sp)
    addiu a0, sp, 0x330
    sw a3, 0x390(sp)
    sw a1, 0x394(sp)
    sb v1, 0x398(sp)
    lw a1, 0x8(v0)
    jal func_001DEA50
    addiu a2, sp, 0x370
    lw a2, 0x330(sp)
    addiu v0, sp, 0x300
    lw v1, 0x340(sp)
    addiu a0, v0, 0x10
    lui v0, 0x85
    addiu a1, sp, 0x350
    sw a2, 0x2F0(sp)
    addiu v0, v0, -0x5D40
    sw v1, 0x300(sp)
    jal func_001F9760
    sw v0, 0x31C(sp)
    lw a3, 0x360(sp)
    addiu a0, sp, 0x4D0
    lw v1, 0x364(sp)
    addiu a1, s4, 0xF80
    lbu v0, 0x368(sp)
    addiu a2, sp, 0x2F0
    sw a3, 0x320(sp)
    sw v1, 0x324(sp)
    jal func_001EA400
    sb v0, 0x328(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x31C(sp)
    sw v0, 0x35C(sp)
    sw v0, 0x38C(sp)
L001DE18C:
    dsll32 v0, s0, 0
L001DE190:
    dsra32 v0, v0, 0
    lw s0, 0x4(v0)
L001DE198:
    dsll32 v1, s0, 0
    dsll32 v0, s6, 0
    dsra32 v1, v1, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L001DDECC
    dsll32 v0, s0, 0
    lw s0, 0x50C(sp)
    beql s0, zero, L001DE200
    lw s0, 0x514(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DE1FC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DE1FC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001DE1FC:
    lw s0, 0x514(sp)
L001DE200:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz s0, L001DE250
    sw v0, 0x48C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DE250
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DE250
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001DE250:
    lw v0, 0x4A0(sp)
    beql v0, zero, L001DE894
    lw a1, 0x4A4(sp)
    addiu v0, sp, 0x52C
    lw v1, 0x530(sp)
    sw v0, 0x580(sp)
    addiu a0, sp, 0x450
    lwc1 $f1, 0x580(sp)
    lui v0, 0x85
    sw v1, 0x57C(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f0, 0x57C(sp)
    sw v0, 0x45C(sp)
    swc1 $f1, 0x564(sp)
    lw v0, 0x564(sp)
    swc1 $f0, 0x560(sp)
    lw s6, 0x560(sp)
    jal func_001F94C0
    sw v0, 0x5BC(sp)
    daddu a0, s4, zero
    jal func_00184920
    daddu s2, zero, zero
    bnel v0, zero, L001DE2C4
    daddiu s2, zero, 0x1
    jal func_001E6A50
    daddu a0, s4, zero
    beql v0, zero, L001DE2C8
    addiu a0, sp, 0x4C8
    daddiu s2, zero, 0x1
L001DE2C4:
    addiu a0, sp, 0x4C8
L001DE2C8:
    addiu a1, sp, 0x5B0
    addiu a2, sp, 0x5CC
    jal Message_MsgGetHomingAttackPriority_MakeSharedPtr
    sw zero, 0x5B0(sp)
    lw v1, 0x4C8(sp)
    lw v0, 0x4CC(sp)
    sw v1, 0x500(sp)
    beqz v0, L001DE2FC
    sw v0, 0x504(sp)
    lw v1, 0x504(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001DE2FC:
    lw s0, 0x4CC(sp)
    beql s0, zero, L001DE7D8
    lw v1, 0x5BC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DE7D4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DE7D4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
    b L001DE7D4
    nop
L001DE350:
    jal func_001660F0
    addiu a0, sp, 0x578
    lw v0, 0x578(sp)
    addiu a0, sp, 0x558
    addiu a1, sp, 0x4A0
    addiu a2, sp, 0x5B4
    lw v0, 0xC(v0)
    jal func_001E9E70
    sw v0, 0x5B4(sp)
    addiu a0, sp, 0x55C
    addiu a1, sp, 0x4A0
    jal func_001E9E30
    addiu a2, sp, 0x5B4
    lw s0, 0x55C(sp)
    addiu a0, sp, 0x430
    lw s5, 0x558(sp)
    addiu a1, sp, 0x574
    jal func_001EB1F0
    addiu a2, sp, 0x570
    addiu a0, sp, 0x420
    jal func_0016DE60
    daddu a1, s4, zero
    sw s0, 0x56C(sp)
    b L001DE3BC
    daddu s1, zero, zero
L001DE3B4:
    jal func_000FEA60
    addiu s1, s1, 0x1
L001DE3BC:
    lw v1, 0x56C(sp)
    dsll32 v0, s5, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L001DE3B4
    addiu a0, sp, 0x56C
    blez s1, L001DE4F0
    nop
    b L001DE4E4
    sw s0, 0x5AC(sp)
L001DE3E0:
    addiu a0, sp, 0x5A8
    jal func_001E9950
    addiu a1, s4, 0xF80
    lw v1, 0x5A8(sp)
    addiu v0, s4, 0xF84
    beql v1, v0, L001DE4DC
    addiu a0, sp, 0x5AC
    lw v0, 0x5AC(sp)
    addiu a0, sp, 0x2E0
    addiu a1, sp, 0x450
    addiu a2, v1, 0x30
    lw v0, 0x10(v0)
    sw v0, 0x464(sp)
    lw v0, 0x44(v1)
    jal func_000DB420
    sw v0, 0x460(sp)
    lui v1, 0x85
    lw v0, 0x5A8(sp)
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x2C0
    sw v1, 0x2EC(sp)
    addiu a1, sp, 0x450
    lw v0, 0x40(v0)
    sw v1, 0x2CC(sp)
    sw v0, 0x440(sp)
    jal func_001F9760
    sw v0, 0x2B0(sp)
    lw v1, 0x460(sp)
    addiu a0, sp, 0x450
    lw v0, 0x464(sp)
    addiu a1, sp, 0x420
    sw v1, 0x2D0(sp)
    jal func_001F94F0
    sw v0, 0x2D4(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x270
    jal func_001DE9F0
    addiu a1, sp, 0x2B0
    lwc1 $f0, 0x270(sp)
    addiu v0, sp, 0x240
    lw v1, 0x280(sp)
    addiu a0, v0, 0x10
    lui v0, 0x85
    addiu a1, sp, 0x290
    swc1 $f0, 0x230(sp)
    addiu v0, v0, -0x5D40
    sw v1, 0x240(sp)
    jal func_001F9760
    sw v0, 0x25C(sp)
    lw v1, 0x2A0(sp)
    addiu a0, sp, 0x594
    lw v0, 0x2A4(sp)
    addiu a1, sp, 0x430
    addiu a2, sp, 0x230
    sw v1, 0x260(sp)
    jal func_001EB170
    sw v0, 0x264(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x25C(sp)
    sw v0, 0x29C(sp)
    sw v0, 0x2CC(sp)
    addiu a0, sp, 0x5AC
L001DE4DC:
    jal func_000FEA60
    nop
L001DE4E4:
    lw v0, 0x5AC(sp)
    bnel v0, s5, L001DE3E0
    addiu a2, v0, 0x10
L001DE4F0:
    lui v0, 0x85
    addiu a0, sp, 0x3F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3FC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x400
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x40C(sp)
    lw v0, 0x43C(sp)
    addiu s5, sp, 0x434
    b L001DE794
    sw v0, 0x5A0(sp)
L001DE528:
    addiu v0, zero, 0x28
    beq a0, v0, L001DE544
    nop
    lwc1 $f0, 0x34(v1)
    c.le.s $f0, $f20
    bc1fl L001DE78C
    addiu a0, sp, 0x5A0
L001DE544:
    beql s2, zero, L001DE564
    lw v0, 0x5A0(sp)
    addiu a1, v1, 0x30
    jal func_001E7D50
    daddu a0, s4, zero
    beqz v0, L001DE788
    nop
    lw v0, 0x5A0(sp)
L001DE564:
    daddu a0, s4, zero
    lw t0, -0x4FC4(gp)
    addiu a1, sp, 0x3F0
    addiu a2, sp, 0x420
    jal func_00182E80
    addiu a3, v0, 0x30
    beql v0, zero, L001DE65C
    lw v0, 0x5A0(sp)
    lw a0, 0x410(sp)
    jal func_00201C00
    sw zero, 0x5B0(sp)
    jal func_0010BB70
    daddu a0, v0, zero
    lw a0, 0x500(sp)
    lui a2, 0x7C
    lui a3, 0x7A
    lw s0, 0x410(sp)
    daddu s1, v0, zero
    addiu a1, zero, 0xC
    addiu a2, a2, -0x2248
    addiu a3, a3, 0x7350
    jal __dynamic_cast
    daddu t0, zero, zero
    sw s0, 0x14(v0)
    lw v1, 0x500(sp)
    lw v0, 0x504(sp)
    sw v1, 0x4C0(sp)
    beqz v0, L001DE5E8
    sw v0, 0x4C4(sp)
    lw v1, 0x4C4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001DE5E8:
    lui a1, 0x7C
    daddu a3, s1, zero
    daddu a0, s4, zero
    addiu a1, a1, -0x2300
    addiu a2, zero, 0x1205
    jal func_0016E8B0
    addiu t0, sp, 0x4C0
    lw s1, 0x4C4(sp)
    beqz s1, L001DE650
    andi s0, v0, 0xFF
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DE650
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L001DE650
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L001DE650:
    beqz s0, L001DE788
    nop
    lw v0, 0x5A0(sp)
L001DE65C:
    addiu a0, sp, 0x220
    addiu a1, s3, 0x10
    lw v0, 0x40(v0)
    sw v0, 0x0(s3)
    lw v0, 0x5A0(sp)
    lw v0, 0x20(v0)
    sw v0, 0x8(s3)
    lw v0, 0x5A0(sp)
    jal func_000DB420
    addiu a2, v0, 0x30
    lui v0, 0x85
    addiu a1, s4, 0xF80
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x59C
    sw v0, 0x22C(sp)
    addiu a2, s3, 0x4
    lw v0, 0x5A0(sp)
    lw v0, 0x44(v0)
    jal func_001E9950
    sw v0, 0x4(s3)
    lw v1, 0x59C(sp)
    addiu a0, zero, 0x1
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sb a0, 0x48(v1)
    lw a1, 0x434(sp)
    sw v0, 0x40C(sp)
    sw v0, 0x3FC(sp)
    beqz a1, L001DE6DC
    sw v0, 0x42C(sp)
    jal MslRbTree_EraseSubtree
    addiu a0, sp, 0x430
L001DE6DC:
    lw s0, 0x504(sp)
    beql s0, zero, L001DE72C
    lw a1, 0x4A4(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DE728
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DE728
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001DE728:
    lw a1, 0x4A4(sp)
L001DE72C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz a1, L001DE744
    sw v0, 0x45C(sp)
    jal func_001EAB80
    addiu a0, sp, 0x4A0
L001DE744:
    lw v0, 0x520(sp)
    addiu v1, sp, 0x51C
    sw v1, 0x54C(sp)
    addiu a0, sp, 0x554
    addiu a1, sp, 0x518
    addiu a2, sp, 0x550
    sw v0, 0x550(sp)
    jal func_00109B10
    addiu a3, sp, 0x54C
    lw a1, 0x52C(sp)
    beql a1, zero, L001DE8E0
    addiu v0, zero, 0x1
    jal func_001EA830
    addiu a0, sp, 0x528
    addiu v0, zero, 0x1
    b L001DE8E0
    nop
L001DE788:
    addiu a0, sp, 0x5A0
L001DE78C:
    jal func_000FEA60
    nop
L001DE794:
    lw v1, 0x5A0(sp)
    dsll32 v0, s5, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L001DE528
    lw a0, 0x20(v1)
    lw a1, 0x434(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x40C(sp)
    sw v0, 0x3FC(sp)
    beqz a1, L001DE7CC
    sw v0, 0x42C(sp)
    jal MslRbTree_EraseSubtree
    addiu a0, sp, 0x430
L001DE7CC:
    jal func_001660F0
    addiu a0, sp, 0x5BC
L001DE7D4:
    lw v1, 0x5BC(sp)
L001DE7D8:
    dsll32 v0, s6, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L001DE350
    sw v1, 0x578(sp)
    lw s0, 0x504(sp)
    beql s0, zero, L001DE838
    lw a1, 0x4A4(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DE834
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001DE834
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001DE834:
    lw a1, 0x4A4(sp)
L001DE838:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz a1, L001DE850
    sw v0, 0x45C(sp)
    jal func_001EAB80
    addiu a0, sp, 0x4A0
L001DE850:
    lw v0, 0x520(sp)
    addiu v1, sp, 0x51C
    sw v1, 0x540(sp)
    addiu a0, sp, 0x548
    addiu a1, sp, 0x518
    addiu a2, sp, 0x544
    sw v0, 0x544(sp)
    jal func_00109B10
    addiu a3, sp, 0x540
    lw a1, 0x52C(sp)
    beql a1, zero, L001DE8E0
    daddu v0, zero, zero
    jal func_001EA830
    addiu a0, sp, 0x528
    daddu v0, zero, zero
    b L001DE8E0
    nop
L001DE894:
    beql a1, zero, L001DE8A8
    lw v0, 0x520(sp)
    jal func_001EAB80
    addiu a0, sp, 0x4A0
    lw v0, 0x520(sp)
L001DE8A8:
    addiu v1, sp, 0x51C
    sw v1, 0x534(sp)
    addiu a0, sp, 0x53C
    addiu a1, sp, 0x518
    addiu a2, sp, 0x538
    sw v0, 0x538(sp)
    jal func_00109B10
    addiu a3, sp, 0x534
    lw a1, 0x52C(sp)
    beql a1, zero, L001DE8E0
    daddu v0, zero, zero
    jal func_001EA830
    addiu a0, sp, 0x528
    daddu v0, zero, zero
L001DE8E0:
    ld ra, 0x80(sp)
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x5D0
}
#pragma schedule on

