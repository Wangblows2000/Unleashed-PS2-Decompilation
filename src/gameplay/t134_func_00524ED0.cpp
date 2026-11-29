/* ASM FALLBACK: C attempt from structure diverged in register/stack allocation from the first instruction (global packet state code) */
#include "common.h"
extern "C" void func_00524E00(void);
extern "C" void func_005371A0(void);
extern "C" void func_005371B0(void);
#pragma schedule off
extern "C" asm void func_00524ED0(void) {
    addiu sp, sp, -0x80
    daddu a3, zero, zero
    sd ra, 0x60(sp)
    daddu t0, zero, zero
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    lui s3, 0x8A
    sq s1, 0x10(sp)
    addiu s3, s3, -0x3500
    sq s0, 0x0(sp)
    daddu s1, zero, zero
    blez a1, L00524F48
    daddu s0, zero, zero
    addiu a2, sp, 0x78
L00524F10:
    lw v1, 0x0(a0)
    lw v0, 0x4C(v1)
    andi v0, v0, 0x700
    bnez v0, L00524F38
    nop
    lw v0, 0x38(v1)
    addiu s0, s0, 0x1
    sw v1, 0x0(a2)
    addiu a2, a2, 0x4
    addu a3, a3, v0
L00524F38:
    addiu t0, t0, 0x1
    slt v0, t0, a1
    bnez v0, L00524F10
    addiu a0, a0, 0x4
L00524F48:
    bnez s0, L00524F58
    nop
    b L005251E4
    daddu v0, zero, zero
L00524F58:
    lui v0, 0x8A
    lhu v0, -0x3516(v0)
    bnez v0, L00524F9C
    nop
    lui v1, 0x8A
    lui v0, 0x8A
    lw a0, -0x3524(v1)
    lbu v0, -0x351B(v0)
    lui v1, 0x8A
    addu a0, a0, a3
    addiu v1, v1, -0x3530
    sll v0, v0, 2
    addu v0, v1, v0
    lw v0, 0x0(v0)
    sltu at, v0, a0
    beqz at, L0052508C
    nop
L00524F9C:
    lui v0, 0x8A
    lui a3, 0x8A
    lbu a1, -0x351B(v0)
    lui a0, 0x8A
    lui v1, 0x8A
    addiu a1, a1, 0x1
    lui v0, 0x8A
    sb a1, -0x351B(a0)
    lbu v0, -0x351C(v0)
    lbu v1, -0x351B(v1)
    bne v1, v0, L00524FD4
    addiu a3, a3, -0x3500
    lui v0, 0x8A
    sb zero, -0x351B(v0)
L00524FD4:
    lw a2, 0x4(a3)
    ori a1, zero, 0x9000
    lui a0, 0x8A
    lui v1, 0x8A
    sll v0, a2, 1
    addu v0, v0, a2
    sll v0, v0, 3
    addu a3, a3, v0
    lw t0, 0x1C(a3)
    addiu v0, a3, 0x18
    addiu a2, t0, 0x10
    sw a2, 0x1C(a3)
    sh a1, 0x2(t0)
    sh zero, 0x0(t0)
    sw zero, 0x4(t0)
    lhu a0, -0x351A(a0)
    lhu v1, -0x3516(v1)
    addiu a0, a0, -0x1
    beqz v1, L0052502C
    andi a0, a0, 0x1FF
    b L00525030
    addiu v1, zero, 0x200
L0052502C:
    daddu v1, zero, zero
L00525030:
    or a0, a0, v1
    lui a2, 0x8A
    lhu v1, 0x2(t0)
    andi a3, a0, 0xFFFF
    lui a0, 0x8A
    lui a1, 0x8A
    addiu s1, zero, 0x1
    or v1, v1, a3
    sh v1, 0x2(t0)
    lui a3, 0x8A
    lhu a2, -0x3516(a2)
    addiu a3, a3, -0x353C
    lbu a0, -0x351B(a0)
    lui v1, 0x8A
    lw t0, 0x10(v0)
    addiu a2, a2, 0x1
    sh a2, -0x3516(a1)
    sll a0, a0, 2
    addiu a1, t0, 0x1
    addu a0, a3, a0
    sw a1, 0x10(v0)
    lw v0, 0x0(a0)
    sw v0, -0x3524(v1)
L0052508C:
    lui v1, 0x8A
    lui v0, 0x8A
    lhu a0, -0x351A(v1)
    addiu v1, zero, 0x1
    bne a0, v1, L005250C8
    sw a0, -0x36C4(v0)
    lui v0, 0x8A
    daddu s1, v1, zero
    lhu a1, -0x3516(v0)
    addiu a0, zero, 0x3F
    lui v1, 0x8A
    lui v0, 0x8A
    sd a0, 0x4358(v0)
    addiu v0, a1, 0x1
    sh v0, -0x3516(v1)
L005250C8:
    beqz s0, L00525168
    daddu s4, zero, zero
    addiu s5, sp, 0x78
L005250D4:
    lw a0, 0x4(s3)
    lw s2, 0x0(s5)
    sll v1, a0, 1
    addu v1, v1, a0
    lw v0, 0x3C(s2)
    sll v1, v1, 3
    addu a1, s3, v1
    lw a2, 0x1C(a1)
    addu v0, a2, v0
    addiu a0, v0, -0x30
    sw a0, 0x1C(a1)
    lw v1, 0x18(a1)
    lw v0, 0x20(a1)
    addu v0, v1, v0
    sltu at, v0, a0
    beqz at, L00525120
    addiu a3, a1, 0x18
    b L005251E4
    addiu v0, zero, -0x2
L00525120:
    lui v0, 0x8A
    lw v1, 0x10(a3)
    lw a1, -0x3524(v0)
    daddu a0, s2, zero
    addiu v0, v1, 0x1
    jal func_00524E00
    sw v0, 0x10(a3)
    lui v0, 0x8A
    addiu s4, s4, 0x1
    lw a1, -0x3524(v0)
    sltu v1, s4, s0
    lw a0, 0x38(s2)
    addiu s5, s5, 0x4
    lui v0, 0x8A
    addu a0, a1, a0
    bnez v1, L005250D4
    sw a0, -0x3524(v0)
    nop
L00525168:
    lui v0, 0x8A
    lhu v0, -0x3516(v0)
    beql v0, zero, L005251E4
    addiu v0, s1, 0x1
    andi v1, v0, 0xFFFF
    lui v0, 0x8A
    slti at, v1, 0x2
    lhu s0, -0x36C4(v0)
    lui v0, 0x8A
    lhu a0, -0x351A(v0)
    lui v0, 0x8A
    addiu a0, a0, 0x1
    bnez at, L005251A8
    sh a0, -0x351A(v0)
    ori v0, s0, 0x8000
    andi s0, v0, 0xFFFF
L005251A8:
    jal func_005371A0
    addiu a0, zero, 0x1
    andi a0, s0, 0xFFFF
    lui v1, 0x700
    or a0, a0, v1
    sw a0, 0x0(v0)
    lui v1, 0x9000
    sw v1, 0x4(v0)
    addiu a0, v0, 0x10
    sw zero, 0x8(v0)
    jal func_005371B0
    sw zero, 0xC(v0)
    lui v0, 0x8A
    sh zero, -0x3516(v0)
    addiu v0, s1, 0x1
L005251E4:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

