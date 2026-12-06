/* ASM FALLBACK: 3 C attempts did not reproduce the original */
#include "common.h"
extern "C" void Matrix4_Multiply(void);
extern "C" void func_0051E4D0(void);
extern "C" void func_0051E4E0(void);
extern "C" void func_00520A90(void);
extern "C" void func_00520B00(void);
extern "C" void func_00522DF0(void);
extern "C" void func_005254D0(void);
extern "C" void func_00536390(void);
extern "C" void func_00536420(void);
extern "C" void func_00536740(void);
extern "C" void func_00536940(void);
extern "C" void func_00536A60(void);
extern "C" void func_005371C0(void);
#pragma schedule off
extern "C" asm void func_00526050(void) {
    addiu sp, sp, -0xC0
    lui v0, 0x4300
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, a3, zero
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    sq s0, 0x10(sp)
    addiu a0, zero, 0x1A
    swc1 $f20, 0x0(sp)
    daddu a1, zero, zero
    mtc1 v0, $f20
    daddu s1, zero, zero
    jal func_005371C0
    daddu s0, zero, zero
    lui v0, 0x8A
    lui v1, 0x8A
    sw zero, -0x36E0(v0)
    addiu a0, zero, 0x8
    lui v0, 0x8A
    sw zero, -0x36D0(v1)
    sw zero, -0x36CC(v0)
    addiu v1, zero, 0x1
    lui v0, 0x77
    bne s3, v1, L005260F8
    sw a0, -0x48FC(v0)
    lui v0, 0x8A
    ori a0, a0, 0x40
    sw v1, -0x36E0(v0)
    addiu a1, zero, 0x40
    lui v1, 0x77
    lui v0, 0x8A
    sw a0, -0x48FC(v1)
    lw v1, -0x56D0(gp)
    sw a1, -0x36D0(v0)
    lui v0, 0x77
    sw v1, -0x48F8(v0)
L005260F8:
    addiu a0, zero, 0x2
    beq s5, a0, L00526140
    nop
    addiu a0, zero, 0x1
    beq s5, a0, L00526118
    nop
    b L00526168
    lui v0, 0x8A
L00526118:
    lui v0, 0x8A
    lw v0, -0x36A8(v0)
    beql v0, a0, L00526188
    addiu v0, zero, 0x3
    jal func_00536420
    nop
    addiu v1, zero, 0x1
    lui v0, 0x8A
    b L00526184
    sw v1, -0x36A8(v0)
L00526140:
    lui v0, 0x8A
    lw v0, -0x36A8(v0)
    beq v0, a0, L00526184
    nop
    jal func_00536420
    nop
    addiu v1, zero, 0x2
    lui v0, 0x8A
    b L00526184
    sw v1, -0x36A8(v0)
L00526168:
    lw v0, -0x36A8(v0)
    beqz v0, L00526184
    nop
    jal func_00536420
    daddu a0, zero, zero
    lui v0, 0x8A
    sw zero, -0x36A8(v0)
L00526184:
    addiu v0, zero, 0x3
L00526188:
    beq s4, v0, L005261B4
    nop
    addiu v0, zero, 0x4
    beq s4, v0, L005261B4
    nop
    addiu v1, zero, 0x1
    bne s4, v1, L00526278
    nop
    lw v0, -0x41D0(gp)
    bne v0, v1, L00526278
    nop
L005261B4:
    lui v0, 0x77
    ld a2, -0x41C8(gp)
    lw a3, -0x48FC(v0)
    lui v1, 0x77
    addiu a1, zero, 0x20
    addiu a0, zero, 0x2
    lui v0, 0x77
    ori a3, a3, 0x10
    addiu v0, v0, -0x48F0
    sw a3, -0x48FC(v1)
    sw a1, 0x0(v0)
    bne s2, a0, L00526208
    sh a2, 0x4(v0)
    addiu v1, zero, 0x1
    bnel s3, v1, L00526200
    ori v1, a1, 0x8
    ori v1, a1, 0x4
    b L00526224
    sw v1, 0x0(v0)
L00526200:
    b L00526224
    sw v1, 0x0(v0)
L00526208:
    lw v1, -0x41DC(gp)
    bnel v1, zero, L00526220
    ori v1, a1, 0x2
    ori v1, a1, 0x1
    b L00526224
    sw v1, 0x0(v0)
L00526220:
    sw v1, 0x0(v0)
L00526224:
    lw v1, -0x41E4(gp)
    lw a0, -0x41D0(gp)
    bnez a0, L00526244
    sh v1, 0x6(v0)
    lw v1, 0x0(v0)
    ori v1, v1, 0x100
    b L00526278
    sw v1, 0x0(v0)
L00526244:
    addiu v1, zero, 0x1
    bne a0, v1, L00526278
    nop
    lw v1, 0x0(v0)
    lui a0, 0x77
    addiu a0, a0, -0x49F0
    ori v1, v1, 0x400
    jal func_0051E4D0
    sw v1, 0x0(v0)
    lui a0, 0x8A
    addiu a1, zero, 0x2
    jal func_0051E4E0
    addiu a0, a0, -0x33D0
L00526278:
    lui v0, 0x77
    lui v1, 0x77
    lw a0, -0x7358(v0)
    lui v0, 0x77
    lw v0, -0x737C(v0)
    beqz v0, L0052629C
    sw a0, -0x4904(v1)
    b L005262A0
    daddu a0, zero, zero
L0052629C:
    lui a0, 0x1
L005262A0:
    lui v0, 0x77
    addiu v1, zero, 0x4
    beq s4, v1, L005264A8
    sw a0, -0x4900(v0)
    addiu v0, zero, 0x2
    beq s4, v0, L005264A8
    nop
    addiu v0, zero, 0x3
    beql s4, v0, L005262F0
    addiu v0, zero, 0x2
    addiu v1, zero, 0x1
    beql s4, v1, L005262DC
    lw v0, -0x41D0(gp)
    b L005264BC
    nop
L005262DC:
    beq v0, v1, L005262EC
    nop
    lui v0, 0x437F
    mtc1 v0, $f20
L005262EC:
    addiu v0, zero, 0x2
L005262F0:
    beql s2, v0, L00526308
    lwc1 $f0, -0x56BC(gp)
    beql s2, zero, L00526320
    addiu s1, zero, 0x1
    b L00526324
    daddu a0, s1, zero
L00526308:
    lui v1, 0x437F
    mtc1 v1, $f1
    lui v0, 0x77
    addiu s0, zero, 0x1
    mul.s $f0, $f1, $f0
    swc1 $f0, -0x4934(v0)
L00526320:
    daddu a0, s1, zero
L00526324:
    jal func_00520A90
    nop
    lui v0, 0x8A
    beqz s1, L00526398
    sw s1, -0x36A0(v0)
    lui v0, 0x77
    lui v1, 0x77
    sw zero, -0x493C(v0)
    lui a1, 0x77
    lui v0, 0x77
    sw zero, -0x4940(v1)
    lwc1 $f1, -0x4A10(v0)
    lui v1, 0x77
    sw zero, -0x4938(v1)
    lui a0, 0x77
    lui a2, 0x77
    lui v1, 0x77
    lui v0, 0x77
    lwc1 $f0, -0x4A0C(v0)
    mul.s $f1, $f1, $f20
    lui v0, 0x77
    sw zero, -0x4934(v0)
    mul.s $f0, $f0, $f20
    swc1 $f0, -0x492C(a1)
    lwc1 $f0, -0x4A08(a0)
    swc1 $f1, -0x4930(a2)
    mul.s $f0, $f0, $f20
    b L00526410
    swc1 $f0, -0x4928(v1)
L00526398:
    lui v0, 0x77
    lui t1, 0x77
    lwc1 $f1, -0x4A10(v0)
    lui t2, 0x77
    lwc1 $f2, -0x4A08(t1)
    lui a1, 0x77
    lui t3, 0x77
    lui a0, 0x77
    lui v0, 0x77
    lui a3, 0x77
    lwc1 $f0, -0x4A0C(v0)
    lui v1, 0x77
    mul.s $f1, $f1, $f20
    lui t0, 0x77
    lui a2, 0x77
    lui v0, 0x77
    mul.s $f0, $f0, $f20
    swc1 $f0, -0x493C(t2)
    lwc1 $f0, -0x49FC(a1)
    swc1 $f1, -0x4940(t3)
    lwc1 $f1, -0x4A00(a3)
    mul.s $f0, $f0, $f20
    swc1 $f0, -0x492C(a0)
    lwc1 $f0, -0x49F8(v1)
    mul.s $f2, $f2, $f20
    mul.s $f1, $f1, $f20
    mul.s $f0, $f0, $f20
    swc1 $f2, -0x4938(t0)
    swc1 $f1, -0x4930(a2)
    swc1 $f0, -0x4928(v0)
L00526410:
    beqz s0, L0052643C
    nop
    jal func_00520B00
    daddu a0, s0, zero
    lui v1, 0x8A
    lui v0, 0x8A
    lw v1, -0x36CC(v1)
    sw s0, -0x36A4(v0)
    lui v0, 0x8A
    ori v1, v1, 0x100
    sw v1, -0x36CC(v0)
L0052643C:
    lui a0, 0x77
    jal func_00536390
    addiu a0, a0, -0x4940
    lui v1, 0x8A
    lui v0, 0x8A
    lw v1, -0x36CC(v1)
    ori v1, v1, 0x800
    beqz s1, L00526470
    sw v1, -0x36CC(v0)
    jal func_00536940
    nop
    b L005264BC
    nop
L00526470:
    lui a1, 0x77
    lui a2, 0x8A
    addiu a0, sp, 0x80
    addiu a1, a1, -0x7410
    jal Matrix4_Multiply
    addiu a2, a2, -0x33D0
    daddu a0, zero, zero
    jal func_00536A60
    addiu a1, sp, 0x80
    daddu a0, zero, zero
    jal func_00536740
    addiu a1, zero, 0x2
    b L005264BC
    nop
L005264A8:
    lui v1, 0x8A
    lui v0, 0x8A
    lw v1, -0x36CC(v1)
    ori v1, v1, 0x1000
    sw v1, -0x36CC(v0)
L005264BC:
    lui a0, 0x87
    jal func_005254D0
    addiu a0, a0, 0x28B8
    lui v0, 0x8A
    lui v1, 0x8A
    lw a3, -0x36CC(v0)
    lui a1, 0x8A
    lw v1, -0x36C8(v1)
    lui a2, 0x8A
    addiu a0, sp, 0x80
    addiu a1, a1, -0x3920
    lui v0, 0x8A
    addiu a2, a2, -0x33D0
    or v1, a3, v1
    jal Matrix4_Multiply
    sw v1, -0x36CC(v0)
    addiu a0, zero, 0x1
    jal func_00536A60
    addiu a1, sp, 0x80
    lui v0, 0x8A
    jal func_00522DF0
    lw a0, -0x36CC(v0)
    addiu a1, zero, 0x1
    addiu a0, zero, 0x4
    sw zero, -0x41A4(gp)
    sw a1, -0x41A8(gp)
    sw s4, -0x41B0(gp)
    beq s4, a0, L00526570
    sw a1, -0x4194(gp)
    addiu v1, zero, 0x3
    beql s4, v1, L00526568
    addiu v1, zero, 0x8
    addiu v1, zero, 0x2
    beql s4, v1, L00526560
    sw a0, -0x4198(gp)
    beql s4, a1, L00526558
    addiu v1, zero, 0x6
    b L0052657C
    ld ra, 0x70(sp)
L00526558:
    b L00526578
    sw v1, -0x4198(gp)
L00526560:
    b L00526578
    sw zero, -0x4194(gp)
L00526568:
    b L00526578
    sw v1, -0x4198(gp)
L00526570:
    addiu v1, zero, 0x6
    sw v1, -0x4198(gp)
L00526578:
    ld ra, 0x70(sp)
L0052657C:
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

