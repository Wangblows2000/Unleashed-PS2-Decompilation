/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_002172B0(void);
extern "C" void func_00218A70(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_003432D0(void);
extern "C" void func_00348710(void);
extern "C" void func_00348BB0(void);
extern "C" void func_00348E40(void);
extern "C" void func_00444300(void);
extern "C" void func_00444380(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
#pragma schedule off
extern "C" asm void func_004435C0(void) {
    addiu sp, sp, -0x150
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s1, a0, zero
    sq s0, 0x10(sp)
    addiu a0, s1, 0x80C
    jal func_002172B0
    swc1 $f20, 0x0(sp)
    lui v0, 0x88
    lw v0, -0x83C(v0)
    bnel v0, zero, L00443630
    lui a2, 0x80
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x148
    addiu a1, s1, 0x80C
    addiu a2, a2, -0x56A8
    addiu a3, a3, -0x5740
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x148
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x148(sp)
    b L00443668
    lbu v0, -0x5E08(gp)
L00443630:
    lui a3, 0x80
    addiu a0, sp, 0x140
    addiu a1, s1, 0x80C
    addiu a2, a2, -0x5798
    addiu a3, a3, -0x5740
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x140(sp)
    lbu v0, -0x5E08(gp)
L00443668:
    beqz v0, L00443724
    nop
    lwc1 $f0, -0x5E04(gp)
    lui v1, 0x43E0
    mtc1 v1, $f1
    lui v0, 0x88
    lhu s0, -0x7C8(v0)
    lw a0, 0x31C(s1)
    jal func_003432D0
    mul.s $f20, $f1, $f0
    lw a0, 0x31C(s1)
    lui v0, 0x4380
    mov.s $f13, $f20
    daddu a1, zero, zero
    mtc1 v0, $f12
    daddu a2, s0, zero
    jal func_00348710
    addiu a3, zero, 0x1
    jal func_0047D8A0
    nop
    jal func_0047DAA0
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L00443700
    lw a0, 0x31C(s1)
    lw a0, 0x31C(s1)
    lwc1 $f12, -0x5E54(gp)
    daddu a1, zero, zero
    jal func_00348E40
    daddu a2, s0, zero
    lw a0, 0x31C(s1)
    lwc1 $f12, -0x5E50(gp)
    daddu a2, s0, zero
    jal func_00348BB0
    daddu a1, zero, zero
    b L00443724
    nop
L00443700:
    lwc1 $f12, -0x5E4C(gp)
    daddu a1, zero, zero
    jal func_00348E40
    daddu a2, s0, zero
    lw a0, 0x31C(s1)
    lwc1 $f12, -0x5E48(gp)
    daddu a2, s0, zero
    jal func_00348BB0
    daddu a1, zero, zero
L00443724:
    lui v0, 0x88
    lw v0, -0x83C(v0)
    bnel v0, zero, L004437B4
    lui v0, 0x88
    lui v0, 0x88
    lui a1, 0x76
    lw a2, -0x84C(v0)
    addiu a1, a1, 0x5310
    addiu a0, sp, 0x120
    addiu v1, zero, 0x7
L0044374C:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L0044374C
    nop
    b L004437A0
    daddu a3, zero, zero
L00443770:
    addu v0, v0, sp
    lw v0, 0x120(v0)
    bnel a2, v0, L004437A0
    addiu a3, a3, 0x1
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x80C
    addiu a1, a1, -0x56A8
    jal func_00218A70
    addiu a2, a2, -0x5770
    b L00443828
    nop
L004437A0:
    sltiu v0, a3, 0x7
    bnel v0, zero, L00443770
    sll v0, a3, 2
    b L00443828
    nop
L004437B4:
    lui a1, 0x76
    lw a2, -0x84C(v0)
    addiu a1, a1, 0x5330
    addiu a0, sp, 0x100
    addiu v1, zero, 0x7
L004437C8:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L004437C8
    nop
    b L0044381C
    daddu a3, zero, zero
L004437EC:
    addu v0, v0, sp
    lw v0, 0x100(v0)
    bnel a2, v0, L0044381C
    addiu a3, a3, 0x1
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s1, 0x80C
    addiu a1, a1, -0x5798
    jal func_00218A70
    addiu a2, a2, -0x5770
    b L00443828
    nop
L0044381C:
    sltiu v0, a3, 0x7
    bnel v0, zero, L004437EC
    sll v0, a3, 2
L00443828:
    lui v0, 0x88
    lui a2, 0x88
    lw v0, -0x7C0(v0)
    addiu a2, a2, -0x7B8
    addiu a1, sp, 0xD0
    addiu a0, zero, 0x3
    sw v0, 0xC8(sp)
L00443844:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L00443844
    addiu a1, a1, 0x8
    lui v0, 0x88
    lui v1, 0x88
    lw a2, -0x7A0(v0)
    lw a1, -0x79C(v1)
    lw s0, 0xC8(sp)
    lui v0, 0x88
    sw a2, 0xE8(sp)
    lw a0, -0x790(v0)
    lui v1, 0x88
    sw a1, 0xEC(sp)
    lh a1, -0x7C2(v1)
    lui v0, 0x88
    lw v0, -0x83C(v0)
    bnez v0, L00443910
    sw a0, 0xF8(sp)
    lui a2, 0x76
    addiu a0, sp, 0x80
    addiu a2, a2, 0x5350
    addiu v1, zero, 0xD
L004438B0:
    lw v0, 0x0(a2)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a2, a2, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L004438B0
    nop
    jal func_00444300
    daddu a0, s1, zero
    b L004438FC
    daddu a1, zero, zero
L004438DC:
    addu v1, v1, sp
    lw v1, 0x80(v1)
    bnel s0, v1, L004438FC
    addiu a1, a1, 0x1
    jal func_00444380
    daddu a0, s1, zero
    b L0044397C
    ld ra, 0x30(sp)
L004438FC:
    sltiu v1, a1, 0xD
    bnel v1, zero, L004438DC
    sll v1, a1, 2
    b L00443978
    nop
L00443910:
    lui a2, 0x76
    addiu a0, sp, 0x40
    addiu a2, a2, 0x5390
    addiu v1, zero, 0xF
L00443920:
    lw v0, 0x0(a2)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a2, a2, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L00443920
    nop
    jal func_00444300
    daddu a0, s1, zero
    b L0044396C
    daddu a1, zero, zero
L0044394C:
    addu v1, v1, sp
    lw v1, 0x40(v1)
    bnel s0, v1, L0044396C
    addiu a1, a1, 0x1
    jal func_00444380
    daddu a0, s1, zero
    b L00443978
    nop
L0044396C:
    sltiu v1, a1, 0xF
    bnel v1, zero, L0044394C
    sll v1, a1, 2
L00443978:
    ld ra, 0x30(sp)
L0044397C:
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on

