/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_0010D300(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_00217440(void);
extern "C" void func_002178B0(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_003AAE40(void);
extern "C" void func_003AAF70(void);
extern "C" void func_003AB130(void);
extern "C" void func_003AC390(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_003AB390(void) {
    addiu sp, sp, -0x100
    lui a1, 0x7F
    sd ra, 0x20(sp)
    addiu a1, a1, -0x130
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_003AAE40
    daddu s0, a0, zero
    daddu s1, zero, zero
L003AB3B4:
    lui a1, 0x7F
    addiu a2, s1, 0x1
    addiu a0, sp, 0x70
    jal func_00681230
    addiu a1, a1, 0xA00
    lw a0, 0x86C(s0)
    jal func_002178B0
    addiu a1, sp, 0x70
    addiu s1, s1, 0x1
    sltiu v0, s1, 0x6
    bnez v0, L003AB3B4
    nop
    lw a0, 0x86C(s0)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x180
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AB440
    lw a0, 0x870(s0)
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xF8
    addiu a2, a2, 0x180
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF8(sp)
    lw a0, 0x870(s0)
L003AB440:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x180
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AB498
    lw a0, 0x86C(s0)
    lw a1, 0x870(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xF0
    addiu a2, a2, 0x180
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF0(sp)
    lw a0, 0x86C(s0)
L003AB498:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0xC0
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AB4F0
    lw a0, 0x870(s0)
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xE8
    addiu a2, a2, 0xC0
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
    lw a0, 0x870(s0)
L003AB4F0:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0xC0
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AB548
    lw a0, 0x86C(s0)
    lw a1, 0x870(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xE0
    addiu a2, a2, 0xC0
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE0(sp)
    lw a0, 0x86C(s0)
L003AB548:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x720
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AB5A0
    lw a0, 0x870(s0)
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xD8
    addiu a2, a2, 0x720
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD8(sp)
    lw a0, 0x870(s0)
L003AB5A0:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x720
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AB5F8
    lw a0, 0x86C(s0)
    lw a1, 0x870(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xD0
    addiu a2, a2, 0x720
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD0(sp)
    lw a0, 0x86C(s0)
L003AB5F8:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x170
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AB650
    lw a0, 0x870(s0)
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xC8
    addiu a2, a2, 0x170
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
    lw a0, 0x870(s0)
L003AB650:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x170
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AB6A8
    lw a0, 0x870(s0)
    lw a1, 0x870(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xC0
    addiu a2, a2, 0x170
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC0(sp)
    lw a0, 0x870(s0)
L003AB6A8:
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, -0x110
    jal func_003AAF70
    daddu a0, s0, zero
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003AB734
    lw a0, 0x878(s0)
    lw a0, 0x878(s0)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, -0x150
    jal func_00217440
    addiu a2, a2, -0x130
    bnez v0, L003AB788
    nop
    lw a1, 0x878(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xB8
    addiu a2, a2, -0x150
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB8(sp)
    b L003AB788
    nop
L003AB734:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, -0x140
    jal func_00217440
    addiu a2, a2, -0x130
    bnez v0, L003AB788
    nop
    lw a1, 0x878(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xB0
    addiu a2, a2, -0x140
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
L003AB788:
    lui v0, 0x88
    lui a2, 0x88
    lw v0, -0x7C0(v0)
    addiu a2, a2, -0x7B8
    addiu a1, sp, 0x40
    addiu a0, zero, 0x3
    sw v0, 0x38(sp)
L003AB7A4:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003AB7A4
    addiu a1, a1, 0x8
    lui v0, 0x88
    lui v1, 0x88
    lw a1, -0x7A0(v0)
    lw a0, -0x79C(v1)
    lui v0, 0x88
    sw a1, 0x58(sp)
    sw a0, 0x5C(sp)
    addiu v1, zero, 0x7B
    lw v0, -0x790(v0)
    lw a0, 0x38(sp)
    beq a0, v1, L003AB84C
    sw v0, 0x68(sp)
    addiu v0, zero, 0x79
    beql a0, v0, L003AB850
    lw a1, 0x86C(s0)
    beql a0, zero, L003AB810
    lw a1, 0x86C(s0)
    b L003AB884
    nop
L003AB810:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xA8
    addiu a2, a2, 0x790
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    b L003AB884
    nop
L003AB84C:
    lw a1, 0x86C(s0)
L003AB850:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xA0
    addiu a2, a2, 0x7A0
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
L003AB884:
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    beql v0, zero, L003AB8DC
    daddu a0, s0, zero
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x98
    addiu a2, a2, 0x7B0
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    jal func_003AB130
    daddu a0, s0, zero
    daddu a0, s0, zero
L003AB8DC:
    jal func_003AC390
    nop
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

