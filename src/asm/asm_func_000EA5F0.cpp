/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000E7490(void);
extern "C" void func_000E77C0(void);
extern "C" void func_000E7FB0(void);
extern "C" void func_000EA5C0(void);
extern "C" void func_000EA5D0(void);
extern "C" void func_000EAEF0(void);
extern "C" void func_000EAF00(void);
extern "C" void func_000FD090(void);
extern "C" void func_000FD0C0(void);
extern "C" void func_000FDA10(void);
extern "C" void func_000FE160(void);
extern "C" void func_000FE1A0(void);
extern "C" void func_0010D300(void);
extern "C" void func_0010D330(void);
extern "C" void func_00505130(void);
extern "C" void func_00505240(void);
extern "C" void func_00505280(void);
#pragma schedule off
extern "C" asm void func_000EA5F0(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s2, a1, zero
    sq s1, 0x10(sp)
    daddu a0, s2, zero
    addiu a1, zero, 0x4
    jal func_000FDA10
    sq s0, 0x0(sp)
    daddu a1, v0, zero
    jal func_000FE1A0
    addiu a0, sp, 0xA0
    addiu a0, sp, 0xA0
    jal func_000FDA10
    addiu a1, zero, 0xD
    daddu a1, v0, zero
    jal func_000FE1A0
    addiu a0, sp, 0x70
    jal func_000FD090
    addiu a0, sp, 0x40
    daddu a0, s2, zero
    addiu a1, zero, 0x6
    jal func_000FDA10
    daddu s1, zero, zero
    jal func_000EA5C0
    daddu a0, v0, zero
    slti v0, v0, 0x20
    bnez v0, L000EA6C8
    nop
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x6
    jal func_000EAF00
    daddu a0, v0, zero
    lui a0, 0x88
    daddu s0, v0, zero
    jal func_000E77C0
    addiu a0, a0, -0x850
    slt at, v0, s0
    beqz at, L000EA6C8
    nop
    daddu a0, s2, zero
    jal func_000FDA10
    addiu a1, zero, 0x6
    lui a0, 0x88
    daddu s0, v0, zero
    jal func_000E77C0
    addiu a0, a0, -0x850
    daddu a0, s0, zero
    jal func_000FDA10
    daddu a1, v0, zero
    jal func_000EA5D0
    daddu a0, v0, zero
    daddu s1, v0, zero
L000EA6C8:
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    beql v0, zero, L000EA8F4
    lui a0, 0x88
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    jal func_00505240
    daddu a0, v0, zero
    addiu a0, sp, 0xA0
    jal func_000FDA10
    daddu a1, zero, zero
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EA748
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x2000
    addiu a0, sp, 0xA0
L000EA748:
    jal func_000FDA10
    addiu a1, zero, 0x1
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EA798
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x2000
    addiu a0, sp, 0xA0
L000EA798:
    jal func_000FDA10
    addiu a1, zero, 0x3
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnez v0, L000EA7E4
    nop
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x1000
L000EA7E4:
    lui a0, 0x88
    jal func_000E7490
    addiu a0, a0, -0x850
    addiu v1, zero, 0x2E
    bnel v0, v1, L000EA850
    addiu a0, sp, 0xA0
    addiu a0, sp, 0xA0
    jal func_000FDA10
    addiu a1, zero, 0x5
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnez v0, L000EA84C
    nop
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x1000
L000EA84C:
    addiu a0, sp, 0xA0
L000EA850:
    jal func_000FDA10
    addiu a1, zero, 0xB
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EA8A0
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x2000
    addiu a0, sp, 0xA0
L000EA8A0:
    jal func_000FDA10
    addiu a1, zero, 0xC
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EAE7C
    daddu s0, zero, zero
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x1000
    b L000EADEC
    nop
L000EA8F4:
    jal func_0010D330
    addiu a0, a0, -0x850
    beqz v0, L000EABA4
    nop
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    jal func_00505240
    daddu a0, v0, zero
    addiu a0, sp, 0xA0
    jal func_000FDA10
    daddu a1, zero, zero
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EA970
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x2000
    addiu a0, sp, 0xA0
L000EA970:
    jal func_000FDA10
    addiu a1, zero, 0x1
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EA9C0
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x2000
    addiu a0, sp, 0xA0
L000EA9C0:
    jal func_000FDA10
    addiu a1, zero, 0x3
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EAA10
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x1000
    addiu a0, sp, 0xA0
L000EAA10:
    jal func_000FDA10
    addiu a1, zero, 0x4
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EAA60
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x1000
    addiu a0, sp, 0xA0
L000EAA60:
    jal func_000FDA10
    addiu a1, zero, 0x7
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EAAB0
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x1000
    addiu a0, sp, 0xA0
L000EAAB0:
    jal func_000FDA10
    addiu a1, zero, 0x8
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EAB00
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x2000
    addiu a0, sp, 0xA0
L000EAB00:
    jal func_000FDA10
    addiu a1, zero, 0xA
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EAB50
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x1000
    addiu a0, sp, 0xA0
L000EAB50:
    jal func_000FDA10
    addiu a1, zero, 0xC
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnez v0, L000EADEC
    nop
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x1000
    b L000EADEC
    nop
L000EABA4:
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    jal func_00505240
    daddu a0, v0, zero
    addiu a0, sp, 0xA0
    jal func_000FDA10
    daddu a1, zero, zero
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EAC10
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x2000
    addiu a0, sp, 0xA0
L000EAC10:
    jal func_000FDA10
    addiu a1, zero, 0x1
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EAC60
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x2000
    addiu a0, sp, 0xA0
L000EAC60:
    jal func_000FDA10
    addiu a1, zero, 0x3
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EACB0
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x1000
    addiu a0, sp, 0xA0
L000EACB0:
    jal func_000FDA10
    addiu a1, zero, 0x4
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EAD00
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x1000
    addiu a0, sp, 0xA0
L000EAD00:
    jal func_000FDA10
    addiu a1, zero, 0x5
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EAD50
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x1000
    addiu a0, sp, 0xA0
L000EAD50:
    jal func_000FDA10
    addiu a1, zero, 0x6
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnel v0, zero, L000EADA0
    addiu a0, sp, 0xA0
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x1000
    addiu a0, sp, 0xA0
L000EADA0:
    jal func_000FDA10
    addiu a1, zero, 0xC
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x40
    jal func_000EA5C0
    addiu a0, sp, 0x40
    daddu s0, v0, zero
    slti v0, s0, 0x20
    bnez v0, L000EADEC
    nop
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s0, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x1000
L000EADEC:
    daddu s0, zero, zero
    b L000EAE7C
    nop
L000EADF8:
    jal func_000FDA10
    daddu a1, s0, zero
    jal func_000EAF00
    daddu a0, v0, zero
    blezl v0, L000EAE7C
    addiu s0, s0, 0x1
    beql s1, zero, L000EAE2C
    addiu a0, sp, 0x70
    addu v0, s1, s0
    lbu v0, 0x0(v0)
    beqz v0, L000EAE78
    nop
    addiu a0, sp, 0x70
L000EAE2C:
    jal func_000FDA10
    daddu a1, s0, zero
    daddu a0, v0, zero
    jal func_000FDA10
    daddu a1, zero, zero
    jal func_000EA5C0
    daddu a0, v0, zero
    daddu s2, v0, zero
    slti v0, s2, 0x20
    bnez v0, L000EAE78
    nop
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    addiu a2, s2, 0x400
    daddu a0, v0, zero
    jal func_00505280
    addiu a1, zero, 0x1000
L000EAE78:
    addiu s0, s0, 0x1
L000EAE7C:
    addiu a0, sp, 0x70
    jal func_000EAF00
    nop
    slt v0, s0, v0
    bnel v0, zero, L000EADF8
    addiu a0, sp, 0x70
    jal func_000E7FB0
    nop
    jal func_000EAEF0
    daddu a0, v0, zero
    jal func_00505130
    daddu a0, v0, zero
    addiu a0, sp, 0x40
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x70
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xA0
    jal func_000FD0C0
    addiu a1, zero, -0x1
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

