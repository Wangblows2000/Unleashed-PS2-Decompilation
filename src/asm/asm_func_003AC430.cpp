/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_0010D300(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_00217440(void);
extern "C" void func_002178B0(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_003B8CD0(void);
#pragma schedule off
extern "C" asm void func_003AC430(void) {
    addiu sp, sp, -0x100
    lui a2, 0x7F
    sd ra, 0x20(sp)
    lui a3, 0x7F
    sq s1, 0x10(sp)
    addiu a2, a2, 0x688
    sq s0, 0x0(sp)
    addiu a3, a3, -0x130
    daddu s0, a0, zero
    addiu t0, zero, 0x1
    lw a1, 0x86C(s0)
    jal func_002194A0
    addiu a0, sp, 0xF8
    lui v0, 0x85
    addiu a0, sp, 0xF8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF8(sp)
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xF0
    addiu a2, a2, 0x6F0
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF0(sp)
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xE8
    addiu a2, a2, 0x468
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xE0
    addiu a2, a2, 0x458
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
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x7B8
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AC580
    lw a0, 0x870(s0)
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xD8
    addiu a2, a2, 0x7B8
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
L003AC580:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x7B8
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AC5D8
    lw a0, 0x86C(s0)
    lw a1, 0x870(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xD0
    addiu a2, a2, 0x7B8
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
L003AC5D8:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x7C8
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AC630
    lw a0, 0x870(s0)
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xC8
    addiu a2, a2, 0x7C8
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
L003AC630:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x7C8
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AC688
    lw a0, 0x86C(s0)
    lw a1, 0x870(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xC0
    addiu a2, a2, 0x7C8
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC0(sp)
    lw a0, 0x86C(s0)
L003AC688:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0xC0
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AC6E0
    lw a0, 0x870(s0)
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xB8
    addiu a2, a2, 0xC0
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB8(sp)
    lw a0, 0x870(s0)
L003AC6E0:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0xC0
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AC738
    lw a0, -0x5028(gp)
    lw a1, 0x870(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xB0
    addiu a2, a2, 0xC0
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
    lw a0, -0x5028(gp)
L003AC738:
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003AC7AC
    lw a0, 0x878(s0)
    lw a0, 0x878(s0)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, -0x150
    jal func_00217440
    addiu a2, a2, -0x130
    bnel v0, zero, L003AC804
    lw a0, 0x86C(s0)
    lw a1, 0x878(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xA8
    addiu a2, a2, -0x150
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    b L003AC800
    nop
L003AC7AC:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, -0x140
    jal func_00217440
    addiu a2, a2, -0x130
    bnez v0, L003AC800
    nop
    lw a1, 0x878(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0xA0
    addiu a2, a2, -0x140
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
L003AC800:
    lw a0, 0x86C(s0)
L003AC804:
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0x3E8
    lw a0, 0x86C(s0)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0x400
    lw a0, 0x86C(s0)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0x420
    lui v0, 0x88
    lui a2, 0x88
    lw v0, -0x7C0(v0)
    addiu a2, a2, -0x7B8
    addiu a1, sp, 0x40
    addiu a0, zero, 0x3
    sw v0, 0x38(sp)
L003AC84C:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003AC84C
    addiu a1, a1, 0x8
    lui v0, 0x88
    lui v1, 0x88
    lw a1, -0x7A0(v0)
    lw a0, -0x79C(v1)
    lui v0, 0x88
    sw a1, 0x58(sp)
    sw a0, 0x5C(sp)
    addiu v1, zero, 0x67
    lw v0, -0x790(v0)
    lw a0, 0x38(sp)
    beq a0, v1, L003AC8EC
    sw v0, 0x68(sp)
    addiu v0, zero, 0x64
    beql a0, v0, L003AC8B0
    lw a1, 0x86C(s0)
    b L003AC924
    nop
L003AC8B0:
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x98
    addiu a2, a2, 0x7D8
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    b L003AC924
    nop
L003AC8EC:
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x90
    addiu a2, a2, 0x4F8
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
L003AC924:
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    beqz v0, L003AC970
    nop
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x88
    addiu a2, a2, 0xA50
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
L003AC970:
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f2, 0x16C0(v0)
    daddu s1, zero, zero
    lwc1 $f1, 0x16C4(v1)
    lui v0, 0x76
    lwc1 $f0, 0x16C8(v0)
    swc1 $f2, 0x78(sp)
    swc1 $f1, 0x7C(sp)
    b L003AC9CC
    swc1 $f0, 0x80(sp)
L003AC99C:
    addiu a0, sp, 0x70
    addiu a1, s0, 0x854
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x70(sp)
    addiu s1, s1, 0x1
L003AC9CC:
    sll v0, s1, 2
    addu v0, v0, sp
    lw a2, 0x78(v0)
    bnel a2, zero, L003AC99C
    lui a3, 0x7F
    jal func_003B8CD0
    daddu a0, s0, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

