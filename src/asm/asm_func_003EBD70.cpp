/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_001DA790(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA500(void);
extern "C" void func_0024C5E0(void);
extern "C" void func_0024C630(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002AFA30(void);
extern "C" void func_002AFC50(void);
extern "C" void func_00517E30(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_003EBD70(void) {
    addiu sp, sp, -0x1D0
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    addiu a0, sp, 0x170
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f20, 0x3E0(a1)
    lui a1, 0x7C
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lbu a0, 0x2720(s3)
    beqz a0, L003EBDF4
    lw v1, 0x8(s4)
    addiu a0, zero, 0x1
    daddu a2, zero, zero
    sw a0, 0x8(s4)
    addiu a1, zero, 0x152
L003EBDD0:
    sll a0, a2, 2
    addu a0, a0, sp
    addiu a2, a2, 0x1
    sw a1, 0x1B0(a0)
    slti a0, a2, 0x8
    bnez a0, L003EBDD0
    nop
    b L003EBE88
    lw a0, 0x8(s4)
L003EBDF4:
    lbu a0, 0xAA2(s3)
    xori a0, a0, 0x1
    sltiu a0, a0, 0x1
    beql a0, zero, L003EBE3C
    lbu a0, 0x396(s3)
    addiu a0, zero, 0x3
    daddu a2, zero, zero
    sw a0, 0x8(s4)
    addiu a1, zero, 0x140
L003EBE18:
    sll a0, a2, 2
    addu a0, a0, sp
    addiu a2, a2, 0x1
    sw a1, 0x1B0(a0)
    slti a0, a2, 0x8
    bnez a0, L003EBE18
    nop
    b L003EBE84
    nop
L003EBE3C:
    xori a0, a0, 0x1
    sltiu a0, a0, 0x1
    beql a0, zero, L003EBE80
    addiu a0, zero, 0x4
    addiu a0, zero, 0x2
    daddu a2, zero, zero
    sw a0, 0x8(s4)
    addiu a1, zero, 0x27
L003EBE5C:
    sll a0, a2, 2
    addu a0, a0, sp
    addiu a2, a2, 0x1
    sw a1, 0x1B0(a0)
    slti a0, a2, 0x8
    bnez a0, L003EBE5C
    nop
    b L003EBE84
    nop
L003EBE80:
    sw a0, 0x8(s4)
L003EBE84:
    lw a0, 0x8(s4)
L003EBE88:
    beql v1, a0, L003EBF30
    lw a0, 0x8(s4)
    daddu s1, zero, zero
    sll a0, s1, 2
L003EBE98:
    addiu v1, zero, -0x1
    addu a0, s4, a0
    addiu s0, a0, 0x3C
    lw a0, 0x3C(a0)
    beql a0, v1, L003EBF1C
    addiu s1, s1, 0x1
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L003EBF08
    lw a1, 0x0(s0)
    lb v0, -0x5284(gp)
    bnez v0, L003EBEF8
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x14E0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L003EBEF8:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a1, 0x0(s0)
L003EBF08:
    jal func_002AFC50
    lw a0, -0x4D3C(gp)
    addiu v1, zero, -0x1
    sw v1, 0x0(s0)
    addiu s1, s1, 0x1
L003EBF1C:
    slti v1, s1, 0x8
    bnel v1, zero, L003EBE98
    sll a0, s1, 2
    sw zero, 0x0(s4)
    lw a0, 0x8(s4)
L003EBF30:
    addiu v1, zero, 0x4
    beql a0, v1, L003EC2A4
    ld ra, 0x80(sp)
    lw v0, -0x5208(gp)
    lw v0, 0x0(v0)
    beql v0, zero, L003EBF50
    daddu v0, zero, zero
    lw v0, 0x0(v0)
L003EBF50:
    addiu a1, v0, 0x14C
    addiu a0, sp, 0x160
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_00517E30
    sw v0, 0x16C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x15C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x14C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x13C(sp)
    daddu s2, zero, zero
    sll a1, s2, 2
L003EBFAC:
    addiu v1, zero, -0x1
    addu a2, s4, a1
    lw a0, 0x3C(a2)
    beq a0, v1, L003EC164
    addiu s6, a2, 0x3C
    lwc1 $f0, 0xC(a2)
    addu v0, a1, s2
    sll a0, v0, 2
    lui v1, 0x7F
    sll v0, s2, 6
    addiu v1, v1, 0x51F0
    add.s $f0, $f0, $f20
    addu s5, s4, v0
    addu s0, v1, a0
    addiu s1, s5, 0x60
    addu v0, s4, s2
    daddu a0, s3, zero
    swc1 $f0, 0xC(a2)
    lb a2, 0x2C(v0)
    jal func_0024C5E0
    daddu a1, s1, zero
    lwc1 $f2, 0x10(s0)
    addiu a0, sp, 0x120
    lwc1 $f1, 0xC(s0)
    daddu a1, s1, zero
    lwc1 $f0, 0x8(s0)
    addiu a2, sp, 0x130
    swc1 $f2, 0x138(sp)
    swc1 $f1, 0x134(sp)
    jal func_001DA790
    swc1 $f0, 0x130(sp)
    addiu a0, sp, 0x110
    addiu a1, sp, 0x140
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x160
    sw v0, 0x11C(sp)
    addiu a2, sp, 0x140
    jal func_000ED2F0
    sw v0, 0x12C(sp)
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x150
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    jal Vec3_Normalize
    sw v0, 0x10C(sp)
    lui v0, 0x3F00
    addiu a0, sp, 0xE0
    mtc1 v0, $f12
    jal func_0016F6E0
    addiu a1, sp, 0x150
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x140
    jal func_000ED300
    addiu a2, sp, 0xE0
    daddu a0, s1, zero
    jal func_001F9D70
    addiu a1, sp, 0xD0
    lwc1 $f1, 0x4(s0)
    lui v0, 0x3F80
    mtc1 v0, $f0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    c.eq.s $f0, $f1
    sw v1, 0xDC(sp)
    bc1t L003EC100
    sw v1, 0xEC(sp)
    daddu s0, s1, zero
    addiu a0, sp, 0x90
    swc1 $f1, 0x170(sp)
    daddu a1, s0, zero
    swc1 $f1, 0x184(sp)
    addiu a2, sp, 0x170
    jal func_001FA500
    swc1 $f1, 0x198(sp)
    daddu a0, s0, zero
    jal func_001FA490
    addiu a1, sp, 0x90
L003EC100:
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L003EC158
    lw a1, 0x0(s6)
    lb v0, -0x5284(gp)
    bnez v0, L003EC148
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x14E0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L003EC148:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a1, 0x0(s6)
L003EC158:
    lw a0, -0x4D3C(gp)
    jal func_002AFA30
    addiu a2, s5, 0x60
L003EC164:
    addiu s2, s2, 0x1
    slti v1, s2, 0x8
    bnel v1, zero, L003EBFAC
    sll a1, s2, 2
    lwc1 $f1, 0x0(s4)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f20
    c.le.s $f1, $f0
    bc1f L003EC288
    swc1 $f1, 0x0(s4)
    daddu s1, zero, zero
    sll a0, s1, 2
L003EC198:
    addiu v1, zero, -0x1
    addu a0, s4, a0
    addiu s5, a0, 0x3C
    lw a0, 0x3C(a0)
    bnel a0, v1, L003EC27C
    addiu s1, s1, 0x1
    addu v0, s4, s1
    andi s0, s1, 0x7
    addiu s2, v0, 0x2C
    sll v0, s0, 2
    addu v1, v0, s0
    lui v0, 0x7F
    sll v1, v1, 2
    addiu v0, v0, 0x51F0
    addu v0, v0, v1
    lw a1, 0x0(v0)
    jal func_0024C630
    daddu a0, s3, zero
    dsll32 a2, v0, 24
    sb v0, 0x0(s2)
    sll v0, s1, 6
    dsra32 a2, a2, 24
    addu s2, s4, v0
    daddu a0, s3, zero
    jal func_0024C5E0
    addiu a1, s2, 0x60
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L003EC258
    sll v0, s0, 2
    lb v0, -0x5284(gp)
    bnez v0, L003EC248
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x14E0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L003EC248:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    sll v0, s0, 2
L003EC258:
    lw a0, -0x4D3C(gp)
    addu v0, v0, sp
    addiu a2, s2, 0x60
    lw a1, 0x1B0(v0)
    daddu a3, s3, zero
    jal func_002AF780
    daddu t0, zero, zero
    sw v0, 0x0(s5)
    addiu s1, s1, 0x1
L003EC27C:
    slti v1, s1, 0x8
    bnel v1, zero, L003EC198
    sll a0, s1, 2
L003EC288:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x13C(sp)
    sw v1, 0x14C(sp)
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    ld ra, 0x80(sp)
L003EC2A4:
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1D0
}
#pragma schedule on

