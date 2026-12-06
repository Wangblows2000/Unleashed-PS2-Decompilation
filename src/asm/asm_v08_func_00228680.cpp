/* ASM FALLBACK: large function (over 1500 bytes); no C attempt made in this session, asm used under the fallback policy */
#include "common.h"
extern "C" void func_000D15C0(void);
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BE0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000E9D30(void);
extern "C" void func_00100740(void);
extern "C" void func_00160B20(void);
extern "C" void func_001FA390(void);
extern "C" void func_001FA500(void);
extern "C" void func_00223330(void);
extern "C" void func_00227AC0(void);
extern "C" void func_00228CA0(void);
extern "C" void PathAnimation_Entity_Construct(void);
extern "C" void func_00235030(void);
extern "C" void func_00235080(void);
extern "C" void func_00235090(void);
extern "C" void func_00539630(void);
extern "C" void func_00539830(void);
#pragma schedule off
extern "C" asm void func_00228680(void) {
    addiu sp, sp, -0x180
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    daddu s6, a1, zero
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, 0x0(a1)
    sw v0, 0x14(a0)
    lw s0, 0x4(a1)
    lw v0, 0x18(a0)
    beq s0, v0, L0022872C
    daddu s2, a0, zero
    beql s0, zero, L002286E0
    lw s1, 0x18(s2)
    ld v0, 0x0(s0)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s0)
    lw s1, 0x18(s2)
L002286E0:
    beql s1, zero, L0022872C
    sw s0, 0x18(s2)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00228728
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00228728
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00228728:
    sw s0, 0x18(s2)
L0022872C:
    jal func_00235080
    lw a0, 0x0(s6)
    daddu s1, v0, zero
    sll v0, s1, 3
    addiu s0, v0, 0x10
    jal func_000D6BE0
    daddu a0, s0, zero
    lui a1, 0x23
    lui a2, 0x23
    daddu a0, v0, zero
    addiu a1, a1, -0x7320
    addiu a2, a2, -0x7BF0
    addiu a3, zero, 0x8
    jal func_00539830
    daddu t0, s1, zero
    lw a0, 0x1C(s2)
    lui a1, 0x23
    addiu a1, a1, -0x7BF0
    jal func_00539630
    sw v0, 0x1C(s2)
    jal func_000D6BE0
    daddu a0, s0, zero
    lui a1, 0x23
    lui a2, 0x23
    daddu a0, v0, zero
    addiu a1, a1, -0x7330
    addiu a2, a2, -0x7CA0
    addiu a3, zero, 0x8
    jal func_00539830
    daddu t0, s1, zero
    lw a0, 0x20(s2)
    lui a1, 0x23
    addiu a1, a1, -0x7CA0
    jal func_00539630
    sw v0, 0x20(s2)
    b L00228C54
    daddu s0, zero, zero
L002287C0:
    addiu a0, sp, 0x168
    jal func_00235030
    daddu a2, s0, zero
    lw a0, 0x0(s6)
    daddu a1, s0, zero
    jal func_00235090
    daddu s4, zero, zero
    daddu a1, v0, zero
    jal func_000DCC90
    addiu a0, sp, 0x158
    lui a1, 0x7C
    addiu a0, sp, 0x158
    addiu a1, a1, 0x5D80
    jal func_00160B20
    addiu a2, zero, -0x1
    addiu a3, zero, -0x1
    beql v0, a3, L0022887C
    lw a1, 0x168(sp)
    addiu a2, v0, 0x1
    addiu a0, sp, 0x148
    jal func_00223330
    addiu a1, sp, 0x158
    lui a1, 0x7C
    addiu a0, sp, 0x148
    jal func_00100740
    addiu a1, a1, 0x5D88
    bnel v0, zero, L00228838
    lui a1, 0x7C
    b L0022886C
    daddiu s4, zero, 0x1
L00228838:
    addiu a0, sp, 0x148
    jal func_00100740
    addiu a1, a1, 0x5D90
    bnel v0, zero, L00228854
    lui a1, 0x7C
    b L0022886C
    daddiu s4, zero, 0x1
L00228854:
    addiu a0, sp, 0x148
    jal func_00100740
    addiu a1, a1, 0x5D98
    bnel v0, zero, L00228870
    addiu a0, sp, 0x148
    daddiu s4, zero, 0x1
L0022886C:
    addiu a0, sp, 0x148
L00228870:
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a1, 0x168(sp)
L0022887C:
    jal func_00228CA0
    addiu a0, sp, 0x138
    lw s3, 0x168(sp)
    addiu a0, sp, 0xA0
    jal func_001FA390
    addiu a1, s3, 0x70
    addiu a1, s3, 0x30
    addiu a0, sp, 0xE0
    jal func_001FA500
    addiu a2, sp, 0xA0
    daddu t1, s4, zero
    addiu a0, sp, 0x140
    addiu a1, sp, 0x158
    addiu a2, sp, 0x138
    addiu a3, sp, 0xE0
    jal func_00227AC0
    addiu t0, zero, 0x6
    lw s3, 0x13C(sp)
    beql s3, zero, L00228910
    lw v1, 0x20(s2)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0022890C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0022890C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L0022890C:
    lw v1, 0x20(s2)
L00228910:
    sll fp, s0, 3
    lw v0, 0x140(sp)
    addu s4, v1, fp
    sw v0, 0x0(s4)
    lw s3, 0x144(sp)
    lw v0, 0x4(s4)
    beql s3, v0, L00228998
    lw v0, 0x140(sp)
    beql s3, zero, L00228948
    lw s5, 0x4(s4)
    ld v0, 0x0(s3)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s3)
    lw s5, 0x4(s4)
L00228948:
    beql s5, zero, L00228994
    sw s3, 0x4(s4)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00228990
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00228990
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00228990:
    sw s3, 0x4(s4)
L00228994:
    lw v0, 0x140(sp)
L00228998:
    beql v0, zero, L00228BB0
    lw s3, 0x144(sp)
    addiu a0, zero, 0x18
    jal func_000D6BD0
    daddu s7, zero, zero
    beqz v0, L002289EC
    daddu s3, v0, zero
    lw v1, 0x140(sp)
    lw v0, 0x144(sp)
    sw v1, 0x130(sp)
    beqz v0, L002289D8
    sw v0, 0x134(sp)
    lw v1, 0x134(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002289D8:
    daddu a0, s3, zero
    addiu a1, sp, 0x130
    jal PathAnimation_Entity_Construct
    addiu s7, zero, 0x1
    daddu s3, v0, zero
L002289EC:
    addiu a0, zero, 0x20
    sw s3, 0x128(sp)
    addiu s4, sp, 0x128
    jal func_000D6BD0
    sw zero, 0x12C(sp)
    beql v0, zero, L00228A34
    sw v0, 0x12C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, 0x510
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s3, 0x18(v0)
    sw v0, 0x12C(sp)
L00228A34:
    bnel v0, zero, L00228A7C
    addiu a0, s4, 0x4
    beqz s3, L00228A58
    nop
    lw t9, 0x0(s3)
    daddu a0, s3, zero
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00228A58:
    lui v0, 0x85
    addiu a0, sp, 0x174
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x174(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x174(sp)
    addiu a0, s4, 0x4
L00228A7C:
    daddu a1, s3, zero
    jal func_000E9D30
    daddu a2, s3, zero
    lw v1, 0x1C(s2)
    lw v0, 0x128(sp)
    addu s4, v1, fp
    sw v0, 0x0(s4)
    lw s3, 0x12C(sp)
    lw v0, 0x4(s4)
    beql s3, v0, L00228B10
    lw s3, 0x12C(sp)
    beql s3, zero, L00228AC0
    lw s5, 0x4(s4)
    ld v0, 0x0(s3)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s3)
    lw s5, 0x4(s4)
L00228AC0:
    beql s5, zero, L00228B0C
    sw s3, 0x4(s4)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00228B08
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L00228B08
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L00228B08:
    sw s3, 0x4(s4)
L00228B0C:
    lw s3, 0x12C(sp)
L00228B10:
    beqz s3, L00228B58
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00228B58
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00228B58
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00228B58:
    beqz s7, L00228BAC
    nop
    lw s3, 0x134(sp)
    beqz s3, L00228BAC
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00228BAC
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00228BAC
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00228BAC:
    lw s3, 0x144(sp)
L00228BB0:
    beql s3, zero, L00228BFC
    addiu a0, sp, 0x158
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00228BF8
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00228BF8
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00228BF8:
    addiu a0, sp, 0x158
L00228BFC:
    jal func_000D2760
    addiu a1, zero, -0x1
    lw s3, 0x16C(sp)
    beql s3, zero, L00228C54
    addiu s0, s0, 0x1
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00228C50
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00228C50
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00228C50:
    addiu s0, s0, 0x1
L00228C54:
    sltu v0, s0, s1
    bnel v0, zero, L002287C0
    lw a1, 0x0(s6)
    ld ra, 0x90(sp)
    addiu v0, zero, 0x1
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x180
}
#pragma schedule on

