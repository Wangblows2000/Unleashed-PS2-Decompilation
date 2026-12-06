/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_005165D0(void);
extern "C" void func_00516C70(void);
extern "C" void func_00518040(void);
extern "C" void func_005182E0(void);
extern "C" void Matrix4_Multiply(void);
extern "C" void func_005188F0(void);
extern "C" void func_00519A10(void);
extern "C" void func_00519BD0(void);
extern "C" void func_00519D90(void);
extern "C" void func_0051A0B0(void);
extern "C" void func_0051A290(void);
extern "C" void func_0051A470(void);
extern "C" void func_0051CD00(void);
extern "C" void func_0051CD20(void);
extern "C" void func_0051CD90(void);
#pragma schedule off
extern "C" asm void func_00518B00(void) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    sll v1, s2, 3
L00518B1C:
    lw v0, -0x4334(gp)
    addu v1, v1, s2
    lw a0, -0x4330(gp)
    sll v1, v1, 4
    daddu a1, zero, zero
    jal func_0051CD20
    addu s1, v0, v1
    jal func_0051CD00
    lw a0, -0x4330(gp)
    lw v1, 0x0(s1)
    daddu s0, v0, zero
    andi v0, v1, 0x1
    bnez v0, L00518BA0
    nop
    andi v0, v1, 0x2000
    bnez v0, L00518B80
    nop
    lwc1 $f12, 0xC(s1)
    lwc1 $f13, 0x10(s1)
    lwc1 $f14, 0x14(s1)
    jal func_0051A0B0
    daddu a0, s0, zero
    b L00518BA0
    nop
    nop
L00518B80:
    lw a1, -0x4350(gp)
    addiu a0, sp, 0x40
    jal func_00518040
    addiu a2, s1, 0xC
    daddu a0, s0, zero
    jal func_005188F0
    addiu a1, sp, 0x40
    nop
L00518BA0:
    lw v1, 0x0(s1)
    andi v0, v1, 0x1000
    beqz v0, L00518C00
    nop
    lw v0, -0x4350(gp)
    lwc1 $f0, 0x0(v0)
    swc1 $f0, 0x0(s0)
    lwc1 $f0, 0x10(v0)
    swc1 $f0, 0x10(s0)
    lwc1 $f0, 0x20(v0)
    swc1 $f0, 0x20(s0)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x4(s0)
    lwc1 $f0, 0x14(v0)
    swc1 $f0, 0x14(s0)
    lwc1 $f0, 0x24(v0)
    swc1 $f0, 0x24(s0)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x8(s0)
    lwc1 $f0, 0x18(v0)
    swc1 $f0, 0x18(s0)
    lwc1 $f0, 0x28(v0)
    b L00518C70
    swc1 $f0, 0x28(s0)
L00518C00:
    lui v0, 0x1C
    and v0, v1, v0
    beqz v0, L00518C70
    nop
    lui v0, 0x4
    and v0, v1, v0
    beqz v0, L00518C30
    nop
    daddu a0, s0, zero
    jal func_0051A470
    daddu a1, zero, zero
    nop
L00518C30:
    lw v1, 0x0(s1)
    lui v0, 0x8
    and v0, v1, v0
    beqz v0, L00518C50
    nop
    daddu a0, s0, zero
    jal func_0051A470
    addiu a1, zero, 0x1
L00518C50:
    lw v1, 0x0(s1)
    lui v0, 0x10
    and v0, v1, v0
    beqz v0, L00518C70
    nop
    daddu a0, s0, zero
    jal func_0051A470
    addiu a1, zero, 0x2
L00518C70:
    lw v1, 0x0(s1)
    andi v0, v1, 0x2
    bnez v0, L00518D28
    nop
    andi v1, v1, 0xF00
    addiu v0, zero, 0x400
    beq v1, v0, L00518CF0
    nop
    addiu v0, zero, 0x100
    beq v1, v0, L00518CD0
    nop
    beqz v1, L00518CB0
    nop
    b L00518D10
    nop
    nop
L00518CB0:
    lw a1, 0x18(s1)
    lw a2, 0x1C(s1)
    lw a3, 0x20(s1)
    jal func_00519A10
    daddu a0, s0, zero
    b L00518D28
    nop
    nop
L00518CD0:
    lw a1, 0x18(s1)
    lw a2, 0x1C(s1)
    lw a3, 0x20(s1)
    jal func_00519BD0
    daddu a0, s0, zero
    b L00518D28
    nop
    nop
L00518CF0:
    lw a1, 0x18(s1)
    lw a2, 0x1C(s1)
    lw a3, 0x20(s1)
    jal func_00519D90
    daddu a0, s0, zero
    b L00518D28
    nop
    nop
L00518D10:
    lw a1, 0x18(s1)
    lw a2, 0x1C(s1)
    lw a3, 0x20(s1)
    jal func_00519A10
    daddu a0, s0, zero
    nop
L00518D28:
    lw v0, 0x0(s1)
    andi v0, v0, 0x4
    bnez v0, L00518D50
    nop
    lwc1 $f12, 0x24(s1)
    lwc1 $f13, 0x28(s1)
    lwc1 $f14, 0x2C(s1)
    jal func_0051A290
    daddu a0, s0, zero
    nop
L00518D50:
    lh v1, 0x4(s1)
    addiu v0, zero, -0x1
    beq v1, v0, L00518DA8
    nop
    lw v0, 0x0(s1)
    andi v0, v0, 0x8
    beqz v0, L00518D90
    nop
    lw v0, -0x4340(gp)
    sll v1, v1, 6
    daddu a1, s0, zero
    jal func_005182E0
    addu a0, v0, v1
    b L00518DA8
    nop
    nop
L00518D90:
    lw v0, -0x4340(gp)
    sll v1, v1, 6
    daddu a1, s0, zero
    addiu a2, s1, 0x30
    jal Matrix4_Multiply
    addu a0, v0, v1
L00518DA8:
    lw v0, -0x433C(gp)
    beqz v0, L00518DF8
    nop
    bnez s2, L00518DD8
    nop
    lw v0, -0x4338(gp)
    beqz v0, L00518DD8
    nop
    jal func_00516C70
    daddu a0, s0, zero
    swc1 $f0, -0x56F4(gp)
    nop
L00518DD8:
    lw a0, -0x433C(gp)
    lw a1, -0x4334(gp)
    lwc1 $f12, -0x56F4(gp)
    lw t0, -0x4338(gp)
    daddu a2, s2, zero
    jal func_005165D0
    daddu a3, s0, zero
    nop
L00518DF8:
    lh a0, 0x8(s1)
    addiu v0, zero, -0x1
    beq a0, v0, L00518E10
    nop
    jal func_00518B00
    nop
L00518E10:
    jal func_0051CD90
    lw a0, -0x4330(gp)
    lh s2, 0xA(s1)
    addiu v1, zero, -0x1
    bnel s2, v1, L00518B1C
    sll v1, s2, 3
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

