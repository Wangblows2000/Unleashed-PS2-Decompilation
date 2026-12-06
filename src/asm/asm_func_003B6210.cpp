/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00217920(void);
extern "C" void func_00218A10(void);
extern "C" void func_00218A70(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_00287F60(void);
extern "C" void func_002C5C30(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void func_003B6210(void) {
    addiu sp, sp, -0x90
    lui v0, 0x76
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    lwc1 $f0, 0x19A0(v0)
    lw a0, 0x10(a1)
    lui v0, 0x76
    lui a1, 0x7F
    lwc1 $f2, 0x19A4(v0)
    addiu a1, a1, 0x11C8
    swc1 $f0, 0x50(sp)
    lui v0, 0x76
    lwc1 $f1, 0x19A8(v0)
    swc1 $f2, 0x54(sp)
    lui v0, 0x76
    lwc1 $f0, 0x19AC(v0)
    swc1 $f1, 0x58(sp)
    lui v0, 0x76
    lwc1 $f1, 0x19B0(v0)
    swc1 $f0, 0x5C(sp)
    lui v0, 0x76
    lwc1 $f0, 0x19B4(v0)
    swc1 $f1, 0x40(sp)
    lui v0, 0x76
    lwc1 $f1, 0x19B8(v0)
    swc1 $f0, 0x44(sp)
    lui v0, 0x76
    lwc1 $f0, 0x19BC(v0)
    swc1 $f1, 0x48(sp)
    jal func_00681890
    swc1 $f0, 0x4C(sp)
    bnel v0, zero, L003B630C
    lw a0, 0x10(s1)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x770
    addiu a2, a2, 0x11D0
    addiu a3, zero, 0x1
    jal func_00218A70
    addiu a0, v0, 0x1C4
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x770
    addiu a2, a2, 0x11E0
    addiu a3, zero, 0x1
    jal func_00218A70
    addiu a0, v0, 0x1C4
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x770
    addiu a2, a2, 0x11F0
    daddu a3, zero, zero
    jal func_00218A70
    addiu a0, v0, 0x1C4
    b L003B6384
    daddu s0, zero, zero
L003B630C:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x11F8
    bnel v0, zero, L003B6388
    lw a0, 0x14(s1)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x770
    addiu a2, a2, 0x11D0
    daddu a3, zero, zero
    jal func_00218A70
    addiu a0, v0, 0x1C4
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x770
    addiu a2, a2, 0x11E0
    daddu a3, zero, zero
    jal func_00218A70
    addiu a0, v0, 0x1C4
    lw v0, 0x50(s2)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a1, a1, 0x770
    addiu a2, a2, 0x11F0
    daddu a3, zero, zero
    jal func_00218A70
    addiu a0, v0, 0x1C4
    addiu s0, zero, 0x1
L003B6384:
    lw a0, 0x14(s1)
L003B6388:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, 0x1200
    bnel v0, zero, L003B6458
    lw a0, 0x14(s1)
    lw v0, 0x50(s2)
    lui a1, 0x7F
    addiu a1, a1, 0x770
    jal func_00217920
    addiu a0, v0, 0x1C4
    sll v0, s0, 2
    lw v1, 0x50(s2)
    addu v0, v0, sp
    lui a2, 0x7F
    lw a3, 0x50(v0)
    addiu a0, sp, 0x70
    addiu a2, a2, 0x770
    addiu a1, v1, 0x1C4
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x70(sp)
    lw v0, 0x50(s2)
    lui a2, 0x7F
    addiu v1, zero, 0x10
    addiu a0, sp, 0x88
    addiu a2, a2, 0x770
    sw zero, 0x12CC(v0)
    lw v0, 0x50(s2)
    sw zero, 0x12D0(v0)
    lw v0, 0x50(s2)
    sw v1, 0x12D4(v0)
    lw v0, 0x50(s2)
    jal func_00218A10
    addiu a1, v0, 0x1C4
    jal func_002864C0
    addiu a0, sp, 0x88
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, gp, -0x62B4
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    b L003B6598
    ld ra, 0x30(sp)
L003B6458:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x70
    bnel v0, zero, L003B64D8
    lw a0, 0x14(s1)
    lw v0, 0x50(s2)
    addiu a1, zero, 0x1
    lui a2, 0x7F
    addiu v1, zero, 0x8
    addiu a0, sp, 0x80
    addiu a2, a2, 0x770
    sw a1, 0x12CC(v0)
    lw v0, 0x50(s2)
    sw zero, 0x12D0(v0)
    lw v0, 0x50(s2)
    sw v1, 0x12D4(v0)
    lw v0, 0x50(s2)
    jal func_00218A10
    addiu a1, v0, 0x1C4
    jal func_002864C0
    addiu a0, sp, 0x80
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, gp, -0x62B0
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    b L003B6594
    nop
L003B64D8:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x30
    bnez v0, L003B6594
    nop
    sll v0, s0, 2
    lw v1, 0x50(s2)
    addu v0, v0, sp
    lui a2, 0x7F
    lw a3, 0x40(v0)
    addiu a0, sp, 0x68
    addiu a2, a2, 0x770
    addiu a1, v1, 0x1C4
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    lw v0, 0x50(s2)
    addiu v1, zero, 0x2
    lui a2, 0x7F
    addiu a0, sp, 0x78
    addiu a2, a2, 0x770
    sw v1, 0x12CC(v0)
    lw v0, 0x50(s2)
    jal func_00218A10
    addiu a1, v0, 0x1C4
    jal func_002864C0
    addiu a0, sp, 0x78
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, gp, -0x62AC
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    lui v0, 0x1C
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
L003B6594:
    ld ra, 0x30(sp)
L003B6598:
    addiu v0, zero, 0x1
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

