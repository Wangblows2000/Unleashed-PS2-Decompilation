/* ASM FALLBACK: C attempts did not reproduce the original (bool helper block layout, counter pointer) */
#include "common.h"
extern "C" void func_001ED7D0(void);
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_002178B0(void);
extern "C" void func_002181F0(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C5C30(void);
extern "C" void func_003365F0(void);
#pragma schedule off
extern "C" asm void func_00336C80(void) {
    addiu sp, sp, -0x30
    lbu v0, -0x64E8(gp)
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    beqz v0, L00336CB8
    daddu s0, a0, zero
    lw v0, -0x5028(gp)
    lw v0, 0x38(v0)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    beql v0, zero, L00336CBC
    daddu v0, zero, zero
    b L00336CBC
    daddiu v0, zero, 0x1
L00336CB8:
    daddiu v0, zero, 0x1
L00336CBC:
    beql v0, zero, L00336EF0
    lw v0, 0x70(s0)
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L00336D58
    lui a1, 0x7D
    lw v0, 0x70(s0)
    bnez v0, L00336D28
    nop
    lui a1, 0x7D
    addiu a0, s0, 0x18C
    jal func_002181F0
    addiu a1, a1, 0x52F8
    lwc1 $f1, -0x64D8(gp)
    c.lt.s $f0, $f1
    bc1t L00336D28
    nop
    addiu v1, zero, -0x1
    lui v0, 0x1C
    sw v1, 0x70(s0)
    ori a0, v0, 0x3A9
    addiu a1, zero, 0x10
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
L00336D28:
    lui a1, 0x7D
    addiu a0, s0, 0x18C
    jal func_002173B0
    addiu a1, a1, 0x52F8
    beql v0, zero, L00336F7C
    ld ra, 0x10(sp)
    lw v1, 0x80(s0)
    bltz v1, L00336F78
    addiu a0, s0, 0x80
    addiu v1, v1, 0x1
    b L00336F78
    sw v1, 0x0(a0)
L00336D58:
    lui a2, 0x7D
    addiu a0, s0, 0x18C
    addiu a1, a1, 0x52F8
    jal func_00217440
    addiu a2, a2, 0x4FB0
    beqz v0, L00336DC0
    nop
    lw v0, 0x70(s0)
    bnez v0, L00336DC0
    nop
    lui a1, 0x7D
    addiu a0, s0, 0x18C
    jal func_002181F0
    addiu a1, a1, 0x52F8
    lwc1 $f1, -0x64D4(gp)
    c.lt.s $f0, $f1
    bc1t L00336DC0
    nop
    addiu v1, zero, -0x1
    lui v0, 0x1C
    sw v1, 0x70(s0)
    ori a0, v0, 0x3A9
    addiu a1, zero, 0x10
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
L00336DC0:
    lui a1, 0x7D
    lui a2, 0x7D
    addiu a0, s0, 0x18C
    addiu a1, a1, 0x52F8
    jal func_00217530
    addiu a2, a2, 0x4FB0
    beql v0, zero, L00336E2C
    lui a1, 0x7D
    lui a2, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x28
    addiu a1, s0, 0x18C
    addiu a2, a2, 0x52F8
    addiu a3, a3, 0x4FB8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x28
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x28(sp)
    lwc1 $f1, -0x64D0(gp)
    lwc1 $f0, -0x75C0(gp)
    mul.s $f0, $f1, $f0
    b L00336F78
    swc1 $f0, 0x84(s0)
L00336E2C:
    lui a2, 0x7D
    addiu a0, s0, 0x18C
    addiu a1, a1, 0x52F8
    jal func_00217530
    addiu a2, a2, 0x4FB8
    beql v0, zero, L00336EAC
    lui a1, 0x7D
    lwc1 $f2, 0x84(s0)
    lwc1 $f1, -0x75C0(gp)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f2, $f1
    c.lt.s $f1, $f0
    bc1f L00336F78
    swc1 $f1, 0x84(s0)
    lui a2, 0x7D
    lui a3, 0x7D
    swc1 $f0, 0x84(s0)
    addiu a1, s0, 0x18C
    addiu a0, sp, 0x20
    addiu a2, a2, 0x52F8
    addiu a3, a3, 0x5308
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x20
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x20(sp)
    b L00336F78
    nop
L00336EAC:
    lui a2, 0x7D
    addiu a0, s0, 0x18C
    addiu a1, a1, 0x52F8
    jal func_00217530
    addiu a2, a2, 0x5308
    beqz v0, L00336F78
    nop
    lui a1, 0x7D
    addiu a0, s0, 0x18C
    jal func_002178B0
    addiu a1, a1, 0x52F8
    lw v1, 0x80(s0)
    bltz v1, L00336F78
    addiu a0, s0, 0x80
    addiu v1, v1, 0x1
    b L00336F78
    sw v1, 0x0(a0)
L00336EF0:
    bnez v0, L00336F38
    nop
    lui a1, 0x7D
    addiu a0, s0, 0x18C
    jal func_002181F0
    addiu a1, a1, 0x5310
    lwc1 $f1, -0x64CC(gp)
    c.lt.s $f0, $f1
    bc1t L00336F38
    nop
    addiu v1, zero, -0x1
    lui v0, 0x1C
    sw v1, 0x70(s0)
    ori a0, v0, 0x3A9
    addiu a1, zero, 0x10
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
L00336F38:
    lui a1, 0x7D
    addiu a0, s0, 0x18C
    jal func_002173B0
    addiu a1, a1, 0x5310
    beqz v0, L00336F78
    nop
    lbu v1, -0x4C04(gp)
    beql v1, zero, L00336F68
    lw v1, 0x80(s0)
    jal func_003365F0
    daddu a0, s0, zero
    lw v1, 0x80(s0)
L00336F68:
    bltz v1, L00336F78
    addiu a0, s0, 0x80
    addiu v1, v1, 0x1
    sw v1, 0x0(a0)
L00336F78:
    ld ra, 0x10(sp)
L00336F7C:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

