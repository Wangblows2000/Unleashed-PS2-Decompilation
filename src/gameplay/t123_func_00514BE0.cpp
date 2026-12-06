/* ASM FALLBACK: non-MW code (hand-scheduled nops, $at macros); C not attempted */
#include "common.h"
extern "C" void CTextureSwap_Construct(void);
extern "C" void func_00509500(void);
extern "C" void func_005096A0(void);
extern "C" void func_00525660(void);
extern "C" void func_005256E0(void);
extern "C" void func_00525710(void);
extern "C" void func_00525760(void);
extern "C" void func_00525A30(void);
extern "C" void func_00525EC0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_00514BE0(void) {
    addiu sp, sp, -0xB0
    mtc1 zero, f0
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    c.eq.s f0, f17
    bc1t @L00514E5C
    sq s0, 0x0(sp)
    beql a1, zero, @L00514E60
    ld ra, 0x20(sp)
    addiu a0, sp, 0x80
    beqz a0, @L00514C2C
    addiu v1, zero, 0x30
@L00514C10:
    sb zero, 0x0(a0)
    addiu v1, v1, -0x1
    addiu a0, a0, 0x1
    nop
    nop
    bnez v1, @L00514C10
    nop
@L00514C2C:
    lui v1, 0x4000
    addiu a0, zero, -0x100
    mtc1 v1, f0
    nop
    div.s f1, f14, f0
    lui v1, 0x437F
    div.s f0, f15, f0
    mul.s f2, f0, f16
    mtc1 v1, f0
    nop
    mul.s f0, f0, f17
    cvt.w.s f0, f0
    mul.s f3, f1, f16
    sub.s f1, f12, f3
    mfc1 v1, f0
    add.s f0, f12, f3
    swc1 f1, 0x80(sp)
    swc1 f1, 0x98(sp)
    sub.s f1, f13, f2
    swc1 f0, 0x8C(sp)
    swc1 f0, 0xA4(sp)
    add.s f0, f13, f2
    swc1 f1, 0x84(sp)
    swc1 f1, 0x90(sp)
    swc1 f0, 0x9C(sp)
    bgez v1, @L00514CA0
    swc1 f0, 0xA8(sp)
    b @L00514CB0
    daddu v1, zero, zero
@L00514CA0:
    slti at, v1, 0x100
    bnel at, zero, @L00514CB4
    addu a3, a0, v1
    addiu v1, zero, 0xFF
@L00514CB0:
    addu a3, a0, v1
@L00514CB4:
    bgez a1, @L00514E5C
    nop
    addiu v0, zero, -0x1
    lui a2, 0x77
    subu s0, v0, a1
    addiu a2, a2, -0x74B0
    addiu a1, sp, 0x30
    addiu a0, zero, 0xA
@L00514CD4:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, @L00514CD4
    addiu a1, a1, 0x8
    lwc1 f1, 0x84(sp)
    lw v0, -0x4368(gp)
    lwc1 f0, 0x8C(sp)
    sw a3, 0x38(sp)
    lwc1 f2, 0x80(sp)
    sw a3, 0x4C(sp)
    swc1 f1, 0x34(sp)
    sw a3, 0x60(sp)
    swc1 f0, 0x44(sp)
    sw a3, 0x74(sp)
    lwc1 f1, 0x98(sp)
    lwc1 f0, 0x9C(sp)
    swc1 f2, 0x30(sp)
    swc1 f1, 0x58(sp)
    swc1 f0, 0x5C(sp)
    lwc1 f2, 0x90(sp)
    lwc1 f1, 0xA4(sp)
    lwc1 f0, 0xA8(sp)
    swc1 f2, 0x48(sp)
    swc1 f1, 0x6C(sp)
    bnez v0, @L00514D94
    swc1 f0, 0x70(sp)
    lb v0, -0x5310(gp)
    bnez v0, @L00514D88
    nop
    lui a0, 0x87
    jal CTextureSwap_Construct
    addiu a0, a0, 0x7240
    lui a0, 0x87
    lui a1, 0x51
    lui a2, 0x8A
    addiu a0, a0, 0x7240
    addiu a1, a1, -0x6E40
    jal func_00539F80
    addiu a2, a2, -0x3F80
    addiu v0, zero, 0x1
    sb v0, -0x5310(gp)
@L00514D88:
    lui v0, 0x87
    addiu v0, v0, 0x7240
    sw v0, -0x4368(gp)
@L00514D94:
    lw a0, -0x4368(gp)
    jal func_005096A0
    addiu a1, gp, -0x4364
    daddu s1, v0, zero
    lw v0, -0x4368(gp)
    bnel v0, zero, @L00514DFC
    lw a0, -0x4368(gp)
    lb v0, -0x5310(gp)
    bnez v0, @L00514DEC
    nop
    lui a0, 0x87
    jal CTextureSwap_Construct
    addiu a0, a0, 0x7240
    lui a0, 0x87
    lui a1, 0x51
    lui a2, 0x8A
    addiu a0, a0, 0x7240
    addiu a1, a1, -0x6E40
    jal func_00539F80
    addiu a2, a2, -0x3F80
    addiu v0, zero, 0x1
    sb v0, -0x5310(gp)
@L00514DEC:
    lui v0, 0x87
    addiu v0, v0, 0x7240
    sw v0, -0x4368(gp)
    lw a0, -0x4368(gp)
@L00514DFC:
    addiu a1, gp, -0x4364
    jal func_00509500
    daddu a2, s0, zero
    jal func_00525660
    addiu a0, zero, 0x1
    daddu a0, s1, zero
    jal func_005256E0
    daddu a1, s0, zero
    daddu a0, zero, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_00525710
    daddu a3, zero, zero
    addiu a0, zero, 0x2
    jal func_00525760
    addiu a1, zero, 0x1
    lui v0, 0xBF80
    addiu a0, zero, 0x1
    mtc1 v0, f12
    addiu a1, sp, 0x30
    jal func_00525A30
    addiu a2, zero, 0x4
    jal func_00525EC0
    nop
@L00514E5C:
    ld ra, 0x20(sp)
@L00514E60:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
