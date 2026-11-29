/* ASM FALLBACK: non-MW code: alignment nops after filled jal delay slots, not emitted by mwccps2 3.0.1 -O4,s; C not attempted */
#include "common.h"
extern "C" void func_00399F70(void);
extern "C" void func_00399F80(void);
extern "C" void func_00399F90(void);
extern "C" void func_00399FA0(void);
extern "C" void func_0039B510(void);
extern "C" void func_0039B6B0(void);
extern "C" void func_0039B730(void);
extern "C" void func_0039B850(void);
extern "C" void func_0039B970(void);
extern "C" void func_0039B9B0(void);
extern "C" void func_0039B9F0(void);
extern "C" void func_0039BA60(void);
extern "C" void func_0051CDC0(void);
extern "C" void func_00520C60(void);
#pragma schedule off
extern "C" asm void func_0039A4B0(void) {
    addiu sp, sp, -0x1A0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, a0, zero
    sq s6, 0x60(sp)
    addiu a0, sp, 0x198
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a1, zero
    sq s3, 0x30(sp)
    daddu a1, fp, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sw a2, 0x11C(sp)
    jal func_00399F70
    sq s0, 0x0(sp)
    sw s5, 0x4(fp)
    addiu a0, sp, 0x198
    lh v0, 0x4(s5)
    addiu a1, zero, 0x28
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    jal func_00399F80
    swc1 $f0, 0x8(fp)
    jal func_00399FA0
    addiu a0, sp, 0x198
    daddu s4, v0, zero
    addiu a0, sp, 0x198
    lw v0, 0xC(s5)
    jal func_00399F80
    sll a1, v0, 6
    addiu a0, sp, 0x198
    jal func_00399FA0
    sw s4, 0xC(fp)
    lw v1, 0xC(s5)
    daddu s3, v0, zero
    addiu a0, sp, 0x198
    sll v0, v1, 2
    addu v0, v0, v1
    jal func_00399F80
    sll a1, v0, 3
    addiu a0, sp, 0x198
    jal func_00399FA0
    sw s3, 0x10(fp)
    lw v1, 0xC(s5)
    daddu s2, v0, zero
    addiu a0, sp, 0x198
    sll v0, v1, 2
    addu v0, v0, v1
    jal func_00399F80
    sll a1, v0, 3
    addiu a0, sp, 0x198
    jal func_00399FA0
    sw s2, 0x14(fp)
    lw v1, 0xC(s5)
    daddu s1, v0, zero
    addiu a0, sp, 0x198
    sll v0, v1, 2
    addu v0, v0, v1
    jal func_00399F80
    sll a1, v0, 3
    addiu a0, sp, 0x198
    jal func_00399FA0
    sw s1, 0x18(fp)
    lw v1, 0xC(s5)
    daddu s0, v0, zero
    addiu a0, sp, 0x198
    sll v0, v1, 2
    addu v0, v0, v1
    jal func_00399F80
    sll a1, v0, 3
    addiu a0, sp, 0x198
    jal func_00399FA0
    sw s0, 0x1C(fp)
    lw v1, 0xC(s5)
    daddu s6, v0, zero
    addiu a0, sp, 0x198
    sll v0, v1, 2
    addu v0, v0, v1
    jal func_00399F80
    sll a1, v0, 3
    addiu a0, sp, 0x198
    jal func_00399FA0
    sw s6, 0x20(fp)
    lw v1, 0xC(s5)
    daddu s7, v0, zero
    addiu a0, sp, 0x198
    sll v0, v1, 2
    addu v0, v0, v1
    jal func_00399F80
    sll a1, v0, 3
    addiu a0, sp, 0x198
    jal func_00399F90
    sw s7, 0x24(fp)
    sw v0, 0x0(fp)
    lw v1, 0xC(s5)
    slt v1, zero, v1
    bnez v1, L0039A64C
    sw zero, 0x100(sp)
L0039A644:
    b L0039AC28
    nop
L0039A64C:
    daddu fp, zero, zero
L0039A650:
    lw a1, 0x11C(sp)
    lw a2, 0x100(sp)
    jal func_0051CDC0
    addiu a0, sp, 0x160
    lw v0, 0x30(s5)
    lw v1, 0x2C(s5)
    lw t0, 0x34(s5)
    lw a3, 0x38(s5)
    lw a2, 0x3C(s5)
    lw a0, 0x40(s5)
    addu v0, v0, fp
    lw v0, 0x0(v0)
    addu a1, v1, fp
    lw v1, 0x44(s5)
    lw a1, 0x0(a1)
    sw v0, 0xF0(sp)
    addu v0, t0, fp
    lw v0, 0x0(v0)
    sw v0, 0xE0(sp)
    addu v0, a3, fp
    lw v0, 0x0(v0)
    sw v0, 0xD0(sp)
    addu v0, a2, fp
    lw v0, 0x0(v0)
    sw v0, 0xC0(sp)
    addu v0, a0, fp
    lw v0, 0x0(v0)
    sw v0, 0xB0(sp)
    addu v0, v1, fp
    lw v0, 0x0(v0)
    beqz a1, L0039AAF0
    sw v0, 0xA0(sp)
    lui v0, 0xC71C
    addiu a0, s4, 0x1C
    ori v0, v0, 0x4000
    sw v0, 0x4(s4)
    sw a1, 0x2C(s4)
    lhu v0, 0x0(a1)
    sh v0, 0x2(s4)
    lh v0, 0x0(a1)
    andi v0, v0, 0x7FF
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    jal func_0039B6B0
    swc1 $f0, 0x8(s4)
    sw v0, 0x30(s4)
    daddu a0, s4, zero
    lh v0, 0x4(s5)
    mtc1 v0, $f0
    jal func_0039B510
    cvt.s.w $f12, $f0
L0039A720:
    lw v1, 0xF0(sp)
    beqz v1, L0039AB98
    nop
    lui v0, 0xC71C
    addiu v1, zero, 0x4000
    ori v0, v0, 0x4000
    sw v0, 0x4(s3)
    lw v0, 0xF0(sp)
    sw v0, 0x14(s3)
    lhu v0, 0x0(v0)
    sh v0, 0x2(s3)
    lw v0, 0xF0(sp)
    lh v0, 0x0(v0)
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    swc1 $f0, 0x8(s3)
    lhu v0, 0x2(s3)
    andi v0, v0, 0xC000
    bne v0, v1, L0039A790
    nop
    lw a3, 0xF0(sp)
    addiu a0, s3, 0x10
    addiu a1, s3, 0x1C
    jal func_0039B9F0
    addiu a2, s3, 0x20
    b L0039A7A0
    sw v0, 0x18(s3)
L0039A790:
    lw a1, 0xF0(sp)
    jal func_0039B970
    addiu a0, s3, 0x10
    sw v0, 0x18(s3)
L0039A7A0:
    lh v0, 0x4(s5)
    daddu a0, s3, zero
    mtc1 v0, $f0
    jal func_0039B730
    cvt.s.w $f12, $f0
    nop
L0039A7B8:
    lw v1, 0xE0(sp)
    beqz v1, L0039ABB0
    nop
    lui v0, 0xC71C
    addiu v1, zero, 0x4000
    ori v0, v0, 0x4000
    sw v0, 0x4(s2)
    lw v0, 0xE0(sp)
    sw v0, 0x14(s2)
    lhu v0, 0x0(v0)
    sh v0, 0x2(s2)
    lw v0, 0xE0(sp)
    lh v0, 0x0(v0)
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    swc1 $f0, 0x8(s2)
    lhu v0, 0x2(s2)
    andi v0, v0, 0xC000
    bne v0, v1, L0039A828
    nop
    lw a3, 0xE0(sp)
    addiu a0, s2, 0x10
    addiu a1, s2, 0x1C
    jal func_0039B9F0
    addiu a2, s2, 0x20
    b L0039A838
    sw v0, 0x18(s2)
L0039A828:
    lw a1, 0xE0(sp)
    jal func_0039B970
    addiu a0, s2, 0x10
    sw v0, 0x18(s2)
L0039A838:
    lh v0, 0x4(s5)
    daddu a0, s2, zero
    mtc1 v0, $f0
    jal func_0039B730
    cvt.s.w $f12, $f0
    nop
L0039A850:
    lw v1, 0xD0(sp)
    beqz v1, L0039ABC8
    nop
    lui v0, 0xC71C
    addiu v1, zero, 0x4000
    ori v0, v0, 0x4000
    sw v0, 0x4(s1)
    lw v0, 0xD0(sp)
    sw v0, 0x14(s1)
    lhu v0, 0x0(v0)
    sh v0, 0x2(s1)
    lw v0, 0xD0(sp)
    lh v0, 0x0(v0)
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    swc1 $f0, 0x8(s1)
    lhu v0, 0x2(s1)
    andi v0, v0, 0xC000
    bne v0, v1, L0039A8C0
    nop
    lw a3, 0xD0(sp)
    addiu a0, s1, 0x10
    addiu a1, s1, 0x1C
    jal func_0039B9F0
    addiu a2, s1, 0x20
    b L0039A8D0
    sw v0, 0x18(s1)
L0039A8C0:
    lw a1, 0xD0(sp)
    jal func_0039B970
    addiu a0, s1, 0x10
    sw v0, 0x18(s1)
L0039A8D0:
    lh v0, 0x4(s5)
    daddu a0, s1, zero
    mtc1 v0, $f0
    jal func_0039B730
    cvt.s.w $f12, $f0
    nop
L0039A8E8:
    lw v1, 0xC0(sp)
    beqz v1, L0039ABE0
    nop
    lui v0, 0xC71C
    addiu v1, zero, 0x4000
    ori v0, v0, 0x4000
    sw v0, 0x4(s0)
    lw v0, 0xC0(sp)
    sw v0, 0x14(s0)
    lhu v0, 0x0(v0)
    sh v0, 0x2(s0)
    lw v0, 0xC0(sp)
    lh v0, 0x0(v0)
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    swc1 $f0, 0x8(s0)
    lhu v0, 0x2(s0)
    andi v0, v0, 0xC000
    bne v0, v1, L0039A958
    nop
    lw a3, 0xC0(sp)
    addiu a0, s0, 0x10
    addiu a1, s0, 0x1C
    jal func_0039BA60
    addiu a2, s0, 0x20
    b L0039A968
    sw v0, 0x18(s0)
L0039A958:
    lw a1, 0xC0(sp)
    jal func_0039B9B0
    addiu a0, s0, 0x10
    sw v0, 0x18(s0)
L0039A968:
    lh v0, 0x4(s5)
    daddu a0, s0, zero
    mtc1 v0, $f0
    jal func_0039B850
    cvt.s.w $f12, $f0
    nop
L0039A980:
    lw v1, 0xB0(sp)
    beqz v1, L0039ABF8
    nop
    lui v0, 0xC71C
    addiu v1, zero, 0x4000
    ori v0, v0, 0x4000
    sw v0, 0x4(s6)
    lw v0, 0xB0(sp)
    sw v0, 0x14(s6)
    lhu v0, 0x0(v0)
    sh v0, 0x2(s6)
    lw v0, 0xB0(sp)
    lh v0, 0x0(v0)
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    swc1 $f0, 0x8(s6)
    lhu v0, 0x2(s6)
    andi v0, v0, 0xC000
    bne v0, v1, L0039A9F0
    nop
    lw a3, 0xB0(sp)
    addiu a0, s6, 0x10
    addiu a1, s6, 0x1C
    jal func_0039BA60
    addiu a2, s6, 0x20
    b L0039AA00
    sw v0, 0x18(s6)
L0039A9F0:
    lw a1, 0xB0(sp)
    jal func_0039B9B0
    addiu a0, s6, 0x10
    sw v0, 0x18(s6)
L0039AA00:
    lh v0, 0x4(s5)
    daddu a0, s6, zero
    mtc1 v0, $f0
    jal func_0039B850
    cvt.s.w $f12, $f0
    nop
L0039AA18:
    lw v1, 0xA0(sp)
    beqz v1, L0039AC10
    nop
    lui v0, 0xC71C
    addiu v1, zero, 0x4000
    ori v0, v0, 0x4000
    sw v0, 0x4(s7)
    lw v0, 0xA0(sp)
    sw v0, 0x14(s7)
    lhu v0, 0x0(v0)
    sh v0, 0x2(s7)
    lw v0, 0xA0(sp)
    lh v0, 0x0(v0)
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    swc1 $f0, 0x8(s7)
    lhu v0, 0x2(s7)
    andi v0, v0, 0xC000
    bne v0, v1, L0039AA88
    nop
    lw a3, 0xA0(sp)
    addiu a0, s7, 0x10
    addiu a1, s7, 0x1C
    jal func_0039BA60
    addiu a2, s7, 0x20
    b L0039AA98
    sw v0, 0x18(s7)
L0039AA88:
    lw a1, 0xA0(sp)
    jal func_0039B9B0
    addiu a0, s7, 0x10
    sw v0, 0x18(s7)
L0039AA98:
    lh v0, 0x4(s5)
    daddu a0, s7, zero
    mtc1 v0, $f0
    jal func_0039B850
    cvt.s.w $f12, $f0
    nop
L0039AAB0:
    lw v1, 0x100(sp)
    lw a0, 0xC(s5)
    addiu s4, s4, 0x40
    addiu s3, s3, 0x28
    addiu s2, s2, 0x28
    addiu s1, s1, 0x28
    addiu s0, s0, 0x28
    addiu s6, s6, 0x28
    addiu s7, s7, 0x28
    addiu v1, v1, 0x1
    sw v1, 0x100(sp)
    slt v1, v1, a0
    bnez v1, L0039A650
    addiu fp, fp, 0x4
    b L0039A644
    nop
L0039AAF0:
    addiu v0, sp, 0x170
    addiu a1, s4, 0x4
    lwc1 $f3, 0x0(v0)
    addiu a0, sp, 0x120
    lwc1 $f2, 0x4(v0)
    lwc1 $f1, 0x8(v0)
    lwc1 $f0, 0xC(v0)
    swc1 $f3, 0x4(s4)
    swc1 $f2, 0x8(s4)
    swc1 $f1, 0xC(s4)
    jal func_00520C60
    swc1 $f0, 0x10(s4)
    lwc1 $f0, 0x120(sp)
    addiu v1, sp, 0x130
    addiu a0, zero, -0x1
    swc1 $f0, 0x14(s4)
    lwc1 $f0, 0x0(v1)
    swc1 $f0, 0x18(s4)
    addiu v1, sp, 0x140
    lwc1 $f0, 0x0(v1)
    swc1 $f0, 0x1C(s4)
    addiu v1, sp, 0x124
    lwc1 $f0, 0x0(v1)
    swc1 $f0, 0x20(s4)
    addiu v1, sp, 0x134
    lwc1 $f0, 0x0(v1)
    swc1 $f0, 0x24(s4)
    addiu v1, sp, 0x144
    lwc1 $f0, 0x0(v1)
    swc1 $f0, 0x28(s4)
    addiu v1, sp, 0x128
    lwc1 $f0, 0x0(v1)
    swc1 $f0, 0x2C(s4)
    addiu v1, sp, 0x138
    lwc1 $f0, 0x0(v1)
    swc1 $f0, 0x30(s4)
    addiu v1, sp, 0x148
    lwc1 $f0, 0x0(v1)
    swc1 $f0, 0x34(s4)
    b L0039A720
    sw a0, 0x0(s4)
    nop
L0039AB98:
    addiu v1, zero, -0x1
    lwc1 $f0, 0x160(sp)
    swc1 $f0, 0x4(s3)
    b L0039A7B8
    sw v1, 0x0(s3)
    nop
L0039ABB0:
    addiu v1, sp, 0x164
    lwc1 $f0, 0x0(v1)
    addiu a0, zero, -0x1
    swc1 $f0, 0x4(s2)
    b L0039A850
    sw a0, 0x0(s2)
L0039ABC8:
    addiu v1, sp, 0x168
    lwc1 $f0, 0x0(v1)
    addiu a0, zero, -0x1
    swc1 $f0, 0x4(s1)
    b L0039A8E8
    sw a0, 0x0(s1)
L0039ABE0:
    addiu v1, sp, 0x180
    lwc1 $f0, 0x0(v1)
    addiu a0, zero, -0x1
    swc1 $f0, 0x4(s0)
    b L0039A980
    sw a0, 0x0(s0)
L0039ABF8:
    addiu v1, sp, 0x184
    lwc1 $f0, 0x0(v1)
    addiu a0, zero, -0x1
    swc1 $f0, 0x4(s6)
    b L0039AA18
    sw a0, 0x0(s6)
L0039AC10:
    addiu v1, sp, 0x188
    lwc1 $f0, 0x0(v1)
    addiu a0, zero, -0x1
    swc1 $f0, 0x4(s7)
    b L0039AAB0
    sw a0, 0x0(s7)
L0039AC28:
    ld ra, 0x90(sp)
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
    addiu sp, sp, 0x1A0
}
#pragma schedule on

