/* ASM FALLBACK: 4 C attempts did not reproduce the original (stack slot order of the loop string local) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_0010D300(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00218A70(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00312420(void);
extern "C" void func_003AAC80(void);
extern "C" void func_003AAE40(void);
extern "C" void func_003ABBB0(void);
extern "C" void func_003B47F0(void);
#pragma schedule off
extern "C" asm void func_003ABF00(void) {
    addiu sp, sp, -0x80
    lui a1, 0x7F
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw a0, 0x86C(a0)
    jal func_00217920
    addiu a1, a1, 0x678
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x6F0
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x6E0
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x4C0
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x988
    lui a1, 0x7F
    daddu a0, s1, zero
    jal func_003AAE40
    addiu a1, a1, -0x128
    lwc1 $f1, 0xC08(s1)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L003ABF90
    lw s0, 0xA58(s1)
    addiu s0, s0, 0x1
L003ABF90:
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x6E0
    addiu a2, a2, 0xA18
    jal func_00218A70
    daddu a3, s0, zero
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x6E0
    addiu a2, a2, 0xA28
    jal func_00218A70
    daddu a3, s0, zero
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    lui a2, 0x7F
    daddu a3, s0, zero
    addiu a1, a1, 0x6E0
    jal func_00218A70
    addiu a2, a2, 0xA38
    lw a0, 0x870(s1)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0x720
    lw a0, 0x870(s1)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0x180
    lw a1, 0x870(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x68
    addiu a2, a2, 0x160
    addiu a3, a3, 0x200
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    lw a0, 0x870(s1)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0x160
    lw a1, 0x870(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x60
    addiu a2, a2, 0x170
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x60(sp)
    lw a0, 0x870(s1)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0x170
    lw a1, 0x870(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x58
    addiu a2, a2, 0xC0
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x58
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x58(sp)
    lw a0, 0x870(s1)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0xC0
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x638
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x658
    jal func_003B47F0
    daddu a0, s1, zero
    jal func_003AAC80
    daddu a0, s1, zero
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    beql v0, zero, L003AC174
    lw a1, 0x86C(s1)
    lw a1, 0x86C(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x30
    addiu a2, a2, 0x7B0
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x30
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x30(sp)
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x7B0
    jal func_003ABBB0
    daddu a0, s1, zero
    lw a1, 0x86C(s1)
L003AC174:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x50
    addiu a2, a2, 0x638
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x50(sp)
    lw a1, 0x86C(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x48
    addiu a2, a2, 0x658
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x48
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x48(sp)
    lw a1, 0x86C(s1)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x40
    addiu a2, a2, 0x988
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x40(sp)
    lw a0, 0x86C(s1)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0x988
    daddu s0, zero, zero
L003AC22C:
    lui a1, 0x7F
    addiu a0, sp, 0x70
    jal func_000DCC90
    addiu a1, a1, 0x668
    addiu v0, s0, 0x31
    addiu a0, sp, 0x70
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v0, 0x70(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003AC264
    addiu a2, sp, 0x71
    lw a2, 0x78(sp)
L003AC264:
    lw a1, 0x86C(s1)
    lui a3, 0x7F
    addiu a0, sp, 0x38
    addiu a3, a3, 0xA48
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x38
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x38(sp)
    lw v0, 0x70(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003AC2A8
    addiu a1, sp, 0x71
    lw a1, 0x78(sp)
L003AC2A8:
    jal func_002178B0
    lw a0, 0x86C(s1)
    addiu a0, sp, 0x70
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s0, s0, 0x1
    sltiu v1, s0, 0x6
    bnez v1, L003AC22C
    nop
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

