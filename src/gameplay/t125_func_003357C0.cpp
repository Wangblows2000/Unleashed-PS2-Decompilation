/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void func_000D2760(void);
extern "C" void func_0010D300(void);
extern "C" void func_001EC4E0(void);
extern "C" void func_002173B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00218D20(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C5C30(void);
extern "C" void func_00332B70(void);
extern "C" void func_00333040(void);
extern "C" void func_00334EC0(void);
extern "C" void func_0067B530(void);
extern "C" void func_00681230(void);
extern "C" asm void func_003357C0(void) {
    addiu sp, sp, -0x80
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s1, a0, zero
    sq s0, 0x10(sp)
    lui a0, 0x88
    addiu a0, a0, -0x850
    jal func_0010D300
    swc1 $f20, 0x0(sp)
    bnel v0, zero, L_00335A64
    ld ra, 0x30(sp)
    lw a0, 0x12C(s1)
    addiu v1, zero, 0x3
    beql a0, v1, L_00335A58
    daddu a0, s1, zero
    addiu a1, zero, 0x2
    beql a0, a1, L_0033599C
    daddu a0, s1, zero
    addiu v1, zero, 0x1
    beql a0, v1, L_003358E0
    daddu s0, zero, zero
    beql a0, zero, L_00335824
    lui a1, 0x7D
    b L_00335A60
    nop
L_00335824:
    addiu a0, s1, 0x1A4
    jal func_002173B0
    addiu a1, a1, 0x50F0
    beqz v0, L_00335A60
    nop
    lw v0, 0x12C(s1)
    bltz v0, L_0033584C
    addiu v1, s1, 0x12C
    addiu v0, v0, 0x1
    sw v0, 0x0(v1)
L_0033584C:
    lui v0, 0x13
    addiu a1, zero, 0x10
    ori a0, v0, 0x3A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    b L_00335A60
    nop
L_0033586C:
    bltzl v0, L_00335880
    srl v1, v0, 1
    mtc1 v0, $f0
    b L_00335898
    cvt.s.w $f20, $f0
L_00335880:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f20, $f0
    add.s $f20, $f20, $f20
L_00335898:
    lui v0, 0x4120
    mtc1 v0, $f12
    jal func_0067B530
    mov.s $f13, $f20
    lwc1 $f1, 0x138(s1)
    c.lt.s $f1, $f0
    bc1fl L_003358E0
    addiu s0, s0, 0x1
    lwc1 $f12, -0x64F0(gp)
    jal func_0067B530
    mov.s $f13, $f20
    lwc1 $f1, -0x64F4(gp)
    jal func_001EC4E0
    mul.s $f12, $f1, $f0
    lwc1 $f1, 0x138(s1)
    add.s $f0, $f1, $f0
    b L_003358EC
    swc1 $f0, 0x138(s1)
L_003358E0:
    sltiu v0, s0, 0xA
    bnel v0, zero, L_0033586C
    addiu v0, s0, 0x1
L_003358EC:
    lwc1 $f1, 0x13C(s1)
    lwc1 $f0, 0x138(s1)
    c.lt.s $f0, $f1
    bc1tl L_00335908
    lwc1 $f1, 0x138(s1)
    swc1 $f1, 0x138(s1)
    lwc1 $f1, 0x138(s1)
L_00335908:
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L_00335930
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a2, $f0
    b L_00335944
    nop
L_00335930:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, v0
L_00335944:
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00681230
    addiu a1, a1, 0x5178
    lui a1, 0x7D
    lui a2, 0x7D
    addiu a0, s1, 0x1A4
    addiu a1, a1, 0x50F0
    addiu a2, a2, 0x5190
    jal func_00218D20
    addiu a3, sp, 0x40
    lwc1 $f1, 0x138(s1)
    lwc1 $f0, 0x13C(s1)
    c.lt.s $f1, $f0
    bc1t L_00335A60
    nop
    lw v1, 0x12C(s1)
    bltz v1, L_00335A60
    addiu a0, s1, 0x12C
    addiu v1, v1, 0x1
    b L_00335A60
    sw v1, 0x0(a0)
L_0033599C:
    jal func_00333040
    nop
    beql v0, zero, L_00335A44
    lw v1, 0x12C(s1)
    addiu a0, sp, 0x70
    daddu a1, s1, zero
    jal func_00332B70
    addiu a2, zero, 0x2
    lw v0, 0x70(sp)
    andi v0, v0, 0x1
    beql v0, zero, L_003359D0
    addiu a1, sp, 0x71
    lw a1, 0x78(sp)
L_003359D0:
    jal func_00217920
    addiu a0, s1, 0x1A4
    lw v0, 0x70(sp)
    andi v0, v0, 0x1
    beql v0, zero, L_003359EC
    addiu a2, sp, 0x71
    lw a2, 0x78(sp)
L_003359EC:
    lui a3, 0x7D
    addiu a0, sp, 0x68
    addiu a1, s1, 0x1A4
    addiu a3, a3, 0x4FB0
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    lui v0, 0x15
    addiu a1, zero, 0x10
    ori a0, v0, 0x3A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    addiu a0, sp, 0x70
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v1, 0x12C(s1)
L_00335A44:
    bltz v1, L_00335A60
    addiu a0, s1, 0x12C
    addiu v1, v1, 0x1
    b L_00335A60
    sw v1, 0x0(a0)
L_00335A58:
    jal func_00334EC0
    nop
L_00335A60:
    ld ra, 0x30(sp)
L_00335A64:
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x80
}
