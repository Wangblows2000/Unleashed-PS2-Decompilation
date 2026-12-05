/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D15C0(void);
extern "C" void func_002D2180(void);
extern "C" void func_002D2240(void);
extern "C" void func_002D2300(void);
extern "C" void func_0067DA98(void);
#pragma schedule off
extern "C" asm void func_002D11E0(void) {
    addiu sp, sp, -0x160
    addiu v0, zero, -0x1
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, zero, zero
    sq s6, 0x60(sp)
    daddu s7, a3, zero
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, t0, zero
    sq s0, 0x0(sp)
    daddu s1, t1, zero
    sw v0, 0x0(a2)
    lw s0, 0x0(a0)
    addiu v0, zero, 0x7C
    sb zero, 0xA0(sp)
    lw a0, 0x0(a1)
    lb v1, 0x0(s0)
    subu a0, a0, s0
    bne v1, v0, L002D12B0
    addu s6, s2, a0
    addiu v1, s0, 0x1
    sw v1, 0x0(s5)
    lw v0, 0x0(s4)
    sltu v0, v1, v0
    xori v0, v0, 0x1
    beqz v0, L002D12B0
    daddiu fp, zero, 0x1
    andi v0, s1, 0xFF
    subu v1, v1, s0
    andi v0, v0, 0x1
    beqz v0, L002D12A8
    addu v1, s2, v1
    lui v0, 0x85
    sw v1, 0x13C(sp)
    addiu v0, v0, 0x2F00
    addiu a0, sp, 0x138
    sw v0, 0x138(sp)
    jal func_000D15C0
    sw s6, 0x140(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x138(sp)
L002D12A8:
    b L002D1B80
    daddu v0, zero, zero
L002D12B0:
    lw v1, 0x0(s5)
    addiu v0, zero, 0x30
    lb a0, 0x0(v1)
    beql a0, v0, L002D14F4
    lw v1, 0x0(s4)
    jal func_0067DA98
    nop
    beqz v0, L002D14F0
    nop
    addiu a0, sp, 0x154
    daddu a1, s5, zero
    daddu a2, s4, zero
    addiu a3, sp, 0x158
    jal func_002D2300
    daddu t0, s7, zero
    lw a0, 0x154(sp)
    sw a0, 0x0(s5)
    lw v0, 0x0(s4)
    sltu v0, a0, v0
    xori v0, v0, 0x1
    beql v0, zero, L002D1354
    lb v1, 0x0(a0)
    dsll32 v1, s0, 0
    andi v0, s1, 0xFF
    dsra32 v1, v1, 0
    andi v0, v0, 0x1
    subu v1, a0, v1
    beqz v0, L002D134C
    addu v1, s2, v1
    lui v0, 0x85
    sw v1, 0x12C(sp)
    addiu v0, v0, 0x2F00
    addiu a0, sp, 0x128
    sw v0, 0x128(sp)
    jal func_000D15C0
    sw s6, 0x130(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x128(sp)
L002D134C:
    b L002D1B80
    daddu v0, zero, zero
L002D1354:
    addiu v0, zero, 0x25
    bnel v1, v0, L002D13D4
    lw v1, 0x0(s5)
    lw v0, 0x158(sp)
    addiu v0, v0, -0x1
    sw v0, 0x0(s3)
    lw v0, 0x0(s5)
    addiu v0, v0, 0x1
    beqz fp, L002D13C8
    sw v0, 0x0(s5)
    lw a0, 0x0(s5)
    dsll32 v1, s0, 0
    dsra32 v1, v1, 0
    andi v0, s1, 0xFF
    andi v0, v0, 0x1
    subu v1, a0, v1
    beqz v0, L002D13D0
    addu v1, s2, v1
    lui v0, 0x85
    sw v1, 0x11C(sp)
    addiu v0, v0, 0x2F00
    addiu a0, sp, 0x118
    sw v0, 0x118(sp)
    jal func_000D15C0
    sw s6, 0x120(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    b L002D13D0
    sw v0, 0x118(sp)
L002D13C8:
    b L002D1B80
    addiu v0, zero, 0x1
L002D13D0:
    lw v1, 0x0(s5)
L002D13D4:
    addiu v0, zero, 0x24
    lb v1, 0x0(v1)
    bnel v1, v0, L002D1400
    lw v1, 0x158(sp)
    lw v0, 0x158(sp)
    addiu v0, v0, -0x1
    sw v0, 0x0(s3)
    lw v0, 0x0(s5)
    addiu v0, v0, 0x1
    b L002D14F0
    sw v0, 0x0(s5)
L002D1400:
    addiu v0, zero, -0x1
    sd v1, 0x20(s3)
    b L002D15E0
    sw v0, 0x0(s3)
L002D1410:
    addiu v0, zero, 0x23
    beql v1, v0, L002D14D8
    lhu v1, 0x32(s3)
    addiu v0, zero, 0x30
    beql v1, v0, L002D14CC
    lw v0, 0x48(s3)
    addiu v0, zero, 0x2B
    beql v1, v0, L002D14C0
    lhu v0, 0x32(s3)
    addiu v0, zero, 0x20
    beql v1, v0, L002D14B4
    lw v0, 0x48(s3)
    addiu v0, zero, 0x5F
    beql v1, v0, L002D14A8
    lhu v0, 0x32(s3)
    addiu v0, zero, 0x3D
    beql v1, v0, L002D149C
    lw v0, 0x48(s3)
    addiu v0, zero, 0x2D
    beql v1, v0, L002D1490
    lhu v0, 0x32(s3)
    addiu v0, zero, 0x68
    beql v1, v0, L002D14E8
    lw v0, 0x0(s5)
    addiu v0, zero, 0x6C
    beq v1, v0, L002D14E4
    nop
    addiu v0, zero, 0x27
    beq v1, v0, L002D14E4
    nop
    b L002D156C
    lb v1, 0x0(a0)
L002D1490:
    ori v0, v0, 0x20
    b L002D14E4
    sh v0, 0x32(s3)
L002D149C:
    ori v0, v0, 0x4
    b L002D14E4
    sw v0, 0x48(s3)
L002D14A8:
    ori v0, v0, 0x10
    b L002D14E4
    sh v0, 0x32(s3)
L002D14B4:
    ori v0, v0, 0x2
    b L002D14E4
    sw v0, 0x48(s3)
L002D14C0:
    ori v0, v0, 0x800
    b L002D14E4
    sh v0, 0x32(s3)
L002D14CC:
    ori v0, v0, 0x1
    b L002D14E4
    sw v0, 0x48(s3)
L002D14D8:
    daddiu v0, zero, 0x600
    or v0, v1, v0
    sh v0, 0x32(s3)
L002D14E4:
    lw v0, 0x0(s5)
L002D14E8:
    addiu v0, v0, 0x1
    sw v0, 0x0(s5)
L002D14F0:
    lw v1, 0x0(s4)
L002D14F4:
    lw a0, 0x0(s5)
    xor v0, a0, v1
    sltiu v0, v0, 0x1
    xori v0, v0, 0x1
    bnel v0, zero, L002D1410
    lb v1, 0x0(a0)
    sltu v0, a0, v1
    xori v0, v0, 0x1
    beqz v0, L002D1568
    nop
    dsll32 v1, s0, 0
    andi v0, s1, 0xFF
    dsra32 v1, v1, 0
    andi v0, v0, 0x1
    subu v1, a0, v1
    beqz v0, L002D1560
    addu v1, s2, v1
    lui v0, 0x85
    sw v1, 0x10C(sp)
    addiu v0, v0, 0x2F00
    addiu a0, sp, 0x108
    sw v0, 0x108(sp)
    jal func_000D15C0
    sw s6, 0x110(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x108(sp)
L002D1560:
    b L002D1B80
    addiu v0, zero, 0x1
L002D1568:
    lb v1, 0x0(a0)
L002D156C:
    addiu v0, zero, 0x2A
    bnel v1, v0, L002D1598
    lw v1, 0x0(s5)
    lw a1, 0x0(s5)
    addiu a0, sp, 0x150
    lw a2, 0x0(s4)
    jal func_002D2180
    daddu a3, s7, zero
    lw v0, 0x150(sp)
    sw v0, 0x0(s5)
    lw v1, 0x0(s5)
L002D1598:
    lw v0, 0x0(s4)
    xor v0, v1, v0
    sltiu v0, v0, 0x1
    xori v0, v0, 0x1
    beql v0, zero, L002D15E4
    lw a0, 0x0(s5)
    jal func_0067DA98
    lb a0, 0x0(v1)
    beqz v0, L002D15E0
    nop
    addiu a0, sp, 0x14C
    daddu a1, s5, zero
    daddu a2, s4, zero
    addiu a3, s3, 0x20
    jal func_002D2240
    daddu t0, s7, zero
    lw v0, 0x14C(sp)
    sw v0, 0x0(s5)
L002D15E0:
    lw a0, 0x0(s5)
L002D15E4:
    lw v0, 0x0(s4)
    sltu v0, a0, v0
    xori v0, v0, 0x1
    beql v0, zero, L002D1644
    lb v1, 0x0(a0)
    dsll32 v1, s0, 0
    andi v0, s1, 0xFF
    dsra32 v1, v1, 0
    andi v0, v0, 0x1
    subu v1, a0, v1
    beqz v0, L002D163C
    addu v1, s2, v1
    lui v0, 0x85
    sw v1, 0xFC(sp)
    addiu v0, v0, 0x2F00
    addiu a0, sp, 0xF8
    sw v0, 0xF8(sp)
    jal func_000D15C0
    sw s6, 0x100(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xF8(sp)
L002D163C:
    b L002D1B80
    addiu v0, zero, 0x1
L002D1644:
    addiu v0, zero, 0x2E
    bnel v1, v0, L002D1714
    lw a1, 0x0(s4)
    lw v0, 0x0(s5)
    addiu v1, v0, 0x1
    sw v1, 0x0(s5)
    lw v0, 0x0(s4)
    xor v0, v1, v0
    sltiu v0, v0, 0x1
    xori v0, v0, 0x1
    beql v0, zero, L002D16A4
    lw v1, 0x0(s5)
    lb v1, 0x0(v1)
    addiu v0, zero, 0x2A
    bne v1, v0, L002D16A0
    nop
    lw a1, 0x0(s5)
    addiu a0, sp, 0x148
    lw a2, 0x0(s4)
    jal func_002D2180
    daddu a3, s7, zero
    lw v0, 0x148(sp)
    sw v0, 0x0(s5)
L002D16A0:
    lw v1, 0x0(s5)
L002D16A4:
    lw v0, 0x0(s4)
    xor v0, v1, v0
    sltiu v0, v0, 0x1
    xori v0, v0, 0x1
    beql v0, zero, L002D1710
    sd zero, 0x28(s3)
    jal func_0067DA98
    lb a0, 0x0(v1)
    beqz v0, L002D16F8
    nop
    daddu t0, s7, zero
    addiu a0, sp, 0x144
    daddu a1, s5, zero
    daddu a2, s4, zero
    jal func_002D2240
    addiu a3, s3, 0x28
    lw v1, 0x144(sp)
    daddiu v0, zero, 0x1
    sb v0, 0xA0(sp)
    b L002D1710
    sw v1, 0x0(s5)
L002D16F8:
    sd zero, 0x28(s3)
    b L002D1710
    nop
L002D1704:
    lw v0, 0x0(s5)
L002D1708:
    addiu v0, v0, 0x1
    sw v0, 0x0(s5)
L002D1710:
    lw a1, 0x0(s4)
L002D1714:
    lw v1, 0x0(s5)
    beql v1, a1, L002D174C
    sltu v0, v1, a1
    lb a0, 0x0(v1)
    addiu v0, zero, 0x6C
    beql a0, v0, L002D1708
    lw v0, 0x0(s5)
    addiu v0, zero, 0x4C
    beq a0, v0, L002D1704
    nop
    addiu v0, zero, 0x68
    beq a0, v0, L002D1704
    nop
    sltu v0, v1, a1
L002D174C:
    xori v0, v0, 0x1
    beqz v0, L002D17A4
    nop
    dsll32 a0, s0, 0
    andi v0, s1, 0xFF
    dsra32 a0, a0, 0
    andi v0, v0, 0x1
    subu v1, v1, a0
    beqz v0, L002D179C
    addu v1, s2, v1
    lui v0, 0x85
    sw v1, 0xEC(sp)
    addiu v0, v0, 0x2F00
    addiu a0, sp, 0xE8
    sw v0, 0xE8(sp)
    jal func_000D15C0
    sw s6, 0xF0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xE8(sp)
L002D179C:
    b L002D1B80
    addiu v0, zero, 0x1
L002D17A4:
    beql fp, zero, L002D17D4
    lb v0, 0x0(v1)
    lb a0, 0x0(v1)
    addiu v0, zero, 0x7C
    bne a0, v0, L002D17D0
    nop
    lw v1, 0x0(s5)
    addiu v0, zero, 0x1
    addiu v1, v1, 0x1
    b L002D1B80
    sw v1, 0x0(s5)
L002D17D0:
    lb v0, 0x0(v1)
L002D17D4:
    addiu a0, zero, 0x6E
    beql v0, a0, L002D1AA0
    addiu v0, zero, -0x3
    addiu a0, zero, 0x73
    beql v0, a0, L002D1A84
    lbu v0, 0xA0(sp)
    addiu a0, zero, 0x53
    beq v0, a0, L002D1A80
    nop
    addiu a0, zero, 0x63
    beql v0, a0, L002D1A78
    addiu v0, zero, 0x1
    addiu a0, zero, 0x43
    beq v0, a0, L002D1A74
    nop
    addiu a0, zero, 0x67
    beql v0, a0, L002D1A40
    lhu a0, 0x32(s3)
    addiu a0, zero, 0x47
    beql v0, a0, L002D1A34
    lhu v0, 0x32(s3)
    addiu a0, zero, 0x74
    beql v0, a0, L002D1A18
    addiu v1, zero, 0x20
    addiu a0, zero, 0x54
    beql v0, a0, L002D1998
    lw v0, 0x0(s5)
    addiu a0, zero, 0x69
    beql v0, a0, L002D1978
    lhu v1, 0x32(s3)
    addiu a0, zero, 0x64
    beq v0, a0, L002D1974
    nop
    addiu a0, zero, 0x75
    beq v0, a0, L002D1974
    nop
    addiu a0, zero, 0x66
    beql v0, a0, L002D1958
    lhu v1, 0x32(s3)
    addiu a0, zero, 0x65
    beql v0, a0, L002D1918
    lhu a0, 0x32(s3)
    addiu a0, zero, 0x45
    beql v0, a0, L002D190C
    lhu v0, 0x32(s3)
    addiu a0, zero, 0x6F
    beql v0, a0, L002D18EC
    lhu v1, 0x32(s3)
    addiu a0, zero, 0x78
    beql v0, a0, L002D18CC
    lhu v1, 0x32(s3)
    addiu a0, zero, 0x70
    beq v0, a0, L002D18C8
    nop
    addiu a0, zero, 0x58
    beql v0, a0, L002D18C0
    lhu v0, 0x32(s3)
    b L002D1AA8
    dsll32 a0, s0, 0
L002D18C0:
    ori v0, v0, 0x4000
    sh v0, 0x32(s3)
L002D18C8:
    lhu v1, 0x32(s3)
L002D18CC:
    ori v0, zero, 0xFFB5
    andi v0, v0, 0xFFFF
    and v0, v1, v0
    sh v0, 0x32(s3)
    lhu v0, 0x32(s3)
    ori v0, v0, 0x8
    b L002D1AE8
    sh v0, 0x32(s3)
L002D18EC:
    ori v0, zero, 0xFFB5
    andi v0, v0, 0xFFFF
    and v0, v1, v0
    sh v0, 0x32(s3)
    lhu v0, 0x32(s3)
    ori v0, v0, 0x40
    b L002D1AE8
    sh v0, 0x32(s3)
L002D190C:
    ori v0, v0, 0x4000
    sh v0, 0x32(s3)
    lhu a0, 0x32(s3)
L002D1918:
    ori v0, zero, 0xFEFB
    andi v1, v0, 0xFFFF
    ori v0, zero, 0xFFB5
    and v1, a0, v1
    andi v0, v0, 0xFFFF
    sh v1, 0x32(s3)
    lhu v1, 0x32(s3)
    ori v1, v1, 0x100
    sh v1, 0x32(s3)
    lhu v1, 0x32(s3)
    and v0, v1, v0
    sh v0, 0x32(s3)
    lhu v0, 0x32(s3)
    ori v0, v0, 0x2
    b L002D1AE8
    sh v0, 0x32(s3)
L002D1958:
    ori v0, zero, 0xFEFB
    andi v0, v0, 0xFFFF
    and v0, v1, v0
    sh v0, 0x32(s3)
    lhu v0, 0x32(s3)
    ori v0, v0, 0x4
    sh v0, 0x32(s3)
L002D1974:
    lhu v1, 0x32(s3)
L002D1978:
    ori v0, zero, 0xFFB5
    andi v0, v0, 0xFFFF
    and v0, v1, v0
    sh v0, 0x32(s3)
    lhu v0, 0x32(s3)
    ori v0, v0, 0x2
    b L002D1AE8
    sh v0, 0x32(s3)
L002D1998:
    addiu a0, v0, 0x1
    sw a0, 0x0(s5)
    lw v0, 0x0(s4)
    sltu v0, a0, v0
    xori v0, v0, 0x1
    beql v0, zero, L002D19FC
    lb v0, 0x0(a0)
    dsll32 v1, s0, 0
    andi v0, s1, 0xFF
    dsra32 v1, v1, 0
    andi v0, v0, 0x1
    subu v1, a0, v1
    beqz v0, L002D1A00
    addu v1, s2, v1
    lui v0, 0x85
    sw v1, 0xDC(sp)
    addiu v0, v0, 0x2F00
    addiu a0, sp, 0xD8
    sw v0, 0xD8(sp)
    jal func_000D15C0
    sw s6, 0xE0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    b L002D1A00
    sw v0, 0xD8(sp)
L002D19FC:
    sb v0, 0x30(s3)
L002D1A00:
    lw v1, 0x48(s3)
    addiu v0, zero, -0x2
    ori v1, v1, 0x8
    sw v1, 0x48(s3)
    b L002D1AE8
    sw v0, 0x0(s3)
L002D1A18:
    addiu v0, zero, -0x2
    sb v1, 0x30(s3)
    lw v1, 0x48(s3)
    ori v1, v1, 0x8
    sw v1, 0x48(s3)
    b L002D1AE8
    sw v0, 0x0(s3)
L002D1A34:
    ori v0, v0, 0x4000
    b L002D1AE8
    sh v0, 0x32(s3)
L002D1A40:
    ori v0, zero, 0xFFB5
    andi v1, v0, 0xFFFF
    ori v0, zero, 0xFEFB
    and v1, a0, v1
    andi v0, v0, 0xFFFF
    sh v1, 0x32(s3)
    lhu v1, 0x32(s3)
    ori v1, v1, 0x2
    sh v1, 0x32(s3)
    lhu v1, 0x32(s3)
    and v0, v1, v0
    b L002D1AE8
    sh v0, 0x32(s3)
L002D1A74:
    addiu v0, zero, 0x1
L002D1A78:
    b L002D1AE8
    sd v0, 0x40(s3)
L002D1A80:
    lbu v0, 0xA0(sp)
L002D1A84:
    beql v0, zero, L002D1A98
    addiu v0, zero, 0x6
    ld v0, 0x28(s3)
    sd v0, 0x40(s3)
    addiu v0, zero, 0x6
L002D1A98:
    b L002D1AE8
    sd v0, 0x28(s3)
L002D1AA0:
    b L002D1AE8
    sw v0, 0x0(s3)
L002D1AA8:
    andi v0, s1, 0xFF
    dsra32 a0, a0, 0
    andi v0, v0, 0x1
    subu v1, v1, a0
    beqz v0, L002D1AE8
    addu v1, s2, v1
    lui v0, 0x85
    sw v1, 0xCC(sp)
    addiu v0, v0, 0x2F00
    addiu a0, sp, 0xC8
    sw v0, 0xC8(sp)
    jal func_000D15C0
    sw s6, 0xD0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xC8(sp)
L002D1AE8:
    lw v0, 0x0(s5)
    addiu v0, v0, 0x1
    beqz fp, L002D1B7C
    sw v0, 0x0(s5)
    lw v0, 0x0(s4)
    lw a0, 0x0(s5)
    xor v0, a0, v0
    sltiu v0, v0, 0x1
    xori v0, v0, 0x1
    beql v0, zero, L002D1B3C
    dsll32 v1, s0, 0
    lb v1, 0x0(a0)
    addiu v0, zero, 0x7C
    bne v1, v0, L002D1B38
    nop
    lw v1, 0x0(s5)
    addiu v0, zero, 0x1
    addiu v1, v1, 0x1
    b L002D1B80
    sw v1, 0x0(s5)
L002D1B38:
    dsll32 v1, s0, 0
L002D1B3C:
    andi v0, s1, 0xFF
    dsra32 v1, v1, 0
    andi v0, v0, 0x1
    subu v1, a0, v1
    beqz v0, L002D1B7C
    addu v1, s2, v1
    lui v0, 0x85
    sw v1, 0xBC(sp)
    addiu v0, v0, 0x2F00
    addiu a0, sp, 0xB8
    sw v0, 0xB8(sp)
    jal func_000D15C0
    sw s6, 0xC0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xB8(sp)
L002D1B7C:
    addiu v0, zero, 0x1
L002D1B80:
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
    addiu sp, sp, 0x160
}
#pragma schedule on

