/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_001EE0A0(void);
extern "C" void func_00369CD0(void);
extern "C" void func_00369ED0(void);
extern "C" void func_0036A1A0(void);
extern "C" void func_0036BA70(void);
extern "C" void func_00420340(void);
#pragma schedule off
extern "C" asm void func_003696F0(void) {
    addiu sp, sp, -0x80
    sd ra, 0x60(sp)
    addiu a2, sp, 0x78
    sq s5, 0x50(sp)
    addiu a3, sp, 0x7E
    sq s4, 0x40(sp)
    addiu t0, sp, 0x74
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw zero, 0x78(sp)
    jal func_0036A1A0
    sw zero, 0x74(sp)
    andi s2, s3, 0xFFFF
    slti at, s2, 0x6D
    beql at, zero, L003697B8
    daddu a1, s3, zero
    lui v0, 0x76
    lw s0, 0x78(sp)
    lw v0, 0x62C(v0)
    slt v0, s0, v0
    bnez v0, L003697B4
    lhu s1, 0x7E(sp)
    lui v0, 0x76
    lw v0, 0x630(v0)
    slt v0, v0, s0
    bnez v0, L003697B4
    nop
    bltz s1, L003697B4
    nop
    slti at, s1, 0x1E
    beqz at, L003697B4
    nop
    jal func_00420340
    addiu s5, zero, 0x1
    sll a0, s0, 4
    sll v1, s1, 2
    subu a1, a0, s0
    addu v1, v1, s1
    sll a0, a1, 2
    sll v1, v1, 2
    addu a0, a1, a0
    sll a0, a0, 3
    addu v0, v0, a0
    addu v0, v0, v1
    sw s5, 0x419C(v0)
L003697B4:
    daddu a1, s3, zero
L003697B8:
    jal func_00369CD0
    daddu a0, s4, zero
    bnel v0, zero, L00369CA4
    ld ra, 0x60(sp)
    jal func_00420340
    nop
    lw a2, 0x78(sp)
    ori v1, zero, 0xFFFF
    lw a0, 0x74(sp)
    sll a1, a2, 1
    addu a1, a1, a2
    sll a0, a0, 1
    sll a1, a1, 1
    addu a1, v0, a1
    addu a0, a1, a0
    lhu s1, 0x3294(a0)
    beq s1, v1, L00369CA0
    nop
    sh zero, 0x7E(sp)
    b L003698FC
    daddu v1, zero, zero
L0036980C:
    jal func_00420340
    nop
    lw a1, 0x78(sp)
    lhu a0, 0x7E(sp)
    sll v1, a1, 4
    subu a1, v1, a1
    sll v1, a0, 2
    addu v1, v1, a0
    sll a0, a1, 2
    sll v1, v1, 2
    addu a0, a1, a0
    sll a0, a0, 3
    addu v0, v0, a0
    addu v0, v0, v1
    lhu v0, 0x41A6(v0)
    bnel s1, v0, L003698F4
    lhu v0, 0x7E(sp)
    jal func_00420340
    lw s0, 0x74(sp)
    lw a1, 0x78(sp)
    lhu a0, 0x7E(sp)
    sll v1, a1, 4
    subu a1, v1, a1
    sll v1, a0, 2
    addu v1, v1, a0
    sll a0, a1, 2
    sll v1, v1, 2
    addu a0, a1, a0
    sll a0, a0, 3
    addu v0, v0, a0
    addu v0, v0, v1
    lw v0, 0x41A8(v0)
    bne s0, v0, L003698F0
    nop
    jal func_00420340
    nop
    lw a1, 0x78(sp)
    lhu a0, 0x7E(sp)
    sll v1, a1, 4
    subu a1, v1, a1
    sll v1, a0, 2
    addu v1, v1, a0
    sll a0, a1, 2
    sll v1, v1, 2
    addu a0, a1, a0
    sll a0, a0, 3
    addu v0, v0, a0
    addu v0, v0, v1
    jal func_00420340
    lhu s0, 0x41A4(v0)
    andi a0, s0, 0xFFFF
    addiu v1, zero, 0x2
    sll a0, a0, 2
    addu a0, v0, a0
    lw a0, 0x30DC(a0)
    bne a0, v1, L00369CA0
    nop
L003698F0:
    lhu v0, 0x7E(sp)
L003698F4:
    addiu v1, v0, 0x1
    sh v1, 0x7E(sp)
L003698FC:
    andi v0, v1, 0xFFFF
    slti v0, v0, 0x1E
    bnez v0, L0036980C
    nop
    jal func_00420340
    daddiu s1, zero, 0x1
    lw a1, 0x78(sp)
    lw v1, 0x74(sp)
    sll a0, a1, 1
    addu a0, a0, a1
    sll v1, v1, 1
    sll a0, a0, 1
    addu v0, v0, a0
    addu v1, v0, v1
    lhu v0, 0x3294(v1)
    addiu v0, v0, 0x1
    jal func_00420340
    sh v0, 0x3294(v1)
    lw a2, 0x78(sp)
    daddu v1, zero, zero
    lw a0, 0x74(sp)
    sll a1, a2, 1
    addu a1, a1, a2
    sll a0, a0, 1
    sll a1, a1, 1
    addu a1, v0, a1
    addu a0, a1, a0
    lhu s3, 0x3294(a0)
    b L00369AE8
    sh zero, 0x7E(sp)
L00369974:
    jal func_00420340
    nop
    lw a1, 0x78(sp)
    lhu a0, 0x7E(sp)
    sll v1, a1, 4
    subu a1, v1, a1
    sll v1, a0, 2
    addu v1, v1, a0
    sll a0, a1, 2
    sll v1, v1, 2
    addu a0, a1, a0
    sll a0, a0, 3
    addu a0, v0, a0
    addu v1, a0, v1
    lhu v1, 0x41A6(v1)
    bnel s3, v1, L00369AE0
    lhu v1, 0x7E(sp)
    jal func_00420340
    lw s0, 0x74(sp)
    lw a1, 0x78(sp)
    lhu a0, 0x7E(sp)
    sll v1, a1, 4
    subu a1, v1, a1
    sll v1, a0, 2
    addu v1, v1, a0
    sll a0, a1, 2
    sll v1, v1, 2
    addu a0, a1, a0
    sll a0, a0, 3
    addu a0, v0, a0
    addu v1, a0, v1
    lw v1, 0x41A8(v1)
    bne s0, v1, L00369ADC
    nop
    jal func_00420340
    nop
    lw a1, 0x78(sp)
    lhu a0, 0x7E(sp)
    sll v1, a1, 4
    subu a1, v1, a1
    sll v1, a0, 2
    addu v1, v1, a0
    sll a0, a1, 2
    sll v1, v1, 2
    addu a0, a1, a0
    sll a0, a0, 3
    addu v0, v0, a0
    addu v0, v0, v1
    lhu s1, 0x41A4(v0)
    jal func_00420340
    addiu s0, zero, 0x1
    andi a0, s1, 0xFFFF
    slti at, s2, 0x6D
    sll v1, a0, 2
    addu v1, v0, v1
    beqz at, L00369AD8
    sw s0, 0x30DC(v1)
    slti at, a0, 0x6D
    beql at, zero, L00369ADC
    daddu s1, zero, zero
    lui v1, 0x76
    lw s0, 0x78(sp)
    lw v1, 0x62C(v1)
    slt v1, s0, v1
    bnez v1, L00369AD8
    lhu s1, 0x7E(sp)
    lui v1, 0x76
    lw v1, 0x630(v1)
    slt v1, v1, s0
    bnez v1, L00369AD8
    nop
    bltz s1, L00369AD8
    nop
    slti at, s1, 0x1E
    beqz at, L00369AD8
    nop
    jal func_00420340
    addiu s5, zero, 0x2
    sll a0, s0, 4
    sll v1, s1, 2
    subu a1, a0, s0
    addu v1, v1, s1
    sll a0, a1, 2
    sll v1, v1, 2
    addu a0, a1, a0
    sll a0, a0, 3
    addu a0, v0, a0
    addu v1, a0, v1
    sw s5, 0x419C(v1)
L00369AD8:
    daddu s1, zero, zero
L00369ADC:
    lhu v1, 0x7E(sp)
L00369AE0:
    addiu v1, v1, 0x1
    sh v1, 0x7E(sp)
L00369AE8:
    andi v1, v1, 0xFFFF
    slti v1, v1, 0x1E
    bnez v1, L00369974
    nop
    beqz s1, L00369CA0
    nop
    jal func_00420340
    ori s0, zero, 0xFFFF
    lw a3, 0x78(sp)
    daddu a0, s4, zero
    lw v1, 0x74(sp)
    addiu a1, zero, 0x1
    sll a2, a3, 1
    addu a2, a2, a3
    sll v1, v1, 1
    sll a2, a2, 1
    addu v0, v0, a2
    addu v0, v0, v1
    jal func_0036BA70
    sh s0, 0x3294(v0)
    lw a0, 0x74(sp)
    addiu v1, zero, 0x1
    beq a0, v1, L00369C4C
    nop
    beqz a0, L00369B58
    nop
    b L00369CA0
    nop
L00369B58:
    jal func_00420340
    nop
    lhu a0, 0x34BA(v0)
    addiu v1, zero, 0x7
    addiu a0, a0, 0x1
    sh a0, 0x34BA(v0)
    lw a0, 0x78(sp)
    beql a0, v1, L00369BB0
    lw a0, 0x78(sp)
    beql a0, zero, L00369B8C
    lw a0, -0x5028(gp)
    b L00369BA0
    addiu a2, a0, -0x1
L00369B8C:
    addiu a1, zero, 0x8
    jal func_001EE0A0
    daddu a2, zero, zero
    b L00369BAC
    nop
L00369BA0:
    lw a0, -0x5028(gp)
    jal func_001EE0A0
    addiu a1, zero, 0x8
L00369BAC:
    lw a0, 0x78(sp)
L00369BB0:
    addiu v1, zero, 0x7
    beql a0, v1, L00369C3C
    daddu a0, s4, zero
    addiu a1, zero, 0x4
    beql a0, a1, L00369C2C
    daddu a0, s4, zero
    addiu v1, zero, 0x3
    beql a0, v1, L00369C10
    daddu a0, s4, zero
    addiu v1, zero, 0x2
    beql a0, v1, L00369C00
    daddu a0, s4, zero
    beql a0, zero, L00369BF0
    daddu a0, s4, zero
    b L00369CA0
    nop
L00369BF0:
    jal func_00369ED0
    daddu a1, zero, zero
    b L00369CA0
    nop
L00369C00:
    jal func_00369ED0
    addiu a1, zero, 0x1
    b L00369CA0
    nop
L00369C10:
    jal func_00369ED0
    addiu a1, zero, 0x2
    daddu a0, s4, zero
    jal func_00369ED0
    addiu a1, zero, 0x3
    b L00369CA0
    nop
L00369C2C:
    jal func_00369ED0
    nop
    b L00369CA0
    nop
L00369C3C:
    jal func_00369ED0
    addiu a1, zero, 0x5
    b L00369CA0
    nop
L00369C4C:
    jal func_00420340
    nop
    lhu a0, 0x34BC(v0)
    addiu v1, zero, 0x7
    addiu a0, a0, 0x1
    sh a0, 0x34BC(v0)
    lw a0, 0x78(sp)
    beq a0, v1, L00369CA0
    nop
    beql a0, zero, L00369C80
    lw a0, -0x5028(gp)
    b L00369C94
    addiu a2, a0, -0x1
L00369C80:
    addiu a1, zero, 0x9
    jal func_001EE0A0
    daddu a2, zero, zero
    b L00369CA0
    nop
L00369C94:
    lw a0, -0x5028(gp)
    jal func_001EE0A0
    addiu a1, zero, 0x9
L00369CA0:
    ld ra, 0x60(sp)
L00369CA4:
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

