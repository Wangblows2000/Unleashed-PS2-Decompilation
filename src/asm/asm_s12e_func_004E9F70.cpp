/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_0029F260(void);
extern "C" void func_0029F270(void);
extern "C" void SimpleModel_Construct(void);
extern "C" void func_0029FBB0(void);
extern "C" void func_002E1CD0(void);
extern "C" void func_002E2AA0(void);
extern "C" void func_002E4C90(void);
extern "C" void func_002E4EB0(void);
extern "C" void func_004E7920(void);
#pragma schedule off
extern "C" asm void func_004E9F70(void) {
    addiu sp, sp, -0x120
    lui a2, 0x76
    sd ra, 0x80(sp)
    addiu a2, a2, 0x7DF0
    sq s7, 0x70(sp)
    addiu a1, sp, 0xB0
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    addiu a0, zero, 0x4
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
L004E9FAC:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L004E9FAC
    addiu a1, a1, 0x8
    lui a2, 0x76
    addiu a1, sp, 0x90
    addiu a2, a2, 0x7E10
    addiu a0, zero, 0x4
L004E9FDC:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L004E9FDC
    addiu a1, a1, 0x8
    lw v0, 0x7A0(s5)
    addiu a0, sp, 0x108
    sll v0, v0, 2
    addu v0, v0, sp
    lw s3, 0xB0(v0)
    lw s4, 0x90(v0)
    jal func_000DCC90
    daddu a1, s3, zero
    addiu a0, sp, 0x11C
    addiu a1, s5, 0xC
    jal func_002E4C90
    addiu a2, sp, 0x108
    addiu a0, sp, 0x108
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s6, sp, 0x11C
    jal func_002E2AA0
    daddu a0, s6, zero
    lui s1, 0x81
    daddu s2, v0, zero
    addiu s1, s1, 0x45C0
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
    addiu s7, sp, 0x118
    jal func_002E2AA0
    daddu a0, s7, zero
    lhu v1, 0x7B4(s5)
    daddu s0, v0, zero
    addiu v0, zero, 0xC0F
    beq v1, v0, L004EA298
    addiu a0, zero, 0x1
    addiu v0, zero, 0xC0C
    beql v1, v0, L004EA230
    dsll32 v0, a0, 24
    addiu v0, zero, 0xBFD
    beql v1, v0, L004EA190
    dsll32 v0, a0, 24
    addiu v0, zero, 0xBFA
    beql v1, v0, L004EA124
    dsll32 v0, a0, 24
    beql v1, zero, L004EA0CC
    lw v0, 0x10(s5)
    b L004EA324
    addiu a0, sp, 0x118
L004EA0CC:
    bnel v0, zero, L004EA1D8
    lw v0, 0x14(s5)
    jal func_000D6BD0
    addiu a0, zero, 0x120
    beql v0, zero, L004EA0F0
    sw v0, 0x10(s5)
    jal SimpleModel_Construct
    daddu a0, v0, zero
    sw v0, 0x10(s5)
L004EA0F0:
    daddu a0, v0, zero
    jal func_0029F270
    daddu a1, zero, zero
    daddu a1, s4, zero
    daddu a0, s2, zero
    addiu a2, zero, 0x6
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu v0, zero, 0xBFA
    daddu a0, zero, zero
    sh v0, 0x7B4(s5)
    dsll32 v0, a0, 24
L004EA124:
    dsra32 v0, v0, 24
    beql v0, zero, L004EA15C
    addiu a0, sp, 0x118
    jal func_000FD610
    daddu a0, s2, zero
    sltu v0, zero, v0
    beqz v0, L004EA150
    nop
    jal func_000FD720
    daddu a0, s2, zero
    sltu v0, zero, v0
L004EA150:
    bnel v0, zero, L004EA178
    lw a0, 0x10(s5)
    addiu a0, sp, 0x118
L004EA15C:
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004EA340
    addiu v0, zero, 0x1
L004EA178:
    jal func_0029FBB0
    daddu a1, s6, zero
    addiu v0, zero, 0xBFD
    daddu a0, zero, zero
    sh v0, 0x7B4(s5)
    dsll32 v0, a0, 24
L004EA190:
    dsra32 v0, v0, 24
    beql v0, zero, L004EA1B0
    addiu a0, sp, 0x118
    jal func_0029F260
    lw a0, 0x10(s5)
    bnel v0, zero, L004EA1CC
    daddu a0, s5, zero
    addiu a0, sp, 0x118
L004EA1B0:
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004EA340
    addiu v0, zero, 0x1
L004EA1CC:
    jal func_004E7920
    nop
    lw v0, 0x14(s5)
L004EA1D8:
    bnel v0, zero, L004EA2DC
    daddu a1, s3, zero
    jal func_000D6BD0
    addiu a0, zero, 0x120
    beql v0, zero, L004EA1FC
    sw v0, 0x14(s5)
    jal SimpleModel_Construct
    daddu a0, v0, zero
    sw v0, 0x14(s5)
L004EA1FC:
    daddu a0, v0, zero
    jal func_0029F270
    daddu a1, zero, zero
    daddu a0, s0, zero
    addiu a1, zero, 0x77B
    addiu a2, zero, 0x6
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu v0, zero, 0xC0C
    daddu a0, zero, zero
    sh v0, 0x7B4(s5)
    dsll32 v0, a0, 24
L004EA230:
    dsra32 v0, v0, 24
    beql v0, zero, L004EA268
    addiu a0, sp, 0x118
    jal func_000FD610
    daddu a0, s0, zero
    sltu v0, zero, v0
    beqz v0, L004EA25C
    nop
    jal func_000FD720
    daddu a0, s0, zero
    sltu v0, zero, v0
L004EA25C:
    bnel v0, zero, L004EA284
    lw a0, 0x14(s5)
    addiu a0, sp, 0x118
L004EA268:
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004EA340
    addiu v0, zero, 0x1
L004EA284:
    jal func_0029FBB0
    daddu a1, s7, zero
    addiu v0, zero, 0xC0F
    daddu a0, zero, zero
    sh v0, 0x7B4(s5)
L004EA298:
    dsll32 v0, a0, 24
    dsra32 v0, v0, 24
    beql v0, zero, L004EA2BC
    addiu a0, sp, 0x118
    jal func_0029F260
    lw a0, 0x14(s5)
    bnez v0, L004EA2D8
    nop
    addiu a0, sp, 0x118
L004EA2BC:
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004EA340
    addiu v0, zero, 0x1
L004EA2D8:
    daddu a1, s3, zero
L004EA2DC:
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
    addiu a0, sp, 0x118
L004EA324:
    addiu a1, zero, -0x1
    jal func_002E1CD0
    sh zero, 0x7B4(s5)
    addiu a0, sp, 0x11C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu v0, zero, 0x3
L004EA340:
    ld ra, 0x80(sp)
    lq s7, 0x70(sp)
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

