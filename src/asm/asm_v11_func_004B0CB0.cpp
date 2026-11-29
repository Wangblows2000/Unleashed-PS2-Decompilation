/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00341F00(void);
extern "C" void func_00345C30(void);
extern "C" void func_00345C70(void);
extern "C" void func_00348BB0(void);
extern "C" void func_00348E40(void);
extern "C" void func_00349310(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
extern "C" void func_004B1320(void);
extern "C" void func_004B13C0(void);
extern "C" void func_004BDD20(void);
extern "C" void func_004BE280(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_004B0CB0(void) {
    addiu sp, sp, -0x1F0
    sd ra, 0x60(sp)
    sq s3, 0x50(sp)
    sq s2, 0x40(sp)
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v1, 0x2B4(a0)
    beqz v1, L004B12E8
    daddu s3, a0, zero
    lbu v0, 0x60C(s3)
    beqz v0, L004B0D04
    nop
    lh v0, 0x688(s3)
    xor v0, v0, zero
    b L004B0D24
    sltiu v0, v0, 0x1
L004B0D04:
    jal func_0047D8A0
    nop
    jal func_0047DAA0
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    xor v0, v0, zero
    sltiu v0, v0, 0x1
L004B0D24:
    lh a0, 0x678(s3)
    addiu v1, zero, 0x1
    bne a0, v1, L004B0D48
    andi s0, v0, 0xFF
    jal func_004BDD20
    nop
    dsll32 v0, v0, 16
    b L004B0D78
    dsra32 v0, v0, 16
L004B0D48:
    addiu v0, zero, 0x3
    bnel a0, v0, L004B0D74
    dsll32 v0, v1, 16
    jal func_004BE280
    nop
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    addiu v0, v0, 0x1
    dsll32 v0, v0, 16
    b L004B0D78
    dsra32 v0, v0, 16
L004B0D74:
    dsra32 v0, v0, 16
L004B0D78:
    dsll32 a3, v0, 16
    lui a1, 0x80
    lui v0, 0x76
    dsra32 a3, a3, 16
    lwc1 $f0, 0x6F70(v0)
    addiu a0, sp, 0x70
    lui v0, 0x76
    lwc1 $f2, 0x6F74(v0)
    swc1 $f0, 0x80(sp)
    lui v0, 0x76
    lwc1 $f1, 0x6F78(v0)
    swc1 $f2, 0x84(sp)
    lui v0, 0x76
    lwc1 $f0, 0x6F7C(v0)
    swc1 $f1, 0x88(sp)
    lh v0, 0x678(s3)
    swc1 $f0, 0x8C(sp)
    sll v0, v0, 2
    addu v0, v0, sp
    lw a2, 0x80(v0)
    jal func_00681230
    addiu a1, a1, 0x2E58
    lwc1 $f0, -0x7EF0(gp)
    lw v0, 0x2B4(s3)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x1D8
    daddu a1, s3, zero
    addiu a2, a2, 0x2DA8
    addiu a3, a3, 0x2E38
    mtc1 zero, $f20
    jal func_004B1320
    swc1 $f0, 0xC8(v0)
    lwc1 $f1, 0x1D8(sp)
    lui a2, 0x80
    lwc1 $f0, 0x1DC(sp)
    lui a3, 0x80
    addiu a0, sp, 0x1D0
    daddu a1, s3, zero
    swc1 $f1, 0x1E8(sp)
    addiu a2, a2, 0x2DA8
    addiu a3, a3, 0x2E40
    jal func_004B1320
    swc1 $f0, 0x1EC(sp)
    lwc1 $f1, 0x1D0(sp)
    lwc1 $f0, 0x1D4(sp)
    swc1 $f1, 0x1E0(sp)
    bnez s0, L004B0E44
    swc1 $f0, 0x1E4(sp)
    lui v0, 0x4080
    mtc1 v0, $f20
L004B0E44:
    addiu a0, sp, 0x1C0
    jal func_000DCC90
    addiu a1, sp, 0x70
    lui a1, 0x80
    addiu a0, sp, 0x1B0
    jal func_000DCC90
    addiu a1, a1, 0x2E60
    lwc1 $f2, 0x1EC(sp)
    lw a0, 0x2B4(s3)
    lwc1 $f0, 0x1E4(sp)
    addiu a1, sp, 0x1C0
    lwc1 $f1, 0x1E0(sp)
    addiu a2, sp, 0x1B0
    lwc1 $f12, 0x1E8(sp)
    addiu a3, zero, -0x1
    sub.s $f0, $f0, $f2
    daddu t0, zero, zero
    daddu t1, zero, zero
    sub.s $f13, $f2, $f20
    sub.s $f14, $f1, $f12
    jal func_00341F00
    sub.s $f15, $f0, $f20
    addiu a0, sp, 0x1B0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1C0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1A0
    jal func_000DCC90
    addiu a1, sp, 0x70
    lw a0, 0x2B4(s3)
    jal func_00345C30
    addiu a1, sp, 0x1A0
    daddu s2, v0, zero
    addiu a0, sp, 0x1A0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x190
    jal func_000DCC90
    addiu a1, sp, 0x70
    lui a1, 0x80
    addiu a0, sp, 0x180
    jal func_000DCC90
    addiu a1, a1, 0x2E60
    lw a0, 0x2B4(s3)
    addiu a1, sp, 0x190
    jal func_00345C70
    addiu a2, sp, 0x180
    daddu s1, v0, zero
    addiu a0, sp, 0x180
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x190
    jal func_000D2760
    addiu a1, zero, -0x1
    lh v1, 0x678(s3)
    addiu v0, zero, 0x1
    bnel v1, v0, L004B0F50
    addiu v0, zero, 0x3
    lw a0, 0x2B4(s3)
    lwc1 $f12, 0x634(s3)
    daddu a2, s1, zero
    jal func_00348BB0
    daddu a1, s2, zero
    b L004B0F70
    lh v1, 0x678(s3)
L004B0F50:
    bne v1, v0, L004B0F6C
    nop
    lw a0, 0x2B4(s3)
    lwc1 $f12, 0x644(s3)
    daddu a2, s1, zero
    jal func_00348BB0
    daddu a1, s2, zero
L004B0F6C:
    lh v1, 0x678(s3)
L004B0F70:
    addiu v0, zero, 0x3
    bnel v1, v0, L004B11B4
    addiu v0, zero, 0x1
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x178
    daddu a1, s3, zero
    addiu a2, a2, 0x2E68
    jal func_004B13C0
    addiu a3, a3, 0x2E38
    lui a2, 0x80
    lui a3, 0x80
    lwc1 $f23, 0x178(sp)
    addiu a0, sp, 0x170
    lwc1 $f24, 0x17C(sp)
    daddu a1, s3, zero
    addiu a2, a2, 0x2E68
    jal func_004B13C0
    addiu a3, a3, 0x2E40
    lwc1 $f21, 0x170(sp)
    addiu a0, sp, 0x160
    lwc1 $f22, 0x174(sp)
    jal func_000DCC90
    addiu a1, sp, 0x70
    lui a1, 0x80
    addiu a0, sp, 0x150
    jal func_000DCC90
    addiu a1, a1, 0x2E78
    sub.s $f0, $f22, $f24
    lw a0, 0x2B4(s3)
    addiu a1, sp, 0x160
    addiu a2, sp, 0x150
    addiu a3, zero, -0x1
    addiu t0, zero, 0x1
    daddu t1, zero, zero
    sub.s $f14, $f21, $f23
    sub.s $f13, $f24, $f20
    sub.s $f15, $f0, $f20
    jal func_00341F00
    mov.s $f12, $f23
    addiu a0, sp, 0x150
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x160
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x140
    jal func_000DCC90
    addiu a1, sp, 0x70
    lui a1, 0x80
    addiu a0, sp, 0x130
    jal func_000DCC90
    addiu a1, a1, 0x2E78
    lw a0, 0x2B4(s3)
    addiu a1, sp, 0x140
    jal func_00345C70
    addiu a2, sp, 0x130
    daddu s1, v0, zero
    addiu a0, sp, 0x130
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x140
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x2B4(s3)
    lwc1 $f12, 0x648(s3)
    daddu a2, s1, zero
    jal func_00348BB0
    daddu a1, s2, zero
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x128
    daddu a1, s3, zero
    addiu a2, a2, 0x2E68
    jal func_004B13C0
    addiu a3, a3, 0x2E48
    lui a2, 0x80
    lui a3, 0x80
    lwc1 $f23, 0x128(sp)
    addiu a0, sp, 0x120
    lwc1 $f24, 0x12C(sp)
    daddu a1, s3, zero
    addiu a2, a2, 0x2E68
    jal func_004B13C0
    addiu a3, a3, 0x2E50
    lwc1 $f22, 0x124(sp)
    bnez s0, L004B10D8
    lwc1 $f21, 0x120(sp)
    lui v0, 0x40A0
    mtc1 v0, $f20
L004B10D8:
    addiu a0, sp, 0x110
    jal func_000DCC90
    addiu a1, sp, 0x70
    lui a1, 0x80
    addiu a0, sp, 0x100
    jal func_000DCC90
    addiu a1, a1, 0x2E88
    sub.s $f0, $f22, $f24
    lw a0, 0x2B4(s3)
    addiu a1, sp, 0x110
    addiu a2, sp, 0x100
    addiu a3, zero, -0x1
    daddu t0, zero, zero
    daddu t1, zero, zero
    sub.s $f14, $f21, $f23
    sub.s $f13, $f24, $f20
    sub.s $f15, $f0, $f20
    jal func_00341F00
    mov.s $f12, $f23
    addiu a0, sp, 0x100
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x110
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xF0
    jal func_000DCC90
    addiu a1, sp, 0x70
    lui a1, 0x80
    addiu a0, sp, 0xE0
    jal func_000DCC90
    addiu a1, a1, 0x2E88
    lw a0, 0x2B4(s3)
    addiu a1, sp, 0xF0
    jal func_00345C70
    addiu a2, sp, 0xE0
    daddu s0, v0, zero
    addiu a0, sp, 0xE0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xF0
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x2B4(s3)
    lwc1 $f12, 0x64C(s3)
    daddu a1, s2, zero
    jal func_00348BB0
    daddu a2, s0, zero
    lw a0, 0x2B4(s3)
    lwc1 $f12, 0x650(s3)
    daddu a1, s2, zero
    jal func_00348E40
    daddu a2, s0, zero
    b L004B12E0
    lw a0, 0x2B4(s3)
L004B11B4:
    bne v1, v0, L004B12DC
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xD8
    daddu a1, s3, zero
    addiu a2, a2, 0x2E90
    jal func_004B13C0
    addiu a3, a3, 0x2E38
    lui a2, 0x80
    lui a3, 0x80
    lwc1 $f22, 0xD8(sp)
    addiu a0, sp, 0xD0
    lwc1 $f23, 0xDC(sp)
    daddu a1, s3, zero
    addiu a2, a2, 0x2E90
    jal func_004B13C0
    addiu a3, a3, 0x2E40
    lwc1 $f20, 0xD0(sp)
    addiu a0, sp, 0xC0
    lwc1 $f21, 0xD4(sp)
    jal func_000DCC90
    addiu a1, sp, 0x70
    lui a1, 0x80
    addiu a0, sp, 0xB0
    jal func_000DCC90
    addiu a1, a1, 0x2E78
    sub.s $f0, $f21, $f23
    lw a0, 0x2B4(s3)
    addiu a1, sp, 0xC0
    addiu a2, sp, 0xB0
    addiu a3, zero, -0x1
    daddu t0, zero, zero
    daddu t1, zero, zero
    mtc1 zero, $f1
    sub.s $f14, $f20, $f22
    sub.s $f13, $f23, $f1
    sub.s $f15, $f0, $f1
    jal func_00341F00
    mov.s $f12, $f22
    addiu a0, sp, 0xB0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xC0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xA0
    jal func_000DCC90
    addiu a1, sp, 0x70
    lui a1, 0x80
    addiu a0, sp, 0x90
    jal func_000DCC90
    addiu a1, a1, 0x2E78
    lw a0, 0x2B4(s3)
    addiu a1, sp, 0xA0
    jal func_00345C70
    addiu a2, sp, 0x90
    daddu s0, v0, zero
    addiu a0, sp, 0x90
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a0, 0x2B4(s3)
    lwc1 $f12, 0x638(s3)
    daddu a1, s2, zero
    jal func_00348BB0
    daddu a2, s0, zero
    lw a0, 0x2B4(s3)
    lwc1 $f12, 0x63C(s3)
    daddu a1, s2, zero
    jal func_00348E40
    daddu a2, s0, zero
L004B12DC:
    lw a0, 0x2B4(s3)
L004B12E0:
    jal func_00349310
    nop
L004B12E8:
    ld ra, 0x60(sp)
    lwc1 $f24, 0x10(sp)
    lq s3, 0x50(sp)
    lwc1 $f23, 0xC(sp)
    lq s2, 0x40(sp)
    lwc1 $f22, 0x8(sp)
    lq s1, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1F0
}
#pragma schedule on

