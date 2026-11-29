/* ASM FALLBACK: 6 C attempts; f20/f21 register swap not reproduced */
#include "common.h"
extern "C" void func_000ED300(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA410(void);
extern "C" void func_001FA490(void);
extern "C" void func_00274C50(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_00539F80(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_002746B0(void) {
    addiu sp, sp, -0x110
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a3, zero
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 f21, 0x4(sp)
    daddu s0, a2, zero
    addiu a0, zero, 0x4
    addiu a1, zero, 0x2
    jal func_00274C50
    swc1 f20, 0x0(sp)
    daddu s4, v0, zero
    beql s4, zero, L00274934
    ld ra, 0x60(sp)
    addiu a0, sp, 0xD0
    jal func_001FA410
    daddu a1, s0, zero
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00274760
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L00274750
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x1230
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00274750:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L00274760:
    daddu a1, s4, zero
    addiu a2, sp, 0xD0
    daddu a3, s1, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    lwc1 f0, 0x144(s3)
    lui v0, 0xC000
    mtc1 v0, f1
    nop
    div.s f0, f0, f1
    cvt.w.s f0, f0
    mfc1 s3, f0
    nop
    slt at, s2, s3
    beqz at, L002747A4
    nop
    daddu s3, s2, zero
L002747A4:
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x8C(sp)
    lui a1, 0x7C
    addiu a0, sp, 0x90
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    b L00274918
    addiu s2, zero, 0x1
L002747D0:
    jal func_00680488
    nop
    mtc1 v0, f0
    lui a0, 0x3000
    cvt.s.w f1, f0
    lui v1, 0x3F00
    lui v0, 0x3E80
    mtc1 a0, f0
    nop
    mul.s f1, f0, f1
    mtc1 v1, f0
    nop
    mul.s f1, f0, f1
    mtc1 v0, f0
    jal func_00680488
    sub.s f20, f1, f0
    mtc1 v0, f0
    nop
    cvt.s.w f1, f0
    lui v0, 0x3000
    mtc1 v0, f0
    nop
    mul.s f2, f0, f1
    lwc1 f1, -0x7CC4(gp)
    lwc1 f0, -0x7CBC(gp)
    mul.s f1, f1, f2
    jal func_00680488
    sub.s f21, f1, f0
    mtc1 v0, f0
    lui a3, 0x3000
    cvt.s.w f1, f0
    lui v1, 0x3F00
    lui v0, 0x3E80
    addiu a0, sp, 0x70
    daddu a1, s0, zero
    addiu a2, sp, 0x80
    mtc1 a3, f0
    nop
    mul.s f1, f0, f1
    mtc1 v1, f0
    nop
    mul.s f1, f0, f1
    mtc1 v0, f0
    nop
    sub.s f0, f1, f0
    swc1 f0, 0x80(sp)
    swc1 f21, 0x84(sp)
    jal func_000ED300
    swc1 f20, 0x88(sp)
    addiu a0, sp, 0x90
    jal func_001F9D70
    addiu a1, sp, 0x70
    lw v0, -0x4D3C(gp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    bnez v0, L002748FC
    sw v1, 0x7C(sp)
    lb v0, -0x5284(gp)
    bnez v0, L002748F0
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x1230
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L002748F0:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L002748FC:
    lw a0, -0x4D3C(gp)
    daddu a1, s4, zero
    addiu a2, sp, 0x90
    daddu a3, s1, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    addiu s2, s2, 0x1
L00274918:
    slt v1, s2, s3
    bnez v1, L002747D0
    nop
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x8C(sp)
    ld ra, 0x60(sp)
L00274934:
    lwc1 f21, 0x4(sp)
    lq s4, 0x50(sp)
    lwc1 f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x110
}
