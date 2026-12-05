/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00116CB0(void);
extern "C" void func_00119AD0(void);
extern "C" void func_0030A6E0(void);
extern "C" void func_0030A700(void);
extern "C" void func_0030A710(void);
extern "C" void func_00340820(void);
extern "C" void func_00341F00(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void func_00355790(void) {
    addiu sp, sp, -0x130
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    daddu s0, a1, zero
    jal func_00119AD0
    daddu a0, s0, zero
    daddu s2, v0, zero
    addiu v0, zero, 0x7
    bnel s2, v0, L0035599C
    addiu v0, zero, 0x8
    addiu a0, sp, 0x12C
    daddu a1, s0, zero
    jal func_0030A6E0
    addiu a2, zero, 0x2
    beql v0, zero, L00355898
    addiu a0, sp, 0x114
    addiu a0, sp, 0x128
    daddu a1, s0, zero
    jal func_0030A6E0
    addiu a2, zero, 0x3
    beqz v0, L00355894
    nop
    addiu a0, sp, 0x124
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x4
    beqz v0, L00355894
    nop
    addiu a0, sp, 0x120
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x5
    beqz v0, L00355894
    nop
    addiu a0, sp, 0x11C
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x6
    beqz v0, L00355894
    nop
    addiu a0, sp, 0x118
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x7
    beqz v0, L00355894
    nop
    lw a1, 0x12C(sp)
    lwc1 $f12, 0x124(sp)
    lw a2, 0x128(sp)
    lwc1 $f13, 0x120(sp)
    lwc1 $f14, 0x11C(sp)
    daddu a0, s1, zero
    lwc1 $f15, 0x118(sp)
    addiu a3, zero, -0x1
    daddu t0, zero, zero
    jal func_00340820
    daddu t1, zero, zero
    daddu a0, s0, zero
    jal func_00116CB0
    daddu a1, v0, zero
    b L00355FA0
    addiu v0, zero, 0x1
L00355894:
    addiu a0, sp, 0x114
L00355898:
    daddu a1, s0, zero
    jal func_0030A710
    addiu a2, zero, 0x2
    beqz v0, L00355998
    nop
    addiu a0, sp, 0x110
    daddu a1, s0, zero
    jal func_0030A710
    addiu a2, zero, 0x3
    beqz v0, L00355998
    nop
    addiu a0, sp, 0x124
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x4
    beqz v0, L00355998
    nop
    addiu a0, sp, 0x120
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x5
    beqz v0, L00355998
    nop
    addiu a0, sp, 0x11C
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x6
    beqz v0, L00355998
    nop
    addiu a0, sp, 0x118
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x7
    beqz v0, L00355998
    nop
    lw a1, 0x114(sp)
    jal func_000DCC90
    addiu a0, sp, 0xB0
    lw a1, 0x110(sp)
    jal func_000DCC90
    addiu a0, sp, 0xA0
    lwc1 $f12, 0x124(sp)
    daddu a0, s1, zero
    lwc1 $f13, 0x120(sp)
    addiu a1, sp, 0xB0
    lwc1 $f14, 0x11C(sp)
    addiu a2, sp, 0xA0
    lwc1 $f15, 0x118(sp)
    addiu a3, zero, -0x1
    daddu t0, zero, zero
    jal func_00341F00
    daddu t1, zero, zero
    daddu s1, v0, zero
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB0
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a0, s0, zero
    jal func_00116CB0
    daddu a1, s1, zero
    b L00355FA0
    addiu v0, zero, 0x1
L00355998:
    addiu v0, zero, 0x8
L0035599C:
    bnel s2, v0, L00355BAC
    addiu v0, zero, 0x9
    addiu a0, sp, 0x10C
    daddu a1, s0, zero
    jal func_0030A6E0
    addiu a2, zero, 0x2
    beql v0, zero, L00355A90
    addiu a0, sp, 0xF0
    addiu a0, sp, 0x108
    daddu a1, s0, zero
    jal func_0030A6E0
    addiu a2, zero, 0x3
    beqz v0, L00355A8C
    nop
    addiu a0, sp, 0x104
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x4
    beqz v0, L00355A8C
    nop
    addiu a0, sp, 0x100
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x5
    beqz v0, L00355A8C
    nop
    addiu a0, sp, 0xFC
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x6
    beqz v0, L00355A8C
    nop
    addiu a0, sp, 0xF8
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x7
    beqz v0, L00355A8C
    nop
    addiu a0, sp, 0xF4
    daddu a1, s0, zero
    jal func_0030A6E0
    addiu a2, zero, 0x8
    beqz v0, L00355A8C
    nop
    lw a1, 0x10C(sp)
    lwc1 $f12, 0x104(sp)
    lw a2, 0x108(sp)
    lwc1 $f13, 0x100(sp)
    lwc1 $f14, 0xFC(sp)
    lw a3, 0xF4(sp)
    lwc1 $f15, 0xF8(sp)
    daddu a0, s1, zero
    daddu t0, zero, zero
    jal func_00340820
    daddu t1, zero, zero
    daddu a0, s0, zero
    jal func_00116CB0
    daddu a1, v0, zero
    b L00355FA0
    addiu v0, zero, 0x1
L00355A8C:
    addiu a0, sp, 0xF0
L00355A90:
    daddu a1, s0, zero
    jal func_0030A710
    addiu a2, zero, 0x2
    beqz v0, L00355BA8
    nop
    addiu a0, sp, 0xEC
    daddu a1, s0, zero
    jal func_0030A710
    addiu a2, zero, 0x3
    beqz v0, L00355BA8
    nop
    addiu a0, sp, 0x104
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x4
    beqz v0, L00355BA8
    nop
    addiu a0, sp, 0x100
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x5
    beqz v0, L00355BA8
    nop
    addiu a0, sp, 0xFC
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x6
    beqz v0, L00355BA8
    nop
    addiu a0, sp, 0xF8
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x7
    beqz v0, L00355BA8
    nop
    addiu a0, sp, 0xF4
    daddu a1, s0, zero
    jal func_0030A6E0
    addiu a2, zero, 0x8
    beqz v0, L00355BA8
    nop
    lw a1, 0xF0(sp)
    jal func_000DCC90
    addiu a0, sp, 0x90
    lw a1, 0xEC(sp)
    jal func_000DCC90
    addiu a0, sp, 0x80
    lwc1 $f12, 0x104(sp)
    lw a3, 0xF4(sp)
    lwc1 $f13, 0x100(sp)
    daddu a0, s1, zero
    lwc1 $f14, 0xFC(sp)
    addiu a1, sp, 0x90
    lwc1 $f15, 0xF8(sp)
    addiu a2, sp, 0x80
    daddu t0, zero, zero
    jal func_00341F00
    daddu t1, zero, zero
    daddu s1, v0, zero
    addiu a0, sp, 0x80
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x90
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a0, s0, zero
    jal func_00116CB0
    daddu a1, s1, zero
    b L00355FA0
    addiu v0, zero, 0x1
L00355BA8:
    addiu v0, zero, 0x9
L00355BAC:
    bnel s2, v0, L00355FA0
    addiu v0, zero, -0x1
    addiu a0, sp, 0xE8
    daddu a1, s0, zero
    jal func_0030A6E0
    addiu a2, zero, 0x2
    beql v0, zero, L00355CB8
    addiu a0, sp, 0xC8
    addiu a0, sp, 0xE4
    daddu a1, s0, zero
    jal func_0030A6E0
    addiu a2, zero, 0x3
    beqz v0, L00355CB4
    nop
    addiu a0, sp, 0xE0
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x4
    beqz v0, L00355CB4
    nop
    addiu a0, sp, 0xDC
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x5
    beqz v0, L00355CB4
    nop
    addiu a0, sp, 0xD8
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x6
    beqz v0, L00355CB4
    nop
    addiu a0, sp, 0xD4
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x7
    beqz v0, L00355CB4
    nop
    addiu a0, sp, 0xD0
    daddu a1, s0, zero
    jal func_0030A6E0
    addiu a2, zero, 0x8
    beqz v0, L00355CB4
    nop
    addiu a0, sp, 0xCC
    daddu a1, s0, zero
    jal func_0030A6E0
    addiu a2, zero, 0x9
    beqz v0, L00355CB4
    nop
    lw t0, 0xCC(sp)
    lwc1 $f12, 0xE0(sp)
    lw a1, 0xE8(sp)
    lwc1 $f13, 0xDC(sp)
    lw a2, 0xE4(sp)
    lwc1 $f14, 0xD8(sp)
    lwc1 $f15, 0xD4(sp)
    lw a3, 0xD0(sp)
    daddu a0, s1, zero
    jal func_00340820
    daddu t1, zero, zero
    daddu a0, s0, zero
    jal func_00116CB0
    daddu a1, v0, zero
    b L00355FA0
    addiu v0, zero, 0x1
L00355CB4:
    addiu a0, sp, 0xC8
L00355CB8:
    daddu a1, s0, zero
    jal func_0030A710
    addiu a2, zero, 0x2
    beql v0, zero, L00355DEC
    addiu a0, sp, 0xC8
    addiu a0, sp, 0xC4
    daddu a1, s0, zero
    jal func_0030A710
    addiu a2, zero, 0x3
    beqz v0, L00355DE8
    nop
    addiu a0, sp, 0xE0
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x4
    beqz v0, L00355DE8
    nop
    addiu a0, sp, 0xDC
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x5
    beqz v0, L00355DE8
    nop
    addiu a0, sp, 0xD8
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x6
    beqz v0, L00355DE8
    nop
    addiu a0, sp, 0xD4
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x7
    beqz v0, L00355DE8
    nop
    addiu a0, sp, 0xD0
    daddu a1, s0, zero
    jal func_0030A6E0
    addiu a2, zero, 0x8
    beqz v0, L00355DE8
    nop
    addiu a0, sp, 0xCC
    daddu a1, s0, zero
    jal func_0030A6E0
    addiu a2, zero, 0x9
    beqz v0, L00355DE8
    nop
    lw a1, 0xC8(sp)
    jal func_000DCC90
    addiu a0, sp, 0x70
    lw a1, 0xC4(sp)
    jal func_000DCC90
    addiu a0, sp, 0x60
    lw t0, 0xCC(sp)
    lwc1 $f12, 0xE0(sp)
    lwc1 $f13, 0xDC(sp)
    lw a3, 0xD0(sp)
    lwc1 $f14, 0xD8(sp)
    daddu a0, s1, zero
    lwc1 $f15, 0xD4(sp)
    addiu a1, sp, 0x70
    addiu a2, sp, 0x60
    jal func_00341F00
    daddu t1, zero, zero
    daddu s1, v0, zero
    addiu a0, sp, 0x60
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x70
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a0, s0, zero
    jal func_00116CB0
    daddu a1, s1, zero
    b L00355FA0
    addiu v0, zero, 0x1
L00355DE8:
    addiu a0, sp, 0xC8
L00355DEC:
    daddu a1, s0, zero
    jal func_0030A710
    addiu a2, zero, 0x2
    beqz v0, L00355F9C
    nop
    addiu a0, sp, 0xC4
    daddu a1, s0, zero
    jal func_0030A710
    addiu a2, zero, 0x3
    beqz v0, L00355F9C
    nop
    addiu a0, sp, 0xE0
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x4
    beqz v0, L00355F9C
    nop
    addiu a0, sp, 0xDC
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x5
    beqz v0, L00355F9C
    nop
    addiu a0, sp, 0xD8
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x6
    beqz v0, L00355F9C
    nop
    addiu a0, sp, 0xD4
    daddu a1, s0, zero
    jal func_0030A700
    addiu a2, zero, 0x7
    beqz v0, L00355F9C
    nop
    addiu a0, sp, 0xD0
    daddu a1, s0, zero
    jal func_0030A6E0
    addiu a2, zero, 0x8
    beqz v0, L00355F9C
    nop
    addiu a0, sp, 0xC0
    daddu a1, s0, zero
    jal func_0030A710
    addiu a2, zero, 0x9
    beqz v0, L00355F9C
    nop
    lw a0, 0xC0(sp)
    lui a1, 0x7F
    addiu a1, a1, -0x67A0
    jal func_00681890
    sw zero, 0xCC(sp)
    bnel v0, zero, L00355ECC
    lw a0, 0xC0(sp)
    sw zero, 0xCC(sp)
    lw a0, 0xC0(sp)
L00355ECC:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x6798
    bnel v0, zero, L00355EEC
    lw a0, 0xC0(sp)
    addiu v0, zero, 0x1
    sw v0, 0xCC(sp)
    lw a0, 0xC0(sp)
L00355EEC:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x6788
    bnel v0, zero, L00355F0C
    lw a0, 0xC0(sp)
    addiu v0, zero, 0x2
    sw v0, 0xCC(sp)
    lw a0, 0xC0(sp)
L00355F0C:
    lui a1, 0x7F
    jal func_00681890
    addiu a1, a1, -0x6780
    bnel v0, zero, L00355F2C
    lw a1, 0xC8(sp)
    addiu v0, zero, 0x3
    sw v0, 0xCC(sp)
    lw a1, 0xC8(sp)
L00355F2C:
    jal func_000DCC90
    addiu a0, sp, 0x50
    lw a1, 0xC4(sp)
    jal func_000DCC90
    addiu a0, sp, 0x40
    lw t0, 0xCC(sp)
    lwc1 $f12, 0xE0(sp)
    lwc1 $f13, 0xDC(sp)
    lw a3, 0xD0(sp)
    lwc1 $f14, 0xD8(sp)
    daddu a0, s1, zero
    lwc1 $f15, 0xD4(sp)
    addiu a1, sp, 0x50
    addiu a2, sp, 0x40
    jal func_00341F00
    daddu t1, zero, zero
    daddu s1, v0, zero
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x50
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a0, s0, zero
    jal func_00116CB0
    daddu a1, s1, zero
    b L00355FA0
    addiu v0, zero, 0x1
L00355F9C:
    addiu v0, zero, -0x1
L00355FA0:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x130
}
#pragma schedule on

