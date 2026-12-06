/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void FadeAdaptor_Construct(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000DD520(void);
extern "C" void func_000DD5C0(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_000FD9C0(void);
extern "C" void func_001EF2D0(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001FA090(void);
extern "C" void func_001FA490(void);
extern "C" void func_0029F270(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002C0BE0(void);
extern "C" void func_002C2290(void);
extern "C" void func_002C2320(void);
extern "C" void func_002C2510(void);
extern "C" void func_002E1CD0(void);
extern "C" void func_002E2AA0(void);
extern "C" void func_002E4C90(void);
extern "C" void func_002E4EB0(void);
extern "C" void func_00364F90(void);
extern "C" void func_00365470(void);
extern "C" void func_003673F0(void);
extern "C" void func_00367400(void);
extern "C" void func_00368DF0(void);
extern "C" void func_00368F60(void);
extern "C" void func_0036D130(void);
extern "C" void func_0036D1A0(void);
extern "C" void func_00372800(void);
extern "C" void func_004E7600(void);
extern "C" void func_004E7920(void);
extern "C" void WorldMap_GetFlagPosition(void);
extern "C" void func_004E9F70(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067B488(void);
extern "C" void func_0067B4A0(void);
#pragma schedule off
extern "C" asm void func_004F1860(void) {
    addiu sp, sp, -0x1A0
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    daddu s0, a0, zero
    swc1 $f20, 0x0(sp)
    lw v0, 0x67C(a0)
    addiu a0, zero, 0x78
    beq v0, a0, L004F23F8
    nop
    addiu v1, zero, 0x71
    beql v0, v1, L004F23F8
    sw a0, 0x67C(s0)
    addiu v1, zero, 0x70
    beq v0, v1, L004F23D4
    nop
    addiu v1, zero, 0x6F
    beq v0, v1, L004F23A8
    nop
    addiu v1, zero, 0x6E
    beq v0, v1, L004F2310
    nop
    addiu v1, zero, 0x65
    beql v0, v1, L004F22E8
    lwc1 $f2, 0x690(s0)
    addiu v1, zero, 0x64
    beql v0, v1, L004F22D4
    lui v0, 0x4270
    addiu v1, zero, 0x5B
    beql v0, v1, L004F22AC
    lwc1 $f2, 0x690(s0)
    addiu v1, zero, 0x5A
    beql v0, v1, L004F21C8
    lui a2, 0x77
    addiu v1, zero, 0x51
    beql v0, v1, L004F21A4
    lw a0, 0x794(s0)
    addiu v1, zero, 0x50
    beql v0, v1, L004F2160
    lw a0, 0x794(s0)
    addiu v1, zero, 0x47
    beql v0, v1, L004F2128
    lwc1 $f2, 0x690(s0)
    addiu v1, zero, 0x46
    beql v0, v1, L004F20E4
    lw a0, 0x10(s0)
    addiu v1, zero, 0x3D
    beql v0, v1, L004F20C0
    lw a0, 0x794(s0)
    addiu v1, zero, 0x3C
    beql v0, v1, L004F2034
    lw v0, 0x794(s0)
    addiu v1, zero, 0x33
    beql v0, v1, L004F200C
    lwc1 $f2, 0x690(s0)
    addiu v1, zero, 0x32
    beql v0, v1, L004F1F60
    lui a1, 0x7C
    addiu v1, zero, 0x2A
    beql v0, v1, L004F1ED8
    lwc1 $f2, 0x690(s0)
    addiu v1, zero, 0x29
    beql v0, v1, L004F1E6C
    lw v0, -0x4D0C(gp)
    addiu v1, zero, 0x28
    beql v0, v1, L004F1DC8
    lw v1, 0x10(s0)
    addiu v1, zero, 0x1E
    beql v0, v1, L004F1C54
    lui a2, 0x77
    addiu v1, zero, 0x17
    beql v0, v1, L004F1BF0
    lw v0, 0x534(s0)
    addiu v1, zero, 0x16
    beql v0, v1, L004F1BC4
    lw v0, 0x10(s0)
    addiu v1, zero, 0x15
    beql v0, v1, L004F1B5C
    lw v0, 0x534(s0)
    addiu v1, zero, 0x14
    beq v0, v1, L004F1B34
    nop
    addiu v1, zero, 0xB
    beq v0, v1, L004F1A7C
    nop
    addiu v1, zero, 0xA
    beql v0, v1, L004F19D8
    addiu a0, zero, 0x1E
    beql v0, zero, L004F19D4
    sw v1, 0x67C(s0)
    b L004F248C
    daddu a0, s0, zero
L004F19D4:
    addiu a0, zero, 0x1E
L004F19D8:
    jal func_000DD5C0
    nop
    lui a1, 0x81
    addiu a0, sp, 0x180
    jal func_000DCC90
    addiu a1, a1, 0x4A10
    addiu a0, sp, 0x18C
    addiu a1, s0, 0xC
    jal func_002E4C90
    addiu a2, sp, 0x180
    addiu a0, sp, 0x18C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x180
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x81
    addiu a0, sp, 0x170
    jal func_000DCC90
    addiu a1, a1, 0x4A10
    addiu a0, sp, 0x19C
    addiu a1, s0, 0xC
    jal func_002E4C90
    addiu a2, sp, 0x170
    addiu a0, sp, 0x170
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_002E2AA0
    addiu a0, sp, 0x19C
    daddu a0, v0, zero
    addiu a1, zero, 0xB28
    addiu a2, zero, 0x6
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu a0, sp, 0x19C
    jal func_002E1CD0
    addiu a1, zero, -0x1
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
L004F1A7C:
    lui a1, 0x81
    addiu a0, sp, 0x160
    jal func_000DCC90
    addiu a1, a1, 0x4A10
    addiu a0, sp, 0x198
    addiu a1, s0, 0xC
    jal func_002E4C90
    addiu a2, sp, 0x160
    addiu a0, sp, 0x160
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_002E2AA0
    addiu a0, sp, 0x198
    daddu s1, v0, zero
    jal func_000FD610
    daddu a0, s1, zero
    sltu v0, zero, v0
    beqz v0, L004F1AD4
    nop
    jal func_000FD720
    daddu a0, s1, zero
    sltu v0, zero, v0
L004F1AD4:
    beql v0, zero, L004F1B24
    addiu a0, sp, 0x198
    daddu a0, s1, zero
    jal func_000FD9C0
    daddu a1, zero, zero
    jal func_000DD520
    daddu a0, v0, zero
    lui a1, 0x81
    addiu a0, sp, 0x150
    jal func_000DCC90
    addiu a1, a1, 0x4A10
    addiu a0, s0, 0xC
    jal func_002E4EB0
    addiu a1, sp, 0x150
    addiu a0, sp, 0x150
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0x14
    sw v0, 0x67C(s0)
    addiu a0, sp, 0x198
L004F1B24:
    jal func_002E1CD0
    addiu a1, zero, -0x1
    b L004F2488
    nop
L004F1B34:
    jal func_00364F90
    nop
    jal func_00368F60
    daddu a0, v0, zero
    sw v0, 0x7A0(s0)
    sh zero, 0x7B4(s0)
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
    lw v0, 0x534(s0)
L004F1B5C:
    addiu v1, zero, 0x1
    daddu a0, s0, zero
    jal func_004E9F70
    sw v1, 0x0(v0)
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    slti v0, v0, 0x2
    bnel v0, zero, L004F1B98
    lw a0, 0x10(s0)
    lw v0, 0x534(s0)
    sw zero, 0x0(v0)
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
    lw a0, 0x10(s0)
L004F1B98:
    beql a0, zero, L004F1BAC
    lw a0, 0x14(s0)
    jal func_0029F270
    daddu a1, zero, zero
    lw a0, 0x14(s0)
L004F1BAC:
    beqz a0, L004F2488
    nop
    jal func_0029F270
    daddu a1, zero, zero
    b L004F2488
    nop
L004F1BC4:
    sw v0, 0x24(s0)
    jal func_00364F90
    sw zero, 0x10(s0)
    jal func_00368DF0
    daddu a0, v0, zero
    sw v0, 0x7A0(s0)
    sh zero, 0x7B4(s0)
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
    lw v0, 0x534(s0)
L004F1BF0:
    addiu v1, zero, 0x1
    daddu a0, s0, zero
    jal func_004E9F70
    sw v1, 0x0(v0)
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    slti v0, v0, 0x2
    bnel v0, zero, L004F1C28
    lw a0, 0x10(s0)
    lw v1, 0x534(s0)
    addiu v0, zero, 0x1E
    sw zero, 0x0(v1)
    sw v0, 0x67C(s0)
    lw a0, 0x10(s0)
L004F1C28:
    beql a0, zero, L004F1C3C
    lw a0, 0x14(s0)
    jal func_0029F270
    daddu a1, zero, zero
    lw a0, 0x14(s0)
L004F1C3C:
    beqz a0, L004F2488
    nop
    jal func_0029F270
    daddu a1, zero, zero
    b L004F2488
    nop
L004F1C54:
    addiu a1, sp, 0x130
    addiu a2, a2, -0x7B60
    addiu a0, zero, 0x4
L004F1C60:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L004F1C60
    addiu a1, a1, 0x8
    jal func_00364F90
    nop
    jal func_00368DF0
    daddu a0, v0, zero
    sll v0, v0, 2
    addiu a0, sp, 0x120
    addu v0, v0, sp
    daddu a1, s0, zero
    lw a2, 0x130(v0)
    jal WorldMap_GetFlagPosition
    addiu a3, zero, 0x1
    lwc1 $f3, 0x128(sp)
    lwc1 $f2, 0x120(sp)
    lwc1 $f0, 0x124(sp)
    mula.s $f3, $f3
    madd.s $f1, $f2, $f2
    mula.s $f0, $f0
    sqrt.s $f0, $f1
    div.s $f12, $f3, $f0
    madda.s $f2, $f2
    nop
    madd.s $f0, $f3, $f3
    sqrt.s $f21, $f0
    nop
    nop
    jal func_0067B488
    nop
    mov.s $f20, $f0
    lwc1 $f0, 0x124(sp)
    div.s $f12, $f0, $f21
    nop
    nop
    jal func_0067B4A0
    nop
    lwc1 $f1, 0x120(sp)
    mov.s $f21, $f0
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L004F1D38
    lui v0, 0xBF80
    lui v0, 0xBF80
    mtc1 v0, $f0
    nop
    mul.s $f20, $f20, $f0
    lui v0, 0xBF80
L004F1D38:
    lui a2, 0x77
    mtc1 v0, $f0
    addiu a2, a2, -0x7B40
    mul.s $f21, $f21, $f0
    addiu a1, sp, 0xE0
    addiu a0, zero, 0x8
L004F1D50:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L004F1D50
    addiu a1, a1, 0x8
    jal func_00364F90
    nop
    jal func_00368DF0
    daddu a0, v0, zero
    sll v1, v0, 3
    daddu a0, s0, zero
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x12C(sp)
    addu v0, v1, sp
    lwc1 $f1, 0xE0(v0)
    lwc1 $f0, 0xE4(v0)
    add.s $f1, $f20, $f1
    add.s $f0, $f21, $f0
    swc1 $f1, -0x45C8(gp)
    swc1 $f1, -0x45C0(gp)
    swc1 $f0, -0x45C4(gp)
    jal func_004E7600
    swc1 $f0, -0x45BC(gp)
    addiu v0, zero, 0x28
    b L004F2488
    sw v0, 0x67C(s0)
L004F1DC8:
    lw v0, 0x24(s0)
    sw v0, 0x10(s0)
    sw v1, 0x24(s0)
    lw a0, 0x10(s0)
    jal func_0029F270
    addiu a1, zero, 0x1
    lw a0, 0x14(s0)
    jal func_0029F270
    addiu a1, zero, 0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004F1E44
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004F1E34
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x76D0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004F1E34:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004F1E44:
    addiu a1, zero, 0x44
    lw a0, 0x8(v0)
    jal func_002C0BE0
    daddu a2, zero, zero
    lui v0, 0x4270
    sw v0, 0x674(s0)
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    b L004F2488
    sw v0, 0x67C(s0)
L004F1E6C:
    bnel v0, zero, L004F1EC0
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004F1EB0
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x76D0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004F1EB0:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004F1EC0:
    jal func_002C2290
    lw a0, 0x8(v0)
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    b L004F2488
    sw v0, 0x67C(s0)
L004F1ED8:
    lwc1 $f1, 0x674(s0)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f2
    c.le.s $f1, $f0
    bc1f L004F2488
    swc1 $f1, 0x674(s0)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004F1F4C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004F1F3C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x76D0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004F1F3C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004F1F4C:
    jal func_002C2320
    lw a0, 0x8(v0)
    addiu v0, zero, 0x32
    b L004F2488
    sw v0, 0x67C(s0)
L004F1F60:
    addiu a0, sp, 0xA0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lui v0, 0x4100
    addiu a0, sp, 0xA0
    mtc1 v0, $f12
    nop
    mov.s $f13, $f12
    jal func_001FA090
    mov.s $f14, $f12
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L004F1FE0
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L004F1FD0
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7710
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L004F1FD0:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L004F1FE0:
    addiu a1, zero, 0x15A
    addiu a2, sp, 0xA0
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    sw v0, 0x798(s0)
    sw zero, 0x674(s0)
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
    lwc1 $f2, 0x690(s0)
L004F200C:
    lwc1 $f1, 0x674(s0)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f2
    c.le.s $f1, $f0
    bc1f L004F2488
    swc1 $f1, 0x674(s0)
    addiu v0, zero, 0x3C
    b L004F2488
    sw v0, 0x67C(s0)
L004F2034:
    bnel v0, zero, L004F2068
    lwc1 $f0, -0x5754(gp)
    jal func_000D6BD0
    addiu a0, zero, 0x14
    beqz v0, L004F2060
    daddu s1, v0, zero
    jal FadeAdaptor_Construct
    daddu a0, s1, zero
    lui v0, 0x86
    addiu v0, v0, -0x2DE0
    sw v0, 0x10(s1)
L004F2060:
    sw s1, 0x794(s0)
    lwc1 $f0, -0x5754(gp)
L004F2068:
    swc1 $f0, 0x194(sp)
    lw a0, 0x794(s0)
    lw t9, 0x10(a0)
    lw t9, 0x24(t9)
    jalr ra, t9
    addiu a1, sp, 0x194
    lw a0, 0x794(s0)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lw t9, 0x10(a0)
    lw t9, 0x20(t9)
    jalr ra, t9
    nop
    lw a0, 0x794(s0)
    lw t9, 0x10(a0)
    lw t9, 0x18(t9)
    jalr ra, t9
    nop
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
    lw a0, 0x794(s0)
L004F20C0:
    lw t9, 0x10(a0)
    lw t9, 0x14(t9)
    jalr ra, t9
    nop
    beqz v0, L004F2488
    nop
    addiu v0, zero, 0x46
    b L004F2488
    sw v0, 0x67C(s0)
L004F20E4:
    jal func_0029F270
    daddu a1, zero, zero
    lw v1, 0x10(s0)
    lw v0, 0x24(s0)
    sw v0, 0x10(s0)
    jal func_00364F90
    sw v1, 0x24(s0)
    addiu a1, zero, 0x1
    daddu a0, v0, zero
    jal func_00372800
    daddu a2, a1, zero
    lui v0, 0x4320
    sw v0, 0x674(s0)
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
    lwc1 $f2, 0x690(s0)
L004F2128:
    lwc1 $f1, 0x674(s0)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f2
    c.le.s $f1, $f0
    bc1f L004F2488
    swc1 $f1, 0x674(s0)
    swc1 $f0, 0x674(s0)
    lw a0, 0x10(s0)
    jal func_0029F270
    addiu a1, zero, 0x1
    addiu v0, zero, 0x50
    b L004F2488
    sw v0, 0x67C(s0)
L004F2160:
    lui v0, 0x3F80
    mtc1 v0, $f12
    lw t9, 0x10(a0)
    lw t9, 0x20(t9)
    jalr ra, t9
    nop
    lw a0, 0x794(s0)
    lw t9, 0x10(a0)
    lw t9, 0x1C(t9)
    jalr ra, t9
    nop
    lui v0, 0x4270
    sw v0, 0x674(s0)
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
    lw a0, 0x794(s0)
L004F21A4:
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
    beqz v0, L004F2488
    nop
    addiu v0, zero, 0x5A
    b L004F2488
    sw v0, 0x67C(s0)
L004F21C8:
    addiu a1, sp, 0x80
    addiu a2, a2, -0x7B00
    addiu a0, zero, 0x4
L004F21D4:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L004F21D4
    addiu a1, a1, 0x8
    jal func_001EF2D0
    lw a0, 0x10(s0)
    daddu a1, v0, zero
    jal func_001F8A30
    addiu a0, sp, 0x40
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L004F2260
    lw s1, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L004F2250
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x8A
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, -0x7710
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L004F2250:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw s1, -0x4D3C(gp)
L004F2260:
    jal func_00364F90
    nop
    jal func_00368DF0
    daddu a0, v0, zero
    sll v0, v0, 2
    daddu a0, s1, zero
    addu v0, v0, sp
    addiu a2, sp, 0x40
    lw a1, 0x80(v0)
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    sw v0, 0x79C(s0)
    lui v0, 0x4270
    sw v0, 0x674(s0)
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
    lwc1 $f2, 0x690(s0)
L004F22AC:
    lwc1 $f1, 0x674(s0)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f2
    c.le.s $f1, $f0
    bc1f L004F2488
    swc1 $f1, 0x674(s0)
    addiu v0, zero, 0x64
    b L004F2488
    sw v0, 0x67C(s0)
L004F22D4:
    sw v0, 0x674(s0)
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
    lwc1 $f2, 0x690(s0)
L004F22E8:
    lwc1 $f1, 0x674(s0)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f2
    c.le.s $f1, $f0
    bc1f L004F2488
    swc1 $f1, 0x674(s0)
    addiu v0, zero, 0x6E
    b L004F2488
    sw v0, 0x67C(s0)
L004F2310:
    jal func_00364F90
    nop
    jal func_00367400
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    beql v0, v1, L004F2390
    lw v0, 0x67C(s0)
    addiu v1, zero, 0x1
    beql v0, v1, L004F2384
    lw v0, 0x67C(s0)
    addiu v1, zero, 0x3
    beq v0, v1, L004F234C
    nop
    b L004F239C
    lw v0, 0x67C(s0)
L004F234C:
    jal func_00364F90
    nop
    jal func_0036D1A0
    daddu a0, v0, zero
    beqz v0, L004F2488
    nop
    jal func_00364F90
    nop
    jal func_0036D130
    daddu a0, v0, zero
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    b L004F2488
    sw v0, 0x67C(s0)
L004F2384:
    addiu v0, v0, 0x1
    b L004F2488
    sw v0, 0x67C(s0)
L004F2390:
    addiu v0, v0, 0x2
    b L004F2488
    sw v0, 0x67C(s0)
L004F239C:
    addiu v0, v0, 0x3
    b L004F2488
    sw v0, 0x67C(s0)
L004F23A8:
    jal func_00364F90
    nop
    jal func_00367400
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    bne v0, v1, L004F2488
    nop
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    b L004F2488
    sw v0, 0x67C(s0)
L004F23D4:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_003673F0
    daddu a1, zero, zero
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    b L004F2488
    sw v0, 0x67C(s0)
L004F23F8:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00365470
    addiu a1, zero, 0x1
    lwc1 $f0, -0x5750(gp)
    swc1 $f0, 0x190(sp)
    lw a0, 0x794(s0)
    lw t9, 0x10(a0)
    lw t9, 0x24(t9)
    jalr ra, t9
    addiu a1, sp, 0x190
    lw a0, 0x794(s0)
    lw t9, 0x10(a0)
    lw t9, 0x1C(t9)
    jalr ra, t9
    nop
    lw a0, 0x10(s0)
    beql a0, zero, L004F2454
    lw a0, 0x14(s0)
    jal func_0029F270
    daddu a1, zero, zero
    lw a0, 0x14(s0)
L004F2454:
    beqz a0, L004F2464
    nop
    jal func_0029F270
    daddu a1, zero, zero
L004F2464:
    lui v0, 0x77
    lui v1, 0x77
    lwc1 $f2, -0x7AE0(v0)
    lwc1 $f1, -0x7ADC(v1)
    lui v0, 0x77
    lwc1 $f0, -0x7AD8(v0)
    swc1 $f2, 0x7B8(s0)
    swc1 $f1, 0x7BC(s0)
    swc1 $f0, 0x7C0(s0)
L004F2488:
    daddu a0, s0, zero
L004F248C:
    jal func_004E7920
    nop
    ld ra, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1A0
}
#pragma schedule on

