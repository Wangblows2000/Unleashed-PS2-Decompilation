/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void Message_MsgGetDamageInfo_MakeSharedPtr(void);
extern "C" void func_00278870(void);
extern "C" void func_00278A50(void);
extern "C" void CVector_Construct49(void);
extern "C" void func_0037E400(void);
extern "C" void func_00380E10(void);
extern "C" void func_00406070(void);
#pragma schedule off
extern "C" asm void func_0037F410(void) {
    addiu sp, sp, -0xE0
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw v0, 0xA38(a0)
    bnez v0, L0037F45C
    daddu s1, a1, zero
    lw v0, 0xA28(s2)
    beql v0, zero, L0037F7B8
    daddu v0, zero, zero
    lw v0, 0xA20(s2)
    beqz v0, L0037F45C
    nop
    lw v0, 0xA3C(s2)
    bnel v0, zero, L0037F468
    lw v0, 0xA24(s2)
L0037F45C:
    daddu v0, zero, zero
    b L0037F7B8
    nop
L0037F468:
    bnel v0, zero, L0037F7B8
    daddu v0, zero, zero
    jal func_00278A50
    nop
    bnel v0, zero, L0037F48C
    addiu a0, sp, 0x80
    daddu v0, zero, zero
    b L0037F7B8
    nop
L0037F48C:
    jal CVector_Construct49
    nop
    addiu a0, sp, 0xC8
    jal Message_MsgGetDamageInfo_MakeSharedPtr
    addiu a1, sp, 0x80
    lw v1, 0xC8(sp)
    lw v0, 0xCC(sp)
    sw v1, 0xC0(sp)
    beqz v0, L0037F4C4
    sw v0, 0xC4(sp)
    lw v1, 0xC4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0037F4C4:
    lw a3, 0x0(s1)
    lui a1, 0x7F
    addiu a0, s2, 0x20
    addiu a1, a1, -0x3110
    addiu a2, zero, 0x4A1
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xC0
    lw s0, 0xC4(sp)
    beql s0, zero, L0037F530
    lw s0, 0xCC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0037F52C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0037F52C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0037F52C:
    lw s0, 0xCC(sp)
L0037F530:
    beql s0, zero, L0037F57C
    lw a1, 0x8C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0037F578
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0037F578
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0037F578:
    lw a1, 0x8C(sp)
L0037F57C:
    jal func_00406070
    addiu a0, s2, 0xBB4
    beql v0, zero, L0037F5A0
    lw v0, 0x80(sp)
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    b L0037F7B8
    sw v1, 0xAC(sp)
L0037F5A0:
    addiu a0, sp, 0x50
    addiu a1, s2, 0xDB0
    addiu a2, sp, 0xA0
    sw v0, 0xD90(s2)
    lw v0, 0x84(sp)
    sw v0, 0xD94(s2)
    lw v0, 0x88(sp)
    sw v0, 0xD98(s2)
    lw v0, 0x8C(sp)
    sw v0, 0xD9C(s2)
    lb v0, 0x90(sp)
    sb v0, 0xDA0(s2)
    lbu v0, 0x91(sp)
    sb v0, 0xDA1(s2)
    lbu v0, 0x92(sp)
    sb v0, 0xDA2(s2)
    lbu v0, 0x93(sp)
    sb v0, 0xDA3(s2)
    lbu v0, 0x94(sp)
    sb v0, 0xDA4(s2)
    lbu v0, 0x95(sp)
    sb v0, 0xDA5(s2)
    lb v0, 0x96(sp)
    sb v0, 0xDA6(s2)
    lbu v0, 0x97(sp)
    sb v0, 0xDA7(s2)
    lwc1 $f1, 0x98(sp)
    lwc1 $f0, 0x9C(sp)
    swc1 $f1, 0xDA8(s2)
    jal func_000DB420
    swc1 $f0, 0xDAC(s2)
    lwc1 $f0, 0x88(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x70
    sw v0, 0x5C(sp)
    addiu a1, s2, 0xAB0
    cvt.s.w $f20, $f0
    jal func_000DB420
    addiu a2, s1, 0x20
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xAC0
    sw v0, 0x7C(sp)
    jal func_000DB420
    addiu a2, s1, 0x30
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    lw v0, 0xA24(s2)
    beql v0, zero, L0037F68C
    mov.s $f12, $f20
    lwc1 $f0, 0x14(s1)
    daddu a0, s2, zero
    jal func_00278870
    cvt.s.w $f12, $f0
    b L0037F6A8
    addiu v0, zero, 0x1
L0037F68C:
    jal func_00278870
    daddu a0, s2, zero
    lui a1, 0x7F
    daddu a0, s2, zero
    jal func_0037E400
    addiu a1, a1, -0x31A8
    addiu v0, zero, 0x1
L0037F6A8:
    daddu a0, s2, zero
    sw v0, 0xD8(sp)
    jal func_00278A50
    sw v0, 0xD4(sp)
    sb v0, 0xDF(sp)
    addiu a0, sp, 0xB8
    addiu a1, sp, 0xD8
    addiu a2, sp, 0xDF
    jal func_00380E10
    addiu a3, sp, 0xD4
    lw v1, 0xB8(sp)
    lw v0, 0xBC(sp)
    sw v1, 0xB0(sp)
    beqz v0, L0037F6F4
    sw v0, 0xB4(sp)
    lw v1, 0xB4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0037F6F4:
    lw a3, 0x0(s1)
    lui a1, 0x7F
    addiu a0, s2, 0x20
    addiu a1, a1, -0x3110
    addiu a2, zero, 0x4C5
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xB0
    lw s0, 0xB4(sp)
    beql s0, zero, L0037F760
    lw s0, 0xBC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0037F75C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0037F75C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0037F75C:
    lw s0, 0xBC(sp)
L0037F760:
    beqz s0, L0037F7A8
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0037F7A8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0037F7A8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0037F7A8:
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0xAC(sp)
L0037F7B8:
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

