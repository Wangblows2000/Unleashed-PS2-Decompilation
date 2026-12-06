/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000D71D0(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_0029F260(void);
extern "C" void SimpleModel_Construct(void);
extern "C" void func_0029FBB0(void);
extern "C" void func_002E1CD0(void);
extern "C" void func_002E2AA0(void);
extern "C" void func_002E4C90(void);
extern "C" void func_002E4EB0(void);
extern "C" void func_00364F90(void);
extern "C" void func_003689C0(void);
extern "C" void WorldMap_GetFlagPosition(void);
#pragma schedule off
extern "C" asm void func_004EA370(void) {
    addiu sp, sp, -0x120
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    lui s4, 0x81
    sq s2, 0x20(sp)
    addiu s4, s4, 0x4770
    sq s1, 0x10(sp)
    addiu a0, sp, 0x108
    daddu a1, s4, zero
    jal func_000DCC90
    sq s0, 0x0(sp)
    addiu a0, sp, 0x11C
    addiu a1, s5, 0xC
    jal func_002E4C90
    addiu a2, sp, 0x108
    addiu a0, sp, 0x108
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s3, sp, 0x11C
    jal func_002E2AA0
    daddu a0, s3, zero
    lui s1, 0x81
    daddu s2, v0, zero
    addiu s1, s1, 0x47A0
    addiu a0, sp, 0xF8
    jal func_000DCC90
    daddu a1, s1, zero
    addiu a0, sp, 0x118
    addiu a1, s5, 0xC
    jal func_002E4C90
    addiu a2, sp, 0xF8
    addiu a0, sp, 0xF8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s6, sp, 0x118
    jal func_002E2AA0
    daddu a0, s6, zero
    daddu s0, v0, zero
    addiu a0, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xCC(sp)
    lhu v1, 0x7B4(s5)
    addiu v0, zero, 0xC5C
    beq v1, v0, L004EA724
    addiu a0, zero, 0x1
    addiu v0, zero, 0xC4A
    beql v1, v0, L004EA5B0
    dsll32 v0, a0, 24
    addiu v0, zero, 0xC3F
    beql v1, v0, L004EA534
    dsll32 v0, a0, 24
    addiu v0, zero, 0xC3C
    beql v1, v0, L004EA4BC
    dsll32 v0, a0, 24
    beql v1, zero, L004EA470
    lw v0, 0x24(s5)
    b L004EA7E4
    nop
L004EA470:
    bnel v0, zero, L004EA580
    lw v0, 0x1C(s5)
    jal func_000D6BD0
    addiu a0, zero, 0x120
    beql v0, zero, L004EA494
    sw v0, 0x24(s5)
    jal SimpleModel_Construct
    daddu a0, v0, zero
    sw v0, 0x24(s5)
L004EA494:
    daddu a0, s2, zero
    addiu a1, zero, 0x771
    addiu a2, zero, 0x6
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu v0, zero, 0xC3C
    daddu a0, zero, zero
    sh v0, 0x7B4(s5)
    dsll32 v0, a0, 24
L004EA4BC:
    dsra32 v0, v0, 24
    beqz v0, L004EA4F0
    nop
    jal func_000FD610
    daddu a0, s2, zero
    sltu v0, zero, v0
    beqz v0, L004EA4E8
    nop
    jal func_000FD720
    daddu a0, s2, zero
    sltu v0, zero, v0
L004EA4E8:
    bnel v0, zero, L004EA51C
    lw a0, 0x24(s5)
L004EA4F0:
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, -0x5D40
    addiu a1, zero, -0x1
    jal func_002E1CD0
    sw v0, 0xCC(sp)
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004EA810
    addiu v0, zero, 0x1
L004EA51C:
    jal func_0029FBB0
    daddu a1, s3, zero
    addiu v0, zero, 0xC3F
    daddu a0, zero, zero
    sh v0, 0x7B4(s5)
    dsll32 v0, a0, 24
L004EA534:
    dsra32 v0, v0, 24
    beqz v0, L004EA550
    nop
    jal func_0029F260
    lw a0, 0x24(s5)
    bnez v0, L004EA57C
    nop
L004EA550:
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, -0x5D40
    addiu a1, zero, -0x1
    jal func_002E1CD0
    sw v0, 0xCC(sp)
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004EA810
    addiu v0, zero, 0x1
L004EA57C:
    lw v0, 0x1C(s5)
L004EA580:
    bnel v0, zero, L004EA7A0
    daddu a1, s4, zero
    daddu a0, s0, zero
    addiu a1, zero, 0x770
    addiu a2, zero, 0x6
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu v0, zero, 0xC4A
    daddu a0, zero, zero
    sh v0, 0x7B4(s5)
    dsll32 v0, a0, 24
L004EA5B0:
    dsra32 v0, v0, 24
    beqz v0, L004EA5E4
    nop
    jal func_000FD610
    daddu a0, s0, zero
    sltu v0, zero, v0
    beqz v0, L004EA5DC
    nop
    jal func_000FD720
    daddu a0, s0, zero
    sltu v0, zero, v0
L004EA5DC:
    bnez v0, L004EA610
    nop
L004EA5E4:
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, -0x5D40
    addiu a1, zero, -0x1
    jal func_002E1CD0
    sw v0, 0xCC(sp)
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004EA810
    addiu v0, zero, 0x1
L004EA610:
    jal func_00364F90
    nop
    jal func_003689C0
    daddu a0, v0, zero
    daddu a2, v0, zero
    addiu a0, sp, 0xB0
    daddu a1, s5, zero
    jal WorldMap_GetFlagPosition
    daddu a3, zero, zero
    lw a2, 0x478(s5)
    addiu a0, sp, 0xA0
    daddu a1, s5, zero
    jal WorldMap_GetFlagPosition
    daddu a3, zero, zero
    addiu a0, sp, 0x90
    addiu a1, sp, 0xB0
    jal func_000ED2F0
    addiu a2, sp, 0xA0
    addiu a0, sp, 0x80
    addiu a1, sp, 0xC0
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    jal func_001F93A0
    sw v0, 0xBC(sp)
    lui v0, 0x4000
    mtc1 v0, $f1
    nop
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    sll v0, v1, 2
    sw v1, 0x28(s5)
    addu v0, v0, v1
    sll v0, v0, 2
    sw v0, 0x2C(s5)
    b L004EA788
    sw zero, 0x678(s5)
L004EA6C0:
    jal func_000D6BD0
    addiu a0, zero, 0x120
    beql v0, zero, L004EA6DC
    sw v0, 0x114(sp)
    jal SimpleModel_Construct
    daddu a0, v0, zero
    sw v0, 0x114(sp)
L004EA6DC:
    addiu a0, s5, 0x18
    lw v1, 0x1C(s5)
    addiu a2, zero, 0x1
    lw v0, 0x20(s5)
    addiu a3, sp, 0x114
    sll v1, v1, 2
    jal func_000D71D0
    addu a1, v0, v1
    lw v1, 0x678(s5)
    lw v0, 0x20(s5)
    sll v1, v1, 2
    addu v0, v0, v1
    lw a0, 0x0(v0)
    jal func_0029FBB0
    daddu a1, s6, zero
    addiu v0, zero, 0xC5C
    daddu a0, zero, zero
    sh v0, 0x7B4(s5)
L004EA724:
    dsll32 v0, a0, 24
    dsra32 v0, v0, 24
    beqz v0, L004EA754
    nop
    lw v1, 0x678(s5)
    lw v0, 0x20(s5)
    sll v1, v1, 2
    addu v0, v0, v1
    jal func_0029F260
    lw a0, 0x0(v0)
    bnel v0, zero, L004EA780
    lw v0, 0x678(s5)
L004EA754:
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, -0x5D40
    addiu a1, zero, -0x1
    jal func_002E1CD0
    sw v0, 0xCC(sp)
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004EA810
    addiu v0, zero, 0x1
L004EA780:
    addiu v0, v0, 0x1
    sw v0, 0x678(s5)
L004EA788:
    lw v1, 0x678(s5)
    lw v0, 0x28(s5)
    slt v0, v1, v0
    bnez v0, L004EA6C0
    nop
    daddu a1, s4, zero
L004EA7A0:
    jal func_000DCC90
    addiu a0, sp, 0xE8
    addiu a0, s5, 0xC
    jal func_002E4EB0
    addiu a1, sp, 0xE8
    addiu a0, sp, 0xE8
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a1, s1, zero
    jal func_000DCC90
    addiu a0, sp, 0xD8
    addiu a0, s5, 0xC
    jal func_002E4EB0
    addiu a1, sp, 0xD8
    addiu a0, sp, 0xD8
    jal func_000D2760
    addiu a1, zero, -0x1
L004EA7E4:
    lui v0, 0x85
    sh zero, 0x7B4(s5)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x118
    sw v0, 0xCC(sp)
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu v0, zero, 0x3
L004EA810:
    ld ra, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

