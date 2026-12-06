/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_004B7FD0(void);
extern "C" void func_004B8000(void);
extern "C" void func_004BA2E0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004B1680(void) {
    addiu sp, sp, -0x80
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v0, 0x612(a0)
    beqz v0, L004B16A0
    daddu s0, a0, zero
    b L004B1DF4
    addiu v0, zero, -0x1
L004B16A0:
    lw v0, -0x52B0(gp)
    bnel v0, zero, L004B16F8
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004B16E8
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
L004B16E8:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004B16F8:
    jal func_000E19A0
    nop
    lbu a0, 0x614(s0)
    bnez a0, L004B17C4
    nop
    lw v1, 0x8(v0)
    andi v1, v1, 0x10
    bnel v1, zero, L004B1730
    lbu v1, 0x618(s0)
    lw v1, 0x10(v0)
    andi v1, v1, 0x10
    beqz v1, L004B17C4
    nop
    lbu v1, 0x618(s0)
L004B1730:
    bnel v1, zero, L004B1750
    daddu v1, zero, zero
    lbu v1, 0x619(s0)
    bnez v1, L004B174C
    nop
    b L004B1750
    daddiu v1, zero, 0x1
L004B174C:
    daddu v1, zero, zero
L004B1750:
    beqz v1, L004B17C4
    nop
    lh v0, 0x66A(s0)
    bltzl v0, L004B1798
    lh v0, 0x66A(s0)
    slti at, v0, 0x4
    beqz at, L004B1794
    nop
    addiu v1, zero, 0x1
    addiu v0, zero, -0x1
    sb v1, 0x612(s0)
    sb v1, 0x613(s0)
    sb v1, 0x620(s0)
    sb zero, 0x621(s0)
    sh v0, 0x66C(s0)
    b L004B1DF4
    sh v0, 0x66A(s0)
L004B1794:
    lh v0, 0x66A(s0)
L004B1798:
    addiu v0, v0, -0x4
    sh v0, 0x66A(s0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bgezl v0, L004B17BC
    addiu v0, zero, -0x1
    addiu v0, v0, 0xC
    sh v0, 0x66A(s0)
    addiu v0, zero, -0x1
L004B17BC:
    b L004B1DF0
    sh v0, 0x66C(s0)
L004B17C4:
    bnel a0, zero, L004B184C
    lw a0, 0x8(v0)
    lw v1, 0x8(v0)
    andi v1, v1, 0x20
    bnel v1, zero, L004B17F0
    lbu v1, 0x618(s0)
    lw v1, 0x10(v0)
    andi v1, v1, 0x20
    beqz v1, L004B1848
    nop
    lbu v1, 0x618(s0)
L004B17F0:
    bnel v1, zero, L004B1810
    daddu v1, zero, zero
    lbu v1, 0x619(s0)
    bnez v1, L004B180C
    nop
    b L004B1810
    daddiu v1, zero, 0x1
L004B180C:
    daddu v1, zero, zero
L004B1810:
    beqz v1, L004B1848
    nop
    lh a0, 0x66A(s0)
    addiu v1, zero, 0xC
    addiu v0, zero, -0x1
    addiu a0, a0, 0x4
    sh a0, 0x66A(s0)
    dsll32 a0, a0, 16
    dsra32 a0, a0, 16
    div a0, v1
    mfhi v1
    sh v1, 0x66A(s0)
    b L004B1DF0
    sh v0, 0x66C(s0)
L004B1848:
    lw a0, 0x8(v0)
L004B184C:
    andi v1, a0, 0x40
    bnel v1, zero, L004B186C
    lbu v1, 0x618(s0)
    lw v1, 0x10(v0)
    andi v1, v1, 0x40
    beql v1, zero, L004B1B2C
    andi v1, a0, 0x80
    lbu v1, 0x618(s0)
L004B186C:
    bnel v1, zero, L004B188C
    daddu v1, zero, zero
    lbu v1, 0x619(s0)
    bnez v1, L004B1888
    nop
    b L004B188C
    daddiu v1, zero, 0x1
L004B1888:
    daddu v1, zero, zero
L004B188C:
    beqz v1, L004B1B28
    nop
    lh v0, 0x66A(s0)
    addiu v0, v0, -0x1
    sh v0, 0x66A(s0)
    lbu v0, 0x614(s0)
    beql v0, zero, L004B18B8
    lh v0, 0x66A(s0)
    jal func_004BA2E0
    daddu a0, s0, zero
    lh v0, 0x66A(s0)
L004B18B8:
    addiu a2, zero, -0x1
    bnel v0, a2, L004B19A0
    lh v1, 0x670(s0)
    jal func_004B7FD0
    daddu a0, s0, zero
    beql v0, zero, L004B1930
    addiu v1, zero, -0x2
    addiu v1, zero, -0x2
    lui a2, 0x80
    addiu v0, zero, -0x1
    sh v1, 0x66A(s0)
    addiu t0, zero, 0x1
    sh v0, 0x66C(s0)
    sh t0, 0x670(s0)
    lui a3, 0x80
    sh v0, 0x672(s0)
    addiu a0, sp, 0x78
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EA0
    sb t0, 0x614(s0)
    jal func_002194A0
    addiu a3, a3, 0x2EB0
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    b L004B1984
    lbu v0, 0x614(s0)
L004B1930:
    lui a2, 0x80
    addiu v0, zero, -0x1
    sh v1, 0x66A(s0)
    sh v0, 0x66C(s0)
    lui a3, 0x80
    sh zero, 0x670(s0)
    addiu t0, zero, 0x1
    sh v0, 0x672(s0)
    addiu a0, sp, 0x70
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EB8
    sb t0, 0x614(s0)
    jal func_002194A0
    addiu a3, a3, 0x2EB0
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x70(sp)
    lbu v0, 0x614(s0)
L004B1984:
    beql v0, zero, L004B1DF4
    lh v0, 0x66A(s0)
    jal func_004BA2E0
    daddu a0, s0, zero
    lh v0, 0x66A(s0)
    b L004B1DF4
    nop
L004B19A0:
    bnel v1, zero, L004B1AC4
    addiu v0, zero, 0x1
    jal func_004B8000
    daddu a0, s0, zero
    beql v0, zero, L004B1A18
    addiu v0, zero, -0x2
    addiu v0, zero, 0xB
    lui a2, 0x80
    sh v0, 0x66A(s0)
    addiu v1, zero, -0x1
    sh v1, 0x66C(s0)
    lui a3, 0x80
    addiu v0, zero, -0x2
    sh v1, 0x670(s0)
    sh v0, 0x672(s0)
    addiu a0, sp, 0x68
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2EC8
    addiu t0, zero, 0x3
    jal func_002194A0
    sb zero, 0x614(s0)
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    b L004B1ABC
    lh v0, 0x66A(s0)
L004B1A18:
    lui a2, 0x80
    sh v0, 0x66A(s0)
    addiu v1, zero, -0x1
    addiu v0, zero, 0x1
    sh v1, 0x66C(s0)
    sh v0, 0x670(s0)
    lui a3, 0x80
    sh v1, 0x672(s0)
    addiu a0, sp, 0x60
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EB8
    sb v0, 0x614(s0)
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x60(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x58
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2EB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x58
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x58(sp)
    lbu v0, 0x614(s0)
    beqz v0, L004B1AB8
    nop
    jal func_004BA2E0
    daddu a0, s0, zero
L004B1AB8:
    lh v0, 0x66A(s0)
L004B1ABC:
    b L004B1DF4
    nop
L004B1AC4:
    bnel v1, v0, L004B1DF0
    sh a2, 0x66C(s0)
    addiu v1, zero, 0xB
    lui a3, 0x80
    sh v1, 0x66A(s0)
    addiu v0, zero, -0x2
    sh a2, 0x66C(s0)
    addiu a0, sp, 0x50
    sh a2, 0x670(s0)
    addiu a1, s0, 0x240
    lui a2, 0x80
    sh v0, 0x672(s0)
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2EC8
    addiu t0, zero, 0x3
    jal func_002194A0
    sb zero, 0x614(s0)
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x50(sp)
    b L004B1DF4
    lh v0, 0x66A(s0)
L004B1B28:
    andi v1, a0, 0x80
L004B1B2C:
    bnel v1, zero, L004B1B48
    lbu v0, 0x618(s0)
    lw v0, 0x10(v0)
    andi v0, v0, 0x80
    beql v0, zero, L004B1DF4
    lh v0, 0x66A(s0)
    lbu v0, 0x618(s0)
L004B1B48:
    bnel v0, zero, L004B1B68
    daddu v0, zero, zero
    lbu v0, 0x619(s0)
    bnez v0, L004B1B64
    nop
    b L004B1B68
    daddiu v0, zero, 0x1
L004B1B64:
    daddu v0, zero, zero
L004B1B68:
    beqz v0, L004B1DF0
    nop
    lh v0, 0x66A(s0)
    addiu v0, v0, 0x1
    sh v0, 0x66A(s0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    slti v0, v0, 0xC
    bnel v0, zero, L004B1C6C
    lh v1, 0x670(s0)
    jal func_004B8000
    daddu a0, s0, zero
    beql v0, zero, L004B1BFC
    addiu v1, zero, -0x2
    addiu v1, zero, -0x2
    lui a2, 0x80
    addiu v0, zero, -0x1
    sh v1, 0x66A(s0)
    sh v0, 0x66C(s0)
    lui a3, 0x80
    sh zero, 0x670(s0)
    addiu t0, zero, 0x1
    sh v0, 0x672(s0)
    addiu a0, sp, 0x48
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EB8
    sb t0, 0x614(s0)
    jal func_002194A0
    addiu a3, a3, 0x2EB0
    lui v0, 0x85
    addiu a0, sp, 0x48
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x48(sp)
    b L004B1C50
    lbu v0, 0x614(s0)
L004B1BFC:
    lui a2, 0x80
    addiu v0, zero, -0x1
    sh v1, 0x66A(s0)
    addiu t0, zero, 0x1
    sh v0, 0x66C(s0)
    sh t0, 0x670(s0)
    lui a3, 0x80
    sh v0, 0x672(s0)
    addiu a0, sp, 0x40
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EA0
    sb t0, 0x614(s0)
    jal func_002194A0
    addiu a3, a3, 0x2EB0
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x40(sp)
    lbu v0, 0x614(s0)
L004B1C50:
    beql v0, zero, L004B1DF4
    lh v0, 0x66A(s0)
    jal func_004BA2E0
    daddu a0, s0, zero
    lh v0, 0x66A(s0)
    b L004B1DF4
    nop
L004B1C6C:
    addiu v0, zero, 0x1
    bne v1, v0, L004B1D90
    nop
    jal func_004B7FD0
    daddu a0, s0, zero
    beql v0, zero, L004B1CE4
    addiu a2, zero, -0x2
    sh zero, 0x66A(s0)
    addiu v1, zero, -0x1
    sh v1, 0x66C(s0)
    lui a2, 0x80
    lui a3, 0x80
    addiu v0, zero, -0x2
    sh v1, 0x670(s0)
    addiu a0, sp, 0x38
    sh v0, 0x672(s0)
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2EC8
    addiu t0, zero, 0x3
    jal func_002194A0
    sb zero, 0x614(s0)
    lui v0, 0x85
    addiu a0, sp, 0x38
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x38(sp)
    b L004B1D88
    lh v0, 0x66A(s0)
L004B1CE4:
    lui a3, 0x80
    addiu v1, zero, -0x1
    sh a2, 0x66A(s0)
    sh v1, 0x66C(s0)
    addiu v0, zero, 0x1
    sh zero, 0x670(s0)
    addiu a0, sp, 0x30
    sh a2, 0x672(s0)
    addiu a1, s0, 0x240
    lui a2, 0x80
    sb v0, 0x614(s0)
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x30
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x30(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x28
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2EB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x28
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x28(sp)
    lbu v0, 0x614(s0)
    beqz v0, L004B1D84
    nop
    jal func_004BA2E0
    daddu a0, s0, zero
L004B1D84:
    lh v0, 0x66A(s0)
L004B1D88:
    b L004B1DF4
    nop
L004B1D90:
    bnel v1, zero, L004B1DEC
    addiu v0, zero, -0x1
    sh zero, 0x66A(s0)
    addiu v0, zero, -0x1
    sh v0, 0x66C(s0)
    lui a2, 0x80
    lui a3, 0x80
    sh v0, 0x670(s0)
    addiu a0, sp, 0x20
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2EC8
    addiu t0, zero, 0x3
    jal func_002194A0
    sb zero, 0x614(s0)
    lui v0, 0x85
    addiu a0, sp, 0x20
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x20(sp)
    b L004B1DF4
    lh v0, 0x66A(s0)
L004B1DEC:
    sh v0, 0x66C(s0)
L004B1DF0:
    lh v0, 0x66A(s0)
L004B1DF4:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

