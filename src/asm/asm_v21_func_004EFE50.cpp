/* ASM FALLBACK: 3 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002B99D0(void);
extern "C" void func_00364F90(void);
extern "C" void func_003651B0(void);
extern "C" void func_00365470(void);
extern "C" void func_003654E0(void);
#pragma schedule off
extern "C" asm void func_004EFE50(void) {
    addiu sp, sp, -0xB0
    addiu v1, zero, 0x15
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    lw a0, 0x67C(a0)
    beql a0, v1, L004F00B4
    lw a1, 0x478(s0)
    addiu v1, zero, 0x14
    beql a0, v1, L004F0054
    lui v1, 0x77
    addiu v1, zero, 0xC
    beql a0, v1, L004F01BC
    ld ra, 0x20(sp)
    addiu v1, zero, 0xB
    beql a0, v1, L004EFFE0
    lui a2, 0x77
    addiu v1, zero, 0xA
    beql a0, v1, L004EFFD8
    addiu v1, a0, 0x1
    addiu v1, zero, 0x2
    beq a0, v1, L004EFF98
    nop
    addiu a1, zero, 0x1
    beql a0, a1, L004EFF38
    lui a2, 0x77
    beql a0, zero, L004EFECC
    lw a0, 0x52C(s0)
    b L004F01B8
    nop
L004EFECC:
    jal func_002B99D0
    nop
    lui v1, 0x77
    lui a0, 0x77
    lwc1 $f1, -0x7D08(v1)
    ld a1, -0x7D10(a0)
    lui v1, 0x77
    lui a0, 0x77
    lwc1 $f0, -0x7D20(v1)
    sd a1, 0x88(sp)
    swc1 $f1, 0x90(sp)
    lwc1 $f4, -0x7D1C(a0)
    lui v1, 0x77
    lwc1 $f3, -0x7D18(v1)
    lwc1 $f2, 0x88(sp)
    lwc1 $f1, 0x8C(sp)
    swc1 $f0, 0x7B8(s0)
    swc1 $f4, 0x7BC(s0)
    swc1 $f3, 0x7C0(s0)
    swc1 $f2, 0x7C4(s0)
    lwc1 $f0, 0x90(sp)
    swc1 $f1, 0x7C8(s0)
    swc1 $f0, 0x7CC(s0)
    lw v1, 0x67C(s0)
    addiu v1, v1, 0x1
    b L004F01B8
    sw v1, 0x67C(s0)
L004EFF38:
    addiu a1, sp, 0x50
    addiu a2, a2, -0x7D00
    addiu a0, zero, 0x4
L004EFF44:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L004EFF44
    addiu a1, a1, 0x8
    jal func_00364F90
    nop
    lw v1, 0x478(s0)
    daddu a0, v0, zero
    sll v0, v1, 2
    addu v0, v0, sp
    lw a2, 0x50(v0)
    jal func_003651B0
    addiu a1, zero, 0x1
    lw v1, 0x67C(s0)
    addiu v1, v1, 0x1
    b L004F01B8
    sw v1, 0x67C(s0)
L004EFF98:
    jal func_00364F90
    nop
    jal func_003654E0
    daddu a0, v0, zero
    addiu v1, zero, 0x24
    beql v0, v1, L004EFFD0
    addiu v1, zero, 0x14
    addiu v1, zero, 0x8
    beql v0, v1, L004EFFC8
    addiu v1, zero, 0xA
    b L004F01B8
    nop
L004EFFC8:
    b L004F01B8
    sw v1, 0x67C(s0)
L004EFFD0:
    b L004F01B8
    sw v1, 0x67C(s0)
L004EFFD8:
    b L004F01B8
    sw v1, 0x67C(s0)
L004EFFE0:
    addiu a1, sp, 0x30
    addiu a2, a2, -0x7CE0
    addiu a0, zero, 0x4
L004EFFEC:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L004EFFEC
    addiu a1, a1, 0x8
    jal func_00364F90
    nop
    lw v1, 0x478(s0)
    daddu a0, v0, zero
    sll v0, v1, 2
    addu v0, v0, sp
    jal func_00365470
    lw a1, 0x30(v0)
    lui v1, 0x77
    lui a0, 0x77
    lwc1 $f2, -0x7CC0(v1)
    lwc1 $f1, -0x7CBC(a0)
    lui v1, 0x77
    lwc1 $f0, -0x7CB8(v1)
    swc1 $f2, 0x7B8(s0)
    swc1 $f1, 0x7BC(s0)
    b L004F01B8
    swc1 $f0, 0x7C0(s0)
L004F0054:
    lui a0, 0x77
    lwc1 $f1, -0x7C98(v1)
    ld a1, -0x7CA0(a0)
    lui v1, 0x77
    lui a0, 0x77
    lwc1 $f0, -0x7CB0(v1)
    sd a1, 0x78(sp)
    swc1 $f1, 0x80(sp)
    lwc1 $f4, -0x7CAC(a0)
    lui v1, 0x77
    lwc1 $f3, -0x7CA8(v1)
    lwc1 $f2, 0x78(sp)
    lwc1 $f1, 0x7C(sp)
    swc1 $f0, 0x7B8(s0)
    swc1 $f4, 0x7BC(s0)
    swc1 $f3, 0x7C0(s0)
    swc1 $f2, 0x7C4(s0)
    lwc1 $f0, 0x80(sp)
    swc1 $f1, 0x7C8(s0)
    swc1 $f0, 0x7CC(s0)
    lw v1, 0x67C(s0)
    addiu v1, v1, 0x1
    b L004F01B8
    sw v1, 0x67C(s0)
L004F00B4:
    addiu v1, zero, 0x7
    bnel a1, v1, L004F00E8
    sll v0, a1, 3
    lui v1, 0x77
    lui a0, 0x77
    lwc1 $f2, -0x7C90(v1)
    lwc1 $f1, -0x7C8C(a0)
    lui v1, 0x77
    lwc1 $f0, -0x7C88(v1)
    swc1 $f2, 0x7B8(s0)
    swc1 $f1, 0x7BC(s0)
    b L004F01B8
    swc1 $f0, 0x7C0(s0)
L004F00E8:
    lui a3, 0x81
    subu v0, v0, a1
    addiu a0, sp, 0xA8
    sll v0, v0, 4
    addiu a3, a3, 0x4470
    addu v0, s0, v0
    addiu t0, zero, 0x3
    lw a2, 0x38(v0)
    addiu s1, v0, 0x30
    jal func_002194A0
    addiu a1, s1, 0x58
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    lw a2, 0x4(s1)
    lui a3, 0x81
    addiu a0, sp, 0xA0
    addiu a1, s1, 0x58
    addiu a3, a3, 0x4470
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
    lw a2, 0xC(s1)
    lui a3, 0x81
    addiu a0, sp, 0x98
    addiu a1, s1, 0x58
    addiu a3, a3, 0x4470
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    lui v1, 0x77
    lui a0, 0x77
    lwc1 $f2, -0x7C80(v1)
    lwc1 $f1, -0x7C7C(a0)
    lui v1, 0x77
    lwc1 $f0, -0x7C78(v1)
    swc1 $f2, 0x7B8(s0)
    swc1 $f1, 0x7BC(s0)
    swc1 $f0, 0x7C0(s0)
L004F01B8:
    ld ra, 0x20(sp)
L004F01BC:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

