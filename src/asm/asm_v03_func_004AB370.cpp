/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00216E60(void);
extern "C" void CSDLIB_RCPtr_CSDLIB_CScene_Construct(void);
extern "C" void CSDLIB_RCPtr_CSDLIB_CNode_Construct(void);
extern "C" void func_00218430(void);
extern "C" void func_00218440(void);
extern "C" void func_002184A0(void);
extern "C" void func_00218A10(void);
extern "C" void func_002825F0(void);
extern "C" void func_00287870(void);
extern "C" void func_003400B0(void);
extern "C" void func_00340820(void);
extern "C" void func_00343CA0(void);
extern "C" void func_00344200(void);
extern "C" void func_003444B0(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
extern "C" void func_004AB660(void);
extern "C" void func_004AB670(void);
extern "C" void func_004AB680(void);
extern "C" void func_004AB690(void);
extern "C" void func_004AB6A0(void);
extern "C" void func_0067B168(void);
#pragma schedule off
extern "C" asm void func_004AB370(void) {
    addiu sp, sp, -0xE0
    sd ra, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    addiu a0, s4, 0x210
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    jal func_00216E60
    swc1 $f20, 0x0(sp)
    beql v0, zero, L004AB3E4
    daddu s3, zero, zero
    lwc1 $f12, -0x75C0(gp)
    jal func_00218440
    addiu a0, s4, 0x210
    jal func_0067B168
    nop
    lwc1 $f13, -0x7F0C(gp)
    lui v0, 0x80
    mov.s $f14, $f0
    mtc1 v0, $f12
    jal func_002184A0
    addiu a0, s4, 0x210
    daddu s3, zero, zero
L004AB3E4:
    sll v0, s3, 1
L004AB3E8:
    addu v0, v0, s3
    sll s5, v0, 4
    addu v0, s5, s4
    addiu s2, v0, 0x268
    jal func_00216E60
    daddu a0, s2, zero
    beql v0, zero, L004AB618
    addiu s3, s3, 0x1
    jal func_00218430
    daddu a0, s2, zero
    jal func_004AB6A0
    nop
    jal func_004AB690
    mov.s $f21, $f0
    jal func_004AB680
    mov.s $f20, $f0
    mov.s $f12, $f21
    daddu a0, s2, zero
    mov.s $f13, $f20
    jal func_002184A0
    mov.s $f14, $f0
    addu s1, s4, s5
    lbu v0, 0x28C(s1)
    beqz v0, L004AB580
    addiu s7, s1, 0x28C
    lui a2, 0x80
    addiu a0, sp, 0xC0
    daddu a1, s2, zero
    jal func_00218A10
    addiu a2, a2, 0x2B68
    jal func_004AB670
    addiu a0, sp, 0xC0
    lui a2, 0x80
    daddu a1, v0, zero
    addiu a0, sp, 0xB8
    jal func_00287870
    addiu a2, a2, 0x2B60
    jal func_004AB660
    addiu a0, sp, 0xB8
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0xC8
    lwc1 $f1, 0xC8(sp)
    addiu a0, sp, 0xB8
    lwc1 $f0, 0xCC(sp)
    addiu a1, zero, -0x1
    swc1 $f1, 0xD8(sp)
    jal CSDLIB_RCPtr_CSDLIB_CNode_Construct
    swc1 $f0, 0xDC(sp)
    addiu a0, sp, 0xC0
    jal CSDLIB_RCPtr_CSDLIB_CScene_Construct
    addiu a1, zero, -0x1
    daddu s0, s1, zero
    lw a0, 0x518(s4)
    lw a1, 0x280(s0)
    lbu v0, 0x28E(s0)
    sll a1, a1, 1
    addu a0, a0, a1
    lb a1, 0x0(a0)
    lb a2, 0x1(a0)
    beqz v0, L004AB4EC
    addiu v1, s0, 0x28E
    sb zero, 0x0(v1)
    addiu a1, zero, 0x7
    addiu a2, zero, 0x1E
L004AB4EC:
    lw a0, 0x554(s4)
    lwc1 $f12, 0xD8(sp)
    mtc1 zero, $f14
    addiu a3, zero, -0x1
    lwc1 $f13, 0xDC(sp)
    daddu t0, zero, zero
    mov.s $f15, $f14
    jal func_00340820
    daddu t1, zero, zero
    jal func_0047D8A0
    sw v0, 0x288(s1)
    jal func_0047DAA0
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L004AB55C
    lw a1, 0x288(s0)
    lw a1, 0x288(s0)
    lwc1 $f12, -0x5890(gp)
    lw a0, 0x554(s4)
    jal func_003444B0
    addiu s6, s0, 0x288
    lwc1 $f12, -0x588C(gp)
    lw a0, 0x554(s4)
    jal func_00344200
    lw a1, 0x0(s6)
    b L004AB580
    sb zero, 0x0(s7)
L004AB55C:
    lwc1 $f12, -0x5888(gp)
    lw a0, 0x554(s4)
    jal func_003444B0
    addiu s6, s0, 0x288
    lwc1 $f12, -0x5884(gp)
    lw a0, 0x554(s4)
    jal func_00344200
    lw a1, 0x0(s6)
    sb zero, 0x0(s7)
L004AB580:
    lbu v0, 0x28D(s1)
    beqz v0, L004AB614
    addiu s0, s1, 0x28D
    lui a2, 0x80
    daddu a1, s2, zero
    addiu a0, sp, 0xA8
    jal func_00218A10
    addiu a2, a2, 0x2B50
    jal func_004AB670
    addiu a0, sp, 0xA8
    lui a2, 0x80
    daddu a1, v0, zero
    addiu a0, sp, 0xA0
    jal func_00287870
    addiu a2, a2, 0x2B48
    jal func_004AB660
    addiu a0, sp, 0xA0
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0xB0
    lwc1 $f1, 0xB0(sp)
    addiu a0, sp, 0xA0
    lwc1 $f0, 0xB4(sp)
    addiu a1, zero, -0x1
    swc1 $f1, 0xD0(sp)
    jal CSDLIB_RCPtr_CSDLIB_CNode_Construct
    swc1 $f0, 0xD4(sp)
    addiu a0, sp, 0xA8
    jal CSDLIB_RCPtr_CSDLIB_CScene_Construct
    addiu a1, zero, -0x1
    addu v0, s4, s5
    lw a1, 0x288(v0)
    lwc1 $f12, 0xD0(sp)
    lwc1 $f13, 0xD4(sp)
    jal func_00343CA0
    lw a0, 0x554(s4)
    sb zero, 0x0(s0)
L004AB614:
    addiu s3, s3, 0x1
L004AB618:
    slti v0, s3, 0xE
    bnel v0, zero, L004AB3E8
    sll v0, s3, 1
    jal func_003400B0
    lw a0, 0x554(s4)
    ld ra, 0x90(sp)
    lwc1 $f21, 0x4(sp)
    lq s7, 0x80(sp)
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

