/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000FEE10(void);
extern "C" void func_000FF050(void);
extern "C" void func_000FF060(void);
extern "C" void func_001020D0(void);
extern "C" void func_001025C0(void);
extern "C" void func_00108500(void);
extern "C" void func_0067B090(void);
extern "C" void func_0067B358(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_00102DC0(void) {
    addiu sp, sp, -0x300
    sd ra, 0xB0(sp)
    sq fp, 0xA0(sp)
    sq s7, 0x90(sp)
    daddu fp, a3, zero
    sq s6, 0x80(sp)
    sq s5, 0x70(sp)
    sq s4, 0x60(sp)
    sq s3, 0x50(sp)
    daddu s4, a0, zero
    sq s2, 0x40(sp)
    daddu s3, a1, zero
    sq s1, 0x30(sp)
    daddu s2, a2, zero
    sq s0, 0x20(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    sw zero, 0xC(a0)
    lw v0, 0x278(a1)
    sw v0, 0x4(a0)
    lw v0, 0x27C(a1)
    jal func_00680488
    sw v0, 0x8(a0)
    andi a0, v0, 0x7FFF
    lw v1, 0x168(s3)
    lw v0, 0x16C(s3)
    subu v0, v0, v1
    mult v0, v0, a0
    srl v0, v0, 15
    addu v1, v1, v0
    sll v0, v1, 1
    sw v1, 0x128(s4)
    addu v0, v0, v1
    jal func_00108500
    sll a0, v0, 6
    sw v0, 0x12C(s4)
    addiu v0, zero, 0x1
    sw v0, 0x11C(s4)
    lw v1, 0x4(s4)
    addiu v0, zero, 0x2
    beql v1, v0, L00102E7C
    lw v0, 0x338(s3)
    b L00102E84
    addiu s5, zero, 0x1
L00102E7C:
    sw v0, 0x11C(s4)
    addiu s5, zero, 0x1
L00102E84:
    daddu s6, zero, zero
    b L0010363C
    daddu s1, zero, zero
L00102E90:
    jal func_000FF060
    daddu s7, zero, zero
    lw v1, 0x164(s3)
    addiu v0, zero, 0x1
    beql v1, v0, L00102ED0
    daddu a0, s4, zero
    beql v1, zero, L00102EB8
    daddu a0, s4, zero
    b L00102EE4
    sll v1, s1, 1
L00102EB8:
    daddu a1, s3, zero
    daddu a2, s2, zero
    jal func_001025C0
    daddu a3, fp, zero
    b L00102EE0
    nop
L00102ED0:
    daddu a1, s3, zero
    jal func_001020D0
    daddu a2, s2, zero
    daddu s7, v0, zero
L00102EE0:
    sll v1, s1, 1
L00102EE4:
    lw v0, 0x12C(s4)
    addu v1, v1, s1
    sll s0, v1, 6
    jal func_000FEE10
    addu a0, v0, s0
    jal func_000FF050
    nop
    beqz s5, L00102F10
    nop
    daddu s6, s7, zero
    daddu s5, zero, zero
L00102F10:
    jal func_00680488
    nop
    jal func_00680488
    nop
    lwc1 $f3, 0x1B0(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x1B4(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00102F48
    sub.s $f2, $f0, $f3
    mtc1 a0, $f0
    b L00102F64
    cvt.s.w $f0, $f0
L00102F48:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00102F64:
    mul.s $f1, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    madd.s $f0, $f2, $f1
    jal func_00680488
    swc1 $f0, 0x70(v0)
    lwc1 $f2, 0x1BC(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x1B8(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00102FB0
    sub.s $f2, $f2, $f0
    mtc1 a0, $f0
    b L00102FCC
    cvt.s.w $f0, $f0
L00102FB0:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00102FCC:
    mul.s $f0, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mul.s $f0, $f2, $f0
    jal func_00680488
    swc1 $f0, 0x80(v0)
    lwc1 $f3, 0x1C0(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x1C4(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L0010300C
    sub.s $f2, $f0, $f3
    mtc1 a0, $f0
    b L00103028
    cvt.s.w $f0, $f0
L0010300C:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00103028:
    mul.s $f1, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    madd.s $f0, $f2, $f1
    jal func_00680488
    swc1 $f0, 0x74(v0)
    lwc1 $f2, 0x1CC(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x1C8(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00103074
    sub.s $f2, $f2, $f0
    mtc1 a0, $f0
    b L00103090
    cvt.s.w $f0, $f0
L00103074:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00103090:
    mul.s $f0, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mul.s $f0, $f2, $f0
    jal func_00680488
    swc1 $f0, 0x84(v0)
    lwc1 $f3, 0x1D0(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x1D4(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L001030D0
    sub.s $f2, $f0, $f3
    mtc1 a0, $f0
    b L001030EC
    cvt.s.w $f0, $f0
L001030D0:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L001030EC:
    mul.s $f1, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    madd.s $f0, $f2, $f1
    jal func_00680488
    swc1 $f0, 0x78(v0)
    lwc1 $f2, 0x1DC(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x1D8(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00103138
    sub.s $f2, $f2, $f0
    mtc1 a0, $f0
    b L00103154
    cvt.s.w $f0, $f0
L00103138:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00103154:
    mul.s $f0, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mul.s $f0, $f2, $f0
    jal func_00680488
    swc1 $f0, 0x88(v0)
    lwc1 $f3, 0x1E0(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x1E4(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00103194
    sub.s $f2, $f0, $f3
    mtc1 a0, $f0
    b L001031B0
    cvt.s.w $f0, $f0
L00103194:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L001031B0:
    mul.s $f1, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    madd.s $f0, $f2, $f1
    jal func_00680488
    swc1 $f0, 0x7C(v0)
    lwc1 $f2, 0x1EC(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x1E8(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L001031FC
    sub.s $f2, $f2, $f0
    mtc1 a0, $f0
    b L00103218
    cvt.s.w $f0, $f0
L001031FC:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00103218:
    mul.s $f0, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mul.s $f0, $f2, $f0
    jal func_00680488
    swc1 $f0, 0x8C(v0)
    lwc1 $f3, 0x1F0(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x1F4(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00103258
    sub.s $f2, $f0, $f3
    mtc1 a0, $f0
    b L00103274
    cvt.s.w $f0, $f0
L00103258:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00103274:
    mul.s $f1, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    madd.s $f0, $f2, $f1
    swc1 $f0, 0x40(v0)
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    lwc1 $f0, 0x40(v0)
    jal func_00680488
    swc1 $f0, 0x44(v0)
    lwc1 $f2, 0x1FC(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x1F8(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L001032D0
    sub.s $f2, $f2, $f0
    mtc1 a0, $f0
    b L001032EC
    cvt.s.w $f0, $f0
L001032D0:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L001032EC:
    mul.s $f0, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x50(v0)
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    lwc1 $f0, 0x50(v0)
    jal func_00680488
    swc1 $f0, 0x54(v0)
    lwc1 $f3, 0x200(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x204(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L0010333C
    sub.s $f2, $f0, $f3
    mtc1 a0, $f0
    b L00103358
    cvt.s.w $f0, $f0
L0010333C:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00103358:
    mul.s $f1, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    madd.s $f0, $f2, $f1
    jal func_00680488
    swc1 $f0, 0x48(v0)
    lwc1 $f2, 0x20C(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x208(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L001033A4
    sub.s $f2, $f2, $f0
    mtc1 a0, $f0
    b L001033C0
    cvt.s.w $f0, $f0
L001033A4:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L001033C0:
    mul.s $f0, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mul.s $f0, $f2, $f0
    jal func_00680488
    swc1 $f0, 0x58(v0)
    lwc1 $f1, 0x210(s3)
    andi a1, v0, 0x7FFF
    lwc1 $f0, 0x214(s3)
    lui v0, 0x4780
    mtc1 v0, $f3
    cvt.s.w $f1, $f1
    lui v0, 0x43B4
    cvt.s.w $f0, $f0
    mtc1 v0, $f2
    nop
    mul.s $f1, $f3, $f1
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mul.s $f0, $f3, $f0
    div.s $f1, $f1, $f2
    div.s $f0, $f0, $f2
    cvt.w.s $f1, $f1
    cvt.w.s $f0, $f0
    mfc1 a0, $f1
    mfc1 v1, $f0
    nop
    subu v1, v1, a0
    sra v1, v1, 4
    mult v1, v1, a1
    srl v1, v1, 11
    addu v1, a0, v1
    jal func_00680488
    sw v1, 0x60(v0)
    lwc1 $f3, 0x220(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x224(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00103470
    sub.s $f2, $f0, $f3
    mtc1 a0, $f0
    b L0010348C
    cvt.s.w $f0, $f0
L00103470:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L0010348C:
    mul.s $f1, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    madd.s $f0, $f2, $f1
    jal func_00680488
    swc1 $f0, 0x90(v0)
    lwc1 $f2, 0x22C(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x228(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L001034D8
    sub.s $f2, $f2, $f0
    mtc1 a0, $f0
    b L001034F4
    cvt.s.w $f0, $f0
L001034D8:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L001034F4:
    mul.s $f0, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mul.s $f0, $f2, $f0
    jal func_00680488
    swc1 $f0, 0xA0(v0)
    lwc1 $f3, 0x230(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x234(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00103534
    sub.s $f2, $f0, $f3
    mtc1 a0, $f0
    b L00103550
    cvt.s.w $f0, $f0
L00103534:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00103550:
    mul.s $f1, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    madd.s $f0, $f2, $f1
    jal func_00680488
    swc1 $f0, 0x94(v0)
    lwc1 $f2, 0x23C(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x238(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L0010359C
    sub.s $f2, $f2, $f0
    mtc1 a0, $f0
    b L001035B8
    cvt.s.w $f0, $f0
L0010359C:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L001035B8:
    mul.s $f0, $f1, $f0
    lw v0, 0x12C(s4)
    addu v0, v0, s0
    mul.s $f0, $f2, $f0
    jal func_00680488
    swc1 $f0, 0xA4(v0)
    lw a0, 0x244(s3)
    andi a1, v0, 0x7FFF
    lw v1, 0x240(s3)
    lw v0, 0x12C(s4)
    subu v1, a0, v1
    mult v1, v1, a1
    addu v0, v0, s0
    srl v1, v1, 15
    jal func_00680488
    sw v1, 0xB0(v0)
    andi a0, v0, 0x7FFF
    lw v1, 0x24C(s3)
    lw v0, 0x248(s3)
    subu v0, v1, v0
    mult v0, v0, a0
    jal func_00680488
    srl s7, v0, 15
    lw v1, 0x11C(s4)
    andi v0, v0, 0x7FFF
    addu a0, s7, v0
    addiu s1, s1, 0x1
    lw v0, 0x12C(s4)
    divu a0, v1
    addu v0, v0, s0
    nop
    mfhi v1
    sw v1, 0x64(v0)
L0010363C:
    lw v0, 0x128(s4)
    slt v0, s1, v0
    bnez v0, L00102E90
    nop
    jal func_00680488
    nop
    andi a0, v0, 0x7FFF
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00103674
    lwc1 $f4, 0x358(s3)
    mtc1 a0, $f0
    b L00103690
    cvt.s.w $f0, $f0
L00103674:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00103690:
    mul.s $f3, $f1, $f0
    lwc1 $f2, 0x354(s3)
    mtc1 zero, $f1
    lwc1 $f0, -0x7544(gp)
    adda.s $f1, $f2
    madd.s $f1, $f4, $f3
    mul.s $f23, $f0, $f1
    lwc1 $f1, 0x364(s3)
    lwc1 $f0, -0x7EE4(gp)
    cvt.s.w $f1, $f1
    jal func_00680488
    mul.s $f20, $f0, $f1
    andi a0, v0, 0x7FFF
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L001036E0
    lwc1 $f5, -0x7548(gp)
    mtc1 a0, $f0
    b L001036FC
    cvt.s.w $f0, $f0
L001036E0:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L001036FC:
    mul.s $f0, $f1, $f0
    lui v1, 0x3F80
    lui a0, 0x4000
    lui v0, 0x3F00
    mul.s $f4, $f20, $f0
    mtc1 v1, $f2
    mtc1 zero, $f1
    mtc1 a0, $f3
    nop
    adda.s $f1, $f2
    madd.s $f1, $f3, $f4
    sub.s $f4, $f1, $f20
    add.s $f1, $f2, $f5
    lwc1 $f3, 0x360(s3)
    mul.s $f1, $f5, $f1
    mtc1 v0, $f0
    nop
    mul.s $f2, $f0, $f1
    mul.s $f3, $f3, $f4
    div.s $f22, $f3, $f2
    lwc1 $f1, 0x36C(s3)
    lwc1 $f0, -0x7EE4(gp)
    nop
    cvt.s.w $f1, $f1
    jal func_00680488
    mul.s $f20, $f0, $f1
    andi a0, v0, 0x7FFF
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00103784
    lwc1 $f5, -0x7548(gp)
    mtc1 a0, $f0
    b L001037A0
    cvt.s.w $f0, $f0
L00103784:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L001037A0:
    mul.s $f0, $f1, $f0
    lui v1, 0x3F80
    lui a0, 0x4000
    lui v0, 0x3F00
    mul.s $f4, $f20, $f0
    mtc1 v1, $f2
    mtc1 zero, $f1
    mtc1 a0, $f3
    nop
    adda.s $f1, $f2
    madd.s $f1, $f3, $f4
    sub.s $f4, $f1, $f20
    add.s $f1, $f2, $f5
    lwc1 $f3, 0x368(s3)
    mul.s $f1, $f5, $f1
    mtc1 v0, $f0
    nop
    mul.s $f2, $f0, $f1
    mul.s $f3, $f3, $f4
    div.s $f21, $f3, $f2
    lwc1 $f1, 0x26C(s3)
    lwc1 $f0, -0x7EE4(gp)
    nop
    cvt.s.w $f1, $f1
    jal func_00680488
    mul.s $f20, $f0, $f1
    andi a0, v0, 0x7FFF
    lui v0, 0x3800
    mtc1 v0, $f1
    bltzl a0, L00103828
    srl v1, a0, 1
    mtc1 a0, $f0
    b L00103840
    cvt.s.w $f0, $f0
L00103828:
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00103840:
    mul.s $f0, $f1, $f0
    lui a0, 0x3F80
    lui a1, 0x4000
    lui v1, 0x4780
    lui v0, 0x43B4
    mul.s $f5, $f20, $f0
    mtc1 a0, $f3
    mtc1 zero, $f2
    nop
    adda.s $f2, $f3
    mtc1 a1, $f4
    nop
    madd.s $f2, $f4, $f5
    sub.s $f4, $f2, $f20
    lwc1 $f3, 0x268(s3)
    lwc1 $f2, -0x7548(gp)
    mtc1 v0, $f0
    mul.s $f3, $f3, $f4
    mul.s $f2, $f2, $f3
    cvt.w.s $f2, $f2
    mfc1 v0, $f2
    nop
    sw v0, 0x10(s4)
    mtc1 v1, $f1
    sw zero, 0x20(s4)
    sw zero, 0x24(s4)
    sw zero, 0x28(s4)
    lwc1 $f2, 0x270(s3)
    cvt.s.w $f2, $f2
    mul.s $f1, $f1, $f2
    div.s $f0, $f1, $f0
    nop
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_00680488
    nop
    andi v0, v0, 0x7FFF
    sll v1, s0, 1
    srl v0, v0, 4
    sll a0, s0, 11
    mult a1, v1, v0
    lw v1, 0x35C(s3)
    subu a0, a1, a0
    lw v0, -0x7554(gp)
    srl a0, a0, 11
    addu v1, v1, s6
    addu s0, v1, a0
    jalr ra, v0
    daddu a0, s0, zero
    lw v0, -0x7550(gp)
    mov.s $f20, $f0
    jalr ra, v0
    daddu a0, s0, zero
    mul.s $f0, $f23, $f0
    sw zero, 0x30(s4)
    mul.s $f1, $f23, $f20
    swc1 $f0, 0x34(s4)
    swc1 $f1, 0x38(s4)
    lw v0, -0x7554(gp)
    jalr ra, v0
    daddu a0, s0, zero
    lw v0, -0x7550(gp)
    daddu a0, s0, zero
    jalr ra, v0
    mov.s $f20, $f0
    mul.s $f1, $f22, $f20
    sw zero, 0x40(s4)
    sw zero, 0x1D0(sp)
    mtc1 zero, $f2
    nop
    adda.s $f2, $f21
    madd.s $f0, $f22, $f0
    swc1 $f0, 0x44(s4)
    swc1 $f1, 0x48(s4)
    sw zero, 0x50(s4)
    swc1 $f21, 0x54(s4)
    sw zero, 0x58(s4)
    lw v0, 0x2B0(s3)
    b L00104384
    sw v0, 0x60(s4)
L00103980:
    lw v0, 0x1D0(sp)
    daddu s5, zero, zero
    cvt.s.w $f24, $f0
    sll fp, v0, 4
    sll s2, v0, 2
L00103994:
    sll s1, s5, 2
    addiu a0, zero, 0x1
    addu v0, s1, s5
    addu v1, s1, sp
    sll v0, v0, 3
    sw a0, 0x2C0(v1)
    addu s0, s3, v0
    lwc1 $f1, 0x6D0(s0)
    addiu s6, s0, 0x6D0
    lwc1 $f0, -0x7EB8(gp)
    cvt.s.w $f1, $f1
    jal func_0067B358
    mul.s $f12, $f0, $f1
    div.s $f0, $f0, $f24
    addu v0, s1, sp
    addiu s7, v0, 0x290
    lwc1 $f1, 0x0(s6)
    swc1 $f0, 0x0(s7)
    lwc1 $f0, -0x7EB8(gp)
    cvt.s.w $f1, $f1
    jal func_0067B358
    mul.s $f12, $f0, $f1
    lui v0, 0x4270
    addu v1, s1, sp
    mtc1 v0, $f1
    lw a0, 0x0(s6)
    div.s $f0, $f0, $f1
    nop
    lw v0, -0x7554(gp)
    jalr ra, v0
    swc1 $f0, 0x270(v1)
    lwc1 $f2, 0x10(s4)
    addiu v0, s0, 0x630
    lwc1 $f1, 0x630(s0)
    sq v0, 0x1C0(sp)
    addiu v0, s0, 0x770
    lui a1, 0x3F80
    cvt.s.w $f2, $f2
    sq v0, 0x1B0(sp)
    lui v1, 0x3F00
    lw a0, 0x0(s6)
    addu v0, s1, sp
    addiu s6, v0, 0x2A0
    lw v0, -0x7554(gp)
    mul.s $f0, $f1, $f0
    mul.s $f1, $f2, $f0
    mtc1 a1, $f0
    nop
    add.s $f0, $f0, $f1
    mul.s $f1, $f1, $f0
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    lwc1 $f0, 0x770(s0)
    div.s $f0, $f0, $f1
    nop
    nop
    jalr ra, v0
    swc1 $f0, 0x0(s6)
    lq v0, 0x1C0(sp)
    addu v1, s1, sp
    lwc1 $f3, 0x0(v0)
    mul.s $f0, $f3, $f0
    lui v0, 0x4270
    mtc1 v0, $f2
    nop
    mul.s $f2, $f2, $f0
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    add.s $f0, $f1, $f2
    lui v0, 0x3F00
    mul.s $f1, $f2, $f0
    mtc1 v0, $f0
    nop
    mul.s $f1, $f0, $f1
    lq v0, 0x1B0(sp)
    lwc1 $f0, 0x0(v0)
    div.s $f0, $f0, $f1
    nop
    nop
    jal func_00680488
    swc1 $f0, 0x280(v1)
    addu a1, s3, s1
    andi a2, v0, 0x7FFF
    lwc1 $f5, 0x2C0(a1)
    addu v0, s1, sp
    lwc1 $f0, 0x2D0(a1)
    addiu a0, v0, 0x2B0
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a2, L00103B14
    sub.s $f4, $f0, $f5
    mtc1 a2, $f0
    b L00103B30
    cvt.s.w $f0, $f0
L00103B14:
    srl v1, a2, 1
    andi v0, a2, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00103B30:
    mul.s $f3, $f1, $f0
    lw v1, 0x64(s4)
    addiu s5, s5, 0x1
    sltiu v0, s5, 0x4
    addu v1, fp, v1
    addu v1, v1, s1
    mtc1 zero, $f23
    nop
    adda.s $f23, $f5
    lwc1 $f1, 0x620(a1)
    madd.s $f3, $f4, $f3
    lwc1 $f2, 0x0(s7)
    add.s $f1, $f1, $f3
    swc1 $f1, 0x0(v1)
    lw v1, 0x68(s4)
    swc1 $f1, 0x0(a0)
    lwc1 $f0, 0x0(s6)
    addu v1, fp, v1
    addu v1, v1, s1
    swc1 $f2, 0x0(v1)
    lw a0, 0x64(s4)
    lw v1, 0x70(s4)
    addu a0, fp, a0
    addu v1, s2, v1
    addu a0, a0, s1
    lw v1, 0x0(v1)
    lwc1 $f1, 0x0(a0)
    addu v1, v1, s1
    swc1 $f1, 0x10(v1)
    lw v1, 0x70(s4)
    addu v1, s2, v1
    lw v1, 0x0(v1)
    addu v1, v1, s1
    swc1 $f2, 0x20(v1)
    lw v1, 0x70(s4)
    addu v1, s2, v1
    lw v1, 0x0(v1)
    addu v1, v1, s1
    bnez v0, L00103994
    swc1 $f0, 0x30(v1)
    b L00103F44
    daddu s5, zero, zero
L00103BD8:
    lui v0, 0x3F80
    mtc1 v0, $f23
    daddu a2, zero, zero
    sll a1, a2, 2
L00103BE8:
    addu v1, a1, sp
    addu v0, s3, a1
    lw a0, 0x2C0(v1)
    lw v0, 0x8B0(v0)
    slt at, a0, v0
    beql at, zero, L00103C30
    addiu a2, a2, 0x1
    addu v1, a1, a2
    sll v0, a0, 2
    sll v1, v1, 3
    addu v1, s3, v1
    addu v0, v1, v0
    lwc1 $f0, 0x810(v0)
    c.le.s $f23, $f0
    bc1t L00103C2C
    nop
    mov.s $f23, $f0
L00103C2C:
    addiu a2, a2, 0x1
L00103C30:
    sltiu v0, a2, 0x4
    bnel v0, zero, L00103BE8
    sll a1, a2, 2
    lwc1 $f0, 0x10(s4)
    lw v0, 0x70(s4)
    sll v1, s5, 6
    addiu s5, s5, 0x1
    cvt.s.w $f0, $f0
    addu v0, s2, v0
    lw v0, 0x0(v0)
    slti at, s5, 0x14
    addu v0, v0, v1
    mul.s $f0, $f23, $f0
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    beqz at, L00103F5C
    sw v1, 0x0(v0)
    sub.s $f2, $f23, $f1
    lui a1, 0x4270
    sll v0, s5, 6
    lui a0, 0x3F80
    lui v1, 0x3F00
    daddu s6, zero, zero
    sq v0, 0x1A0(sp)
    mtc1 a1, $f0
    nop
    mul.s $f21, $f0, $f2
    mtc1 a0, $f0
    nop
    add.s $f0, $f0, $f21
    mul.s $f1, $f21, $f0
    mtc1 v1, $f0
    nop
    mul.s $f20, $f0, $f1
    lwc1 $f0, 0x10(s4)
    cvt.s.w $f0, $f0
    mul.s $f22, $f0, $f2
L00103CC4:
    sll s1, s6, 2
    addu v1, s3, s1
    addu v0, s1, sp
    lw a0, 0x8B0(v1)
    addiu s7, v0, 0x290
    lw a1, 0x2C0(v0)
    lwc1 $f0, 0x0(s7)
    mtc1 zero, $f3
    addiu v1, v0, 0x280
    lwc1 $f6, 0x0(v1)
    sq v1, 0x190(sp)
    slt at, a1, a0
    addiu v1, v0, 0x270
    sq v1, 0x180(sp)
    mula.s $f6, $f20
    addiu v1, v0, 0x2B0
    sq v1, 0x170(sp)
    addiu v1, v0, 0x2A0
    sq v1, 0x160(sp)
    lq v1, 0x180(sp)
    lwc1 $f5, 0x0(v1)
    lq v1, 0x170(sp)
    madd.s $f4, $f21, $f5
    adda.s $f3, $f0
    lwc1 $f2, 0x0(v1)
    lq v1, 0x160(sp)
    add.s $f2, $f2, $f4
    lwc1 $f1, 0x0(v1)
    lq v1, 0x170(sp)
    madd.s $f0, $f22, $f1
    adda.s $f3, $f5
    swc1 $f0, 0x0(s7)
    swc1 $f2, 0x0(v1)
    lq v1, 0x180(sp)
    madd.s $f0, $f21, $f6
    beqz at, L00103ED0
    swc1 $f0, 0x0(v1)
    addu a0, s1, s6
    sll v1, a1, 2
    sll a0, a0, 3
    addu a0, s3, a0
    addu v1, a0, v1
    lwc1 $f0, 0x810(v1)
    c.lt.s $f23, $f0
    bc1tl L00103ED4
    lq v0, 0x170(sp)
    addiu v0, v0, 0x2C0
    sq v0, 0x150(sp)
    lwc1 $f0, -0x7EB8(gp)
    lw v0, 0x0(v0)
    sll v0, v0, 2
    addu s0, a0, v0
    lwc1 $f1, 0x6D0(s0)
    addiu v0, s0, 0x6D0
    sq v0, 0x140(sp)
    cvt.s.w $f1, $f1
    jal func_0067B358
    mul.s $f12, $f0, $f1
    nop
    nop
    div.s $f0, $f0, $f24
    lq v0, 0x140(sp)
    lwc1 $f1, 0x0(v0)
    swc1 $f0, 0x0(s7)
    lwc1 $f0, -0x7EB8(gp)
    cvt.s.w $f1, $f1
    jal func_0067B358
    mul.s $f12, $f0, $f1
    lui v1, 0x4270
    lq v0, 0x140(sp)
    mtc1 v1, $f1
    nop
    div.s $f0, $f0, $f1
    lw v1, -0x7554(gp)
    lw a0, 0x0(v0)
    nop
    lq v0, 0x180(sp)
    jalr ra, v1
    swc1 $f0, 0x0(v0)
    lwc1 $f3, 0x10(s4)
    lq v0, 0x140(sp)
    lwc1 $f2, 0x630(s0)
    lw v1, -0x7554(gp)
    cvt.s.w $f3, $f3
    lw a0, 0x0(v0)
    addiu v0, s0, 0x630
    sq v0, 0x130(sp)
    addiu v0, s0, 0x770
    mul.s $f0, $f2, $f0
    sq v0, 0x120(sp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    mul.s $f2, $f3, $f0
    lui v0, 0x3F00
    add.s $f0, $f1, $f2
    mul.s $f1, $f2, $f0
    mtc1 v0, $f0
    nop
    mul.s $f1, $f0, $f1
    lwc1 $f0, 0x770(s0)
    div.s $f0, $f0, $f1
    nop
    lq v0, 0x160(sp)
    jalr ra, v1
    swc1 $f0, 0x0(v0)
    lq v0, 0x130(sp)
    lui a0, 0x3F00
    lwc1 $f3, 0x0(v0)
    mul.s $f0, $f3, $f0
    lui v0, 0x4270
    mtc1 v0, $f2
    nop
    mul.s $f2, $f2, $f0
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    add.s $f0, $f1, $f2
    lq v0, 0x150(sp)
    lw v0, 0x0(v0)
    mul.s $f1, $f2, $f0
    addiu v1, v0, 0x1
    lq v0, 0x150(sp)
    mtc1 a0, $f0
    sw v1, 0x0(v0)
    mul.s $f1, $f0, $f1
    lq v0, 0x120(sp)
    lwc1 $f0, 0x0(v0)
    div.s $f0, $f0, $f1
    lq v0, 0x190(sp)
    swc1 $f0, 0x0(v0)
L00103ED0:
    lq v0, 0x170(sp)
L00103ED4:
    addiu s6, s6, 0x1
    lw a0, 0x70(s4)
    lwc1 $f1, 0x0(s7)
    sltiu v1, s6, 0x4
    lwc1 $f2, 0x0(v0)
    lq v0, 0x160(sp)
    lwc1 $f0, 0x0(v0)
    addu v0, s2, a0
    lw a0, 0x0(v0)
    lq v0, 0x1A0(sp)
    addu v0, v0, a0
    addu v0, v0, s1
    swc1 $f2, 0x10(v0)
    lw v0, 0x70(s4)
    addu v0, s2, v0
    lw a0, 0x0(v0)
    lq v0, 0x1A0(sp)
    addu v0, v0, a0
    addu v0, v0, s1
    swc1 $f1, 0x20(v0)
    lw v0, 0x70(s4)
    addu v0, s2, v0
    lw a0, 0x0(v0)
    lq v0, 0x1A0(sp)
    addu v0, v0, a0
    addu v0, v0, s1
    bnez v1, L00103CC4
    swc1 $f0, 0x30(v0)
L00103F44:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.lt.s $f23, $f0
    bc1tl L00103BD8
    mov.s $f1, $f23
L00103F5C:
    lw v1, 0x6C(s4)
    lui v0, 0x3F80
    mtc1 v0, $f22
    addu v0, v1, s2
    sw zero, 0x0(v0)
    lwc1 $f0, 0x10(s4)
    lw v0, 0x8C0(s3)
    bnez v0, L00103F84
    cvt.s.w $f23, $f0
    mtc1 zero, $f22
L00103F84:
    daddu s1, zero, zero
L00103F88:
    sll s0, s1, 2
    addiu v1, zero, 0x1
    addu v0, s0, sp
    jal func_00680488
    sw v1, 0x2F0(v0)
    andi a0, v0, 0x7FFF
    addu s5, s3, s0
    addu v0, s0, sp
    lw a1, 0x2F8(s5)
    addiu s6, v0, 0x2E0
    lui v0, 0x4780
    mtc1 v0, $f2
    lwc1 $f9, -0x7544(gp)
    lui v0, 0x3800
    lwc1 $f0, 0x304(s5)
    lwc1 $f7, 0x8C8(s5)
    mul.s $f8, $f2, $f9
    cvt.s.w $f2, $f0
    mtc1 a1, $f0
    nop
    cvt.s.w $f0, $f0
    mtc1 v0, $f1
    bltz a0, L00103FF4
    sub.s $f6, $f2, $f0
    mtc1 a0, $f0
    b L00104010
    cvt.s.w $f0, $f0
L00103FF4:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00104010:
    mul.s $f5, $f1, $f0
    lui a0, 0x4780
    lui v1, 0x43B4
    sll v0, s1, 2
    addu v0, v0, s1
    sll v0, v0, 3
    addu v0, s3, v0
    mtc1 a1, $f0
    nop
    cvt.s.w $f4, $f0
    mtc1 zero, $f3
    nop
    adda.s $f3, $f4
    mtc1 a0, $f2
    madd.s $f3, $f6, $f5
    mul.s $f2, $f2, $f3
    mtc1 v1, $f1
    nop
    div.s $f1, $f2, $f1
    cvt.w.s $f1, $f1
    cvt.s.w $f1, $f1
    mula.s $f1, $f9
    madd.s $f1, $f8, $f7
    lwc1 $f0, 0x94C(v0)
    swc1 $f1, 0x0(s6)
    cvt.s.w $f1, $f0
    lwc1 $f0, -0x7EB8(gp)
    jal func_0067B358
    mul.s $f12, $f0, $f1
    lwc1 $f1, -0x7544(gp)
    lui v0, 0x4780
    mtc1 v0, $f2
    addu v1, s0, sp
    addiu s7, v1, 0x2D0
    mul.s $f1, $f2, $f1
    mul.s $f0, $f1, $f0
    div.s $f0, $f0, $f23
    nop
    nop
    jal func_00680488
    swc1 $f0, 0x0(s7)
    lw a2, 0x2E0(s5)
    lwc1 $f2, 0x2EC(s5)
    andi a0, v0, 0x7FFF
    lui v0, 0x3800
    mtc1 a2, $f0
    cvt.s.w $f2, $f2
    cvt.s.w $f0, $f0
    mtc1 v0, $f1
    bltz a0, L001040E8
    sub.s $f6, $f2, $f0
    mtc1 a0, $f0
    b L00104104
    cvt.s.w $f0, $f0
L001040E8:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00104104:
    mul.s $f5, $f1, $f0
    lui a1, 0x4780
    lui a0, 0x43B4
    lw v1, 0x74(s4)
    addiu s1, s1, 0x1
    sltiu v0, s1, 0x3
    addu v1, fp, v1
    mtc1 a2, $f0
    addu v1, v1, s0
    cvt.s.w $f4, $f0
    mtc1 zero, $f21
    nop
    adda.s $f21, $f4
    mtc1 a1, $f3
    madd.s $f4, $f6, $f5
    mul.s $f3, $f3, $f4
    mtc1 a0, $f2
    nop
    div.s $f2, $f3, $f2
    cvt.w.s $f2, $f2
    cvt.s.w $f2, $f2
    lwc1 $f1, 0x0(s6)
    swc1 $f2, 0x0(v1)
    lw v1, 0x78(s4)
    lwc1 $f0, 0x0(s7)
    mul.s $f1, $f22, $f1
    addu v1, fp, v1
    addu v1, v1, s0
    swc1 $f1, 0x0(v1)
    lw v1, 0x80(s4)
    mul.s $f0, $f22, $f0
    addu v1, s2, v1
    lw v1, 0x0(v1)
    addu v1, v1, s0
    swc1 $f1, 0x20(v1)
    lw v1, 0x80(s4)
    addu v1, s2, v1
    lw v1, 0x0(v1)
    addu v1, v1, s0
    bnez v0, L00103F88
    swc1 $f0, 0x30(v1)
    b L00104354
    daddu s1, zero, zero
L001041B0:
    lui v0, 0x3F80
    mtc1 v0, $f21
    daddu a2, zero, zero
    sll a1, a2, 2
L001041C0:
    addu v1, a1, sp
    addu v0, s3, a1
    lw a0, 0x2F0(v1)
    lw v0, 0xA3C(v0)
    slt at, a0, v0
    beql at, zero, L00104208
    addiu a2, a2, 0x1
    addu v1, a1, a2
    sll v0, a0, 2
    sll v1, v1, 3
    addu v1, s3, v1
    addu v0, v1, v0
    lwc1 $f0, 0x9C4(v0)
    c.le.s $f21, $f0
    bc1t L00104204
    nop
    mov.s $f21, $f0
L00104204:
    addiu a2, a2, 0x1
L00104208:
    sltiu v0, a2, 0x3
    bnel v0, zero, L001041C0
    sll a1, a2, 2
    lwc1 $f0, 0x10(s4)
    lw v0, 0x80(s4)
    sll v1, s1, 6
    addiu s1, s1, 0x1
    cvt.s.w $f0, $f0
    addu v0, s2, v0
    lw v0, 0x0(v0)
    slti at, s1, 0x14
    addu v0, v0, v1
    mul.s $f0, $f21, $f0
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    beqz at, L0010436C
    sw v1, 0x0(v0)
    sub.s $f0, $f21, $f1
    daddu s5, zero, zero
    sll fp, s1, 6
    lwc1 $f1, 0x10(s4)
    cvt.s.w $f1, $f1
    mul.s $f20, $f1, $f0
L00104264:
    sll s0, s5, 2
    addu v1, s0, sp
    addu v0, s3, s0
    addiu s7, v1, 0x2E0
    addiu s6, v1, 0x2D0
    lwc1 $f1, 0x0(s7)
    lw v0, 0xA3C(v0)
    lw v1, 0x2F0(v1)
    lwc1 $f2, 0x0(s6)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f20, $f2
    slt at, v1, v0
    beqz at, L00104308
    swc1 $f0, 0x0(s7)
    sll v0, v1, 2
    addu v1, s0, s5
    sll v1, v1, 3
    addu v1, s3, v1
    addu v0, v1, v0
    lwc1 $f0, 0x9C4(v0)
    c.lt.s $f21, $f0
    bc1tl L0010430C
    lw v1, 0x80(s4)
    lwc1 $f1, 0x94C(v0)
    lwc1 $f0, -0x7EB8(gp)
    cvt.s.w $f1, $f1
    jal func_0067B358
    mul.s $f12, $f0, $f1
    lwc1 $f1, -0x7544(gp)
    lui v0, 0x4780
    mtc1 v0, $f2
    addu v1, s0, sp
    lw v0, 0x2F0(v1)
    mul.s $f1, $f2, $f1
    addiu v0, v0, 0x1
    sw v0, 0x2F0(v1)
    mul.s $f0, $f1, $f0
    div.s $f0, $f0, $f23
    swc1 $f0, 0x0(s6)
L00104308:
    lw v1, 0x80(s4)
L0010430C:
    lwc1 $f1, 0x0(s7)
    lwc1 $f0, 0x0(s6)
    addiu s5, s5, 0x1
    sltiu v0, s5, 0x3
    addu v1, s2, v1
    lw v1, 0x0(v1)
    mul.s $f1, $f22, $f1
    addu v1, fp, v1
    addu v1, v1, s0
    swc1 $f1, 0x20(v1)
    lw v1, 0x80(s4)
    mul.s $f0, $f22, $f0
    addu v1, s2, v1
    lw v1, 0x0(v1)
    addu v1, fp, v1
    addu v1, v1, s0
    bnez v0, L00104264
    swc1 $f0, 0x30(v1)
L00104354:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.lt.s $f21, $f0
    bc1tl L001041B0
    mov.s $f1, $f21
L0010436C:
    lw v0, 0x1D0(sp)
    lw v1, 0x7C(s4)
    addiu v0, v0, 0x1
    sw v0, 0x1D0(sp)
    addu v0, v1, s2
    sw zero, 0x0(v0)
L00104384:
    lw v1, 0x11C(s4)
    lw v0, 0x1D0(sp)
    slt v0, v0, v1
    bnel v0, zero, L00103980
    lwc1 $f0, 0x10(s4)
    lwc1 $f0, 0x10(s4)
    daddu s2, zero, zero
    cvt.s.w $f24, $f0
L001043A4:
    sll s1, s2, 2
    addiu a0, zero, 0x1
    addu v0, s1, s2
    addu v1, s1, sp
    sll v0, v0, 3
    sw a0, 0x260(v1)
    addu s0, s3, v0
    lwc1 $f1, 0x428(s0)
    addiu s5, s0, 0x428
    lwc1 $f0, -0x7EB8(gp)
    cvt.s.w $f1, $f1
    jal func_0067B358
    mul.s $f12, $f0, $f1
    div.s $f0, $f0, $f24
    addu v0, s1, sp
    addiu s6, v0, 0x240
    lwc1 $f1, 0x0(s5)
    swc1 $f0, 0x0(s6)
    lwc1 $f0, -0x7EB8(gp)
    cvt.s.w $f1, $f1
    jal func_0067B358
    mul.s $f12, $f0, $f1
    lui v0, 0x4270
    addu v1, s1, sp
    mtc1 v0, $f1
    lw a0, 0x0(s5)
    div.s $f0, $f0, $f1
    nop
    lw v0, -0x7554(gp)
    jalr ra, v0
    swc1 $f0, 0x210(v1)
    lwc1 $f2, 0x10(s4)
    lui a1, 0x3F80
    lwc1 $f1, 0x388(s0)
    lui v1, 0x3F00
    lw a0, 0x0(s5)
    addu v0, s1, sp
    cvt.s.w $f2, $f2
    addiu s7, s0, 0x388
    addiu fp, s0, 0x4C8
    addiu s5, v0, 0x250
    lw v0, -0x7554(gp)
    mul.s $f0, $f1, $f0
    mul.s $f1, $f2, $f0
    mtc1 a1, $f0
    nop
    add.s $f0, $f0, $f1
    mul.s $f1, $f1, $f0
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    lwc1 $f0, 0x4C8(s0)
    div.s $f0, $f0, $f1
    nop
    nop
    jalr ra, v0
    swc1 $f0, 0x0(s5)
    lwc1 $f3, 0x0(s7)
    lui v0, 0x4270
    mtc1 v0, $f2
    lui v1, 0x3F00
    lui v0, 0x3F80
    mul.s $f0, $f3, $f0
    mul.s $f2, $f2, $f0
    mtc1 v0, $f1
    nop
    add.s $f0, $f1, $f2
    addu v0, s1, sp
    mul.s $f1, $f2, $f0
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    lwc1 $f0, 0x0(fp)
    div.s $f0, $f0, $f1
    nop
    nop
    jal func_00680488
    swc1 $f0, 0x220(v0)
    addu a2, s3, s1
    andi a0, v0, 0x7FFF
    lwc1 $f5, 0x290(a2)
    addu v0, s1, sp
    lwc1 $f0, 0x2A0(a2)
    addiu a1, v0, 0x230
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00104510
    sub.s $f4, $f0, $f5
    mtc1 a0, $f0
    b L0010452C
    cvt.s.w $f0, $f0
L00104510:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L0010452C:
    mul.s $f3, $f1, $f0
    addiu s2, s2, 0x1
    lw a0, 0x280(s3)
    addu v1, s4, s1
    sltiu v0, s2, 0x4
    lwc1 $f1, 0x378(a2)
    mtc1 zero, $f23
    nop
    adda.s $f23, $f5
    sw a0, 0x84(s4)
    madd.s $f3, $f4, $f3
    lw a0, 0x284(s3)
    add.s $f1, $f1, $f3
    sw a0, 0x88(s4)
    lwc1 $f2, 0x0(s6)
    swc1 $f1, 0x90(v1)
    swc1 $f1, 0x0(a1)
    swc1 $f2, 0xA0(v1)
    lwc1 $f1, 0x90(v1)
    lwc1 $f0, 0x0(s5)
    lw v1, 0xB4(s4)
    addu v1, v1, s1
    swc1 $f1, 0x10(v1)
    lw v1, 0xB4(s4)
    addu v1, v1, s1
    swc1 $f2, 0x20(v1)
    lw v1, 0xB4(s4)
    addu v1, v1, s1
    bnez v0, L001043A4
    swc1 $f0, 0x30(v1)
    b L001048D0
    daddu s2, zero, zero
L001045AC:
    lui v0, 0x3F80
    mtc1 v0, $f23
    daddu a2, zero, zero
    sll a1, a2, 2
L001045BC:
    addu v1, a1, sp
    addu v0, s3, a1
    lw a0, 0x260(v1)
    lw v0, 0x608(v0)
    slt at, a0, v0
    beql at, zero, L00104604
    addiu a2, a2, 0x1
    addu v1, a1, a2
    sll v0, a0, 2
    sll v1, v1, 3
    addu v1, s3, v1
    addu v0, v1, v0
    lwc1 $f0, 0x568(v0)
    c.le.s $f23, $f0
    bc1t L00104600
    nop
    mov.s $f23, $f0
L00104600:
    addiu a2, a2, 0x1
L00104604:
    sltiu v0, a2, 0x4
    bnel v0, zero, L001045BC
    sll a1, a2, 2
    lwc1 $f0, 0x10(s4)
    sll v1, s2, 6
    lw v0, 0xB4(s4)
    addiu s2, s2, 0x1
    slti at, s2, 0x14
    cvt.s.w $f0, $f0
    addu v0, v0, v1
    mul.s $f0, $f23, $f0
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    beqz at, L001048E8
    sw v1, 0x0(v0)
    sub.s $f2, $f23, $f1
    lui a0, 0x4270
    lui v1, 0x3F80
    lui v0, 0x3F00
    daddu s5, zero, zero
    sll s7, s2, 6
    mtc1 a0, $f0
    nop
    mul.s $f21, $f0, $f2
    mtc1 v1, $f0
    nop
    add.s $f0, $f0, $f21
    mul.s $f1, $f21, $f0
    mtc1 v0, $f0
    nop
    mul.s $f20, $f0, $f1
    lwc1 $f0, 0x10(s4)
    cvt.s.w $f0, $f0
    mul.s $f22, $f0, $f2
L0010468C:
    sll s1, s5, 2
    addu v1, s3, s1
    addu v0, s1, sp
    lw a0, 0x608(v1)
    addiu fp, v0, 0x210
    addiu s6, v0, 0x240
    lw a1, 0x260(v0)
    lwc1 $f5, 0x0(fp)
    addiu v1, v0, 0x220
    lwc1 $f6, 0x0(v1)
    sq v1, 0x110(sp)
    lwc1 $f0, 0x0(s6)
    slt at, a1, a0
    mtc1 zero, $f3
    addiu v1, v0, 0x230
    sq v1, 0x100(sp)
    mula.s $f6, $f20
    addiu v1, v0, 0x250
    sq v1, 0xF0(sp)
    madd.s $f4, $f21, $f5
    lq v1, 0x100(sp)
    adda.s $f3, $f0
    lwc1 $f2, 0x0(v1)
    lq v1, 0xF0(sp)
    add.s $f2, $f2, $f4
    lwc1 $f1, 0x0(v1)
    madd.s $f0, $f22, $f1
    lq v1, 0x100(sp)
    adda.s $f3, $f5
    swc1 $f0, 0x0(s6)
    madd.s $f0, $f21, $f6
    swc1 $f2, 0x0(v1)
    beqz at, L00104880
    swc1 $f0, 0x0(fp)
    addu a0, s1, s5
    sll v1, a1, 2
    sll a0, a0, 3
    addu a0, s3, a0
    addu v1, a0, v1
    lwc1 $f0, 0x568(v1)
    c.lt.s $f23, $f0
    bc1tl L00104884
    lq v0, 0x100(sp)
    addiu v0, v0, 0x260
    sq v0, 0xE0(sp)
    lwc1 $f0, -0x7EB8(gp)
    lw v0, 0x0(v0)
    sll v0, v0, 2
    addu s0, a0, v0
    lwc1 $f1, 0x428(s0)
    addiu v0, s0, 0x428
    sq v0, 0xD0(sp)
    cvt.s.w $f1, $f1
    jal func_0067B358
    mul.s $f12, $f0, $f1
    nop
    nop
    div.s $f0, $f0, $f24
    lq v0, 0xD0(sp)
    lwc1 $f1, 0x0(v0)
    swc1 $f0, 0x0(s6)
    lwc1 $f0, -0x7EB8(gp)
    cvt.s.w $f1, $f1
    jal func_0067B358
    mul.s $f12, $f0, $f1
    lui v1, 0x4270
    lq v0, 0xD0(sp)
    mtc1 v1, $f1
    nop
    div.s $f0, $f0, $f1
    lw a0, 0x0(v0)
    lw v0, -0x7554(gp)
    nop
    nop
    jalr ra, v0
    swc1 $f0, 0x0(fp)
    lwc1 $f3, 0x10(s4)
    lq v0, 0xD0(sp)
    lwc1 $f2, 0x388(s0)
    addiu fp, s0, 0x388
    lw v1, -0x7554(gp)
    cvt.s.w $f3, $f3
    lw a0, 0x0(v0)
    addiu v0, s0, 0x4C8
    sq v0, 0xC0(sp)
    lui v0, 0x3F80
    mul.s $f0, $f2, $f0
    mtc1 v0, $f1
    nop
    mul.s $f2, $f3, $f0
    lui v0, 0x3F00
    add.s $f0, $f1, $f2
    mul.s $f1, $f2, $f0
    mtc1 v0, $f0
    nop
    mul.s $f1, $f0, $f1
    lwc1 $f0, 0x4C8(s0)
    div.s $f0, $f0, $f1
    nop
    lq v0, 0xF0(sp)
    jalr ra, v1
    swc1 $f0, 0x0(v0)
    lwc1 $f3, 0x0(fp)
    lui v0, 0x4270
    mtc1 v0, $f2
    lui a0, 0x3F00
    lui v0, 0x3F80
    mul.s $f0, $f3, $f0
    mul.s $f2, $f2, $f0
    mtc1 v0, $f1
    nop
    add.s $f0, $f1, $f2
    lq v0, 0xE0(sp)
    lw v0, 0x0(v0)
    mul.s $f1, $f2, $f0
    addiu v1, v0, 0x1
    lq v0, 0xE0(sp)
    mtc1 a0, $f0
    sw v1, 0x0(v0)
    mul.s $f1, $f0, $f1
    lq v0, 0xC0(sp)
    lwc1 $f0, 0x0(v0)
    div.s $f0, $f0, $f1
    lq v0, 0x110(sp)
    swc1 $f0, 0x0(v0)
L00104880:
    lq v0, 0x100(sp)
L00104884:
    lwc1 $f1, 0x0(s6)
    lw v1, 0xB4(s4)
    addiu s5, s5, 0x1
    lwc1 $f2, 0x0(v0)
    addu v1, s7, v1
    addu v1, v1, s1
    swc1 $f2, 0x10(v1)
    lq v0, 0xF0(sp)
    lw v1, 0xB4(s4)
    lwc1 $f0, 0x0(v0)
    addu v1, s7, v1
    addu v1, v1, s1
    swc1 $f1, 0x20(v1)
    sltiu v0, s5, 0x4
    lw v1, 0xB4(s4)
    addu v1, s7, v1
    addu v1, v1, s1
    bnez v0, L0010468C
    swc1 $f0, 0x30(v1)
L001048D0:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.lt.s $f23, $f0
    bc1tl L001045AC
    mov.s $f1, $f23
L001048E8:
    sw zero, 0xB0(s4)
    lw v0, 0x310(s3)
    beql v0, zero, L00104AE8
    sw zero, 0x114(s4)
    addiu a0, zero, 0x1
    sw a0, 0x114(s4)
    lw v0, 0x334(s3)
    bnel v0, zero, L00104958
    lw v1, 0x330(s3)
    lw v1, 0x32C(s3)
    lui v0, 0x3F80
    mtc1 v0, $f1
    lw v0, 0x330(s3)
    sllv v1, a0, v1
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    sllv v0, a0, v0
    mult v0, v0, v1
    div.s $f23, $f1, $f0
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    div.s $f22, $f1, $f0
    nop
    nop
    b L00104990
    nop
L00104958:
    lui v0, 0x3F80
    mtc1 v0, $f1
    lw v0, 0x32C(s3)
    sllv v1, a0, v1
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    sllv v0, a0, v0
    mult v0, v0, v1
    div.s $f22, $f1, $f0
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    div.s $f23, $f1, $f0
L00104990:
    lwc1 $f1, 0xBDC(s3)
    lwc1 $f0, -0x7EE4(gp)
    c.lt.s $f1, $f0
    bc1fl L001049B0
    lwc1 $f0, -0x7548(gp)
    mtc1 zero, $f21
    b L001049C0
    mov.s $f20, $f21
L001049B0:
    nop
    div.s $f0, $f0, $f1
    div.s $f20, $f22, $f0
    div.s $f21, $f23, $f0
L001049C0:
    jal func_00680488
    nop
    andi a3, v0, 0x7FFF
    lw a1, 0x328(s3)
    lui v0, 0x3F80
    lw a2, 0x324(s3)
    mtc1 v0, $f3
    lw v1, 0x32C(s3)
    addiu v0, a1, 0x1
    addiu a0, zero, 0x1
    subu a1, v0, a2
    sllv v0, a0, v1
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    mult v1, a1, a3
    srl v0, v1, 15
    addu v0, a2, v0
    swc1 $f0, 0xE0(s4)
    mtc1 v0, $f0
    lw v0, 0x330(s3)
    cvt.s.w $f0, $f0
    sllv v0, a0, v0
    mtc1 v0, $f1
    nop
    cvt.s.w $f1, $f1
    swc1 $f1, 0xE4(s4)
    lw v0, 0x32C(s3)
    mul.s $f1, $f23, $f0
    sllv v0, a0, v0
    mtc1 v0, $f2
    nop
    cvt.s.w $f2, $f2
    div.s $f2, $f3, $f2
    swc1 $f2, 0xF0(s4)
    lw v0, 0x330(s3)
    mul.s $f0, $f22, $f0
    sllv v0, a0, v0
    mtc1 v0, $f2
    nop
    cvt.s.w $f2, $f2
    div.s $f2, $f3, $f2
    swc1 $f2, 0xF4(s4)
    swc1 $f1, 0x100(s4)
    swc1 $f0, 0x104(s4)
    lwc1 $f1, 0x100(s4)
    lwc1 $f0, 0xE0(s4)
    jal func_0067B090
    mul.s $f12, $f1, $f0
    lwc1 $f1, 0xF0(s4)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0xC0(s4)
    lwc1 $f1, 0x104(s4)
    lwc1 $f0, 0xE4(s4)
    jal func_0067B090
    mul.s $f12, $f1, $f0
    lwc1 $f1, 0xF4(s4)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0xC4(s4)
    swc1 $f21, 0xD0(s4)
    swc1 $f20, 0xD4(s4)
    lw a0, 0x10(s4)
    lw v1, 0x110(s4)
    sw a0, 0x0(v1)
    lw v1, 0x110(s4)
    swc1 $f21, 0x20(v1)
    lw v1, 0x110(s4)
    swc1 $f20, 0x24(v1)
    lw v1, 0x110(s4)
    sw zero, 0x30(v1)
    lw v1, 0x110(s4)
    sw zero, 0x34(v1)
    b L00104CDC
    sw zero, 0x118(s4)
L00104AE8:
    jal func_00680488
    nop
    lwc1 $f3, 0x314(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x31C(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00104B18
    sub.s $f2, $f0, $f3
    mtc1 a0, $f0
    b L00104B34
    cvt.s.w $f0, $f0
L00104B18:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00104B34:
    mul.s $f1, $f1, $f0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    lwc1 $f0, 0xA60(s3)
    madd.s $f1, $f2, $f1
    add.s $f0, $f0, $f1
    jal func_00680488
    swc1 $f0, 0xC0(s4)
    lwc1 $f3, 0x318(s3)
    lui v1, 0x3800
    lwc1 $f0, 0x320(s3)
    andi a1, v0, 0x7FFF
    mtc1 v1, $f1
    bltz a1, L00104B80
    sub.s $f2, $f0, $f3
    mtc1 a1, $f0
    b L00104B9C
    cvt.s.w $f0, $f0
L00104B80:
    srl a0, a1, 1
    andi v1, a1, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00104B9C:
    mul.s $f1, $f1, $f0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    lwc1 $f0, 0xA64(s3)
    madd.s $f1, $f2, $f1
    add.s $f0, $f0, $f1
    swc1 $f0, 0xC4(s4)
    lw a1, 0xBD8(s3)
    b L00104BDC
    addiu a2, zero, 0x1
L00104BC8:
    addu a0, s3, v1
    addiu a2, a2, 0x1
    lwc1 $f0, 0xBB0(a0)
    addu v1, v1, sp
    swc1 $f0, 0x1DC(v1)
L00104BDC:
    slt v1, a2, a1
    bnel v1, zero, L00104BC8
    sll v1, a2, 2
    sll v1, a1, 2
    lui a1, 0x3F80
    addu a0, v1, sp
    sw a1, 0x1DC(a0)
    lui a0, 0x3F00
    mtc1 a1, $f3
    mtc1 zero, $f5
    mtc1 a0, $f2
    b L00104CB0
    daddu v1, zero, zero
L00104C10:
    sll a0, v1, 2
    mov.s $f4, $f5
    addu a0, a0, sp
    lwc1 $f5, 0x1E0(a0)
    lw a2, 0x110(s4)
    cvt.s.w $f1, $f0
    sll a3, v1, 6
    sll a0, v1, 4
    addu a1, s3, a0
    addiu v1, v1, 0x1
    addu a0, a2, a3
    sub.s $f0, $f5, $f4
    mul.s $f4, $f1, $f0
    mul.s $f0, $f5, $f1
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    add.s $f0, $f3, $f4
    sw a2, 0x0(a0)
    lw a0, 0x110(s4)
    mul.s $f0, $f4, $f0
    addu a0, a0, a3
    mul.s $f1, $f2, $f0
    lwc1 $f0, 0xA70(a1)
    div.s $f0, $f0, $f4
    swc1 $f0, 0x20(a0)
    lwc1 $f0, 0xA74(a1)
    lw a0, 0x110(s4)
    div.s $f0, $f0, $f4
    addu a0, a0, a3
    swc1 $f0, 0x24(a0)
    lwc1 $f0, 0xB10(a1)
    lw a0, 0x110(s4)
    div.s $f0, $f0, $f1
    addu a0, a0, a3
    swc1 $f0, 0x30(a0)
    lwc1 $f0, 0xB14(a1)
    lw a0, 0x110(s4)
    div.s $f0, $f0, $f1
    addu a0, a0, a3
    swc1 $f0, 0x34(a0)
L00104CB0:
    lw a0, 0xBD8(s3)
    slt a0, v1, a0
    bnel a0, zero, L00104C10
    lwc1 $f0, 0x10(s4)
    lw v1, 0x110(s4)
    lwc1 $f0, 0x20(v1)
    swc1 $f0, 0xD0(s4)
    lw v1, 0x110(s4)
    lwc1 $f0, 0x24(v1)
    swc1 $f0, 0xD4(s4)
    sw zero, 0x118(s4)
L00104CDC:
    lw v1, 0x4(s3)
    sw v1, 0x134(s4)
    lw v1, 0x8(s3)
    sw v1, 0x138(s4)
    ld ra, 0xB0(sp)
    lwc1 $f24, 0x10(sp)
    lq fp, 0xA0(sp)
    lwc1 $f23, 0xC(sp)
    lq s7, 0x90(sp)
    lwc1 $f22, 0x8(sp)
    lq s6, 0x80(sp)
    lwc1 $f21, 0x4(sp)
    lq s5, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x60(sp)
    lq s3, 0x50(sp)
    lq s2, 0x40(sp)
    lq s1, 0x30(sp)
    lq s0, 0x20(sp)
    jr ra
    addiu sp, sp, 0x300
}
#pragma schedule on

