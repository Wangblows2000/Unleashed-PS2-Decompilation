/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_0013EAE0(void);
extern "C" void func_0067DB50(void);
extern "C" void func_00683598(void);
#pragma schedule off
extern "C" asm void func_0013D370(void) {
    addiu sp, sp, -0x70
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    sw zero, 0x38(a0)
    lw a0, 0x28(a0)
    lw v0, 0x24(s2)
    jalr ra, v0
    daddu s0, a2, zero
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013D3CC
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D3CC:
    beql s3, zero, L0013D3D8
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013D3D8:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    sw v0, 0x14(s2)
    lbu v0, 0x2C(s2)
    bgtzl v0, L0013DFC4
    lbu v0, 0x2C(s2)
    b L0013E194
    addiu v0, zero, -0x1
L0013D3F8:
    beq v0, v1, L0013D500
    nop
    addiu v1, zero, 0xA
    beq v0, v1, L0013D434
    nop
    beql v0, zero, L0013D41C
    lw a0, 0x44(s2)
    b L0013DF20
    dsll32 s3, v0, 24
L0013D41C:
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4590
    b L0013E194
    addiu v0, zero, -0x1
L0013D434:
    bnel s0, zero, L0013D454
    lw v0, 0x38(s2)
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4570
    lw v0, 0x38(s2)
L0013D454:
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnez at, L0013D484
    lb s3, 0x2C(s2)
    sll s4, v0, 1
    beql s4, zero, L0013D470
    addiu s4, zero, 0x4
L0013D470:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s4, zero
    sw v0, 0x34(s2)
    sw s4, 0x3C(s2)
L0013D484:
    lw v1, 0x38(s2)
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v0, v0, v1
    beql v0, zero, L0013D4A8
    lw a0, 0x28(s2)
    sb s3, 0x0(v0)
    lw a0, 0x28(s2)
L0013D4A8:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013D4D8
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D4D8:
    beql s3, zero, L0013D4E4
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013D4E4:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    sw v0, 0x14(s2)
    lw v0, 0xC(s2)
    addiu v0, v0, 0x1
    b L0013DFC0
    sw v0, 0xC(s2)
L0013D500:
    beql s0, zero, L0013D5B0
    lw a0, 0x28(s2)
    lw v0, 0x38(s2)
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnel at, zero, L0013D540
    lw v1, 0x38(s2)
    sll s3, v0, 1
    beql s3, zero, L0013D528
    addiu s3, zero, 0x4
L0013D528:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s2)
    sw s3, 0x3C(s2)
    lw v1, 0x38(s2)
L0013D540:
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v1, v0, v1
    beql v1, zero, L0013D564
    lw a0, 0x28(s2)
    lb v0, -0x74E4(gp)
    sb v0, 0x0(v1)
    lw a0, 0x28(s2)
L0013D564:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013D594
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D594:
    beql s3, zero, L0013D5A0
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013D5A0:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    b L0013DFC0
    sw v0, 0x14(s2)
L0013D5B0:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013D5E0
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D5E0:
    beql s3, zero, L0013D5EC
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013D5EC:
    lw v1, 0x14(s2)
    addiu v0, zero, 0x27
    addiu v1, v1, 0x1
    sw v1, 0x14(s2)
    lbu v1, 0x2C(s2)
    beql v1, v0, L0013DE64
    lw v0, 0x38(s2)
    addiu v0, zero, 0x22
    beql v1, v0, L0013DDC0
    lw v0, 0x38(s2)
    addiu v0, zero, 0x5C
    beql v1, v0, L0013DD1C
    lw v0, 0x38(s2)
    addiu v0, zero, 0x30
    beql v1, v0, L0013DC78
    lw v0, 0x38(s2)
    addiu v0, zero, 0x66
    beql v1, v0, L0013DBD4
    lw v0, 0x38(s2)
    addiu v0, zero, 0x76
    beql v1, v0, L0013DB30
    lw v0, 0x38(s2)
    addiu v0, zero, 0x72
    beql v1, v0, L0013DA8C
    lw v0, 0x38(s2)
    addiu v0, zero, 0x6E
    beql v1, v0, L0013D9E8
    lw v0, 0x38(s2)
    addiu v0, zero, 0x62
    beql v1, v0, L0013D944
    lw v0, 0x38(s2)
    addiu v0, zero, 0x61
    beql v1, v0, L0013D8A0
    lw v0, 0x38(s2)
    addiu v0, zero, 0x74
    beql v1, v0, L0013D7FC
    lw v0, 0x38(s2)
    addiu v0, zero, 0x78
    beql v1, v0, L0013D694
    lw a0, 0x28(s2)
    b L0013DF08
    lw a0, 0x44(s2)
L0013D694:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013D6C4
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D6C4:
    beql s3, zero, L0013D6D0
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013D6D0:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    sw v0, 0x14(s2)
    jal func_0067DB50
    lbu a0, 0x2C(s2)
    bnel v0, zero, L0013D760
    daddu s4, zero, zero
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4550
    daddu s4, zero, zero
    b L0013D760
    nop
L0013D70C:
    addu v0, s4, sp
    sb v1, 0x60(v0)
    lw a0, 0x28(s2)
    lw v0, 0x24(s2)
    jalr ra, v0
    addiu s4, s4, 0x1
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013D748
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D748:
    beql s3, zero, L0013D754
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013D754:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    sw v0, 0x14(s2)
L0013D760:
    lbu a0, 0x2C(s2)
    jal func_0067DB50
    nop
    sltu v0, zero, v0
    xori v0, v0, 0x1
    bnel v0, zero, L0013D78C
    addu v0, s4, sp
    slti v0, s4, 0x4
    bnel v0, zero, L0013D70C
    lbu v1, 0x2C(s2)
    addu v0, s4, sp
L0013D78C:
    addiu a0, sp, 0x60
    sb zero, 0x60(v0)
    addiu a1, sp, 0x6C
    jal func_00683598
    addiu a2, zero, 0x10
    dsll32 s3, v0, 24
    lw a1, 0x3C(s2)
    lw v0, 0x38(s2)
    sltu at, v0, a1
    bnez at, L0013D7D8
    dsra32 s3, s3, 24
    sll s4, v0, 1
    beql s4, zero, L0013D7C4
    addiu s4, zero, 0x4
L0013D7C4:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s4, zero
    sw v0, 0x34(s2)
    sw s4, 0x3C(s2)
L0013D7D8:
    lw v1, 0x38(s2)
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v0, v0, v1
    beqz v0, L0013DFC0
    nop
    b L0013DFC0
    sb s3, 0x0(v0)
L0013D7FC:
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnel at, zero, L0013D830
    lw v1, 0x38(s2)
    sll s3, v0, 1
    beql s3, zero, L0013D818
    addiu s3, zero, 0x4
L0013D818:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s2)
    sw s3, 0x3C(s2)
    lw v1, 0x38(s2)
L0013D830:
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v1, v0, v1
    beql v1, zero, L0013D854
    lw a0, 0x28(s2)
    lb v0, -0x74E0(gp)
    sb v0, 0x0(v1)
    lw a0, 0x28(s2)
L0013D854:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013D884
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D884:
    beql s3, zero, L0013D890
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013D890:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    b L0013DFC0
    sw v0, 0x14(s2)
L0013D8A0:
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnel at, zero, L0013D8D4
    lw v1, 0x38(s2)
    sll s3, v0, 1
    beql s3, zero, L0013D8BC
    addiu s3, zero, 0x4
L0013D8BC:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s2)
    sw s3, 0x3C(s2)
    lw v1, 0x38(s2)
L0013D8D4:
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v1, v0, v1
    beql v1, zero, L0013D8F8
    lw a0, 0x28(s2)
    lb v0, -0x74DC(gp)
    sb v0, 0x0(v1)
    lw a0, 0x28(s2)
L0013D8F8:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013D928
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D928:
    beql s3, zero, L0013D934
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013D934:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    b L0013DFC0
    sw v0, 0x14(s2)
L0013D944:
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnel at, zero, L0013D978
    lw v1, 0x38(s2)
    sll s3, v0, 1
    beql s3, zero, L0013D960
    addiu s3, zero, 0x4
L0013D960:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s2)
    sw s3, 0x3C(s2)
    lw v1, 0x38(s2)
L0013D978:
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v1, v0, v1
    beql v1, zero, L0013D99C
    lw a0, 0x28(s2)
    lb v0, -0x74D8(gp)
    sb v0, 0x0(v1)
    lw a0, 0x28(s2)
L0013D99C:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013D9CC
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D9CC:
    beql s3, zero, L0013D9D8
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013D9D8:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    b L0013DFC0
    sw v0, 0x14(s2)
L0013D9E8:
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnel at, zero, L0013DA1C
    lw v1, 0x38(s2)
    sll s3, v0, 1
    beql s3, zero, L0013DA04
    addiu s3, zero, 0x4
L0013DA04:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s2)
    sw s3, 0x3C(s2)
    lw v1, 0x38(s2)
L0013DA1C:
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v1, v0, v1
    beql v1, zero, L0013DA40
    lw a0, 0x28(s2)
    lb v0, -0x74D4(gp)
    sb v0, 0x0(v1)
    lw a0, 0x28(s2)
L0013DA40:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013DA70
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013DA70:
    beql s3, zero, L0013DA7C
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013DA7C:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    b L0013DFC0
    sw v0, 0x14(s2)
L0013DA8C:
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnel at, zero, L0013DAC0
    lw v1, 0x38(s2)
    sll s3, v0, 1
    beql s3, zero, L0013DAA8
    addiu s3, zero, 0x4
L0013DAA8:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s2)
    sw s3, 0x3C(s2)
    lw v1, 0x38(s2)
L0013DAC0:
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v1, v0, v1
    beql v1, zero, L0013DAE4
    lw a0, 0x28(s2)
    lb v0, -0x74D0(gp)
    sb v0, 0x0(v1)
    lw a0, 0x28(s2)
L0013DAE4:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013DB14
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013DB14:
    beql s3, zero, L0013DB20
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013DB20:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    b L0013DFC0
    sw v0, 0x14(s2)
L0013DB30:
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnel at, zero, L0013DB64
    lw v1, 0x38(s2)
    sll s3, v0, 1
    beql s3, zero, L0013DB4C
    addiu s3, zero, 0x4
L0013DB4C:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s2)
    sw s3, 0x3C(s2)
    lw v1, 0x38(s2)
L0013DB64:
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v1, v0, v1
    beql v1, zero, L0013DB88
    lw a0, 0x28(s2)
    lb v0, -0x74CC(gp)
    sb v0, 0x0(v1)
    lw a0, 0x28(s2)
L0013DB88:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013DBB8
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013DBB8:
    beql s3, zero, L0013DBC4
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013DBC4:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    b L0013DFC0
    sw v0, 0x14(s2)
L0013DBD4:
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnel at, zero, L0013DC08
    lw v1, 0x38(s2)
    sll s3, v0, 1
    beql s3, zero, L0013DBF0
    addiu s3, zero, 0x4
L0013DBF0:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s2)
    sw s3, 0x3C(s2)
    lw v1, 0x38(s2)
L0013DC08:
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v1, v0, v1
    beql v1, zero, L0013DC2C
    lw a0, 0x28(s2)
    lb v0, -0x74C8(gp)
    sb v0, 0x0(v1)
    lw a0, 0x28(s2)
L0013DC2C:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013DC5C
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013DC5C:
    beql s3, zero, L0013DC68
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013DC68:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    b L0013DFC0
    sw v0, 0x14(s2)
L0013DC78:
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnel at, zero, L0013DCAC
    lw v1, 0x38(s2)
    sll s3, v0, 1
    beql s3, zero, L0013DC94
    addiu s3, zero, 0x4
L0013DC94:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s2)
    sw s3, 0x3C(s2)
    lw v1, 0x38(s2)
L0013DCAC:
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v1, v0, v1
    beql v1, zero, L0013DCD0
    lw a0, 0x28(s2)
    lb v0, -0x74C4(gp)
    sb v0, 0x0(v1)
    lw a0, 0x28(s2)
L0013DCD0:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013DD00
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013DD00:
    beql s3, zero, L0013DD0C
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013DD0C:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    b L0013DFC0
    sw v0, 0x14(s2)
L0013DD1C:
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnel at, zero, L0013DD50
    lw v1, 0x38(s2)
    sll s3, v0, 1
    beql s3, zero, L0013DD38
    addiu s3, zero, 0x4
L0013DD38:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s2)
    sw s3, 0x3C(s2)
    lw v1, 0x38(s2)
L0013DD50:
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v1, v0, v1
    beql v1, zero, L0013DD74
    lw a0, 0x28(s2)
    lb v0, -0x74C0(gp)
    sb v0, 0x0(v1)
    lw a0, 0x28(s2)
L0013DD74:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013DDA4
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013DDA4:
    beql s3, zero, L0013DDB0
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013DDB0:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    b L0013DFC0
    sw v0, 0x14(s2)
L0013DDC0:
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnel at, zero, L0013DDF4
    lw v1, 0x38(s2)
    sll s3, v0, 1
    beql s3, zero, L0013DDDC
    addiu s3, zero, 0x4
L0013DDDC:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s2)
    sw s3, 0x3C(s2)
    lw v1, 0x38(s2)
L0013DDF4:
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v1, v0, v1
    beql v1, zero, L0013DE18
    lw a0, 0x28(s2)
    lb v0, -0x74BC(gp)
    sb v0, 0x0(v1)
    lw a0, 0x28(s2)
L0013DE18:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013DE48
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013DE48:
    beql s3, zero, L0013DE54
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013DE54:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    b L0013DFC0
    sw v0, 0x14(s2)
L0013DE64:
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnel at, zero, L0013DE98
    lw v1, 0x38(s2)
    sll s3, v0, 1
    beql s3, zero, L0013DE80
    addiu s3, zero, 0x4
L0013DE80:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s3, zero
    sw v0, 0x34(s2)
    sw s3, 0x3C(s2)
    lw v1, 0x38(s2)
L0013DE98:
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v1, v0, v1
    beql v1, zero, L0013DEBC
    lw a0, 0x28(s2)
    lb v0, -0x74B8(gp)
    sb v0, 0x0(v1)
    lw a0, 0x28(s2)
L0013DEBC:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013DEEC
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013DEEC:
    beql s3, zero, L0013DEF8
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013DEF8:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    b L0013DFC0
    sw v0, 0x14(s2)
L0013DF08:
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4530
    b L0013DFC0
    nop
L0013DF20:
    lw a1, 0x3C(s2)
    lw v0, 0x38(s2)
    sltu at, v0, a1
    bnez at, L0013DF54
    dsra32 s3, s3, 24
    sll s4, v0, 1
    beql s4, zero, L0013DF40
    addiu s4, zero, 0x4
L0013DF40:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s4, zero
    sw v0, 0x34(s2)
    sw s4, 0x3C(s2)
L0013DF54:
    lw v1, 0x38(s2)
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v0, v0, v1
    beql v0, zero, L0013DF78
    lw a0, 0x28(s2)
    sb s3, 0x0(v0)
    lw a0, 0x28(s2)
L0013DF78:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013DFA8
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013DFA8:
    beql s3, zero, L0013DFB4
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013DFB4:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    sw v0, 0x14(s2)
L0013DFC0:
    lbu v0, 0x2C(s2)
L0013DFC4:
    bnel v0, s1, L0013D3F8
    addiu v1, zero, 0x5C
    lw v0, 0x24(s2)
    jalr ra, v0
    lw a0, 0x28(s2)
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013DFFC
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013DFFC:
    beql s3, zero, L0013E008
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013E008:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    beqz s0, L0013E0D0
    sw v0, 0x14(s2)
    lbu v1, 0x2C(s2)
    addiu v0, zero, 0x22
    bnel v1, v0, L0013E0D4
    lw v0, 0x38(s2)
    lw v0, 0x38(s2)
    dsll32 s3, v1, 24
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnez at, L0013E060
    dsra32 s3, s3, 24
    sll s4, v0, 1
    beql s4, zero, L0013E04C
    addiu s4, zero, 0x4
L0013E04C:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s4, zero
    sw v0, 0x34(s2)
    sw s4, 0x3C(s2)
L0013E060:
    lw v1, 0x38(s2)
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v0, v0, v1
    beql v0, zero, L0013E084
    lw a0, 0x28(s2)
    sb s3, 0x0(v0)
    lw a0, 0x28(s2)
L0013E084:
    lw v0, 0x24(s2)
    jalr ra, v0
    nop
    daddu s3, v0, zero
    slti at, s3, 0x100
    bnez at, L0013E0B4
    nop
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013E0B4:
    beql s3, zero, L0013E0C0
    sb zero, 0x2C(s2)
    sb s3, 0x2C(s2)
L0013E0C0:
    lw v0, 0x14(s2)
    addiu v0, v0, 0x1
    b L0013DFC0
    sw v0, 0x14(s2)
L0013E0D0:
    lw v0, 0x38(s2)
L0013E0D4:
    lw a1, 0x3C(s2)
    sltu at, v0, a1
    bnel at, zero, L0013E108
    lw v1, 0x38(s2)
    sll s0, v0, 1
    beql s0, zero, L0013E0F0
    addiu s0, zero, 0x4
L0013E0F0:
    lw a0, 0x34(s2)
    jal func_0013EAE0
    daddu a2, s0, zero
    sw v0, 0x34(s2)
    sw s0, 0x3C(s2)
    lw v1, 0x38(s2)
L0013E108:
    addiu v0, v1, 0x1
    sw v0, 0x38(s2)
    lw v0, 0x34(s2)
    addu v1, v0, v1
    beql v1, zero, L0013E12C
    lw v1, 0x38(s2)
    lb v0, -0x74B4(gp)
    sb v0, 0x0(v1)
    lw v1, 0x38(s2)
L0013E12C:
    addiu v0, zero, 0x27
    bne s1, v0, L0013E188
    addiu s0, v1, -0x1
    bnel s0, zero, L0013E158
    slti at, s0, 0x2
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4510
    slti at, s0, 0x2
L0013E158:
    bnel at, zero, L0013E178
    lw v1, 0x34(s2)
    lw a0, 0x44(s2)
    lui a1, 0x7B
    lw v0, 0x40(s2)
    jalr ra, v0
    addiu a1, a1, -0x4500
    lw v1, 0x34(s2)
L0013E178:
    addiu v0, zero, 0x104
    lb v1, 0x0(v1)
    b L0013E194
    sw v1, 0x1C(s2)
L0013E188:
    lw v1, 0x34(s2)
    addiu v0, zero, 0x103
    sw v1, 0x18(s2)
L0013E194:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

