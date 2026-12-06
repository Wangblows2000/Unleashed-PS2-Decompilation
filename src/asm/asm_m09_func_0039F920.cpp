/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00217440(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00218A70(void);
extern "C" void func_00219030(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C5C30(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DB70(void);
extern "C" void func_00681230(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void func_0039F920(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a1, zero
    sq s2, 0x30(sp)
    lui a1, 0x7F
    sq s1, 0x20(sp)
    daddu s3, a2, zero
    sq s0, 0x10(sp)
    addiu a1, a1, -0x70
    daddu s0, a0, zero
    daddu a0, s4, zero
    jal func_00681890
    swc1 $f20, 0x0(sp)
    bnez v0, L0039F9CC
    nop
    daddu s1, zero, zero
L0039F968:
    lui a1, 0x7F
    addiu a2, s1, 0x1
    addiu a0, sp, 0x90
    jal func_00681230
    addiu a1, a1, -0x68
    lw v0, 0x50(s0)
    lui a3, 0x7F
    addiu a0, sp, 0xE8
    addiu a2, sp, 0x90
    addiu a3, a3, -0x58
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x1C4
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
    addiu s1, s1, 0x1
    sltiu v1, s1, 0x3
    bnez v1, L0039F968
    nop
    b L0039FEE8
    ld ra, 0x60(sp)
L0039F9CC:
    lui a1, 0x7F
    daddu a0, s4, zero
    jal func_00681890
    addiu a1, a1, -0x50
    bnez v0, L0039FA3C
    nop
    lw v0, 0x50(s0)
    lui a1, 0x7F
    addiu a1, a1, -0x48
    jal func_00217920
    addiu a0, v0, 0x1C4
    lw v0, 0x50(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xE0
    addiu a2, a2, -0x48
    addiu a3, a3, -0x128
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x1C4
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE0(sp)
    b L0039FEE4
    nop
L0039FA3C:
    lui a1, 0x7F
    daddu a0, s4, zero
    jal func_00681890
    addiu a1, a1, -0x38
    bnez v0, L0039FAC4
    nop
    daddu s1, zero, zero
L0039FA58:
    lui a1, 0x7F
    addiu a2, s1, 0x1
    addiu a0, sp, 0x90
    jal func_00681230
    addiu a1, a1, -0x68
    lw v0, 0x50(s0)
    lui a3, 0x7F
    addiu a0, sp, 0xD8
    addiu a2, sp, 0x90
    addiu a3, a3, -0x58
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x1C4
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD8(sp)
    lw v0, 0x50(s0)
    addiu a1, sp, 0x90
    jal func_002178B0
    addiu a0, v0, 0x1C4
    addiu s1, s1, 0x1
    sltiu v0, s1, 0x3
    bnez v0, L0039FA58
    nop
L0039FAC4:
    lui a1, 0x7F
    daddu a0, s4, zero
    jal func_00681890
    addiu a1, a1, -0x30
    beqz v0, L0039FAF4
    nop
    lui a1, 0x7F
    daddu a0, s4, zero
    jal func_00681890
    addiu a1, a1, -0x28
    bnez v0, L0039FB0C
    nop
L0039FAF4:
    lui a1, 0x7F
    addiu a0, sp, 0xB0
    jal func_00681230
    addiu a1, a1, -0x20
    b L0039FB20
    daddu s2, zero, zero
L0039FB0C:
    lui a1, 0x7F
    addiu a0, sp, 0xB0
    jal func_00681230
    addiu a1, a1, -0x58
    daddu s2, zero, zero
L0039FB20:
    b L0039FB60
    sltiu v1, s2, 0x3
L0039FB28:
    lui a1, 0x7F
    addiu a2, s2, 0x1
    addiu a0, sp, 0x90
    jal func_00681230
    addiu a1, a1, -0x68
    lw v0, 0x50(s0)
    addiu a1, sp, 0x90
    addiu a2, sp, 0xB0
    jal func_00217440
    addiu a0, v0, 0x1C4
    bnel v0, zero, L0039FB6C
    sltiu at, s2, 0x3
    addiu s2, s2, 0x1
    sltiu v1, s2, 0x3
L0039FB60:
    bnez v1, L0039FB28
    nop
    sltiu at, s2, 0x3
L0039FB6C:
    beqz at, L0039FEE4
    nop
    lui a1, 0x7F
    daddu a0, s4, zero
    jal func_00681890
    addiu a1, a1, -0x30
    bnez v0, L0039FBBC
    nop
    lui a1, 0x7F
    addiu a0, sp, 0x70
    jal func_00681230
    addiu a1, a1, -0x18
    lui v0, 0x1C
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    b L0039FC18
    lw v0, 0x50(s0)
L0039FBBC:
    lui a1, 0x7F
    daddu a0, s4, zero
    jal func_00681890
    addiu a1, a1, -0x28
    bnez v0, L0039FC04
    nop
    lui a1, 0x7F
    addiu a0, sp, 0x70
    jal func_00681230
    addiu a1, a1, -0x10
    lui v0, 0x1D
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    b L0039FC14
    nop
L0039FC04:
    lui a1, 0x7F
    addiu a0, sp, 0x70
    jal func_00681230
    addiu a1, a1, -0x20
L0039FC14:
    lw v0, 0x50(s0)
L0039FC18:
    addiu a1, sp, 0x90
    jal func_00217920
    addiu a0, v0, 0x1C4
    lw v0, 0x50(s0)
    addiu a0, sp, 0xD0
    addiu a2, sp, 0x90
    addiu a3, sp, 0x70
    addiu t0, zero, 0x1
    jal func_002194A0
    addiu a1, v0, 0x1C4
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD0(sp)
    jal func_0047D8A0
    daddu s1, zero, zero
    jal func_0047DB70
    daddu a0, v0, zero
    dsll32 v1, v0, 24
    dsra32 v1, v1, 24
    addiu v0, zero, 0x2
    beql v1, v0, L0039FCA8
    addiu s1, zero, 0x7
    addiu v0, zero, 0x1
    beql v1, v0, L0039FCA8
    addiu s1, zero, 0x3
    beqz v1, L0039FCA8
    nop
    b L0039FCA8
    nop
    addiu s1, zero, 0x3
    b L0039FCA8
    nop
    addiu s1, zero, 0x7
L0039FCA8:
    lui a1, 0x7F
    daddu a0, s3, zero
    addiu a1, a1, -0x8
    jal func_00681890
    daddu s4, zero, zero
    bnez v0, L0039FCCC
    nop
    b L0039FDAC
    lw v0, 0x50(s0)
L0039FCCC:
    lui a1, 0x7F
    daddu a0, s3, zero
    jal func_00681890
    addiu a1, a1, 0x0
    bnez v0, L0039FCEC
    nop
    b L0039FDA8
    addiu s4, zero, 0x1
L0039FCEC:
    lui a1, 0x7F
    daddu a0, s3, zero
    jal func_00681890
    addiu a1, a1, 0x8
    bnez v0, L0039FD0C
    nop
    b L0039FDA8
    addiu s4, zero, 0x2
L0039FD0C:
    lui a1, 0x7F
    daddu a0, s3, zero
    jal func_00681890
    addiu a1, a1, 0x10
    bnez v0, L0039FD2C
    nop
    b L0039FDA8
    addiu s4, zero, 0x3
L0039FD2C:
    lui a1, 0x7F
    daddu a0, s3, zero
    jal func_00681890
    addiu a1, a1, 0x18
    bnez v0, L0039FD4C
    nop
    b L0039FDA8
    nop
L0039FD4C:
    lui a1, 0x7F
    daddu a0, s3, zero
    jal func_00681890
    addiu a1, a1, 0x20
    bnez v0, L0039FD6C
    nop
    b L0039FDA8
    addiu s4, zero, 0x1
L0039FD6C:
    lui a1, 0x7F
    daddu a0, s3, zero
    jal func_00681890
    addiu a1, a1, 0x28
    bnez v0, L0039FD8C
    nop
    b L0039FDA8
    addiu s4, zero, 0x2
L0039FD8C:
    lui a1, 0x7F
    daddu a0, s3, zero
    jal func_00681890
    addiu a1, a1, 0x30
    bnez v0, L0039FDA8
    nop
    addiu s4, zero, 0x3
L0039FDA8:
    lw v0, 0x50(s0)
L0039FDAC:
    addu s1, s1, s4
    lui a2, 0x7F
    addiu a1, sp, 0x90
    addiu a2, a2, 0x38
    daddu a3, s1, zero
    jal func_00218A70
    addiu a0, v0, 0x1C4
    lw v0, 0x50(s0)
    lui a2, 0x7F
    daddu a3, s1, zero
    addiu a1, sp, 0x90
    addiu a2, a2, 0x48
    jal func_00218A70
    addiu a0, v0, 0x1C4
    b L0039FED4
    daddu s1, zero, zero
L0039FDEC:
    bltz s1, L0039FE00
    lwc1 $f5, -0x6388(gp)
    mtc1 s1, $f0
    b L0039FE1C
    cvt.s.w $f4, $f0
L0039FE00:
    srl v1, s1, 1
    andi v0, s1, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f4, $f0
    add.s $f4, $f4, $f4
L0039FE1C:
    lui v0, 0x4000
    mtc1 v0, $f0
    nop
    div.s $f3, $f5, $f0
    nop
    nop
    bltz s2, L0039FE48
    nop
    mtc1 s2, $f0
    b L0039FE64
    cvt.s.w $f2, $f0
L0039FE48:
    srl v1, s2, 1
    andi v0, s2, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0039FE64:
    lui v0, 0x43A0
    lui a1, 0x7F
    mtc1 v0, $f1
    addiu a2, s1, 0x1
    mtc1 zero, $f0
    addiu a0, sp, 0x90
    adda.s $f0, $f1
    addiu a1, a1, -0x68
    msuba.s $f3, $f2
    jal func_00681230
    madd.s $f20, $f5, $f4
    lbu v0, -0x6384(gp)
    beql v0, zero, L0039FEAC
    lui v0, 0x3F40
    lwc1 $f0, -0x7EFC(gp)
    b L0039FEB8
    mul.s $f12, $f20, $f0
    lui v0, 0x3F40
L0039FEAC:
    mtc1 v0, $f0
    nop
    mul.s $f12, $f20, $f0
L0039FEB8:
    lw v1, 0x50(s0)
    lui v0, 0x4370
    mtc1 v0, $f13
    addiu a1, sp, 0x90
    jal func_00219030
    addiu a0, v1, 0x1C4
    addiu s1, s1, 0x1
L0039FED4:
    addiu v1, s2, 0x1
    sltu v1, s1, v1
    bnez v1, L0039FDEC
    nop
L0039FEE4:
    ld ra, 0x60(sp)
L0039FEE8:
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on

