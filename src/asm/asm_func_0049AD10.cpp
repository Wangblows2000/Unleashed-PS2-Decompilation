/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00100740(void);
extern "C" void func_00167510(void);
extern "C" void func_001C57E0(void);
extern "C" void func_001E1E40(void);
extern "C" void func_001E98B0(void);
extern "C" void func_0049C900(void);
extern "C" void func_0049EB10(void);
extern "C" void func_004A0020(void);
#pragma schedule off
extern "C" asm void func_0049AD10(void) {
    addiu sp, sp, -0x60
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    lw s0, 0x170(a0)
    lui a1, 0x80
    addiu a1, a1, 0xD30
    jal func_00100740
    addiu a0, s1, 0x50
    bnel v0, zero, L0049ADEC
    lui a1, 0x80
    lw a0, 0x14D8(s0)
    addiu a1, sp, 0x5C
    addiu a2, sp, 0x58
    jal func_00167510
    addiu a3, zero, 0x142
    beql v0, zero, L0049ADDC
    lw a1, -0x46E0(gp)
    jal func_001E98B0
    lw a0, 0x5C(sp)
    bltzl v0, L0049AD80
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0049AD98
    cvt.s.w $f2, $f0
L0049AD80:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0049AD98:
    lwc1 $f1, 0x58(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L0049ADC8
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a1, $f0
    b L0049ADDC
    nop
L0049ADC8:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    nop
    or a1, a1, v0
L0049ADDC:
    jal func_004A0020
    daddu a0, s0, zero
    b L0049AF68
    daddu a0, s2, zero
L0049ADEC:
    addiu a0, s1, 0x50
    jal func_00100740
    addiu a1, a1, 0xD40
    bnel v0, zero, L0049AE14
    lui a1, 0x80
    daddu a0, s0, zero
    jal func_004A0020
    daddu a1, zero, zero
    b L0049AF64
    nop
L0049AE14:
    addiu a0, s1, 0x50
    jal func_00100740
    addiu a1, a1, 0xD50
    bnel v0, zero, L0049AECC
    lw a0, 0x14D8(s0)
    lw a0, 0x14D8(s0)
    addiu a1, sp, 0x54
    addiu a2, sp, 0x50
    jal func_00167510
    addiu a3, zero, 0x141
    beql v0, zero, L0049AEBC
    lw a1, -0x46E0(gp)
    jal func_001E98B0
    lw a0, 0x54(sp)
    bltzl v0, L0049AE60
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0049AE78
    cvt.s.w $f2, $f0
L0049AE60:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0049AE78:
    lwc1 $f1, 0x50(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L0049AEA8
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a1, $f0
    b L0049AEBC
    nop
L0049AEA8:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    nop
    or a1, a1, v0
L0049AEBC:
    jal func_004A0020
    daddu a0, s0, zero
    b L0049AF64
    nop
L0049AECC:
    addiu a1, sp, 0x4C
    addiu a2, sp, 0x48
    jal func_00167510
    addiu a3, zero, 0x140
    beql v0, zero, L0049AF5C
    lw a1, -0x46E0(gp)
    jal func_001E98B0
    lw a0, 0x4C(sp)
    bltzl v0, L0049AF00
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0049AF18
    cvt.s.w $f2, $f0
L0049AF00:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0049AF18:
    lwc1 $f1, 0x48(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L0049AF48
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a1, $f0
    b L0049AF5C
    nop
L0049AF48:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    nop
    or a1, a1, v0
L0049AF5C:
    jal func_004A0020
    daddu a0, s0, zero
L0049AF64:
    daddu a0, s2, zero
L0049AF68:
    jal func_001C57E0
    nop
    lw a1, 0x10(s1)
    daddu a0, v0, zero
    addiu a2, s1, 0x20
    jal func_001E1E40
    addiu a3, s1, 0x30
    andi v1, v0, 0xFF
    beql v1, zero, L0049B044
    ld ra, 0x30(sp)
    lui a1, 0x80
    addiu a0, s1, 0x50
    jal func_00100740
    addiu a1, a1, 0xD30
    bnel v0, zero, L0049AFC4
    lui a1, 0x80
    lui v0, 0x3F80
    daddu a0, s0, zero
    mtc1 v0, $f12
    jal func_0049C900
    addiu a1, zero, 0x6
    b L0049B01C
    nop
L0049AFC4:
    addiu a0, s1, 0x50
    jal func_00100740
    addiu a1, a1, 0xD40
    beqz v0, L0049B01C
    nop
    lui a1, 0x80
    addiu a0, s1, 0x50
    jal func_00100740
    addiu a1, a1, 0xD50
    bnel v0, zero, L0049B00C
    lui v0, 0x3F80
    lui v0, 0x3F80
    daddu a0, s0, zero
    mtc1 v0, $f12
    jal func_0049C900
    addiu a1, zero, 0x7
    b L0049B01C
    nop
L0049B00C:
    daddu a0, s0, zero
    mtc1 v0, $f12
    jal func_0049C900
    addiu a1, zero, 0x6
L0049B01C:
    lui a1, 0x80
    addiu a0, s1, 0x50
    jal func_00100740
    addiu a1, a1, 0xD50
    bnez v0, L0049B040
    nop
    daddu a0, s0, zero
    jal func_0049EB10
    addiu a1, zero, 0x1
L0049B040:
    ld ra, 0x30(sp)
L0049B044:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

