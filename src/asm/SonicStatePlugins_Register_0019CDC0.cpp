/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D15C0(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_000E9D30(void);
extern "C" void List_InsertPtr(void);
extern "C" void func_00168BD0(void);
extern "C" void func_00197280(void);
extern "C" void func_0019DAB0(void);
#pragma schedule off
extern "C" asm void SonicStatePlugins_Register(void) {
    addiu sp, sp, -0x120
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    jal func_0019DAB0
    sq s0, 0x0(sp)
    addiu a0, zero, 0xC
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L0019CEC8
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beqz v0, L0019CE28
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x30A0
    addiu v1, v1, -0x30C0
    sw v0, 0x0(s1)
    lui v0, 0x85
    sw v1, 0x0(s1)
    addiu v0, v0, -0x3080
    sw v0, 0x0(s1)
L0019CE28:
    addiu a0, zero, 0x20
    sw s1, 0x88(sp)
    addiu s0, sp, 0x88
    jal func_000D6BD0
    sw zero, 0x8C(sp)
    beql v0, zero, L0019CE70
    sw v0, 0x8C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x30E0
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x8C(sp)
L0019CE70:
    bnel v0, zero, L0019CEA4
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0xB0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xB0(sp)
    addiu a0, s0, 0x4
L0019CEA4:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x7254(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x88
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L0019CEC8:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x1B4
    addiu a0, sp, 0xF8
    sw v0, 0xF4(sp)
    addiu a1, a1, 0x1B0
    addiu a2, sp, 0xF4
    addiu a3, sp, 0x11C
    jal List_InsertPtr
    sw s2, 0x11C(sp)
    beql s0, zero, L0019CF48
    addiu a0, zero, 0xC
    lw s0, 0x8C(sp)
    beqz s0, L0019CF44
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019CF44
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019CF44
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0019CF44:
    addiu a0, zero, 0xC
L0019CF48:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L0019D034
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x18
    beqz v0, L0019CF94
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x30A0
    addiu v1, v1, -0x30C0
    sw v0, 0x0(s1)
    lui v0, 0x85
    sw v1, 0x0(s1)
    addiu v0, v0, 0x2500
    sw v0, 0x0(s1)
L0019CF94:
    addiu a0, zero, 0x20
    sw s1, 0x80(sp)
    addiu s0, sp, 0x80
    jal func_000D6BD0
    sw zero, 0x84(sp)
    beql v0, zero, L0019CFDC
    sw v0, 0x84(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x3100
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x84(sp)
L0019CFDC:
    bnel v0, zero, L0019D010
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0xAC
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0xAC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xAC(sp)
    addiu a0, s0, 0x4
L0019D010:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x725C(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x80
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L0019D034:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x1B4
    addiu a0, sp, 0xF0
    sw v0, 0xEC(sp)
    addiu a1, a1, 0x1B0
    addiu a2, sp, 0xEC
    addiu a3, sp, 0x118
    jal List_InsertPtr
    sw s2, 0x118(sp)
    beql s0, zero, L0019D0B4
    addiu a0, zero, 0xC
    lw s0, 0x84(sp)
    beqz s0, L0019D0B0
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019D0B0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019D0B0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0019D0B0:
    addiu a0, zero, 0xC
L0019D0B4:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L0019D1A0
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x14
    beqz v0, L0019D100
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x30A0
    addiu v1, v1, -0x30C0
    sw v0, 0x0(s1)
    lui v0, 0x85
    sw v1, 0x0(s1)
    addiu v0, v0, 0x24E0
    sw v0, 0x0(s1)
L0019D100:
    addiu a0, zero, 0x20
    sw s1, 0x78(sp)
    addiu s0, sp, 0x78
    jal func_000D6BD0
    sw zero, 0x7C(sp)
    beql v0, zero, L0019D148
    sw v0, 0x7C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x3120
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x7C(sp)
L0019D148:
    bnel v0, zero, L0019D17C
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0xA8(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xA8(sp)
    addiu a0, s0, 0x4
L0019D17C:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x7250(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x78
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L0019D1A0:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x1B4
    addiu a0, sp, 0xE8
    sw v0, 0xE4(sp)
    addiu a1, a1, 0x1B0
    addiu a2, sp, 0xE4
    addiu a3, sp, 0x114
    jal List_InsertPtr
    sw s2, 0x114(sp)
    beql s0, zero, L0019D220
    addiu a0, zero, 0xC
    lw s0, 0x7C(sp)
    beqz s0, L0019D21C
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019D21C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019D21C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0019D21C:
    addiu a0, zero, 0xC
L0019D220:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L0019D30C
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x14
    beqz v0, L0019D26C
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x30A0
    addiu v1, v1, -0x30C0
    sw v0, 0x0(s1)
    lui v0, 0x85
    sw v1, 0x0(s1)
    addiu v0, v0, 0x3CB0
    sw v0, 0x0(s1)
L0019D26C:
    addiu a0, zero, 0x20
    sw s1, 0x70(sp)
    addiu s0, sp, 0x70
    jal func_000D6BD0
    sw zero, 0x74(sp)
    beql v0, zero, L0019D2B4
    sw v0, 0x74(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x3140
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x74(sp)
L0019D2B4:
    bnel v0, zero, L0019D2E8
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0xA4
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0xA4(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xA4(sp)
    addiu a0, s0, 0x4
L0019D2E8:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x724C(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x70
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L0019D30C:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x1B4
    addiu a0, sp, 0xE0
    sw v0, 0xDC(sp)
    addiu a1, a1, 0x1B0
    addiu a2, sp, 0xDC
    addiu a3, sp, 0x110
    jal List_InsertPtr
    sw s2, 0x110(sp)
    beql s0, zero, L0019D38C
    addiu a0, zero, 0xC
    lw s0, 0x74(sp)
    beqz s0, L0019D388
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019D388
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019D388
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0019D388:
    addiu a0, zero, 0xC
L0019D38C:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L0019D478
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x1C
    beqz v0, L0019D3D8
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x30A0
    addiu v1, v1, -0x30C0
    sw v0, 0x0(s1)
    lui v0, 0x85
    sw v1, 0x0(s1)
    addiu v0, v0, 0x5F00
    sw v0, 0x0(s1)
L0019D3D8:
    addiu a0, zero, 0x20
    sw s1, 0x68(sp)
    addiu s0, sp, 0x68
    jal func_000D6BD0
    sw zero, 0x6C(sp)
    beql v0, zero, L0019D420
    sw v0, 0x6C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x3160
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x6C(sp)
L0019D420:
    bnel v0, zero, L0019D454
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0xA0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xA0(sp)
    addiu a0, s0, 0x4
L0019D454:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x7248(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x68
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L0019D478:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x1B4
    addiu a0, sp, 0xD8
    sw v0, 0xD4(sp)
    addiu a1, a1, 0x1B0
    addiu a2, sp, 0xD4
    addiu a3, sp, 0x10C
    jal List_InsertPtr
    sw s2, 0x10C(sp)
    beql s0, zero, L0019D4F8
    addiu a0, zero, 0xC
    lw s0, 0x6C(sp)
    beqz s0, L0019D4F4
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019D4F4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019D4F4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0019D4F4:
    addiu a0, zero, 0xC
L0019D4F8:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L0019D5E4
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x14
    beqz v0, L0019D544
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x30A0
    addiu v1, v1, -0x30C0
    sw v0, 0x0(s1)
    lui v0, 0x85
    sw v1, 0x0(s1)
    addiu v0, v0, 0x65C0
    sw v0, 0x0(s1)
L0019D544:
    addiu a0, zero, 0x20
    sw s1, 0x60(sp)
    addiu s0, sp, 0x60
    jal func_000D6BD0
    sw zero, 0x64(sp)
    beql v0, zero, L0019D58C
    sw v0, 0x64(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x3180
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x64(sp)
L0019D58C:
    bnel v0, zero, L0019D5C0
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x9C
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x9C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x9C(sp)
    addiu a0, s0, 0x4
L0019D5C0:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x7244(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x60
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L0019D5E4:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x1B4
    addiu a0, sp, 0xD0
    sw v0, 0xCC(sp)
    addiu a1, a1, 0x1B0
    addiu a2, sp, 0xCC
    addiu a3, sp, 0x108
    jal List_InsertPtr
    sw s2, 0x108(sp)
    beql s0, zero, L0019D664
    addiu a0, zero, 0xC
    lw s0, 0x64(sp)
    beqz s0, L0019D660
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019D660
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019D660
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0019D660:
    addiu a0, zero, 0xC
L0019D664:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L0019D750
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x20
    beqz v0, L0019D6B0
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x30A0
    addiu v1, v1, -0x30C0
    sw v0, 0x0(s1)
    lui v0, 0x85
    sw v1, 0x0(s1)
    addiu v0, v0, 0x6E10
    sw v0, 0x0(s1)
L0019D6B0:
    addiu a0, zero, 0x20
    sw s1, 0x58(sp)
    addiu s0, sp, 0x58
    jal func_000D6BD0
    sw zero, 0x5C(sp)
    beql v0, zero, L0019D6F8
    sw v0, 0x5C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x31A0
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x5C(sp)
L0019D6F8:
    bnel v0, zero, L0019D72C
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x98(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x98(sp)
    addiu a0, s0, 0x4
L0019D72C:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x7258(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x58
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L0019D750:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x1B4
    addiu a0, sp, 0xC8
    sw v0, 0xC4(sp)
    addiu a1, a1, 0x1B0
    addiu a2, sp, 0xC4
    addiu a3, sp, 0x104
    jal List_InsertPtr
    sw s2, 0x104(sp)
    beql s0, zero, L0019D7D0
    addiu a0, zero, 0xC
    lw s0, 0x5C(sp)
    beqz s0, L0019D7CC
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019D7CC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019D7CC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0019D7CC:
    addiu a0, zero, 0xC
L0019D7D0:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L0019D8BC
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x1C
    beqz v0, L0019D81C
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0x30A0
    addiu v1, v1, -0x30C0
    sw v0, 0x0(s1)
    lui v0, 0x86
    sw v1, 0x0(s1)
    addiu v0, v0, 0x2010
    sw v0, 0x0(s1)
L0019D81C:
    addiu a0, zero, 0x20
    sw s1, 0x50(sp)
    addiu s0, sp, 0x50
    jal func_000D6BD0
    sw zero, 0x54(sp)
    beql v0, zero, L0019D864
    sw v0, 0x54(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x31C0
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x54(sp)
L0019D864:
    bnel v0, zero, L0019D898
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x94
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x94(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x94(sp)
    addiu a0, s0, 0x4
L0019D898:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw a1, -0x7240(gp)
    daddu a0, s2, zero
    addiu a2, sp, 0x50
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L0019D8BC:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x1B4
    addiu a0, sp, 0xC0
    sw v0, 0xBC(sp)
    addiu a1, a1, 0x1B0
    addiu a2, sp, 0xBC
    addiu a3, sp, 0x100
    jal List_InsertPtr
    sw s2, 0x100(sp)
    beql s0, zero, L0019D93C
    addiu a0, zero, 0xC
    lw s0, 0x54(sp)
    beqz s0, L0019D938
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019D938
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0019D938
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0019D938:
    addiu a0, zero, 0xC
L0019D93C:
    jal func_000D6BD0
    daddu s0, zero, zero
    beqz v0, L0019DA08
    daddu s2, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x14
    beqz v0, L0019D968
    daddu s1, v0, zero
    jal func_00168BD0
    daddu a0, s1, zero
    daddu s1, v0, zero
L0019D968:
    addiu a0, zero, 0x20
    sw s1, 0x48(sp)
    addiu s0, sp, 0x48
    jal func_000D6BD0
    sw zero, 0x4C(sp)
    beql v0, zero, L0019D9B0
    sw v0, 0x4C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x3820
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x4C(sp)
L0019D9B0:
    bnel v0, zero, L0019D9E4
    addiu a0, s0, 0x4
    jal func_000D6BF0
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x90(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x90(sp)
    addiu a0, s0, 0x4
L0019D9E4:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    daddu a0, s2, zero
    daddu a1, zero, zero
    addiu a2, sp, 0x48
    jal func_00197280
    addiu s0, zero, 0x1
    daddu s2, v0, zero
L0019DA08:
    lui v0, 0x88
    lui a1, 0x88
    addiu v0, v0, 0x1B4
    addiu a0, sp, 0xB8
    sw v0, 0xB4(sp)
    addiu a1, a1, 0x1B0
    addiu a2, sp, 0xB4
    addiu a3, sp, 0xFC
    jal List_InsertPtr
    sw s2, 0xFC(sp)
    beql s0, zero, L0019DA88
    addiu v1, zero, 0x1
    lw s0, 0x4C(sp)
    beqz s0, L0019DA84
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0019DA84
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0019DA84
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0019DA84:
    addiu v1, zero, 0x1
L0019DA88:
    sb v1, -0x50E8(gp)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on
/* SonicStatePlugins_Register was func_0019CDC0 (address 0x0019CDC0); evidence: analysis/naming/names.csv */
