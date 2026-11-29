/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0013EAE0(void);
extern "C" void func_0067DA98(void);
extern "C" void func_0067DB50(void);
extern "C" void func_00682FF8(void);
extern "C" void func_00683658(void);
extern "C" void func_00689188(void);
#pragma schedule off
extern "C" asm void func_0013E1C0(void) {
    addiu sp, sp, -0x60
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lbu s2, 0x2C(a0)
    sw zero, 0x38(a0)
    lw a0, 0x28(a0)
    lw v0, 0x24(s1)
    jalr ra, v0
    addiu s0, zero, 0x1
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013E218
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013E218:
    beql s3, zero, L0013E224
    sb zero, 0x2C(s1)
    sb s3, 0x2C(s1)
L0013E224:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x30
    addiu v1, v1, 0x1
    bne s2, v0, L0013E374
    sw v1, 0x14(s1)
    jal func_00683658
    lbu a0, 0x2C(s1)
    addiu v1, zero, 0x58
    bnel v0, v1, L0013E378
    lw v0, 0x38(s1)
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013E27C
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013E27C:
    beql s0, zero, L0013E288
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013E288:
    lw v0, 0x14(s1)
    addiu s0, zero, 0x3
    addiu v0, v0, 0x1
    b L0013E338
    sw v0, 0x14(s1)
L0013E29C:
    lw a1, 0x3C(s1)
    sltu at, v0, a1
    bnez at, L0013E2CC
    lb s2, 0x2C(s1)
    sll s3, v0, 1
    beql s3, zero, L0013E2B8
    addiu s3, zero, 0x4
L0013E2B8:
    lw a0, 0x34(s1)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s1)
    sw s3, 0x3C(s1)
L0013E2CC:
    lw v1, 0x38(s1)
    addiu v0, v1, 0x1
    sw v0, 0x38(s1)
    lw v0, 0x34(s1)
    addu v0, v0, v1
    beql v0, zero, L0013E2F0
    lw a0, 0x28(s1)
    sb s2, 0x0(v0)
    lw a0, 0x28(s1)
L0013E2F0:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s2, v0, zero
    slti at, s2, 0x100
    bnez at, L0013E320
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013E320:
    beql s2, zero, L0013E32C
    sb zero, 0x2C(s1)
    sb s2, 0x2C(s1)
L0013E32C:
    lw v0, 0x14(s1)
    addiu v0, v0, 0x1
    sw v0, 0x14(s1)
L0013E338:
    jal func_0067DB50
    lbu a0, 0x2C(s1)
    bnel v0, zero, L0013E29C
    lw v0, 0x38(s1)
    lw v0, 0x38(s1)
    sltiu at, v0, 0x9
    bnel at, zero, L0013E6A0
    lw v0, 0x38(s1)
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x44E0
    b L0013E69C
    nop
L0013E374:
    lw v0, 0x38(s1)
L0013E378:
    dsll32 s2, s2, 24
    lw a1, 0x3C(s1)
    sltu at, v0, a1
    bnez at, L0013E3AC
    dsra32 s2, s2, 24
    sll s3, v0, 1
    beql s3, zero, L0013E398
    addiu s3, zero, 0x4
L0013E398:
    lw a0, 0x34(s1)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s1)
    sw s3, 0x3C(s1)
L0013E3AC:
    lw v1, 0x38(s1)
    addiu v0, v1, 0x1
    sw v0, 0x38(s1)
    lw v0, 0x34(s1)
    addu v0, v0, v1
    beql v0, zero, L0013E658
    lbu a0, 0x2C(s1)
    b L0013E654
    sb s2, 0x0(v0)
L0013E3D0:
    lbu v1, 0x2C(s1)
L0013E3D4:
    addiu v0, zero, 0x2E
    bnel v1, v0, L0013E3E8
    xori v0, v1, 0x65
    addiu s0, zero, 0x2
    xori v0, v1, 0x65
L0013E3E8:
    sltiu v0, v0, 0x1
    bnel v0, zero, L0013E400
    andi v0, v0, 0xFF
    xori v0, v1, 0x45
    sltiu v0, v0, 0x1
    andi v0, v0, 0xFF
L0013E400:
    beql v0, zero, L0013E5B8
    lw v0, 0x38(s1)
    addiu v0, zero, 0x2
    beql s0, v0, L0013E42C
    lw v0, 0x38(s1)
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x44B0
    lw v0, 0x38(s1)
L0013E42C:
    lw a1, 0x3C(s1)
    lb s2, 0x2C(s1)
    sltu at, v0, a1
    bnez at, L0013E460
    addiu s0, zero, 0x4
    sll s3, v0, 1
    beql s3, zero, L0013E44C
    daddu s3, s0, zero
L0013E44C:
    lw a0, 0x34(s1)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s1)
    sw s3, 0x3C(s1)
L0013E460:
    lw v1, 0x38(s1)
    addiu v0, v1, 0x1
    sw v0, 0x38(s1)
    lw v0, 0x34(s1)
    addu v0, v0, v1
    beql v0, zero, L0013E484
    lw a0, 0x28(s1)
    sb s2, 0x0(v0)
    lw a0, 0x28(s1)
L0013E484:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s2, v0, zero
    slti at, s2, 0x100
    bnez at, L0013E4B4
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013E4B4:
    beql s2, zero, L0013E4C0
    sb zero, 0x2C(s1)
    sb s2, 0x2C(s1)
L0013E4C0:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x2B
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    beql v1, v0, L0013E4EC
    lw v0, 0x38(s1)
    addiu v0, zero, 0x2D
    bnel v1, v0, L0013E590
    lbu a0, 0x2C(s1)
    lw v0, 0x38(s1)
L0013E4EC:
    dsll32 s2, v1, 24
    lw a1, 0x3C(s1)
    sltu at, v0, a1
    bnez at, L0013E520
    dsra32 s2, s2, 24
    sll s3, v0, 1
    beql s3, zero, L0013E50C
    addiu s3, zero, 0x4
L0013E50C:
    lw a0, 0x34(s1)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s1)
    sw s3, 0x3C(s1)
L0013E520:
    lw v1, 0x38(s1)
    addiu v0, v1, 0x1
    sw v0, 0x38(s1)
    lw v0, 0x34(s1)
    addu v0, v0, v1
    beql v0, zero, L0013E544
    lw a0, 0x28(s1)
    sb s2, 0x0(v0)
    lw a0, 0x28(s1)
L0013E544:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s2, v0, zero
    slti at, s2, 0x100
    bnez at, L0013E574
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013E574:
    beql s2, zero, L0013E580
    sb zero, 0x2C(s1)
    sb s2, 0x2C(s1)
L0013E580:
    lw v0, 0x14(s1)
    addiu v0, v0, 0x1
    sw v0, 0x14(s1)
    lbu a0, 0x2C(s1)
L0013E590:
    jal func_0067DA98
    nop
    bnez v0, L0013E5B4
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4490
L0013E5B4:
    lw v0, 0x38(s1)
L0013E5B8:
    lw a1, 0x3C(s1)
    sltu at, v0, a1
    bnez at, L0013E5E8
    lb s2, 0x2C(s1)
    sll s3, v0, 1
    beql s3, zero, L0013E5D4
    addiu s3, zero, 0x4
L0013E5D4:
    lw a0, 0x34(s1)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s1)
    sw s3, 0x3C(s1)
L0013E5E8:
    lw v1, 0x38(s1)
    addiu v0, v1, 0x1
    sw v0, 0x38(s1)
    lw v0, 0x34(s1)
    addu v0, v0, v1
    beql v0, zero, L0013E60C
    lw a0, 0x28(s1)
    sb s2, 0x0(v0)
    lw a0, 0x28(s1)
L0013E60C:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s2, v0, zero
    slti at, s2, 0x100
    bnez at, L0013E63C
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013E63C:
    beql s2, zero, L0013E648
    sb zero, 0x2C(s1)
    sb s2, 0x2C(s1)
L0013E648:
    lw v0, 0x14(s1)
    addiu v0, v0, 0x1
    sw v0, 0x14(s1)
L0013E654:
    lbu a0, 0x2C(s1)
L0013E658:
    addiu v0, zero, 0x2E
    beql a0, v0, L0013E3D4
    lbu v1, 0x2C(s1)
    jal func_0067DA98
    nop
    bnez v0, L0013E3D0
    nop
    lbu v1, 0x2C(s1)
    xori v0, v1, 0x65
    sltiu v0, v0, 0x1
    bnel v0, zero, L0013E694
    andi v0, v0, 0xFF
    xori v0, v1, 0x45
    sltiu v0, v0, 0x1
    andi v0, v0, 0xFF
L0013E694:
    bnez v0, L0013E3D0
    nop
L0013E69C:
    lw v0, 0x38(s1)
L0013E6A0:
    lw a1, 0x3C(s1)
    sltu at, v0, a1
    bnel at, zero, L0013E6D4
    lw v1, 0x38(s1)
    sll s2, v0, 1
    beql s2, zero, L0013E6BC
    addiu s2, zero, 0x4
L0013E6BC:
    lw a0, 0x34(s1)
    jal func_0013EAE0
    daddu a2, s2, zero
    sw v0, 0x34(s1)
    sw s2, 0x3C(s1)
    lw v1, 0x38(s1)
L0013E6D4:
    addiu v0, v1, 0x1
    sw v0, 0x38(s1)
    lw v0, 0x34(s1)
    addu v1, v0, v1
    beql v1, zero, L0013E6F8
    addiu v0, zero, 0x3
    lb v0, -0x74B0(gp)
    sb v0, 0x0(v1)
    addiu v0, zero, 0x3
L0013E6F8:
    beql s0, v0, L0013E784
    lw s0, 0x34(s1)
    addiu v0, zero, 0x1
    beql s0, v0, L0013E74C
    lw a1, 0x34(s1)
    addiu v0, zero, 0x2
    beql s0, v0, L0013E730
    lw a0, 0x34(s1)
    addiu v0, zero, 0x4
    beq s0, v0, L0013E72C
    nop
    b L0013E7FC
    daddu v0, zero, zero
L0013E72C:
    lw a0, 0x34(s1)
L0013E730:
    jal func_00682FF8
    addiu a1, sp, 0x5C
    jal func_00689188
    daddu a0, v0, zero
    swc1 $f0, 0x20(s1)
    b L0013E7FC
    addiu v0, zero, 0x105
L0013E74C:
    b L0013E770
    sw zero, 0x1C(s1)
L0013E754:
    addiu v0, v0, -0x30
    addiu a1, a1, 0x1
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 1
    addu v0, v0, v1
    sw v0, 0x1C(s1)
L0013E770:
    lb v0, 0x0(a1)
    bnel v0, zero, L0013E754
    lw a0, 0x1C(s1)
    b L0013E7FC
    addiu v0, zero, 0x104
L0013E784:
    b L0013E7EC
    sw zero, 0x1C(s1)
L0013E78C:
    jal func_0067DA98
    dsra32 a0, a0, 24
    beql v0, zero, L0013E7BC
    lb a0, 0x0(s0)
    lb v1, 0x0(s0)
    lw v0, 0x1C(s1)
    addiu v1, v1, -0x30
    addiu s0, s0, 0x1
    sll v0, v0, 4
    addu v0, v1, v0
    b L0013E7EC
    sw v0, 0x1C(s1)
L0013E7BC:
    jal func_0067DB50
    nop
    beql v0, zero, L0013E7F0
    lb v0, 0x0(s0)
    lb a0, 0x0(s0)
    jal func_00683658
    addiu s0, s0, 0x1
    addiu v1, v0, -0x37
    lw v0, 0x1C(s1)
    sll v0, v0, 4
    addu v0, v0, v1
    sw v0, 0x1C(s1)
L0013E7EC:
    lb v0, 0x0(s0)
L0013E7F0:
    bnel v0, zero, L0013E78C
    dsll32 a0, v0, 24
    addiu v0, zero, 0x104
L0013E7FC:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

