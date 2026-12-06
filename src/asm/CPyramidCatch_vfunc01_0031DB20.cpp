/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_0010BB70(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void Message_MsgGetPosition_MakeSharedPtr(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FE690(void);
extern "C" void Bitset128_ConstructWithBit(void);
extern "C" void func_001FEE70(void);
extern "C" void func_001FF1D0(void);
extern "C" void func_00201C00(void);
extern "C" void func_002021B0(void);
extern "C" void func_002021F0(void);
extern "C" void func_00202200(void);
extern "C" void Message_MsgCanCatching_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void CPyramidCatch_vfunc01(void) {
    addiu sp, sp, -0x150
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    daddu s6, a3, zero
    sq s4, 0x50(sp)
    daddu s5, a1, zero
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw a0, 0x114(a0)
    jal func_00202200
    daddu a1, a2, zero
    lw a0, 0x114(s2)
    jal func_002021F0
    daddu a1, s5, zero
    jal func_00109CA0
    addiu a0, sp, 0x128
    sw zero, 0x158(s2)
    sw zero, 0x14C(s2)
    sw zero, 0x150(s2)
    sw zero, 0x154(s2)
    sw zero, 0x144(s2)
    lw a0, 0x114(s2)
    jal func_002021B0
    addiu a1, sp, 0x128
    lw v0, 0x128(sp)
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    bnel v0, zero, L0031E004
    sw zero, 0x158(s2)
    lui v0, 0x85
    lw s3, 0x130(sp)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xF0
    sw v0, 0xFC(sp)
    jal func_001F94C0
    daddu s0, zero, zero
    lui v0, 0x42C8
    mtc1 v0, $f20
    b L0031DF8C
    addiu fp, sp, 0x12C
L0031DBDC:
    jal func_001FE690
    addiu a0, sp, 0xD0
    daddu s1, v0, zero
    addiu a0, sp, 0xC0
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x2C
    daddu a0, s1, zero
    jal func_001FEE70
    daddu a1, v0, zero
    daddu s1, v0, zero
    dsll32 v0, s3, 0
    dsra32 v0, v0, 0
    lw a0, 0x8(v0)
    lw t9, 0x0(a0)
    lw t9, 0x18(t9)
    jalr ra, t9
    nop
    daddu a0, s1, zero
    jal func_001FF1D0
    daddu a1, v0, zero
    bnel v0, zero, L0031DF84
    dsll32 v0, s3, 0
    dsll32 v0, s3, 0
    dsra32 v0, v0, 0
    jal func_00201C00
    lw a0, 0x8(v0)
    daddu s1, v0, zero
    beqz s1, L0031DF80
    nop
    lw v0, 0x15C(s2)
    bnel s1, v0, L0031DC74
    addiu a0, sp, 0x120
    lwc1 $f1, 0x160(s2)
    lwc1 $f0, -0x7C9C(gp)
    c.lt.s $f1, $f0
    bc1t L0031DF80
    nop
    addiu a0, sp, 0x120
L0031DC74:
    jal Message_MsgCanCatching_MakeSharedPtr
    nop
    lw v1, 0x120(sp)
    lw v0, 0x124(sp)
    sw v1, 0x118(sp)
    beqz v0, L0031DCA0
    sw v0, 0x11C(sp)
    lw v1, 0x11C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0031DCA0:
    jal func_0010BB70
    daddu a0, s1, zero
    lui a1, 0x7D
    daddu a0, s6, zero
    addiu a1, a1, 0x3730
    addiu a2, zero, 0xAD
    daddu a3, v0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x118
    lw s4, 0x11C(sp)
    beqz s4, L0031DD10
    andi s7, v0, 0xFF
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0031DD10
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0031DD10
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L0031DD10:
    bnel s7, zero, L0031DD6C
    addiu a0, sp, 0x110
    lw s1, 0x124(sp)
    beqz s1, L0031DF80
    nop
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0031DF80
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0031DF80
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
    b L0031DF80
    nop
L0031DD6C:
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0xF0
    lw v1, 0x110(sp)
    lw v0, 0x114(sp)
    sw v1, 0x108(sp)
    beqz v0, L0031DD98
    sw v0, 0x10C(sp)
    lw v1, 0x10C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0031DD98:
    jal func_0010BB70
    daddu a0, s1, zero
    lui a1, 0x7D
    daddu a0, s6, zero
    addiu a1, a1, 0x3730
    addiu a2, zero, 0xB4
    daddu a3, v0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x108
    lw s4, 0x10C(sp)
    andi v0, v0, 0xFF
    xor s7, v0, zero
    beqz s4, L0031DE10
    sltiu s7, s7, 0x1
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0031DE10
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0031DE10
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L0031DE10:
    lw s4, 0x114(sp)
    beqz s4, L0031DE5C
    nop
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0031DE5C
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0031DE5C
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L0031DE5C:
    beql s7, zero, L0031DEB8
    addiu a0, sp, 0xE0
    lw s1, 0x124(sp)
    beqz s1, L0031DF80
    nop
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0031DF80
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0031DF80
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
    b L0031DF80
    nop
L0031DEB8:
    addiu a1, sp, 0xF0
    jal func_000ED2F0
    daddu a2, s5, zero
    addiu a0, sp, 0xE0
    jal func_001F93A0
    sw zero, 0xE4(sp)
    c.lt.s $f0, $f20
    bc1fl L0031DF30
    lw s1, 0x124(sp)
    swc1 $f0, 0x158(s2)
    addiu s0, s0, 0x1
    lw v1, 0x120(sp)
    mov.s $f20, $f0
    lw v0, -0x4EAC(gp)
    daddu a0, s1, zero
    lw v1, 0x10(v1)
    sw v1, 0x420(v0)
    beqz s1, L0031DF08
    sw s1, 0x150(s2)
    addiu a0, s1, -0x20
L0031DF08:
    sw a0, 0x14C(s2)
    addiu a1, s2, 0x130
    addiu a0, sp, 0xB0
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw s1, 0x15C(s2)
    lw s1, 0x124(sp)
L0031DF30:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz s1, L0031DF80
    sw v0, 0xEC(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0031DF80
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0031DF80
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L0031DF80:
    dsll32 v0, s3, 0
L0031DF84:
    dsra32 v0, v0, 0
    lw s3, 0x4(v0)
L0031DF8C:
    dsll32 v0, s3, 0
    dsra32 v0, v0, 0
    bne v0, fp, L0031DBDC
    nop
    blezl s0, L0031DFF8
    lui v0, 0x85
    lw v0, 0x150(s2)
    sw v0, 0x15C(s2)
    jal func_0010BB70
    lw a0, 0x150(s2)
    sw v0, 0x154(s2)
    lui t0, 0x85
    sw v0, 0x118(s2)
    addiu t0, t0, -0x5D40
    lwc1 $f20, 0x158(s2)
    lw v0, 0x130(sp)
    addiu v1, sp, 0x12C
    addiu a0, sp, 0x148
    addiu a1, sp, 0x128
    addiu a2, sp, 0x144
    addiu a3, sp, 0x140
    sw t0, 0xFC(sp)
    sw v1, 0x140(sp)
    jal func_00109B10
    sw v0, 0x144(sp)
    b L0031E02C
    mov.s $f0, $f20
L0031DFF8:
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    sw zero, 0x158(s2)
L0031E004:
    addiu v0, sp, 0x12C
    sw v0, 0x134(sp)
    addiu a0, sp, 0x13C
    lw v0, 0x130(sp)
    addiu a1, sp, 0x128
    addiu a2, sp, 0x138
    addiu a3, sp, 0x134
    jal func_00109B10
    sw v0, 0x138(sp)
    mtc1 zero, $f0
L0031E02C:
    ld ra, 0xA0(sp)
    lwc1 $f20, 0x0(sp)
    lq fp, 0x90(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on
/* CPyramidCatch_vfunc01 was func_0031DB20 (address 0x0031DB20); evidence: analysis/naming/names.csv */
