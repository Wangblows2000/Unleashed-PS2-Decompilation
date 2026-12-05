/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_000FF120(void);
extern "C" void func_000FF320(void);
extern "C" void func_00100AD0(void);
extern "C" void func_00105ED0(void);
extern "C" void func_00105F70(void);
extern "C" void func_00106000(void);
extern "C" void func_00106090(void);
extern "C" void func_00106390(void);
extern "C" void func_00106580(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_00106950(void) {
    addiu sp, sp, -0x110
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    b L00106D6C
    daddu s0, a3, zero
L0010697C:
    beql at, zero, L00106D64
    lw v0, 0x8(s2)
    sll v0, v1, 2
    lui v1, 0x7B
    addiu v1, v1, -0x70C0
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    lw v0, 0x8(s2)
    daddu a0, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    addu v0, v0, s2
    jal func_00106950
    addiu a1, v0, 0x10
    b L00106D60
    daddu s2, v0, zero
    lw a0, -0x51F0(gp)
    beql a0, zero, L00106A08
    addiu v0, zero, -0x1
    lw v1, 0x10(s2)
    lui v0, 0x8000
    and v0, v1, v0
    beql v0, zero, L001069F4
    lb v0, 0x118(s2)
    jal func_000FF320
    addiu a1, s2, 0x14
    b L00106A0C
    lw v1, 0x0(s1)
L001069F4:
    andi v1, v1, 0x2
    sltu a2, zero, v1
    addiu a1, s2, 0x14
    jal func_000FF120
    sltu a3, zero, v0
L00106A08:
    lw v1, 0x0(s1)
L00106A0C:
    sw v0, 0x4(v1)
    lw a0, -0x51EC(gp)
    beql a0, zero, L00106A24
    addiu v0, zero, -0x1
    jal func_00100AD0
    addiu a1, s2, 0x118
L00106A24:
    lw v1, 0x0(s1)
    daddu a0, s3, zero
    sw v0, 0x8(v1)
    lw a1, 0x0(s1)
    jal func_00106390
    addiu a2, s0, 0x10
    lw a1, 0x0(s1)
    daddu a0, s3, zero
    jal func_00106090
    addiu a2, s2, 0x10
    jal func_00680488
    nop
    lw a0, 0x0(s1)
    andi a1, v0, 0x7FFF
    lui v0, 0x3800
    mtc1 v0, $f1
    lwc1 $f3, 0x254(a0)
    lwc1 $f0, 0x258(a0)
    bltz a1, L00106A80
    sub.s $f2, $f0, $f3
    mtc1 a1, $f0
    b L00106A9C
    cvt.s.w $f0, $f0
L00106A80:
    srl v1, a1, 1
    andi v0, a1, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00106A9C:
    mul.s $f1, $f1, $f0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    lwc1 $f0, -0x7548(gp)
    madd.s $f1, $f2, $f1
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    jal func_00680488
    sw v0, 0xC(a0)
    lw a1, 0x0(s1)
    andi a0, v0, 0x7FFF
    lui v0, 0x3800
    mtc1 v0, $f1
    lwc1 $f3, 0x25C(a1)
    lwc1 $f0, 0x260(a1)
    bltz a0, L00106AF4
    sub.s $f2, $f0, $f3
    mtc1 a0, $f0
    b L00106B10
    cvt.s.w $f0, $f0
L00106AF4:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00106B10:
    mul.s $f1, $f1, $f0
    daddu a0, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    lwc1 $f0, -0x7548(gp)
    madd.s $f1, $f2, $f1
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    sw v0, 0x10(a1)
    lw v0, 0x8(s2)
    addu v0, v0, s2
    jal func_00106950
    addiu a1, v0, 0x10
    daddu s2, v0, zero
    lw v0, 0x0(s1)
    addiu v0, v0, 0xBE0
    b L00106D60
    sw v0, 0x0(s1)
    addiu v0, zero, 0x1
    daddu a2, zero, zero
    sw v0, 0x50(sp)
    lw v0, 0x10(s2)
    sw v0, 0x54(sp)
    lwc1 $f0, 0x14(s2)
    swc1 $f0, 0x58(sp)
    lwc1 $f0, 0x18(s2)
    swc1 $f0, 0x5C(sp)
L00106B90:
    sll v0, a2, 2
    addu a1, v0, s2
    addiu a2, a2, 0x1
    lwc1 $f0, 0x20(a1)
    addu v0, v0, sp
    addiu a0, v0, 0x50
    slti v0, a2, 0xA
    swc1 $f0, 0x10(a0)
    lw v1, 0x50(a1)
    sw v1, 0x38(a0)
    lwc1 $f0, 0x80(a1)
    swc1 $f0, 0x60(a0)
    lwc1 $f0, 0xB0(a1)
    bnez v0, L00106B90
    swc1 $f0, 0x88(a0)
    lw v0, 0x1C(s2)
    daddu a0, s3, zero
    addiu a2, sp, 0x50
    sw v0, 0x100(sp)
    lw a1, 0x0(s1)
    lw v1, 0x10(a1)
    lw v0, 0xC(a1)
    jal func_00106580
    subu a3, v1, v0
    b L00106D60
    nop
    lw v1, 0x0(s1)
    addiu v0, zero, 0x1
    sw v0, 0x350(v1)
    lwc1 $f0, 0x10(s2)
    swc1 $f0, 0x354(v1)
    lwc1 $f0, 0x14(s2)
    swc1 $f0, 0x358(v1)
    lwc1 $f0, 0x18(s2)
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    sw v0, 0x35C(v1)
    lwc1 $f0, 0x1C(s2)
    swc1 $f0, 0x360(v1)
    lwc1 $f0, 0x20(s2)
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    sw v0, 0x364(v1)
    lwc1 $f0, 0x24(s2)
    swc1 $f0, 0x368(v1)
    lwc1 $f0, 0x28(s2)
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    sw v0, 0x36C(v1)
    lw v0, 0x8(s2)
    addu v0, v0, s2
    b L00106D60
    addiu s2, v0, 0x10
    lw a1, 0x0(s1)
    daddu a0, s3, zero
    jal func_00106000
    addiu a2, s2, 0x10
    lw v0, 0x8(s2)
    addu v0, v0, s2
    b L00106D60
    addiu s2, v0, 0x10
    lw a1, 0x0(s1)
    daddu a0, s3, zero
    jal func_00105F70
    addiu a2, s2, 0x10
    lw v0, 0x8(s2)
    addu v0, v0, s2
    b L00106D60
    addiu s2, v0, 0x10
    lw v0, 0x0(s1)
    addiu a0, zero, 0x1
    daddu v1, zero, zero
    sw a0, 0x8C0(v0)
L00106CC0:
    sll a0, v1, 2
    daddu t4, zero, zero
    addu a1, a0, s2
    addu t2, v0, a0
    lwc1 $f0, 0x10(a1)
    addu a0, a0, v1
    addiu t3, a1, 0x10
    sll a1, a0, 3
    addu a0, a1, s2
    addu t0, v0, a1
    addiu t1, a0, 0x10
    swc1 $f0, 0x8C8(t2)
L00106CF0:
    sll a0, t4, 2
    addu a3, t1, a0
    addu a2, t0, a0
    lwc1 $f0, 0x10(a3)
    addiu t4, t4, 0x1
    slti a0, t4, 0xA
    swc1 $f0, 0x8D4(a2)
    lw a1, 0xB0(a3)
    sw a1, 0x94C(a2)
    lwc1 $f0, 0x150(a3)
    bnez a0, L00106CF0
    swc1 $f0, 0x9C4(a2)
    lw a1, 0x1F0(t3)
    addiu v1, v1, 0x1
    slti a0, v1, 0x3
    bnez a0, L00106CC0
    sw a1, 0xA3C(t2)
    lw v0, 0x8(s2)
    addu v0, v0, s2
    b L00106D60
    addiu s2, v0, 0x10
    lw a1, 0x0(s1)
    daddu a0, s3, zero
    jal func_00105ED0
    addiu a2, s2, 0x10
    lw v0, 0x8(s2)
    addu v0, v0, s2
    addiu s2, v0, 0x10
L00106D60:
    lw v0, 0x8(s2)
L00106D64:
    addu v0, v0, s2
    addiu s2, v0, 0x10
L00106D6C:
    lw v1, 0x0(s2)
    addiu v0, zero, 0x9
    bnel v1, v0, L0010697C
    sltiu at, v1, 0x8
    daddu v0, s2, zero
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

