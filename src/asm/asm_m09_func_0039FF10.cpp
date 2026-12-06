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
extern "C" asm void func_0039FF10(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    daddu s0, a0, zero
    lw a0, 0x14(a1)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x70
    bnel v0, zero, L0039FFBC
    lw a0, 0x14(s3)
    daddu s1, zero, zero
L0039FF54:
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
    sltiu v0, s1, 0x3
    bnez v0, L0039FF54
    nop
    b L003A04DC
    addiu v0, zero, 0x1
    lw a0, 0x14(s3)
L0039FFBC:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x50
    bnel v0, zero, L003A002C
    lw a0, 0x14(s3)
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
    b L003A04DC
    addiu v0, zero, 0x1
    lw a0, 0x14(s3)
L003A002C:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x38
    bnel v0, zero, L003A00B4
    lw a0, 0x14(s3)
    daddu s1, zero, zero
L003A0044:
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
    bnez v0, L003A0044
    nop
    lw a0, 0x14(s3)
L003A00B4:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x30
    beqz v0, L003A00E0
    nop
    lw a0, 0x14(s3)
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x28
    bnez v0, L003A00F8
    nop
L003A00E0:
    lui a1, 0x7F
    addiu a0, sp, 0xB0
    jal func_00681230
    addiu a1, a1, -0x20
    b L003A010C
    daddu s2, zero, zero
L003A00F8:
    lui a1, 0x7F
    addiu a0, sp, 0xB0
    jal func_00681230
    addiu a1, a1, -0x58
    daddu s2, zero, zero
L003A010C:
    b L003A014C
    sltiu v0, s2, 0x3
L003A0114:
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
    bnel v0, zero, L003A0158
    sltiu v0, s2, 0x3
    addiu s2, s2, 0x1
    sltiu v0, s2, 0x3
L003A014C:
    bnez v0, L003A0114
    nop
    sltiu v0, s2, 0x3
L003A0158:
    bnel v0, zero, L003A016C
    lw a0, 0x14(s3)
    b L003A04DC
    daddu v0, zero, zero
    lw a0, 0x14(s3)
L003A016C:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x30
    bnel v0, zero, L003A01B4
    lw a0, 0x14(s3)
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
    b L003A020C
    lw v0, 0x50(s0)
    lw a0, 0x14(s3)
L003A01B4:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x28
    bnez v0, L003A01F8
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
    b L003A0208
    nop
L003A01F8:
    lui a1, 0x7F
    addiu a0, sp, 0x70
    jal func_00681230
    addiu a1, a1, -0x20
L003A0208:
    lw v0, 0x50(s0)
L003A020C:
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
    beql v1, v0, L003A029C
    addiu s1, zero, 0x7
    addiu v0, zero, 0x1
    beql v1, v0, L003A029C
    addiu s1, zero, 0x3
    beqz v1, L003A029C
    nop
    b L003A029C
    nop
    addiu s1, zero, 0x3
    b L003A029C
    nop
    addiu s1, zero, 0x7
L003A029C:
    lw a0, 0x10(s3)
    lui a1, 0x7F
    addiu a1, a1, -0x8
    jal func_00681890
    daddu s4, zero, zero
    bnel v0, zero, L003A02C4
    lw a0, 0x10(s3)
    b L003A03A0
    lw v0, 0x50(s0)
    lw a0, 0x10(s3)
L003A02C4:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x0
    bnel v0, zero, L003A02E4
    lw a0, 0x10(s3)
    b L003A039C
    addiu s4, zero, 0x1
    lw a0, 0x10(s3)
L003A02E4:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x8
    bnel v0, zero, L003A0304
    lw a0, 0x10(s3)
    b L003A039C
    addiu s4, zero, 0x2
    lw a0, 0x10(s3)
L003A0304:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x10
    bnel v0, zero, L003A0324
    lw a0, 0x10(s3)
    b L003A039C
    addiu s4, zero, 0x3
    lw a0, 0x10(s3)
L003A0324:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x18
    bnel v0, zero, L003A0344
    lw a0, 0x10(s3)
    b L003A039C
    nop
    lw a0, 0x10(s3)
L003A0344:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x20
    bnel v0, zero, L003A0364
    lw a0, 0x10(s3)
    b L003A039C
    addiu s4, zero, 0x1
    lw a0, 0x10(s3)
L003A0364:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x28
    bnel v0, zero, L003A0384
    lw a0, 0x10(s3)
    b L003A039C
    addiu s4, zero, 0x2
    lw a0, 0x10(s3)
L003A0384:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x30
    bnez v0, L003A039C
    nop
    addiu s4, zero, 0x3
L003A039C:
    lw v0, 0x50(s0)
L003A03A0:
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
    b L003A04C8
    daddu s1, zero, zero
L003A03E0:
    bltz s1, L003A03F4
    lwc1 $f5, -0x6380(gp)
    mtc1 s1, $f0
    b L003A0410
    cvt.s.w $f4, $f0
L003A03F4:
    srl v1, s1, 1
    andi v0, s1, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f4, $f0
    add.s $f4, $f4, $f4
L003A0410:
    lui v0, 0x4000
    mtc1 v0, $f0
    nop
    div.s $f3, $f5, $f0
    nop
    nop
    bltz s2, L003A043C
    nop
    mtc1 s2, $f0
    b L003A0458
    cvt.s.w $f2, $f0
L003A043C:
    srl v1, s2, 1
    andi v0, s2, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L003A0458:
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
    lbu v0, -0x637C(gp)
    beql v0, zero, L003A04A0
    lui v0, 0x3F40
    lwc1 $f0, -0x7EFC(gp)
    b L003A04AC
    mul.s $f12, $f20, $f0
    lui v0, 0x3F40
L003A04A0:
    mtc1 v0, $f0
    nop
    mul.s $f12, $f20, $f0
L003A04AC:
    lw v1, 0x50(s0)
    lui v0, 0x4370
    mtc1 v0, $f13
    addiu a1, sp, 0x90
    jal func_00219030
    addiu a0, v1, 0x1C4
    addiu s1, s1, 0x1
L003A04C8:
    addiu v0, s2, 0x1
    sltu v0, s1, v0
    bnez v0, L003A03E0
    nop
    addiu v0, zero, 0x1
L003A04DC:
    ld ra, 0x60(sp)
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

