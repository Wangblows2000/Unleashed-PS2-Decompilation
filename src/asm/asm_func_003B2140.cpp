/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_002178B0(void);
extern "C" void func_00218350(void);
extern "C" void func_00218D20(void);
extern "C" void func_00218F40(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
#pragma schedule off
extern "C" asm void func_003B2140(void) {
    addiu sp, sp, -0xC0
    lui a1, 0x76
    sd ra, 0x30(sp)
    addiu a1, a1, 0x18B0
    sq s2, 0x20(sp)
    addiu v1, zero, 0x5
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    sq s0, 0x0(sp)
    addiu a0, sp, 0x60
L003B2168:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L003B2168
    nop
    daddu s0, zero, zero
    sll v0, s0, 2
L003B218C:
    addiu a0, s1, 0x1C4
    addu v0, v0, sp
    lw s2, 0x60(v0)
    jal func_002173B0
    daddu a1, s2, zero
    beql v0, zero, L003B21FC
    addiu s0, s0, 0x1
    lui a2, 0x7F
    addiu a0, s1, 0x1C4
    daddu a1, s2, zero
    jal func_00217440
    addiu a2, a2, -0x128
    beqz v0, L003B21F8
    nop
    lui a3, 0x7F
    daddu a2, s2, zero
    addiu a0, sp, 0xB8
    addiu a1, s1, 0x1C4
    addiu a3, a3, -0x118
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xB8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB8(sp)
L003B21F8:
    addiu s0, s0, 0x1
L003B21FC:
    sltiu v0, s0, 0x4
    bnel v0, zero, L003B218C
    sll v0, s0, 2
    lui a1, 0x76
    addiu a0, sp, 0x40
    addiu a1, a1, 0x18D0
    addiu v1, zero, 0x7
L003B2218:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L003B2218
    nop
    daddu s0, zero, zero
    sll v0, s0, 2
L003B223C:
    addiu a0, s1, 0x1C4
    addu v0, v0, sp
    lw s2, 0x40(v0)
    jal func_002173B0
    daddu a1, s2, zero
    beql v0, zero, L003B22AC
    addiu s0, s0, 0x1
    lui a2, 0x7F
    addiu a0, s1, 0x1C4
    daddu a1, s2, zero
    jal func_00217440
    addiu a2, a2, 0xFE0
    beqz v0, L003B22A8
    nop
    lui a3, 0x7F
    daddu a2, s2, zero
    addiu a0, sp, 0xB0
    addiu a1, s1, 0x1C4
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
L003B22A8:
    addiu s0, s0, 0x1
L003B22AC:
    sltiu v0, s0, 0x6
    bnel v0, zero, L003B223C
    sll v0, s0, 2
    lui a1, 0x7F
    addiu a0, s1, 0x1C4
    jal func_002173B0
    addiu a1, a1, 0xFD0
    beql v0, zero, L003B2388
    lwc1 $f1, -0x62E8(gp)
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s1, 0x1C4
    addiu a1, a1, 0xFD0
    jal func_00217440
    addiu a2, a2, 0x1000
    beqz v0, L003B2384
    nop
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s1, 0x1C4
    addiu a1, a1, 0xFD0
    jal func_00218F40
    addiu a2, a2, 0x1020
    daddu a1, v0, zero
    jal func_000DCC90
    addiu a0, sp, 0xA0
    lw v0, 0xA0(sp)
    andi v0, v0, 0x1
    beql v0, zero, L003B2328
    addiu a3, sp, 0xA1
    lw a3, 0xA8(sp)
L003B2328:
    lui a1, 0x7F
    lui a2, 0x7F
    addiu a0, s1, 0x1C4
    addiu a1, a1, 0xFD0
    jal func_00218D20
    addiu a2, a2, 0x1010
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x98
    addiu a1, s1, 0x1C4
    addiu a2, a2, 0xFD0
    addiu a3, a3, -0x118
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
L003B2384:
    lwc1 $f1, -0x62E8(gp)
L003B2388:
    daddu s0, zero, zero
    lwc1 $f0, -0x62E4(gp)
    swc1 $f1, 0x90(sp)
    b L003B24DC
    swc1 $f0, 0x94(sp)
L003B239C:
    addiu a0, s1, 0x1C4
    jal func_00217530
    addiu a2, a2, -0x128
    beql v0, zero, L003B24DC
    addiu s0, s0, 0x1
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x88
    addiu a1, s1, 0x1C4
    addiu a2, a2, 0xFD0
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x80
    addiu a1, s1, 0x1C4
    addiu a2, a2, 0xFC0
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    lui a1, 0x7F
    addiu a0, s1, 0x1C4
    addiu a1, a1, 0xC78
    jal func_00218350
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0x1C4
    addiu a1, a1, 0xC88
    jal func_00218350
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0x1C4
    addiu a1, a1, 0xC98
    jal func_00218350
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0x1C4
    addiu a1, a1, 0xCA8
    jal func_00218350
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0x1C4
    jal func_002178B0
    addiu a1, a1, 0xC78
    lui a1, 0x7F
    addiu a0, s1, 0x1C4
    jal func_002178B0
    addiu a1, a1, 0xC88
    lui a1, 0x7F
    addiu a0, s1, 0x1C4
    jal func_002178B0
    addiu a1, a1, 0xC98
    lui a1, 0x7F
    addiu a0, s1, 0x1C4
    jal func_002178B0
    addiu a1, a1, 0xCA8
    lui a1, 0x7F
    addiu a0, s1, 0x1C4
    addiu a1, a1, 0xFF8
    jal func_00218350
    daddu a2, zero, zero
    lui a1, 0x7F
    addiu a0, s1, 0x1C4
    addiu a1, a1, 0xFE8
    jal func_00218350
    daddu a2, zero, zero
    addiu s0, s0, 0x1
L003B24DC:
    sll v1, s0, 2
    addu v1, v1, sp
    lw a1, 0x90(v1)
    bnel a1, zero, L003B239C
    lui a2, 0x7F
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

