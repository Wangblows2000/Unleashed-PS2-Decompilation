/* ASM FALLBACK: 3 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_003432D0(void);
extern "C" void func_0053A030(void);
#pragma schedule off
extern "C" asm void func_00453560(void) {
    addiu sp, sp, -0xE0
    lbu v0, -0x5DA8(gp)
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    beqz v0, L004537E8
    daddu s1, a1, zero
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f2, 0x5730(v0)
    daddu s0, zero, zero
    lwc1 $f1, 0x5734(v1)
    lui v0, 0x76
    lwc1 $f0, 0x5738(v0)
    swc1 $f2, 0xD0(sp)
    swc1 $f1, 0xD4(sp)
    b L004535F4
    swc1 $f0, 0xD8(sp)
L004535B0:
    jal func_00217530
    daddu a1, s1, zero
    beql v0, zero, L004535F4
    addiu s0, s0, 0x1
    lw a3, 0xD0(sp)
    addiu a0, sp, 0xC8
    addiu a1, s2, 0x124
    daddu a2, s1, zero
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
    addiu s0, s0, 0x1
L004535F4:
    sll v0, s0, 2
    addu v0, v0, sp
    lw a2, 0xD0(v0)
    bnel a2, zero, L004535B0
    addiu a0, s2, 0x124
    lui a2, 0x80
    addiu a0, s2, 0x124
    daddu a1, s1, zero
    jal func_00217530
    addiu a2, a2, -0x4660
    beql v0, zero, L00453890
    ld ra, 0x30(sp)
    lw a3, 0xD0(sp)
    daddu a2, s1, zero
    addiu a0, sp, 0xC0
    addiu a1, s2, 0x124
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC0(sp)
    addiu v1, sp, 0x40
    beqz v1, L0045367C
    addiu v0, zero, 0x54
L00453660:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L00453660
    nop
L0045367C:
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f1, 0x56A8(v0)
    ld a0, 0x56A0(v1)
    lui v0, 0x76
    sd a0, 0x40(sp)
    lwc1 $f2, 0x56B0(v0)
    lui v1, 0x76
    swc1 $f1, 0x48(sp)
    lwc1 $f0, 0x56B4(v1)
    lui v0, 0x76
    lwc1 $f1, 0x56B8(v0)
    swc1 $f2, 0x4C(sp)
    lui v1, 0x76
    swc1 $f0, 0x50(sp)
    lui v0, 0x76
    lwc1 $f0, 0x56C0(v0)
    swc1 $f1, 0x54(sp)
    lui v0, 0x76
    lwc1 $f1, 0x56C4(v0)
    swc1 $f0, 0x58(sp)
    lui v0, 0x76
    lwc1 $f0, 0x56C8(v0)
    swc1 $f1, 0x5C(sp)
    lwc1 $f1, 0x56D0(v1)
    swc1 $f0, 0x60(sp)
    lui v0, 0x76
    lwc1 $f0, 0x56D4(v0)
    swc1 $f1, 0x64(sp)
    lui v1, 0x76
    lwc1 $f1, 0x56D8(v1)
    swc1 $f0, 0x68(sp)
    lui v0, 0x76
    lwc1 $f0, 0x56E0(v0)
    swc1 $f1, 0x6C(sp)
    lui v1, 0x76
    lwc1 $f1, 0x56E4(v1)
    swc1 $f0, 0x70(sp)
    lui v0, 0x76
    lwc1 $f0, 0x56E8(v0)
    swc1 $f1, 0x74(sp)
    lui v1, 0x76
    lwc1 $f1, 0x56F0(v1)
    swc1 $f0, 0x78(sp)
    lui v0, 0x76
    lwc1 $f0, 0x56F4(v0)
    swc1 $f1, 0x7C(sp)
    lui v1, 0x76
    lwc1 $f1, 0x56F8(v1)
    swc1 $f0, 0x80(sp)
    lui v0, 0x76
    lwc1 $f0, 0x5700(v0)
    swc1 $f1, 0x84(sp)
    lui v1, 0x76
    lwc1 $f1, 0x5704(v1)
    swc1 $f0, 0x88(sp)
    lui v0, 0x76
    lwc1 $f0, 0x5708(v0)
    swc1 $f1, 0x8C(sp)
    swc1 $f0, 0x90(sp)
    lw v1, 0x174(s2)
    bltz v1, L004537A0
    sw zero, 0x180(s2)
    slti at, v1, 0x4
    beqz at, L004537A0
    nop
    sll v0, v1, 1
    daddu a0, s2, zero
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x40
L004537A0:
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xB0
    addiu a1, s2, 0x124
    addiu a2, a2, -0x4678
    addiu a3, a3, -0x4748
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
    jal func_003432D0
    lw a0, 0x164(s2)
    b L0045388C
    nop
L004537E8:
    lui v1, 0x76
    lui v0, 0x76
    lwc1 $f0, 0x5740(v1)
    addiu a0, s2, 0x124
    lwc1 $f2, 0x5744(v0)
    lui v1, 0x76
    swc1 $f0, 0xA0(sp)
    lui v0, 0x76
    lwc1 $f1, 0x5748(v1)
    swc1 $f2, 0xA4(sp)
    lwc1 $f0, 0x574C(v0)
    swc1 $f1, 0xA8(sp)
    jal func_002173B0
    swc1 $f0, 0xAC(sp)
    beqz v0, L0045388C
    nop
    b L00453878
    daddu s0, zero, zero
L00453830:
    jal func_00217440
    daddu a1, s1, zero
    beql v0, zero, L00453878
    addiu s0, s0, 0x1
    lui a3, 0x80
    addiu a0, sp, 0xB8
    addiu a1, s2, 0x124
    daddu a2, s1, zero
    addiu a3, a3, -0x4658
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB8(sp)
    addiu s0, s0, 0x1
L00453878:
    sll v1, s0, 2
    addu v1, v1, sp
    lw a2, 0xA0(v1)
    bnel a2, zero, L00453830
    addiu a0, s2, 0x124
L0045388C:
    ld ra, 0x30(sp)
L00453890:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

