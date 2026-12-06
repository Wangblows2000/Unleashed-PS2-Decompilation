/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C1FC0(void);
extern "C" void func_002C2510(void);
extern "C" void func_004B2CE0(void);
extern "C" void func_004B8AB0(void);
extern "C" void func_004B8D90(void);
extern "C" void func_004BA210(void);
extern "C" void func_004BDE40(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004B86A0(void) {
    addiu sp, sp, -0x50
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_004B2CE0
    daddu s0, a0, zero
    lw v0, -0x52B0(gp)
    bnel v0, zero, L004B8710
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004B8700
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
L004B8700:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004B8710:
    jal func_000E19A0
    nop
    lbu v1, 0x618(s0)
    bnez v1, L004B8750
    daddu s1, v0, zero
    lbu v1, 0x619(s0)
    bnel v1, zero, L004B8754
    daddu v1, zero, zero
    lwc1 $f1, 0x654(s0)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B8750
    nop
    b L004B8754
    daddiu v1, zero, 0x1
L004B8750:
    daddu v1, zero, zero
L004B8754:
    beql v1, zero, L004B8964
    lbu v1, 0x61D(s0)
    jal func_004B8D90
    daddu a0, s0, zero
    bnez v0, L004B8960
    nop
    lw a0, 0x8(s1)
    andi v1, a0, 0x2
    beql v1, zero, L004B88A0
    lui v1, 0x1
    lbu v1, 0x618(s0)
    bnel v1, zero, L004B87B8
    daddu v1, zero, zero
    lbu v1, 0x619(s0)
    bnez v1, L004B87B4
    nop
    lwc1 $f1, 0x654(s0)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B87B4
    nop
    b L004B87B8
    daddiu v1, zero, 0x1
L004B87B4:
    daddu v1, zero, zero
L004B87B8:
    beqz v1, L004B889C
    nop
    jal func_004BA210
    daddu a0, s0, zero
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x2E4
    addiu a1, a1, 0x3160
    jal func_00217440
    addiu a2, a2, 0x2DA0
    bnel v0, zero, L004B882C
    lw v0, -0x4D0C(gp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x48
    addiu a1, s0, 0x2E4
    addiu a2, a2, 0x3160
    addiu a3, a3, 0x2DA0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x48
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x48(sp)
    sb zero, 0x61D(s0)
    sb zero, 0x61E(s0)
    lw v0, -0x4D0C(gp)
L004B882C:
    bnel v0, zero, L004B8880
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004B8870
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7BF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004B8870:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004B8880:
    addiu a1, zero, 0x5A
    lw a0, 0x8(v0)
    jal func_002C1FC0
    daddu a2, zero, zero
    addiu v1, zero, 0x1
    b L004B8960
    sb v1, 0x61F(s0)
L004B889C:
    lui v1, 0x1
L004B88A0:
    and v1, a0, v1
    bnel v1, zero, L004B88BC
    lbu v1, 0x61D(s0)
    andi v1, a0, 0x8000
    beqz v1, L004B8960
    nop
    lbu v1, 0x61D(s0)
L004B88BC:
    beqz v1, L004B8960
    nop
    lbu v1, 0x618(s0)
    bnel v1, zero, L004B8900
    daddu v1, zero, zero
    lbu v1, 0x619(s0)
    bnez v1, L004B88FC
    nop
    lwc1 $f1, 0x654(s0)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B88FC
    nop
    b L004B8900
    daddiu v1, zero, 0x1
L004B88FC:
    daddu v1, zero, zero
L004B8900:
    beqz v1, L004B8960
    nop
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x2E4
    addiu a1, a1, 0x3160
    jal func_00217440
    addiu a2, a2, 0x2EC8
    bnez v0, L004B8960
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x40
    addiu a1, s0, 0x2E4
    addiu a2, a2, 0x3160
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x40(sp)
L004B8960:
    lbu v1, 0x61D(s0)
L004B8964:
    beql v1, zero, L004B89C8
    lbu v1, 0x61D(s0)
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x2E4
    addiu a1, a1, 0x3160
    jal func_00217530
    addiu a2, a2, 0x2D70
    beqz v0, L004B89C4
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x38
    addiu a1, s0, 0x2E4
    addiu a2, a2, 0x3160
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x38
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x38(sp)
L004B89C4:
    lbu v1, 0x61D(s0)
L004B89C8:
    bnel v1, zero, L004B8A2C
    lbu v1, 0x61F(s0)
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x2E4
    addiu a1, a1, 0x3160
    jal func_00217530
    addiu a2, a2, 0x2EC8
    beqz v0, L004B8A28
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x30
    addiu a1, s0, 0x2E4
    addiu a2, a2, 0x3160
    addiu a3, a3, 0x2DA0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x30
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x30(sp)
L004B8A28:
    lbu v1, 0x61F(s0)
L004B8A2C:
    bnel v1, zero, L004B8A9C
    ld ra, 0x20(sp)
    lbu v1, 0x618(s0)
    bnel v1, zero, L004B8A70
    daddu v1, zero, zero
    lbu v1, 0x619(s0)
    bnez v1, L004B8A6C
    nop
    lwc1 $f1, 0x654(s0)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L004B8A6C
    nop
    b L004B8A70
    daddiu v1, zero, 0x1
L004B8A6C:
    daddu v1, zero, zero
L004B8A70:
    beqz v1, L004B8A98
    nop
    lh v0, 0x670(s0)
    bgezl v0, L004B8A90
    daddu a0, s0, zero
    jal func_004BDE40
    nop
    daddu a0, s0, zero
L004B8A90:
    jal func_004B8AB0
    nop
L004B8A98:
    ld ra, 0x20(sp)
L004B8A9C:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

