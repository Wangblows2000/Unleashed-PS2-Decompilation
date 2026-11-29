/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00517130(void);
extern "C" void func_005176C0(void);
extern "C" void func_00517A20(void);
extern "C" void func_00517B50(void);
extern "C" void func_00517C80(void);
extern "C" void func_0051B790(void);
#pragma schedule off
extern "C" asm void func_0051BC80(void) {
    addiu sp, sp, -0xD0
    daddu t0, zero, zero
    cvt.w.s $f0, $f12
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a2, zero
    sq s2, 0x30(sp)
    daddu s3, a3, zero
    sq s1, 0x20(sp)
    daddu a3, a1, zero
    sq s0, 0x10(sp)
    sltiu at, a3, 0x2
    mfc1 v0, $f0
    nop
    dsll32 v0, v0, 16
    swc1 $f20, 0x0(sp)
    bnez at, L0051BD18
    dsra32 v0, v0, 16
    dsll32 a2, v0, 16
    dsra32 a2, a2, 16
    addu v0, t0, a3
L0051BCD8:
    srl v1, v0, 1
    sll v0, v1, 3
    addu v0, a0, v0
    lh v0, 0x0(v0)
    slt v0, a2, v0
    bnez v0, L0051BD00
    nop
    b L0051BD08
    daddu t0, v1, zero
    nop
L0051BD00:
    daddu a3, v1, zero
    nop
L0051BD08:
    subu v0, a3, t0
    sltiu at, v0, 0x2
    beql at, zero, L0051BCD8
    addu v0, t0, a3
L0051BD18:
    sll v0, t0, 3
    addu s2, a0, v0
    addiu v0, a1, -0x1
    slt v0, t0, v0
    bnel v0, zero, L0051BD88
    addiu s1, s2, 0x8
    addiu v0, zero, 0x400
    lh a2, 0x4(s2)
    lh a1, 0x2(s2)
    beq s3, v0, L0051BD68
    lh a3, 0x6(s2)
    addiu v0, zero, 0x100
    beql s3, v0, L0051BD58
    daddu a0, s4, zero
    b L0051BD78
    daddu a0, s4, zero
L0051BD58:
    jal func_00517B50
    nop
    b L0051BD80
    nop
L0051BD68:
    jal func_00517C80
    daddu a0, s4, zero
    b L0051BD80
    nop
L0051BD78:
    jal func_00517A20
    nop
L0051BD80:
    b L0051BF7C
    ld ra, 0x60(sp)
L0051BD88:
    beql t0, zero, L0051BDB0
    daddu a2, s4, zero
    addiu v0, a1, -0x2
    slt at, t0, v0
    beqz at, L0051BDAC
    nop
    addiu a1, s2, -0x8
    b L0051BDC0
    addiu s0, s2, 0x10
L0051BDAC:
    daddu a2, s4, zero
L0051BDB0:
    jal func_0051B790
    daddu a3, s3, zero
    b L0051BF78
    nop
L0051BDC0:
    lh a0, 0x0(s2)
    addiu v0, zero, 0x400
    lh v1, 0x0(s1)
    lh a3, 0x6(a1)
    mtc1 a0, $f0
    lh a2, 0x4(a1)
    cvt.s.w $f0, $f0
    subu v1, v1, a0
    lh a1, 0x2(a1)
    mtc1 v1, $f1
    nop
    cvt.s.w $f1, $f1
    sub.s $f0, $f12, $f0
    div.s $f20, $f0, $f1
    nop
    nop
    beq s3, v0, L0051BE2C
    nop
    addiu v0, zero, 0x100
    beql s3, v0, L0051BE1C
    addiu a0, sp, 0xC0
    b L0051BE3C
    addiu a0, sp, 0xC0
L0051BE1C:
    jal func_00517B50
    nop
    b L0051BE48
    lh a3, 0x6(s2)
L0051BE2C:
    jal func_00517C80
    addiu a0, sp, 0xC0
    b L0051BE44
    nop
L0051BE3C:
    jal func_00517A20
    nop
L0051BE44:
    lh a3, 0x6(s2)
L0051BE48:
    addiu v0, zero, 0x400
    lh a1, 0x2(s2)
    beq s3, v0, L0051BE7C
    lh a2, 0x4(s2)
    addiu v0, zero, 0x100
    beql s3, v0, L0051BE6C
    addiu a0, sp, 0xB0
    b L0051BE8C
    addiu a0, sp, 0xB0
L0051BE6C:
    jal func_00517B50
    nop
    b L0051BE98
    lh a3, 0x6(s1)
L0051BE7C:
    jal func_00517C80
    addiu a0, sp, 0xB0
    b L0051BE94
    nop
L0051BE8C:
    jal func_00517A20
    nop
L0051BE94:
    lh a3, 0x6(s1)
L0051BE98:
    addiu v0, zero, 0x400
    lh a1, 0x2(s1)
    beq s3, v0, L0051BECC
    lh a2, 0x4(s1)
    addiu v0, zero, 0x100
    beql s3, v0, L0051BEBC
    addiu a0, sp, 0xA0
    b L0051BEDC
    addiu a0, sp, 0xA0
L0051BEBC:
    jal func_00517B50
    nop
    b L0051BEE8
    lh a3, 0x6(s0)
L0051BECC:
    jal func_00517C80
    addiu a0, sp, 0xA0
    b L0051BEE4
    nop
L0051BEDC:
    jal func_00517A20
    nop
L0051BEE4:
    lh a3, 0x6(s0)
L0051BEE8:
    addiu v0, zero, 0x400
    lh a1, 0x2(s0)
    beq s3, v0, L0051BF1C
    lh a2, 0x4(s0)
    addiu v0, zero, 0x100
    beql s3, v0, L0051BF0C
    addiu a0, sp, 0x90
    b L0051BF2C
    addiu a0, sp, 0x90
L0051BF0C:
    jal func_00517B50
    nop
    b L0051BF38
    addiu a0, sp, 0x80
L0051BF1C:
    jal func_00517C80
    addiu a0, sp, 0x90
    b L0051BF34
    nop
L0051BF2C:
    jal func_00517A20
    nop
L0051BF34:
    addiu a0, sp, 0x80
L0051BF38:
    addiu a1, sp, 0xC0
    addiu a2, sp, 0xB0
    jal func_00517130
    addiu a3, sp, 0xA0
    addiu a0, sp, 0x70
    addiu a1, sp, 0xB0
    addiu a2, sp, 0xA0
    jal func_00517130
    addiu a3, sp, 0x90
    daddu a0, s4, zero
    addiu a1, sp, 0xB0
    mov.s $f12, $f20
    addiu a2, sp, 0x80
    addiu a3, sp, 0x70
    jal func_005176C0
    addiu t0, sp, 0xA0
L0051BF78:
    ld ra, 0x60(sp)
L0051BF7C:
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

