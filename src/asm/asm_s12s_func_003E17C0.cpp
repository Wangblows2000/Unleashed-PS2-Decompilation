/* ASM FALLBACK: 4 C attempts did not reproduce the original (best 151/318 words; stack slot order of local arrays) */
#include "common.h"
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00218A70(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_003432D0(void);
extern "C" void func_00364F90(void);
extern "C" void func_00365470(void);
extern "C" void func_00365570(void);
extern "C" void func_0036A100(void);
extern "C" void func_003DF100(void);
extern "C" void func_003E1D20(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_003E17C0(void) {
    addiu sp, sp, -0x120
    lui a2, 0x76
    sd ra, 0x60(sp)
    addiu a2, a2, 0x2010
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    daddu s1, a1, zero
    sq s0, 0x0(sp)
    addiu a1, sp, 0x90
    addiu a0, zero, 0x4
L003E17F8:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003E17F8
    addiu a1, a1, 0x8
    beqz s1, L003E1828
    lw v0, 0x90C(s2)
    b L003E182C
    addiu v0, v0, 0x9
L003E1828:
    addiu v0, v0, 0x7
L003E182C:
    andi v0, v0, 0x7
    lui a1, 0x7F
    sll v0, v0, 2
    lui a2, 0x7F
    addu v0, v0, sp
    addiu a0, s2, 0x4FC
    lw a3, 0x90(v0)
    addiu a1, a1, 0x4918
    jal func_00218A70
    addiu a2, a2, 0x4BD8
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xE8
    addiu a1, s2, 0x4FC
    addiu a2, a2, 0x4918
    addiu a3, a3, 0x4BE8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
    lui a2, 0x76
    addiu a1, sp, 0x70
    addiu a2, a2, 0x2030
    addiu a0, zero, 0x4
L003E189C:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003E189C
    addiu a1, a1, 0x8
    beqz s1, L003E18CC
    lw v0, 0x90C(s2)
    b L003E18D0
    addiu s0, v0, 0x9
L003E18CC:
    addiu s0, v0, 0x7
L003E18D0:
    jal func_00364F90
    nop
    andi v1, s0, 0x7
    daddu a0, v0, zero
    sll v0, v1, 2
    addu v0, v0, sp
    jal func_00365470
    lw a1, 0x70(v0)
    jal func_003DF100
    daddu a0, s2, zero
    lbu v0, -0x6038(gp)
    beqz v0, L003E192C
    nop
    lw a1, 0x90C(s2)
    jal func_003E1D20
    daddu a0, s2, zero
    bnez v0, L003E192C
    nop
    daddu a0, s2, zero
    jal func_003E17C0
    daddu a1, s1, zero
    b L003E1C98
    ld ra, 0x60(sp)
L003E192C:
    beql s1, zero, L003E1974
    lui a2, 0x7F
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x118
    addiu a1, s2, 0x4FC
    addiu a2, a2, 0x4BB0
    addiu a3, a3, 0x4BF0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x118(sp)
    b L003E19AC
    lw a2, 0x90C(s2)
L003E1974:
    lui a3, 0x7F
    addiu a0, sp, 0x110
    addiu a1, s2, 0x4FC
    addiu a2, a2, 0x4BA0
    addiu a3, a3, 0x4BF0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x110(sp)
    lw a2, 0x90C(s2)
L003E19AC:
    lui a1, 0x76
    lui a0, 0x76
    lui v1, 0x76
    lui v0, 0x76
    sw a2, 0x8F0(s2)
    lwc1 $f0, 0x2050(a1)
    lw s4, 0x8EC(s2)
    lwc1 $f2, 0x2054(a0)
    lwc1 $f1, 0x2058(v1)
    swc1 $f0, 0xD0(sp)
    lwc1 $f0, 0x205C(v0)
    swc1 $f2, 0xD4(sp)
    swc1 $f1, 0xD8(sp)
    jal func_00364F90
    swc1 $f0, 0xDC(sp)
    daddu a0, v0, zero
    jal func_0036A100
    daddu a1, s4, zero
    andi s3, v0, 0xFFFF
    daddu s0, zero, zero
    b L003E1A2C
    daddu s5, zero, zero
L003E1A04:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    daddu a1, s4, zero
    jal func_00365570
    daddu a2, s5, zero
    beql v0, zero, L003E1A2C
    addiu s5, s5, 0x1
    addiu s0, s0, 0x1
    addiu s5, s5, 0x1
L003E1A2C:
    sltu v0, s5, s3
    bnez v0, L003E1A04
    nop
    sltiu v0, s0, 0x4
    bnel v0, zero, L003E1AFC
    daddu s4, zero, zero
    addiu s0, zero, 0x4
    daddu s4, zero, zero
    b L003E1AFC
    nop
L003E1A54:
    b L003E1AE4
    daddu s3, zero, zero
L003E1A5C:
    addiu a3, s4, 0x1
    addiu a0, sp, 0xB0
    jal func_00681230
    addiu a1, a1, 0x48F0
    beql s1, zero, L003E1AB0
    lui a3, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x108
    addiu a1, s2, 0x4FC
    addiu a2, sp, 0xB0
    addiu a3, a3, 0x4B00
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x108
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x108(sp)
    b L003E1AE4
    addiu s3, s3, 0x1
L003E1AB0:
    addiu a0, sp, 0x100
    addiu a1, s2, 0x4FC
    addiu a2, sp, 0xB0
    addiu a3, a3, 0x4B08
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x100(sp)
    addiu s3, s3, 0x1
L003E1AE4:
    sll v0, s3, 2
    addu v0, v0, sp
    lw a2, 0xD0(v0)
    bnel a2, zero, L003E1A5C
    lui a1, 0x7F
    addiu s4, s4, 0x1
L003E1AFC:
    sltu v0, s4, s0
    bnez v0, L003E1A54
    nop
    daddu s0, zero, zero
L003E1B0C:
    b L003E1B34
    daddu s3, zero, zero
L003E1B14:
    addiu a3, s0, 0x5
    addiu a0, sp, 0xB0
    jal func_00681230
    addiu a1, a1, 0x48F0
    addiu a0, s2, 0x4FC
    jal func_002178B0
    addiu a1, sp, 0xB0
    addiu s3, s3, 0x1
L003E1B34:
    sll v0, s3, 2
    addu v0, v0, sp
    lw a2, 0xD0(v0)
    bnel a2, zero, L003E1B14
    lui a1, 0x7F
    addiu s0, s0, 0x1
    sltiu v0, s0, 0x4
    bnez v0, L003E1B0C
    nop
    jal func_00364F90
    lw s3, 0x8F0(s2)
    daddu a0, v0, zero
    jal func_0036A100
    daddu a1, s3, zero
    andi s0, v0, 0xFFFF
    daddu s5, zero, zero
    b L003E1BA4
    daddu s4, zero, zero
L003E1B7C:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    daddu a1, s3, zero
    jal func_00365570
    daddu a2, s4, zero
    beql v0, zero, L003E1BA4
    addiu s4, s4, 0x1
    addiu s5, s5, 0x1
    addiu s4, s4, 0x1
L003E1BA4:
    sltu v0, s4, s0
    bnez v0, L003E1B7C
    nop
    sltiu v0, s5, 0x4
    bnel v0, zero, L003E1BC4
    addiu s0, s5, 0x4
    addiu s5, zero, 0x4
    addiu s0, s5, 0x4
L003E1BC4:
    b L003E1C80
    addiu s4, zero, 0x4
L003E1BCC:
    b L003E1C68
    daddu s3, zero, zero
L003E1BD4:
    addiu a3, s4, 0x1
    addiu a0, sp, 0xB0
    jal func_00681230
    addiu a1, a1, 0x48F0
    beql s1, zero, L003E1C28
    lui a3, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xF8
    addiu a1, s2, 0x4FC
    addiu a2, sp, 0xB0
    addiu a3, a3, 0x4B00
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF8(sp)
    b L003E1C5C
    addiu a0, s2, 0x4FC
L003E1C28:
    addiu a0, sp, 0xF0
    addiu a1, s2, 0x4FC
    addiu a2, sp, 0xB0
    addiu a3, a3, 0x4B08
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF0(sp)
    addiu a0, s2, 0x4FC
L003E1C5C:
    jal func_00217920
    addiu a1, sp, 0xB0
    addiu s3, s3, 0x1
L003E1C68:
    sll v0, s3, 2
    addu v0, v0, sp
    lw a2, 0xD0(v0)
    bnel a2, zero, L003E1BD4
    lui a1, 0x7F
    addiu s4, s4, 0x1
L003E1C80:
    sltu v0, s4, s0
    bnez v0, L003E1BCC
    nop
    jal func_003432D0
    lw a0, 0x2E0(s2)
    ld ra, 0x60(sp)
L003E1C98:
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

