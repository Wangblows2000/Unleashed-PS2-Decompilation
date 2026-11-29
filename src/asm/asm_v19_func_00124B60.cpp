/* ASM FALLBACK: 3 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001233F0(void);
extern "C" void func_001234F0(void);
extern "C" void func_00124960(void);
extern "C" void func_00124970(void);
extern "C" void func_00124EC0(void);
extern "C" void func_00126930(void);
extern "C" void func_00126AE0(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00136F20(void);
extern "C" void func_00137050(void);
extern "C" void func_00138220(void);
extern "C" void func_0013C050(void);
#pragma schedule off
extern "C" asm void func_00124B60(void) {
    addiu sp, sp, -0x90
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_001233F0
    sq s0, 0x0(sp)
L00124B88:
    lw a0, 0x0(s2)
L00124B8C:
    addiu v1, zero, 0x137
    beql a0, v1, L00124CAC
    lui a2, 0x76
    addiu v1, zero, 0x118
    beql a0, v1, L00124C90
    lui a2, 0x76
    addiu v1, zero, 0x10E
    beql a0, v1, L00124BB8
    lw a0, 0x4(s2)
    b L00124CC8
    addiu v1, zero, 0x10F
L00124BB8:
    jal func_00137050
    nop
    lw a0, 0x4(s2)
    daddu s3, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    daddu s1, v0, zero
    addiu a1, zero, 0x2B
    daddu a2, s1, zero
    daddu a3, zero, zero
    daddu t0, s3, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s2)
    beq s1, s3, L00124C1C
    daddu s0, v0, zero
    lw a0, 0x4(s2)
    daddu a3, s3, zero
    addiu a1, zero, 0xA
    daddu a2, s1, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00124C1C:
    jal func_00126AE0
    daddu a0, s2, zero
    jal func_00124EC0
    daddu a0, s2, zero
    jal func_00124960
    lw a0, 0x4(s2)
    jal func_00137050
    lw a0, 0x4(s2)
    beql s1, v0, L00124C64
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu a2, s1, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s2)
L00124C64:
    jal func_00124960
    nop
    jal func_00124970
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    subu a3, v0, s0
    daddu a1, s0, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    b L00124B8C
    lw a0, 0x0(s2)
L00124C90:
    daddu a0, s2, zero
    addiu a1, zero, 0x29
    addiu a2, a2, -0x5740
    jal func_001234F0
    daddu a3, zero, zero
    b L00124B88
    nop
L00124CAC:
    daddu a0, s2, zero
    addiu a1, zero, 0x2A
    addiu a2, a2, -0x5730
    jal func_001234F0
    daddu a3, zero, zero
    b L00124B88
    nop
L00124CC8:
    bne a0, v1, L00124E94
    nop
    jal func_00137050
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu s3, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    daddu s0, v0, zero
    addiu v0, zero, 0x2C
    addiu a1, sp, 0x88
    sb v0, 0x8C(sp)
    sb s0, 0x8D(sp)
    sw zero, 0x88(sp)
    sb s3, 0x8E(sp)
    jal func_00138220
    sb zero, 0x8F(sp)
    lw a0, 0x4(s2)
    lw v0, 0x64(a0)
    beq s0, s3, L00124D40
    addiu s1, v0, -0x1
    addiu v0, zero, 0xA
    addiu a1, sp, 0x80
    sb v0, 0x84(sp)
    sw s3, 0x80(sp)
    sb s0, 0x85(sp)
    sb zero, 0x86(sp)
    jal func_00138220
    sb zero, 0x87(sp)
L00124D40:
    jal func_0013C050
    addiu a0, s2, 0x10
    sw v0, 0x0(s2)
    jal func_00124EC0
    daddu a0, s2, zero
    lw v1, 0x0(s2)
    addiu v0, zero, 0x10F
    bnel v1, v0, L00124E38
    lw v0, 0x4(s2)
    jal func_00137050
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu s5, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    daddu s4, v0, zero
    addiu a1, zero, 0x2C
    daddu a2, s4, zero
    daddu a3, zero, zero
    daddu t0, s5, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s2)
    beq s4, s5, L00124DC8
    daddu s3, v0, zero
    lw a0, 0x4(s2)
    daddu a3, s5, zero
    addiu a1, zero, 0xA
    daddu a2, s4, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00124DC8:
    jal func_00126AE0
    daddu a0, s2, zero
    jal func_00124B60
    daddu a0, s2, zero
    jal func_00124960
    lw a0, 0x4(s2)
    jal func_00137050
    lw a0, 0x4(s2)
    beql s4, v0, L00124E10
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu a2, s4, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s2)
L00124E10:
    jal func_00124960
    nop
    jal func_00124970
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    subu a3, v0, s3
    daddu a1, s3, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw v0, 0x4(s2)
L00124E38:
    sb zero, 0xCC(v0)
    jal func_00137050
    lw a0, 0x4(s2)
    beql s0, v0, L00124E74
    lw v0, 0x4(s2)
    lw a0, 0x4(s2)
    addiu v1, zero, 0xA
    addiu a1, sp, 0x78
    sb v1, 0x7C(sp)
    sw v0, 0x78(sp)
    sb s0, 0x7D(sp)
    sb zero, 0x7E(sp)
    jal func_00138220
    sb zero, 0x7F(sp)
    lw v0, 0x4(s2)
L00124E74:
    daddu a1, s1, zero
    addiu a2, zero, 0x1
    sb zero, 0xCC(v0)
    lw a0, 0x4(s2)
    lw v0, 0x64(a0)
    addiu v0, v0, -0x1
    jal func_00136CC0
    subu a3, v0, s1
L00124E94:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

