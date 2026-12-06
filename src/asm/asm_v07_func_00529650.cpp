/* ASM FALLBACK: C attempts did not reproduce the original (float register allocation of add.s) */
#include "common.h"
extern "C" void func_00518150(void);
extern "C" void func_005181C0(void);
extern "C" void func_00518200(void);
extern "C" void func_00518230(void);
extern "C" void func_005182D0(void);
extern "C" void func_005182E0(void);
extern "C" void func_00518310(void);
extern "C" void Matrix4_Multiply(void);
extern "C" void func_00518850(void);
extern "C" void func_005188A0(void);
extern "C" void func_00518910(void);
extern "C" void func_00518AB0(void);
extern "C" void func_00520C30(void);
extern "C" void func_00529970(void);
extern "C" void func_00529A20(void);
extern "C" void func_00529BE0(void);
#pragma schedule off
extern "C" asm void func_00529650(void) {
    addiu sp, sp, -0x150
    sd ra, 0x80(sp)
    sq s5, 0x70(sp)
    sq s4, 0x60(sp)
    daddu s5, a0, zero
    sq s3, 0x50(sp)
    daddu s4, a1, zero
    sq s2, 0x40(sp)
    daddu s3, a2, zero
    sq s1, 0x30(sp)
    daddu s2, a3, zero
    sq s0, 0x20(sp)
    daddu s1, t0, zero
    swc1 $f25, 0x14(sp)
    daddu s0, t1, zero
    swc1 $f24, 0x10(sp)
    addiu a0, sp, 0x130
    swc1 $f23, 0xC(sp)
    daddu a1, s1, zero
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    mov.s $f20, $f12
    jal func_005182D0
    mov.s $f25, $f13
    addiu a0, sp, 0xF0
    jal func_00518310
    daddu a1, s5, zero
    addiu a0, sp, 0x130
    addiu a1, sp, 0xF0
    jal func_00518230
    daddu a2, a0, zero
    jal func_005181C0
    addiu a0, sp, 0x130
    mov.s $f22, $f0
    daddu a0, s5, zero
    jal func_00529970
    addiu a1, sp, 0x130
    lwc1 $f24, 0x0(s4)
    lui v0, 0x3F80
    mtc1 v0, $f13
    daddu a0, s4, zero
    lwc1 $f23, 0x0(s2)
    daddu a1, s4, zero
    div.s $f12, $f13, $f24
    nop
    nop
    jal func_00518850
    mov.s $f14, $f13
    lui v0, 0x3F80
    daddu a0, s2, zero
    mtc1 v0, $f13
    daddu a1, s2, zero
    div.s $f12, $f13, $f23
    nop
    nop
    jal func_00518850
    mov.s $f14, $f13
    mul.s $f23, $f23, $f24
    addiu a0, sp, 0x14C
    addiu a1, sp, 0x148
    addiu a2, sp, 0x144
    addiu a3, sp, 0x140
    mul.s $f20, $f20, $f24
    mul.s $f21, $f25, $f23
    mov.s $f13, $f22
    mov.s $f12, $f20
    jal func_00529A20
    mov.s $f14, $f21
    daddu a2, s4, zero
    daddu a0, s5, zero
    jal Matrix4_Multiply
    daddu a1, s5, zero
    beql s0, zero, L00529794
    lwc1 $f0, 0x14C(sp)
    lwc1 $f12, 0x14C(sp)
    lwc1 $f13, 0x148(sp)
    jal func_00529BE0
    daddu a0, s5, zero
    b L005297A8
    daddu a0, s3, zero
L00529794:
    daddu a0, s5, zero
    lwc1 $f13, 0x148(sp)
    jal func_00529BE0
    neg.s $f12, $f0
    daddu a0, s3, zero
L005297A8:
    jal func_005182E0
    daddu a1, s5, zero
    mtc1 zero, $f13
    daddu a0, s3, zero
    daddu a1, s5, zero
    mov.s $f12, $f20
    jal func_005188A0
    mov.s $f14, $f13
    beql s0, zero, L005297F0
    lwc1 $f0, 0x140(sp)
    lwc1 $f1, 0x144(sp)
    daddu a0, s3, zero
    lwc1 $f0, 0x140(sp)
    neg.s $f12, $f1
    jal func_00529BE0
    neg.s $f13, $f0
    b L00529804
    sw zero, 0x30(s2)
L005297F0:
    daddu a0, s3, zero
    lwc1 $f12, 0x144(sp)
    jal func_00529BE0
    neg.s $f13, $f0
    sw zero, 0x30(s2)
L00529804:
    daddu a0, s3, zero
    sw zero, 0x34(s2)
    daddu a1, s3, zero
    daddu a2, s2, zero
    jal Matrix4_Multiply
    sw zero, 0x38(s2)
    jal func_00520C30
    addiu a0, sp, 0xB0
    addiu a0, sp, 0xB0
    jal func_00518AB0
    daddu a1, s1, zero
    daddu a0, s1, zero
    jal func_00518AB0
    daddu a1, s3, zero
    add.s $f21, $f20, $f21
    c.le.s $f22, $f21
    bc1tl L005298CC
    daddu a0, s1, zero
    addiu a0, sp, 0xA0
    jal func_005182D0
    daddu a1, s5, zero
    addiu a0, sp, 0x90
    jal func_005182D0
    daddu a1, s3, zero
    neg.s $f0, $f25
    addiu a0, sp, 0xA0
    mul.s $f12, $f0, $f23
    jal func_00518200
    daddu a1, a0, zero
    addiu a0, sp, 0x90
    mov.s $f12, $f21
    jal func_00518200
    daddu a1, a0, zero
    addiu a0, sp, 0x130
    addiu a1, sp, 0xA0
    jal func_00518150
    addiu a2, sp, 0x90
    lui v0, 0x3F80
    addiu a0, sp, 0x130
    mtc1 v0, $f0
    daddu a1, a0, zero
    div.s $f12, $f0, $f20
    nop
    nop
    jal func_00518200
    nop
    daddu a0, s1, zero
    jal func_00518910
    addiu a1, sp, 0x130
    daddu a0, s1, zero
L005298CC:
    daddu a1, s1, zero
    jal Matrix4_Multiply
    addiu a2, sp, 0xB0
    lui v0, 0x3F80
    daddu a0, s5, zero
    mtc1 v0, $f13
    daddu a1, s5, zero
    mov.s $f12, $f24
    jal func_00518850
    mov.s $f14, $f13
    lui v0, 0x3F80
    daddu a0, s3, zero
    mtc1 v0, $f13
    daddu a1, s3, zero
    mov.s $f12, $f23
    jal func_00518850
    mov.s $f14, $f13
    lui v0, 0x3F80
    daddu a0, s1, zero
    mtc1 v0, $f13
    daddu a1, s1, zero
    mov.s $f12, $f23
    jal func_00518850
    mov.s $f14, $f13
    ld ra, 0x80(sp)
    lwc1 $f25, 0x14(sp)
    lq s5, 0x70(sp)
    lwc1 $f24, 0x10(sp)
    lq s4, 0x60(sp)
    lwc1 $f23, 0xC(sp)
    lq s3, 0x50(sp)
    lwc1 $f22, 0x8(sp)
    lq s2, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x20(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on

