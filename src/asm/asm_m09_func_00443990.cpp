/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00216E60(void);
extern "C" void func_00217920(void);
extern "C" void func_00218A70(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C5C30(void);
#pragma schedule off
extern "C" asm void func_00443990(void) {
    addiu sp, sp, -0x90
    lui v0, 0x88
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, -0x83C(v0)
    bnez v0, L00443B08
    daddu s1, a0, zero
    lui v0, 0x88
    addiu v1, zero, 0x2E
    lw v0, -0x850(v0)
    beq v0, v1, L00443B08
    nop
    lui a1, 0x80
    addiu a0, s1, 0x80C
    jal func_00217920
    addiu a1, a1, -0x5630
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x88
    addiu a1, s1, 0x80C
    addiu a2, a2, -0x5630
    addiu a3, a3, -0x54F0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    lui v0, 0x88
    lw v1, -0x850(v0)
    addiu v0, zero, 0x28
    beq v1, v0, L00443A50
    daddu s0, zero, zero
    addiu v0, zero, 0x16
    beql v1, v0, L00443A54
    addiu s0, zero, 0x1
    addiu v0, zero, 0xA
    beq v1, v0, L00443A54
    nop
    b L00443A54
    nop
    addiu s0, zero, 0x1
    b L00443A54
    nop
L00443A50:
    addiu s0, zero, 0x2
L00443A54:
    lbu v0, -0x5E00(gp)
    beqz v0, L00443AC8
    nop
    lui a1, 0x76
    addiu a0, sp, 0x60
    addiu a1, a1, 0x53D0
    addiu v1, zero, 0x5
L00443A70:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L00443A70
    nop
    b L00443AAC
    daddu s2, zero, zero
L00443A94:
    lui a1, 0x80
    addiu a0, s1, 0x80C
    addiu a1, a1, -0x5630
    jal func_00218A70
    daddu a3, s0, zero
    addiu s2, s2, 0x1
L00443AAC:
    sll v0, s2, 2
    addu v0, v0, sp
    lw a2, 0x60(v0)
    bnez a2, L00443A94
    nop
    b L00443C78
    nop
L00443AC8:
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x80C
    addiu a1, a1, -0x5630
    addiu a2, a2, -0x54E0
    jal func_00218A70
    daddu a3, s0, zero
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x80C
    daddu a3, s0, zero
    addiu a1, a1, -0x5630
    jal func_00218A70
    addiu a2, a2, -0x54D0
    b L00443C78
    nop
L00443B08:
    lui v0, 0x88
    addiu v1, zero, 0x2E
    lw v0, -0x850(v0)
    bnel v0, v1, L00443B44
    addiu s1, s1, 0x80C
    jal func_00216E60
    addiu a0, s1, 0x824
    beql v0, zero, L00443B44
    addiu s1, s1, 0x80C
    b L00443B44
    addiu s1, s1, 0x824
    addiu s1, s1, 0x80C
    b L00443B44
    nop
    addiu s1, s1, 0x80C
L00443B44:
    lui a1, 0x80
    daddu a0, s1, zero
    jal func_00217920
    addiu a1, a1, -0x5640
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x80
    daddu a1, s1, zero
    addiu a2, a2, -0x5640
    addiu a3, a3, -0x54C0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    lui v0, 0x88
    lw v1, -0x850(v0)
    addiu v0, zero, 0x58
    beq v1, v0, L00443C14
    daddu s0, zero, zero
    addiu v0, zero, 0x57
    beql v1, v0, L00443C18
    addiu s0, zero, 0x3
    addiu v0, zero, 0x4C
    beql v1, v0, L00443C18
    addiu s0, zero, 0x2
    addiu v0, zero, 0x46
    beq v1, v0, L00443C18
    nop
    addiu v0, zero, 0x3A
    beql v1, v0, L00443C18
    addiu s0, zero, 0x1
    addiu v0, zero, 0x2E
    beql v1, v0, L00443C18
    addiu s0, zero, 0x4
    b L00443C18
    nop
    addiu s0, zero, 0x4
    b L00443C18
    nop
    addiu s0, zero, 0x1
    b L00443C18
    nop
    addiu s0, zero, 0x2
    b L00443C18
    nop
    addiu s0, zero, 0x3
    b L00443C18
    nop
L00443C14:
    addiu s0, zero, 0x4
L00443C18:
    lui a1, 0x76
    addiu a0, sp, 0x40
    addiu a1, a1, 0x53F0
    addiu v1, zero, 0x7
L00443C28:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L00443C28
    nop
    b L00443C64
    daddu s2, zero, zero
L00443C4C:
    lui a1, 0x80
    daddu a0, s1, zero
    addiu a1, a1, -0x5640
    jal func_00218A70
    daddu a3, s0, zero
    addiu s2, s2, 0x1
L00443C64:
    sll v0, s2, 2
    addu v0, v0, sp
    lw a2, 0x40(v0)
    bnez a2, L00443C4C
    nop
L00443C78:
    lui v0, 0x88
    addiu v1, zero, 0x58
    lw a0, -0x850(v0)
    beql a0, v1, L00443DF8
    lui v0, 0x19
    addiu v0, zero, 0x57
    beql a0, v0, L00443DD8
    lui v0, 0x4
    addiu v0, zero, 0x4C
    beql a0, v0, L00443DB8
    lui v0, 0x1E
    addiu v0, zero, 0x46
    beql a0, v0, L00443D98
    lui v0, 0x1B
    addiu v0, zero, 0x3A
    beql a0, v0, L00443D78
    lui v0, 0x1
    addiu v0, zero, 0x2E
    beql a0, v0, L00443D58
    lui v0, 0x3
    addiu v0, zero, 0x28
    beql a0, v0, L00443D38
    lui v0, 0x1F
    addiu v0, zero, 0x16
    beql a0, v0, L00443D18
    lui v0, 0x1
    addiu v0, zero, 0xA
    beql a0, v0, L00443CF8
    lui v0, 0x4
    b L00443E18
    lui v0, 0x18
    lui v0, 0x4
L00443CF8:
    addiu a1, zero, 0x10
    ori a0, v0, 0x1EA9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    b L00443E30
    ld ra, 0x30(sp)
    lui v0, 0x1
L00443D18:
    addiu a1, zero, 0x10
    ori a0, v0, 0x20A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    b L00443E2C
    nop
    lui v0, 0x1F
L00443D38:
    addiu a1, zero, 0x10
    ori a0, v0, 0x23A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    b L00443E2C
    nop
    lui v0, 0x3
L00443D58:
    addiu a1, zero, 0x10
    ori a0, v0, 0x25A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    b L00443E2C
    nop
    lui v0, 0x1
L00443D78:
    addiu a1, zero, 0x10
    ori a0, v0, 0x1FA9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    b L00443E2C
    nop
    lui v0, 0x1B
L00443D98:
    addiu a1, zero, 0x10
    ori a0, v0, 0x21A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    b L00443E2C
    nop
    lui v0, 0x1E
L00443DB8:
    addiu a1, zero, 0x10
    ori a0, v0, 0x22A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    b L00443E2C
    nop
    lui v0, 0x4
L00443DD8:
    addiu a1, zero, 0x10
    ori a0, v0, 0x24A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    b L00443E2C
    nop
    lui v0, 0x19
L00443DF8:
    addiu a1, zero, 0x10
    ori a0, v0, 0x26A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    b L00443E2C
    nop
    lui v0, 0x18
L00443E18:
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
L00443E2C:
    ld ra, 0x30(sp)
L00443E30:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

