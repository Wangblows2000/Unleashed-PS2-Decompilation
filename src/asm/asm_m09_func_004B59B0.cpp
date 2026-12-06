/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_00217600(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00343A90(void);
extern "C" void func_004224B0(void);
extern "C" void func_004B1460(void);
extern "C" void func_004B74F0(void);
extern "C" void func_004BA140(void);
extern "C" void func_004BA2E0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004B59B0(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v1, 0x60E(a0)
    beqz v1, L004B5E60
    daddu s0, a0, zero
    lh v1, 0x66E(s0)
    bgezl v1, L004B5E64
    ld ra, 0x50(sp)
    lbu v1, 0x611(s0)
    bnez v1, L004B5E60
    nop
    lh v1, 0x67C(s0)
    beql v1, zero, L004B5A08
    lw v0, -0x52B0(gp)
    b L004B5E60
    nop
    lw v0, -0x52B0(gp)
L004B5A08:
    bnel v0, zero, L004B5A5C
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004B5A4C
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
    addiu a2, a2, -0x7BC0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L004B5A4C:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004B5A5C:
    jal func_000E19A0
    nop
    lui a2, 0x76
    daddu s1, v0, zero
    addiu a2, a2, 0x6FF0
    addiu a1, sp, 0x60
    addiu a0, zero, 0x5
L004B5A78:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    sw v1, 0x0(a1)
    addiu a2, a2, 0x4
    addiu a1, a1, 0x4
    bgtz a0, L004B5A78
    nop
    lh a0, 0x666(s0)
    addiu v1, zero, 0x1
    sh a0, 0x668(s0)
    sb v1, 0x620(s0)
    lw v1, 0x624(s0)
    bnez v1, L004B5B28
    daddu s3, zero, zero
    daddu v0, zero, zero
    addiu a0, s0, 0x12C
    dsll32 a3, v0, 24
    addiu a1, s0, 0x1CC
    dsra32 a3, a3, 24
    jal func_004224B0
    addiu a2, sp, 0x60
    daddu s3, v0, zero
    bgezl s3, L004B5AE8
    sb zero, 0x620(s0)
    addiu v1, zero, 0x1
    b L004B5B28
    sb v1, 0x620(s0)
    sb zero, 0x620(s0)
L004B5AE8:
    addiu a1, zero, -0x1
    sh s3, 0x666(s0)
    addiu a0, zero, 0x1
    sh a1, 0x66A(s0)
    addiu v1, zero, -0x2
    sh zero, 0x66C(s0)
    sb a0, 0x612(s0)
    sh a1, 0x670(s0)
    sh v1, 0x672(s0)
    sb zero, 0x614(s0)
    lw a0, 0x284(s0)
    beql a0, zero, L004B5B2C
    lbu v1, 0x620(s0)
    jal func_00343A90
    daddu a1, zero, zero
    sb zero, 0x615(s0)
L004B5B28:
    lbu v1, 0x620(s0)
L004B5B2C:
    beqz v1, L004B5B80
    nop
    lbu v1, 0x612(s0)
    beql v1, zero, L004B5B80
    addiu s3, zero, -0x1
    lbu v1, 0x613(s0)
    bnel v1, zero, L004B5B6C
    sh zero, 0x666(s0)
    lbu v1, 0x611(s0)
    bnez v1, L004B5B68
    nop
    jal func_004B1460
    daddu a0, s0, zero
    b L004B5B80
    daddu s3, v0, zero
L004B5B68:
    sh zero, 0x666(s0)
L004B5B6C:
    addiu v1, zero, -0x1
    sh v1, 0x668(s0)
    b L004B5B80
    daddu s3, zero, zero
    addiu s3, zero, -0x1
L004B5B80:
    bgezl s3, L004B5C2C
    lh v1, 0x668(s0)
    daddu s2, zero, zero
    sll v0, s2, 2
L004B5B90:
    addu v0, v0, sp
    addiu s4, v0, 0x60
    lw a1, 0x0(s4)
    jal func_002173B0
    addiu a0, s0, 0x1CC
    beql v0, zero, L004B5C10
    addiu s2, s2, 0x1
    lw a1, 0x0(s4)
    lui a2, 0x80
    addiu a0, s0, 0x1CC
    jal func_00217440
    addiu a2, a2, 0x2D70
    bnez v0, L004B5C0C
    nop
    lw a2, 0x0(s4)
    lui a3, 0x80
    addiu a0, sp, 0xA0
    addiu a1, s0, 0x1CC
    addiu a3, a3, 0x2D70
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
    lw a1, 0x0(s4)
    mtc1 zero, $f12
    jal func_00217600
    addiu a0, s0, 0x1CC
L004B5C0C:
    addiu s2, s2, 0x1
L004B5C10:
    slti v1, s2, 0x4
    bnel v1, zero, L004B5B90
    sll v0, s2, 2
    lbu v1, 0x613(s0)
    beqz v1, L004B5E60
    nop
    lh v1, 0x668(s0)
L004B5C2C:
    beql s3, v1, L004B5D14
    lw v1, 0x8(s1)
    daddu s1, zero, zero
L004B5C38:
    bnel s3, s1, L004B5C88
    sll v0, s1, 2
    sll v0, s1, 2
    lui a3, 0x80
    addu v0, v0, sp
    addiu a0, sp, 0x98
    lw a2, 0x60(v0)
    addiu a1, s0, 0x1CC
    addiu a3, a3, 0x2EB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    b L004B5CD8
    addiu s1, s1, 0x1
    sll v0, s1, 2
L004B5C88:
    lui a3, 0x80
    addu v0, v0, sp
    addiu a0, sp, 0x90
    addiu s2, v0, 0x60
    addiu a1, s0, 0x1CC
    lw a2, 0x0(s2)
    addiu a3, a3, 0x2D70
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
    lw a1, 0x0(s2)
    mtc1 zero, $f12
    jal func_00217600
    addiu a0, s0, 0x1CC
    addiu s1, s1, 0x1
L004B5CD8:
    slti v1, s1, 0x4
    bnez v1, L004B5C38
    nop
    lbu v1, 0x613(s0)
    beql v1, zero, L004B5CF8
    lbu v1, 0x620(s0)
    sb zero, 0x613(s0)
    lbu v1, 0x620(s0)
L004B5CF8:
    beqz v1, L004B5E60
    nop
    jal func_004BA2E0
    daddu a0, s0, zero
    b L004B5E60
    nop
    lw v1, 0x8(s1)
L004B5D14:
    andi v1, v1, 0x1
    beqz v1, L004B5E60
    nop
    lbu v1, 0x618(s0)
    bnel v1, zero, L004B5D44
    daddu v1, zero, zero
    lbu v1, 0x619(s0)
    bnez v1, L004B5D40
    nop
    b L004B5D44
    daddiu v1, zero, 0x1
L004B5D40:
    daddu v1, zero, zero
L004B5D44:
    beqz v1, L004B5E60
    nop
    daddu s1, zero, zero
L004B5D50:
    bnel s3, s1, L004B5E04
    sll v0, s1, 2
    jal func_004BA140
    daddu a0, s0, zero
    sll v0, s1, 2
    lui a3, 0x80
    addu v0, v0, sp
    addiu a0, sp, 0x88
    lw a2, 0x60(v0)
    addiu a1, s0, 0x1CC
    addiu a3, a3, 0x2FE8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    dsll32 a1, s3, 16
    daddu a0, s0, zero
    dsra32 a1, a1, 16
    jal func_004B74F0
    daddu a2, zero, zero
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x78
    addiu a1, s0, 0x1CC
    addiu a2, a2, 0x2D40
    addiu a3, a3, 0x2D50
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    lh v1, 0x67C(s0)
    bnel v1, zero, L004B5E54
    addiu s1, s1, 0x1
    addiu v1, zero, 0x1
    b L004B5E50
    sh v1, 0x67C(s0)
    sll v0, s1, 2
L004B5E04:
    lui a3, 0x80
    addu v0, v0, sp
    addiu a0, sp, 0x80
    addiu s2, v0, 0x60
    addiu a1, s0, 0x1CC
    lw a2, 0x0(s2)
    addiu a3, a3, 0x2D70
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    lw a1, 0x0(s2)
    mtc1 zero, $f12
    jal func_00217600
    addiu a0, s0, 0x1CC
L004B5E50:
    addiu s1, s1, 0x1
L004B5E54:
    slti v1, s1, 0x4
    bnez v1, L004B5D50
    nop
L004B5E60:
    ld ra, 0x50(sp)
L004B5E64:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

