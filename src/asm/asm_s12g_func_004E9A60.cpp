/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002B99E0(void);
extern "C" void func_002C5C30(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004E9A60(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, -0x52B0(gp)
    bnez v0, L004E9ACC
    daddu s0, a0, zero
    lb v0, -0x533C(gp)
    bnez v0, L004E9AC0
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x8A
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, -0x76E0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L004E9AC0:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L004E9ACC:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    lw v1, 0x4(s0)
    daddu s1, v0, zero
    addiu v0, zero, 0x2
    bnel v1, v0, L004E9B88
    lw s2, 0x494(s0)
    addiu v1, sp, 0x50
    beqz v1, L004E9B10
    addiu v0, zero, 0x10
L004E9AF4:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L004E9AF4
    nop
L004E9B10:
    lui v0, 0x81
    lui v1, 0x81
    lw a1, 0x4390(v0)
    addiu a2, sp, 0x50
    lw a0, 0x43A8(v1)
    lui v0, 0x81
    sw a1, 0x50(sp)
    lw v0, 0x43C0(v0)
    daddu v1, zero, zero
    dsll32 a3, v1, 24
    sw a0, 0x54(sp)
    dsra32 a3, a3, 24
    sw v0, 0x58(sp)
    lw a0, 0x52C(s0)
    lw s3, 0x494(s0)
    jal func_002B99E0
    addiu a1, s0, 0x698
    lw v1, 0x498(s0)
    daddu s2, v0, zero
    beql v1, s2, L004E9B98
    lw s2, 0x494(s0)
    lw v0, 0x494(s0)
    bnel v1, v0, L004E9B78
    addiu v0, zero, -0x1
    sw s2, 0x494(s0)
    addiu v0, zero, -0x1
L004E9B78:
    bne s2, v0, L004E9B98
    sw s2, 0x498(s0)
    b L004E9B98
    lw s2, 0x494(s0)
L004E9B88:
    addiu v0, zero, -0x1
    bne s2, v0, L004E9B98
    daddu s3, s2, zero
    daddu s2, zero, zero
L004E9B98:
    lw v1, 0x8(s1)
    andi v0, v1, 0x10
    beql v0, zero, L004E9BF8
    andi v0, v1, 0x20
    bgez s2, L004E9BB8
    nop
    b L004E9C4C
    daddu s2, zero, zero
L004E9BB8:
    blezl s2, L004E9C50
    sw s2, 0x494(s0)
    b L004E9BE8
    addiu v1, s2, -0x1
L004E9BC8:
    addu v0, v0, v1
    sll v0, v0, 4
    addu v0, s0, v0
    lbu v0, 0x404(v0)
    beql v0, zero, L004E9BE8
    addiu v1, v1, -0x1
    b L004E9C4C
    daddu s2, v1, zero
L004E9BE8:
    bgezl v1, L004E9BC8
    sll v0, v1, 1
    b L004E9C4C
    nop
L004E9BF8:
    beqz v0, L004E9C4C
    nop
    bgezl s2, L004E9C10
    slti at, s2, 0x2
    b L004E9C4C
    daddu s2, zero, zero
L004E9C10:
    beqz at, L004E9C4C
    nop
    b L004E9C40
    addiu v1, s2, 0x1
L004E9C20:
    addu v0, v0, v1
    sll v0, v0, 4
    addu v0, s0, v0
    lbu v0, 0x404(v0)
    beql v0, zero, L004E9C40
    addiu v1, v1, 0x1
    b L004E9C4C
    daddu s2, v1, zero
L004E9C40:
    slti at, v1, 0x3
    bnel at, zero, L004E9C20
    sll v0, v1, 1
L004E9C4C:
    sw s2, 0x494(s0)
L004E9C50:
    beql s2, s3, L004E9E54
    daddu v0, s2, zero
    bltzl s2, L004E9DB8
    sll v0, s3, 1
    addiu v0, zero, -0x1
    beql s3, v0, L004E9D0C
    sll v0, s2, 1
    sll v0, s3, 1
    lui a3, 0x81
    addu v0, v0, s3
    addiu a0, sp, 0x90
    sll v0, v0, 4
    addiu a3, a3, 0x4458
    addu v0, v0, s0
    lw a1, 0x40C(v0)
    lw a2, 0x3E0(v0)
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
    daddu s1, zero, zero
    sll v0, s1, 1
L004E9CB8:
    lui a3, 0x81
    addu v0, v0, s1
    addiu a0, sp, 0x88
    sll v0, v0, 4
    addiu a3, a3, 0x4458
    addu v0, s0, v0
    lw a1, 0x40C(v0)
    lw a2, 0x408(v0)
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    addiu s1, s1, 0x1
    slti v0, s1, 0x3
    bnel v0, zero, L004E9CB8
    sll v0, s1, 1
    sll v0, s2, 1
L004E9D0C:
    addu v0, v0, s2
    sll v0, v0, 4
    addu v0, s0, v0
    addiu s1, v0, 0x3E0
    lbu v0, 0x404(v0)
    bnel v0, zero, L004E9D34
    lw a1, 0x2C(s1)
    addiu s2, zero, -0x1
    b L004E9E50
    sw s2, 0x494(s0)
L004E9D34:
    lui a3, 0x81
    lw a2, 0x0(s1)
    addiu a0, sp, 0x80
    addiu a3, a3, 0x4460
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    lw a1, 0x2C(s1)
    lui a3, 0x81
    lw a2, 0x28(s1)
    addiu a0, sp, 0x78
    addiu a3, a3, 0x4460
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    lui v0, 0x81
    daddu a1, zero, zero
    lw a0, 0x4494(v0)
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L004E9E50
    nop
L004E9DB8:
    lui a3, 0x81
    addu v0, v0, s3
    addiu a0, sp, 0x70
    sll v0, v0, 4
    addiu a3, a3, 0x4458
    addu v0, v0, s0
    lw a1, 0x40C(v0)
    lw a2, 0x3E0(v0)
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x70(sp)
    daddu s1, zero, zero
    sll v0, s1, 1
L004E9E00:
    lui a3, 0x81
    addu v0, v0, s1
    addiu a0, sp, 0x68
    sll v0, v0, 4
    addiu a3, a3, 0x4458
    addu v0, s0, v0
    lw a1, 0x40C(v0)
    lw a2, 0x408(v0)
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    addiu s1, s1, 0x1
    slti v0, s1, 0x3
    bnel v0, zero, L004E9E00
    sll v0, s1, 1
L004E9E50:
    daddu v0, s2, zero
L004E9E54:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

