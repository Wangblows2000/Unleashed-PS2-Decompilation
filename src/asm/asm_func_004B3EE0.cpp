/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
#pragma schedule off
extern "C" asm void func_004B3EE0(void) {
    addiu sp, sp, -0xA0
    lui a1, 0x80
    sd ra, 0x10(sp)
    lui a2, 0x80
    sq s0, 0x0(sp)
    addiu a1, a1, 0x2EB8
    daddu s0, a0, zero
    addiu a2, a2, 0x2D70
    jal func_00217530
    addiu a0, s0, 0x240
    beqz v0, L004B3FA0
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x98
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217440
    addiu a2, a2, 0x2FF0
    bnez v0, L004B3FA0
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x90
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
L004B3FA0:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217530
    addiu a2, a2, 0x2D70
    beql v0, zero, L004B4054
    lh v1, 0x670(s0)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x88
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217440
    addiu a2, a2, 0x2FF0
    bnez v0, L004B4050
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x80
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
L004B4050:
    lh v1, 0x670(s0)
L004B4054:
    bgezl v1, L004B42BC
    lbu v0, 0x614(s0)
    lh v0, 0x672(s0)
    beq v1, v0, L004B4198
    nop
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217440
    addiu a2, a2, 0x2EC8
    bnez v0, L004B4100
    nop
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217440
    addiu a2, a2, 0x2FE8
    bnez v0, L004B4100
    nop
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217440
    addiu a2, a2, 0x2DA0
    bnez v0, L004B4100
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x78
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
L004B4100:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217440
    addiu a2, a2, 0x2EC8
    bnez v0, L004B4198
    nop
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217440
    addiu a2, a2, 0x2FE8
    bnez v0, L004B4198
    nop
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217440
    addiu a2, a2, 0x2DA0
    bnez v0, L004B4198
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x70
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x70(sp)
L004B4198:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217530
    addiu a2, a2, 0x2FE8
    beqz v0, L004B4228
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x68
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x60
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x60(sp)
L004B4228:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217530
    addiu a2, a2, 0x2FE8
    beqz v0, L004B42B8
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x58
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x58
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x58(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x50
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x50(sp)
L004B42B8:
    lbu v0, 0x614(s0)
L004B42BC:
    bnel v0, zero, L004B43EC
    lui a1, 0x80
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217530
    addiu a2, a2, 0x2FE8
    beqz v0, L004B4354
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x48
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x48
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x48(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x40
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x40(sp)
L004B4354:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217530
    addiu a2, a2, 0x2FE8
    beql v0, zero, L004B449C
    ld ra, 0x10(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x38
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2EC8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x38
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x38(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a1, s0, 0x240
    addiu a0, sp, 0x30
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
    b L004B4498
    nop
L004B43EC:
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EB8
    jal func_00217530
    addiu a2, a2, 0x2FE8
    beqz v0, L004B4440
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x28
    addiu a1, s0, 0x240
    addiu a2, a2, 0x2EB8
    addiu a3, a3, 0x2FF0
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x28
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x28(sp)
L004B4440:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x240
    addiu a1, a1, 0x2EA0
    jal func_00217530
    addiu a2, a2, 0x2FE8
    beqz v0, L004B4498
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a1, s0, 0x240
    addiu a0, sp, 0x20
    addiu a2, a2, 0x2EA0
    addiu a3, a3, 0x2FF0
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x20
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x20(sp)
L004B4498:
    ld ra, 0x10(sp)
L004B449C:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

