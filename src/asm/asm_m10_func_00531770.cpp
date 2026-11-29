/* ASM FALLBACK: library code with pipeline/alignment nops not emitted by mwccps2 3.0.1 -O4,s; C not attempted */
#include "common.h"
extern "C" void func_00527C80(void);
#pragma schedule off
extern "C" asm void func_00531770(void) {
    addiu sp, sp, -0x60
    lui v1, 0x87
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw s1, 0x28C4(v1)
    lw a2, 0x1C(a0)
    lui v1, 0x4300
    mtc1 v1, $f20
    lw a1, 0x0(a2)
    addiu v1, zero, 0x800
    beq a1, v1, L005317FC
    addiu s0, s1, 0x70
    addiu v1, zero, 0x400
    beql a1, v1, L005317CC
    lw a1, 0x4(a2)
    b L00531814
    lw a2, 0x1C(s2)
    lw a1, 0x4(a2)
L005317CC:
    daddu a0, s1, zero
    jal func_00527C80
    addiu a2, zero, 0x70
    lw v1, 0x44(s1)
    andi v1, v1, 0x10
    bnel v1, zero, L00531810
    addiu a0, zero, 0x1
    lui v1, 0x437F
    mtc1 v1, $f20
    addiu a0, zero, 0x1
    b L00531810
    nop
L005317FC:
    lw a1, 0x4(a2)
    daddu a0, s1, zero
    jal func_00527C80
    addiu a2, zero, 0xE0
    addiu a0, zero, 0x2
L00531810:
    lw a2, 0x1C(s2)
L00531814:
    lui v1, 0x87
    lui a1, 0x10
    lw a2, 0x0(a2)
    sw a2, 0x28C0(v1)
    lw v1, 0x34(s2)
    and v1, v1, a1
    beql v1, zero, L00531A54
    lw v1, 0x40(s1)
    lw v1, 0x40(s1)
    andi v1, v1, 0x8
    bnel v1, zero, L0053193C
    lw a1, 0x1C(s2)
    lui v1, 0x8A
    addiu a1, zero, 0x3
    lw a2, -0x1300(v1)
    beq a2, a1, L005318FC
    nop
    addiu v1, zero, 0x2
    beq a2, v1, L005318AC
    nop
    addiu v1, zero, 0x1
    beq a2, v1, L00531878
    nop
    b L00531938
    nop
L00531878:
    lui v1, 0x8A
    lui a1, 0x8A
    lwc1 $f0, -0x12FC(v1)
    mul.s $f0, $f0, $f20
    lui v1, 0x8A
    swc1 $f0, 0x0(s1)
    lwc1 $f0, -0x12F8(a1)
    mul.s $f0, $f0, $f20
    swc1 $f0, 0x4(s1)
    lwc1 $f0, -0x12F4(v1)
    mul.s $f0, $f0, $f20
    b L00531938
    swc1 $f0, 0x8(s1)
L005318AC:
    lui v1, 0x8A
    lui a1, 0x8A
    lwc1 $f1, -0x12FC(v1)
    lwc1 $f0, 0x0(s1)
    mtc1 zero, $f2
    lui v1, 0x8A
    adda.s $f2, $f0
    madd.s $f0, $f1, $f20
    swc1 $f0, 0x0(s1)
    lwc1 $f0, 0x4(s1)
    lwc1 $f1, -0x12F8(a1)
    adda.s $f2, $f0
    madd.s $f0, $f1, $f20
    swc1 $f0, 0x4(s1)
    lwc1 $f0, 0x8(s1)
    lwc1 $f1, -0x12F4(v1)
    adda.s $f2, $f0
    madd.s $f0, $f1, $f20
    b L00531938
    swc1 $f0, 0x8(s1)
L005318FC:
    lui v1, 0x8A
    lui a1, 0x8A
    lwc1 $f0, -0x12FC(v1)
    lwc1 $f1, 0x0(s1)
    lui v1, 0x8A
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x0(s1)
    lwc1 $f0, -0x12F8(a1)
    lwc1 $f1, 0x4(s1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x4(s1)
    lwc1 $f0, -0x12F4(v1)
    lwc1 $f1, 0x8(s1)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x8(s1)
L00531938:
    lw a1, 0x1C(s2)
L0053193C:
    addiu v1, zero, 0x800
    lw a1, 0x0(a1)
    bne a1, v1, L00531A50
    nop
    lw v1, 0x40(s0)
    andi v1, v1, 0x8
    bnez v1, L00531A50
    nop
    lui v1, 0x8A
    addiu a1, zero, 0x3
    lw a2, -0x1300(v1)
    beq a2, a1, L00531A14
    nop
    addiu v1, zero, 0x2
    beq a2, v1, L005319C4
    nop
    addiu v1, zero, 0x1
    beq a2, v1, L00531990
    nop
    b L00531A50
    nop
L00531990:
    lui v1, 0x8A
    lui a1, 0x8A
    lwc1 $f0, -0x12FC(v1)
    mul.s $f0, $f0, $f20
    lui v1, 0x8A
    swc1 $f0, 0x0(s0)
    lwc1 $f0, -0x12F8(a1)
    mul.s $f0, $f0, $f20
    swc1 $f0, 0x4(s0)
    lwc1 $f0, -0x12F4(v1)
    mul.s $f0, $f0, $f20
    b L00531A50
    swc1 $f0, 0x8(s0)
L005319C4:
    lui v1, 0x8A
    lui a1, 0x8A
    lwc1 $f1, -0x12FC(v1)
    lwc1 $f0, 0x0(s0)
    mtc1 zero, $f2
    lui v1, 0x8A
    adda.s $f2, $f0
    madd.s $f0, $f1, $f20
    swc1 $f0, 0x0(s0)
    lwc1 $f0, 0x4(s0)
    lwc1 $f1, -0x12F8(a1)
    adda.s $f2, $f0
    madd.s $f0, $f1, $f20
    swc1 $f0, 0x4(s0)
    lwc1 $f0, 0x8(s0)
    lwc1 $f1, -0x12F4(v1)
    adda.s $f2, $f0
    madd.s $f0, $f1, $f20
    b L00531A50
    swc1 $f0, 0x8(s0)
L00531A14:
    lui v1, 0x8A
    lui a1, 0x8A
    lwc1 $f0, -0x12FC(v1)
    lwc1 $f1, 0x0(s0)
    lui v1, 0x8A
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x0(s0)
    lwc1 $f0, -0x12F8(a1)
    lwc1 $f1, 0x4(s0)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x4(s0)
    lwc1 $f0, -0x12F4(v1)
    lwc1 $f1, 0x8(s0)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x8(s0)
L00531A50:
    lw v1, 0x40(s1)
L00531A54:
    andi v1, v1, 0x8
    beqz v1, L00531A84
    daddu a2, zero, zero
    lw a1, 0x34(s2)
    lui v1, 0x10
    and v1, a1, v1
    beqz v1, L00531AA4
    nop
    lui s3, 0x8A
    addiu a2, zero, 0x1
    b L00531AA4
    addiu s3, s3, -0x1300
L00531A84:
    lw a1, 0x34(s2)
    lui v1, 0x20
    and v1, a1, v1
    beqz v1, L00531AA4
    nop
    lui s3, 0x8A
    addiu a2, zero, 0x1
    addiu s3, s3, -0x12F0
L00531AA4:
    beql a2, zero, L00531C64
    lw a1, 0x34(s2)
    lw a1, 0x0(s3)
    addiu v1, zero, 0x3
    beql a1, v1, L00531B50
    lwc1 $f1, 0x10(s1)
    addiu v1, zero, 0x2
    beql a1, v1, L00531B08
    lwc1 $f0, 0x10(s1)
    addiu v1, zero, 0x1
    beql a1, v1, L00531AE0
    lwc1 $f0, 0x4(s3)
    b L00531B80
    lw a1, 0x1C(s2)
    lwc1 $f0, 0x4(s3)
L00531AE0:
    mul.s $f0, $f0, $f20
    swc1 $f0, 0x10(s1)
    lwc1 $f0, 0x8(s3)
    mul.s $f0, $f0, $f20
    swc1 $f0, 0x14(s1)
    lwc1 $f0, 0xC(s3)
    mul.s $f0, $f0, $f20
    b L00531B7C
    swc1 $f0, 0x18(s1)
    lwc1 $f0, 0x10(s1)
L00531B08:
    lwc1 $f1, 0x4(s3)
    mtc1 zero, $f2
    nop
    adda.s $f2, $f0
    madd.s $f0, $f1, $f20
    swc1 $f0, 0x10(s1)
    lwc1 $f0, 0x14(s1)
    lwc1 $f1, 0x8(s3)
    adda.s $f2, $f0
    madd.s $f0, $f1, $f20
    swc1 $f0, 0x14(s1)
    lwc1 $f0, 0x18(s1)
    lwc1 $f1, 0xC(s3)
    adda.s $f2, $f0
    madd.s $f0, $f1, $f20
    b L00531B7C
    swc1 $f0, 0x18(s1)
    lwc1 $f1, 0x10(s1)
L00531B50:
    lwc1 $f0, 0x4(s3)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x10(s1)
    lwc1 $f1, 0x14(s1)
    lwc1 $f0, 0x8(s3)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x14(s1)
    lwc1 $f1, 0x18(s1)
    lwc1 $f0, 0xC(s3)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x18(s1)
L00531B7C:
    lw a1, 0x1C(s2)
L00531B80:
    addiu v1, zero, 0x800
    lw a1, 0x0(a1)
    bne a1, v1, L00531C60
    nop
    lw a1, 0x0(s3)
    addiu v1, zero, 0x3
    beql a1, v1, L00531C34
    lwc1 $f1, 0x10(s0)
    addiu v1, zero, 0x2
    beql a1, v1, L00531BEC
    lwc1 $f0, 0x10(s0)
    addiu v1, zero, 0x1
    beql a1, v1, L00531BC4
    lwc1 $f0, 0x4(s3)
    b L00531C60
    nop
    lwc1 $f0, 0x4(s3)
L00531BC4:
    mul.s $f0, $f0, $f20
    swc1 $f0, 0x10(s0)
    lwc1 $f0, 0x8(s3)
    mul.s $f0, $f0, $f20
    swc1 $f0, 0x14(s0)
    lwc1 $f0, 0xC(s3)
    mul.s $f0, $f0, $f20
    b L00531C60
    swc1 $f0, 0x18(s0)
    lwc1 $f0, 0x10(s0)
L00531BEC:
    lwc1 $f1, 0x4(s3)
    mtc1 zero, $f2
    nop
    adda.s $f2, $f0
    madd.s $f0, $f1, $f20
    swc1 $f0, 0x10(s0)
    lwc1 $f0, 0x14(s0)
    lwc1 $f1, 0x8(s3)
    adda.s $f2, $f0
    madd.s $f0, $f1, $f20
    swc1 $f0, 0x14(s0)
    lwc1 $f0, 0x18(s0)
    lwc1 $f1, 0xC(s3)
    adda.s $f2, $f0
    madd.s $f0, $f1, $f20
    b L00531C60
    swc1 $f0, 0x18(s0)
    lwc1 $f1, 0x10(s0)
L00531C34:
    lwc1 $f0, 0x4(s3)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x10(s0)
    lwc1 $f1, 0x14(s0)
    lwc1 $f0, 0x8(s3)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x14(s0)
    lwc1 $f0, 0xC(s3)
    lwc1 $f1, 0x18(s0)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x18(s0)
L00531C60:
    lw a1, 0x34(s2)
L00531C64:
    lui v1, 0x80
    and v1, a1, v1
    beql v1, zero, L00531F04
    lw v1, -0x40B8(gp)
    lw v1, 0x44(s1)
    andi v1, v1, 0x40
    bnel v1, zero, L00531C90
    lw a1, -0x40C8(gp)
    lui v1, 0x4300
    sw v1, 0x1C(s1)
    lw a1, -0x40C8(gp)
L00531C90:
    addiu v1, zero, 0x3
    beql a1, v1, L00531D48
    lwc1 $f1, 0x1C(s1)
    addiu v1, zero, 0x2
    beql a1, v1, L00531CF8
    lwc1 $f0, 0x1C(s1)
    addiu v1, zero, 0x1
    beql a1, v1, L00531CC0
    lwc1 $f0, -0x40C4(gp)
    b L00531D7C
    lwc1 $f1, 0x1C(s1)
    lwc1 $f0, -0x40C4(gp)
L00531CC0:
    lui a1, 0x4300
    mtc1 a1, $f1
    addiu v1, zero, 0x800
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(s1)
    lw a1, 0x1C(s2)
    lw a1, 0x0(a1)
    bne a1, v1, L00531D78
    nop
    lwc1 $f0, -0x40C4(gp)
    mul.s $f0, $f1, $f0
    b L00531D78
    swc1 $f0, 0x1C(s0)
    lwc1 $f0, 0x1C(s1)
L00531CF8:
    lui a1, 0x4300
    lwc1 $f1, -0x40C4(gp)
    addiu v1, zero, 0x800
    mtc1 zero, $f2
    mtc1 a1, $f3
    nop
    adda.s $f2, $f0
    madd.s $f0, $f3, $f1
    swc1 $f0, 0x1C(s1)
    lw a1, 0x1C(s2)
    lw a1, 0x0(a1)
    bne a1, v1, L00531D78
    nop
    lwc1 $f0, 0x1C(s0)
    lwc1 $f1, -0x40C4(gp)
    adda.s $f2, $f0
    madd.s $f0, $f3, $f1
    b L00531D78
    swc1 $f0, 0x1C(s0)
    lwc1 $f1, 0x1C(s1)
L00531D48:
    addiu v1, zero, 0x800
    lwc1 $f0, -0x40C4(gp)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(s1)
    lw a1, 0x1C(s2)
    lw a1, 0x0(a1)
    bne a1, v1, L00531D78
    nop
    lwc1 $f1, 0x1C(s0)
    lwc1 $f0, -0x40C4(gp)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x1C(s0)
L00531D78:
    lwc1 $f1, 0x1C(s1)
L00531D7C:
    lui v1, 0x4300
    mtc1 v1, $f0
    nop
    c.eq.s $f0, $f1
    bc1tl L00531E24
    lw a1, 0x40(s1)
    lw v1, 0x44(s1)
    ori v1, v1, 0x40
    sw v1, 0x44(s1)
    lw a1, 0x50(s1)
    andi v1, a1, 0x1
    bnez v1, L00531DC4
    addiu a2, s1, 0x50
    addiu v1, zero, -0x10
    and v1, a1, v1
    sw v1, 0x0(a2)
    ori v1, v1, 0x1
    sw v1, 0x0(a2)
L00531DC4:
    lw a1, 0x40(s1)
    lui v1, 0x300
    and v1, a1, v1
    beql v1, zero, L00531E3C
    lw a1, 0x1C(s2)
    lwc1 $f2, 0xC(s1)
    lui v1, 0x4300
    lwc1 $f0, 0x1C(s1)
    mtc1 v1, $f1
    nop
    mul.s $f0, $f2, $f0
    swc1 $f0, 0xC(s1)
    lwc1 $f2, 0x38(s1)
    c.le.s $f2, $f1
    bc1t L00531E38
    nop
    lwc1 $f0, 0xC(s1)
    nop
    div.s $f0, $f0, $f2
    nop
    swc1 $f0, 0xC(s1)
    b L00531E38
    swc1 $f1, 0x38(s1)
    lw a1, 0x40(s1)
L00531E24:
    lui v1, 0x300
    and v1, a1, v1
    beqz v1, L00531E38
    nop
    sw zero, 0x1C(s1)
L00531E38:
    lw a1, 0x1C(s2)
L00531E3C:
    addiu v1, zero, 0x800
    lw a1, 0x0(a1)
    bne a1, v1, L00531F00
    nop
    lwc1 $f1, 0x1C(s0)
    lui v1, 0x4300
    mtc1 v1, $f0
    nop
    c.eq.s $f0, $f1
    bc1tl L00531EEC
    lw a1, 0x40(s0)
    lw a1, 0x50(s0)
    andi v1, a1, 0x1
    bnez v1, L00531E8C
    addiu a2, s0, 0x50
    addiu v1, zero, -0x10
    and v1, a1, v1
    sw v1, 0x0(a2)
    ori v1, v1, 0x1
    sw v1, 0x0(a2)
L00531E8C:
    lw a1, 0x40(s0)
    lui v1, 0x300
    and v1, a1, v1
    beqz v1, L00531F00
    nop
    lwc1 $f2, 0xC(s0)
    lui v1, 0x4300
    lwc1 $f0, 0x1C(s0)
    mtc1 v1, $f1
    nop
    mul.s $f0, $f2, $f0
    swc1 $f0, 0xC(s0)
    lwc1 $f2, 0x38(s0)
    c.le.s $f2, $f1
    bc1t L00531F00
    nop
    lwc1 $f0, 0xC(s0)
    nop
    div.s $f0, $f0, $f2
    nop
    swc1 $f0, 0xC(s0)
    b L00531F00
    swc1 $f1, 0x38(s0)
    lw a1, 0x40(s0)
L00531EEC:
    lui v1, 0x300
    and v1, a1, v1
    beqz v1, L00531F00
    nop
    sw zero, 0x1C(s0)
L00531F00:
    lw v1, -0x40B8(gp)
L00531F04:
    beql v1, zero, L00531F40
    lw v1, -0x40C0(gp)
    lw a1, 0x34(s2)
    lui v1, 0x80
    and v1, a1, v1
    beql v1, zero, L00531F38
    sw zero, -0x40C0(gp)
    lw v1, -0x40C8(gp)
    lwc1 $f0, -0x40C4(gp)
    sw v1, -0x40C0(gp)
    b L00531F3C
    swc1 $f0, -0x40BC(gp)
    sw zero, -0x40C0(gp)
L00531F38:
    sw zero, -0x40BC(gp)
L00531F3C:
    lw v1, -0x40C0(gp)
L00531F40:
    beql v1, zero, L00532178
    lw a1, 0x34(s2)
    lw v1, 0x3C(s1)
    addiu a3, zero, -0xFF1
    lw a2, 0x3C(s0)
    addiu a1, zero, 0x3
    andi t0, v1, 0xFF0
    and v1, v1, a3
    sw v1, 0x3C(s1)
    srl v1, t0, 4
    andi t0, a2, 0xFF0
    lw a2, 0x3C(s0)
    and a2, a2, a3
    sw a2, 0x3C(s0)
    lw a2, -0x40C0(gp)
    beq a2, a1, L005320E0
    srl t0, t0, 4
    addiu a1, zero, 0x2
    beql a2, a1, L00532000
    lwc1 $f0, -0x40BC(gp)
    addiu a1, zero, 0x1
    beql a2, a1, L00531FA8
    lwc1 $f1, -0x40BC(gp)
    b L0053215C
    sll a1, v1, 4
    lwc1 $f1, -0x40BC(gp)
L00531FA8:
    lui a1, 0x4300
    mtc1 a1, $f2
    lui v1, 0x4F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f2, $f1
    c.le.s $f0, $f1
    bc1tl L00531FE0
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L00531FF4
    nop
    sub.s $f0, $f1, $f0
L00531FE0:
    lui a1, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, a1
L00531FF4:
    b L00532158
    nop
    lwc1 $f0, -0x40BC(gp)
L00532000:
    lui a1, 0x4300
    mtc1 a1, $f1
    bltz v1, L0053201C
    mul.s $f2, $f1, $f0
    mtc1 v1, $f0
    b L00532038
    cvt.s.w $f0, $f0
L0053201C:
    srl a1, v1, 1
    andi v1, v1, 0x1
    or a1, a1, v1
    mtc1 a1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00532038:
    add.s $f1, $f0, $f2
    lui v1, 0x4F00
    mtc1 v1, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L00532068
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L0053207C
    nop
    sub.s $f0, $f1, $f0
L00532068:
    lui a1, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, a1
L0053207C:
    bltzl t0, L00532094
    srl a2, t0, 1
    mtc1 t0, $f0
    b L005320AC
    cvt.s.w $f0, $f0
    srl a2, t0, 1
L00532094:
    andi a1, t0, 0x1
    or a2, a2, a1
    mtc1 a2, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L005320AC:
    add.s $f1, $f0, $f2
    lui a1, 0x4F00
    mtc1 a1, $f0
    nop
    c.le.s $f0, $f1
    bc1t L005320C8
    nop
L005320C8:
    sltiu at, v1, 0x100
    bnez at, L00532158
    nop
    addiu v1, zero, 0xFF
    b L00532158
    nop
L005320E0:
    bltzl v1, L005320F8
    srl a1, v1, 1
    mtc1 v1, $f0
    b L00532110
    cvt.s.w $f2, $f0
    srl a1, v1, 1
L005320F8:
    andi v1, v1, 0x1
    or a1, a1, v1
    mtc1 a1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L00532110:
    lwc1 $f1, -0x40BC(gp)
    lui v1, 0x4F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f2, $f1
    c.le.s $f0, $f1
    bc1tl L00532144
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L00532158
    nop
    sub.s $f0, $f1, $f0
L00532144:
    lui a1, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, a1
L00532158:
    sll a1, v1, 4
L0053215C:
    lw v1, 0x3C(s1)
    or v1, v1, a1
    sw v1, 0x3C(s1)
    lw v1, 0x3C(s0)
    or v1, v1, a1
    sw v1, 0x3C(s0)
    lw a1, 0x34(s2)
L00532178:
    lui v1, 0x40
    and v1, a1, v1
    beql v1, zero, L00532278
    lw a1, 0x34(s2)
    lw a1, -0x40D0(gp)
    addiu v1, zero, 0x3
    beql a1, v1, L00532244
    lwc1 $f1, 0xC(s1)
    addiu v1, zero, 0x2
    beql a1, v1, L005321F4
    lwc1 $f0, 0xC(s1)
    addiu v1, zero, 0x1
    beql a1, v1, L005321BC
    lwc1 $f0, -0x40CC(gp)
    b L00532274
    nop
    lwc1 $f0, -0x40CC(gp)
L005321BC:
    lui a1, 0x437F
    mtc1 a1, $f1
    addiu v1, zero, 0x800
    mul.s $f0, $f1, $f0
    swc1 $f0, 0xC(s1)
    lw a1, 0x1C(s2)
    lw a1, 0x0(a1)
    bne a1, v1, L00532274
    nop
    lwc1 $f0, -0x40CC(gp)
    mul.s $f0, $f1, $f0
    b L00532274
    swc1 $f0, 0xC(s0)
    lwc1 $f0, 0xC(s1)
L005321F4:
    lui a1, 0x437F
    lwc1 $f1, -0x40CC(gp)
    addiu v1, zero, 0x800
    mtc1 zero, $f2
    mtc1 a1, $f3
    nop
    adda.s $f2, $f0
    madd.s $f0, $f3, $f1
    swc1 $f0, 0xC(s1)
    lw a1, 0x1C(s2)
    lw a1, 0x0(a1)
    bne a1, v1, L00532274
    nop
    lwc1 $f0, 0xC(s0)
    lwc1 $f1, -0x40CC(gp)
    adda.s $f2, $f0
    madd.s $f0, $f3, $f1
    b L00532274
    swc1 $f0, 0xC(s0)
    lwc1 $f1, 0xC(s1)
L00532244:
    addiu v1, zero, 0x800
    lwc1 $f0, -0x40CC(gp)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0xC(s1)
    lw a1, 0x1C(s2)
    lw a1, 0x0(a1)
    bne a1, v1, L00532274
    nop
    lwc1 $f1, 0xC(s0)
    lwc1 $f0, -0x40CC(gp)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0xC(s0)
L00532274:
    lw a1, 0x34(s2)
L00532278:
    lui v1, 0x1000
    and v1, a1, v1
    beqz v1, L005323A8
    nop
    blez a0, L005323A8
    daddu v1, zero, zero
    lui t4, 0x8A
    lui a1, 0xDFFF
    daddu t5, s1, zero
    addiu t4, t4, -0x12E0
    addiu t0, zero, 0x1
    addiu t1, zero, 0x2
    mtc1 zero, $f1
    lui a2, 0x2000
    addiu t2, zero, 0x3
    ori a3, a1, 0xFFFF
L005322B8:
    lw a1, 0x0(t4)
    addiu t6, t5, 0x50
    beq a1, t2, L00532320
    addiu t3, t6, 0x8
    beq a1, t1, L005322F8
    nop
    beq a1, t0, L005322E0
    nop
    b L00532340
    nop
L005322E0:
    lwc1 $f0, 0x4(t4)
    swc1 $f0, 0x0(t3)
    lwc1 $f0, 0x8(t4)
    b L00532340
    swc1 $f0, 0x4(t3)
    nop
L005322F8:
    lwc1 $f2, 0x4(t4)
    lwc1 $f0, 0x0(t3)
    add.s $f0, $f0, $f2
    swc1 $f0, 0x0(t3)
    lwc1 $f2, 0x8(t4)
    lwc1 $f0, 0x4(t3)
    add.s $f0, $f0, $f2
    b L00532340
    swc1 $f0, 0x4(t3)
    nop
L00532320:
    lwc1 $f2, 0x0(t3)
    lwc1 $f0, 0x4(t4)
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x0(t3)
    lwc1 $f2, 0x4(t3)
    lwc1 $f0, 0x8(t4)
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x4(t3)
L00532340:
    lw a1, 0x0(t4)
    beqz a1, L00532390
    nop
    lwc1 $f0, 0x8(t6)
    c.eq.s $f1, $f0
    bc1f L00532370
    nop
    lwc1 $f0, 0xC(t6)
    c.eq.s $f1, $f0
    bc1t L00532380
    nop
    nop
L00532370:
    lw a1, 0x0(t6)
    and a1, a1, a3
    b L00532390
    sw a1, 0x0(t6)
L00532380:
    lw a1, 0x0(t6)
    or a1, a1, a2
    sw a1, 0x0(t6)
    nop
L00532390:
    addiu v1, v1, 0x1
    slt a1, v1, a0
    addiu t5, t5, 0x70
    bnez a1, L005322B8
    addiu t4, t4, 0xC
    nop
L005323A8:
    lw a0, 0x34(s2)
    lui v1, 0x100
    and v1, a0, v1
    beql v1, zero, L00532454
    lw a0, 0x34(s2)
    lw a0, 0x50(s1)
    andi v1, a0, 0x400
    beqz v1, L005323FC
    addiu a1, s1, 0x50
    lui v1, 0x8A
    lw v1, -0x12C0(v1)
    bnez v1, L005323F0
    nop
    addiu v1, zero, -0x7F01
    and v1, a0, v1
    sw v1, 0x0(a1)
    ori v1, v1, 0x2000
    sw v1, 0x0(a1)
L005323F0:
    lui v1, 0x8A
    addiu v1, v1, -0x12B0
    sw v1, -0x4260(gp)
L005323FC:
    lw a0, 0x1C(s2)
    addiu v1, zero, 0x800
    lw a0, 0x0(a0)
    bne a0, v1, L00532450
    nop
    lw a0, 0x50(s0)
    andi v1, a0, 0x400
    beqz v1, L00532450
    addiu a1, s0, 0x50
    lui v1, 0x8A
    lw v1, -0x12C0(v1)
    bnez v1, L00532444
    nop
    addiu v1, zero, -0x7F01
    and v1, a0, v1
    sw v1, 0x0(a1)
    ori v1, v1, 0x2000
    sw v1, 0x0(a1)
L00532444:
    lui v1, 0x8A
    addiu v1, v1, -0x12B0
    sw v1, -0x4260(gp)
L00532450:
    lw a0, 0x34(s2)
L00532454:
    lui v1, 0x200
    and v1, a0, v1
    beql v1, zero, L00532514
    lw a0, 0x34(s2)
    lw a0, -0x40B4(gp)
    addiu v1, zero, 0x2
    beql a0, v1, L005324E8
    addiu a1, zero, 0x42
    addiu v1, zero, 0x1
    beql a0, v1, L005324B8
    addiu a1, zero, 0x48
    beql a0, zero, L00532494
    addiu a1, zero, 0x44
    b L00532510
    nop
    addiu a1, zero, 0x44
L00532494:
    addiu v1, zero, 0x800
    sw a1, 0x48(s1)
    lw a0, 0x1C(s2)
    lw a0, 0x0(a0)
    bne a0, v1, L00532510
    nop
    b L00532510
    sw a1, 0x48(s0)
    addiu a1, zero, 0x48
L005324B8:
    addiu v1, zero, 0x800
    sw a1, 0x48(s1)
    lw a0, 0x44(s1)
    ori a0, a0, 0x40
    sw a0, 0x44(s1)
    lw a0, 0x1C(s2)
    lw a0, 0x0(a0)
    bne a0, v1, L00532510
    nop
    b L00532510
    sw a1, 0x48(s0)
    addiu a1, zero, 0x42
L005324E8:
    addiu v1, zero, 0x800
    sw a1, 0x48(s1)
    lw a0, 0x44(s1)
    ori a0, a0, 0x40
    sw a0, 0x44(s1)
    lw a0, 0x1C(s2)
    lw a0, 0x0(a0)
    bne a0, v1, L00532510
    nop
    sw a1, 0x48(s0)
L00532510:
    lw a0, 0x34(s2)
L00532514:
    lui v1, 0x400
    and v1, a0, v1
    beql v1, zero, L0053256C
    lw a0, 0x34(s2)
    lw a2, 0x48(s1)
    addiu v1, zero, 0x800
    lw a1, -0x40A8(gp)
    lw a0, -0x40A4(gp)
    and a1, a2, a1
    or a0, a0, a1
    sw a0, 0x48(s1)
    lw a0, 0x1C(s2)
    lw a0, 0x0(a0)
    bne a0, v1, L00532568
    nop
    lw a1, 0x48(s1)
    lw a0, -0x40A8(gp)
    lw v1, -0x40A4(gp)
    and a0, a1, a0
    or v1, v1, a0
    sw v1, 0x48(s0)
L00532568:
    lw a0, 0x34(s2)
L0053256C:
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L00532590
    ld ra, 0x50(sp)
    lw a0, -0x40B0(gp)
    lw v1, -0x40AC(gp)
    sw a0, -0x425C(gp)
    sw v1, -0x4258(gp)
    ld ra, 0x50(sp)
L00532590:
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

