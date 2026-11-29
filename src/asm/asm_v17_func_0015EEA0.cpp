/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0015F2B0(void);
extern "C" void func_0015FA70(void);
extern "C" void func_0015FAD0(void);
extern "C" void func_001602B0(void);
extern "C" void func_00160AF0(void);
extern "C" void func_00161620(void);
extern "C" void func_00161640(void);
extern "C" void func_00161750(void);
#pragma schedule off
extern "C" asm void func_0015EEA0(void) {
    addiu sp, sp, -0x90
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    sw a1, 0x7C(sp)
    lw v1, 0x1E8(a0)
    beqz v1, L0015F1C0
    daddu s4, a0, zero
    beql a2, zero, L0015F004
    lw v1, 0x1E8(s4)
    beql v1, zero, L0015EF1C
    daddu s0, zero, zero
    addiu v0, zero, -0x1
    beq a1, v0, L0015EF18
    nop
    bltz a1, L0015EF18
    nop
    lw v0, 0x1EC(s4)
    sltu at, a1, v0
    beqz at, L0015EF18
    nop
    sll v0, a1, 2
    addu v0, v1, v0
    b L0015EF1C
    lw s0, 0x0(v0)
L0015EF18:
    daddu s0, zero, zero
L0015EF1C:
    beql s0, zero, L0015EFFC
    lw a1, 0x34(s0)
    jal func_001602B0
    addiu a0, s4, 0x228
    b L0015EFF0
    addiu a1, zero, -0x1
L0015EF34:
    beql a0, a1, L0015EF98
    lw a0, 0xC(s0)
    lwc1 $f1, 0x8(s0)
    c.lt.s $f1, $f0
    bc1f L0015EF94
    nop
    lw v1, 0x1E8(s4)
    beql v1, zero, L0015EF8C
    daddu s0, zero, zero
    beq a0, a1, L0015EF88
    nop
    bltz a0, L0015EF88
    nop
    lw v0, 0x1EC(s4)
    sltu at, a0, v0
    beqz at, L0015EF88
    nop
    sll v0, a0, 2
    addu v0, v1, v0
    b L0015EF8C
    lw s0, 0x0(v0)
L0015EF88:
    daddu s0, zero, zero
L0015EF8C:
    b L0015EFF0
    nop
L0015EF94:
    lw a0, 0xC(s0)
L0015EF98:
    beq a0, a1, L0015EFF8
    nop
    lwc1 $f1, 0x10(s0)
    c.le.s $f1, $f0
    bc1t L0015EFF8
    nop
    lw v1, 0x1E8(s4)
    beql v1, zero, L0015EFF0
    daddu s0, zero, zero
    beq a0, a1, L0015EFEC
    nop
    bltz a0, L0015EFEC
    nop
    lw v0, 0x1EC(s4)
    sltu at, a0, v0
    beqz at, L0015EFEC
    nop
    sll v0, a0, 2
    addu v0, v1, v0
    b L0015EFF0
    lw s0, 0x0(v0)
L0015EFEC:
    daddu s0, zero, zero
L0015EFF0:
    bnel s0, zero, L0015EF34
    lw a0, 0x4(s0)
L0015EFF8:
    lw a1, 0x34(s0)
L0015EFFC:
    sw a1, 0x7C(sp)
    lw v1, 0x1E8(s4)
L0015F004:
    dsll32 a1, a1, 0
    lw s0, 0x258(s4)
    beqz v1, L0015F048
    dsra32 a1, a1, 0
    addiu v0, zero, -0x1
    beql a1, v0, L0015F04C
    daddu s1, zero, zero
    bltz a1, L0015F048
    nop
    lw v0, 0x1EC(s4)
    sltu at, a1, v0
    beqz at, L0015F048
    nop
    sll v0, a1, 2
    addu v0, v1, v0
    b L0015F04C
    lw s1, 0x0(v0)
L0015F048:
    daddu s1, zero, zero
L0015F04C:
    jal func_00160AF0
    addiu a0, s4, 0x150
    lw a0, 0x0(s1)
    addiu v1, zero, -0x1
    beql a0, v1, L0015F06C
    lw v0, 0xC(v0)
    b L0015F074
    daddu v0, zero, zero
L0015F06C:
    sltu v0, zero, v0
    xori v0, v0, 0x1
L0015F074:
    bnez s0, L0015F0C8
    andi s3, v0, 0xFF
    daddu a0, s4, zero
    daddu a1, s1, zero
    addiu a2, sp, 0x88
    jal func_0015F2B0
    addiu a3, sp, 0x8C
    lw a1, 0x88(sp)
    lui v0, 0xBF80
    daddu a2, s3, zero
    mtc1 v0, $f12
    jal func_00161620
    daddu a0, s4, zero
    beql v0, zero, L0015F1C4
    ld ra, 0x60(sp)
    lw a0, 0x8C(sp)
    lw v1, 0x88(sp)
    sw v1, 0x250(s4)
    sw a0, 0x254(s4)
    b L0015F1C0
    sw s1, 0x258(s4)
L0015F0C8:
    lui v0, 0xBF80
    addiu a0, sp, 0x84
    mtc1 v0, $f20
    addiu a1, s0, 0x14
    jal func_0015FA70
    addiu a2, sp, 0x7C
    lw v1, 0x84(sp)
    addiu v0, s0, 0x18
    beql v1, v0, L0015F0FC
    lbu s2, 0x48(s1)
    lwc1 $f21, 0x14(v1)
    b L0015F100
    lbu s2, 0x10(v1)
L0015F0FC:
    lwc1 $f21, 0x4C(s1)
L0015F100:
    addiu a0, sp, 0x80
    addiu a1, s0, 0x24
    jal func_0015FAD0
    addiu a2, sp, 0x7C
    lw v1, 0x80(sp)
    addiu v0, s0, 0x28
    beql v1, v0, L0015F128
    daddu a0, s4, zero
    lwc1 $f20, 0x10(v1)
    daddu a0, s4, zero
L0015F128:
    daddu a1, s1, zero
    addiu a2, sp, 0x88
    jal func_0015F2B0
    addiu a3, sp, 0x8C
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f21
    bc1fl L0015F168
    andi v0, s2, 0xFF
    lw a1, 0x88(sp)
    daddu a2, s3, zero
    mov.s $f12, $f20
    jal func_00161620
    daddu a0, s4, zero
    b L0015F1A4
    andi v1, v0, 0xFF
L0015F168:
    bnel v0, zero, L0015F190
    lw a1, 0x88(sp)
    lw a1, 0x88(sp)
    daddu a2, s3, zero
    mov.s $f12, $f21
    daddu a0, s4, zero
    jal func_00161640
    mov.s $f13, $f20
    b L0015F1A4
    andi v1, v0, 0xFF
L0015F190:
    daddu a2, s3, zero
    mov.s $f12, $f21
    jal func_00161750
    daddu a0, s4, zero
    andi v1, v0, 0xFF
L0015F1A4:
    beqz v1, L0015F1C0
    nop
    lw a0, 0x8C(sp)
    lw v1, 0x88(sp)
    sw v1, 0x250(s4)
    sw a0, 0x254(s4)
    sw s1, 0x258(s4)
L0015F1C0:
    ld ra, 0x60(sp)
L0015F1C4:
    lwc1 $f21, 0x4(sp)
    lq s4, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

