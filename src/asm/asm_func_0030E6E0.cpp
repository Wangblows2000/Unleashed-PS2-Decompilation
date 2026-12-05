/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_00100740(void);
extern "C" void func_00116D90(void);
extern "C" void func_001191F0(void);
extern "C" void func_00119AD0(void);
extern "C" void func_0030A6E0(void);
extern "C" void func_0030A740(void);
#pragma schedule off
extern "C" asm void func_0030E6E0(void) {
    addiu sp, sp, -0x90
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    daddu s1, a1, zero
    sq s0, 0x0(sp)
    jal func_00119AD0
    daddu a0, s1, zero
    daddu s0, v0, zero
    addiu v1, sp, 0x40
    daddu a0, zero, zero
L0030E710:
    sll v0, a0, 2
    addu v0, v1, v0
    addiu a0, a0, 0x1
    sw zero, 0x0(v0)
    sltiu v0, a0, 0x3
    bnez v0, L0030E710
    nop
    addiu v0, zero, -0x1
    addiu a0, sp, 0x40
    sw v0, 0x8C(sp)
    daddu a1, s1, zero
    jal func_0030A740
    addiu a2, zero, 0x2
    bnel v0, zero, L0030E768
    lw v0, 0x8C(sp)
    addiu a0, sp, 0x8C
    daddu a1, s1, zero
    jal func_0030A6E0
    addiu a2, zero, 0x2
    beql v0, zero, L0030EDE8
    addiu a0, sp, 0x40
    lw v0, 0x8C(sp)
L0030E768:
    beql v0, zero, L0030E78C
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2EC0
    bnel v0, zero, L0030E7CC
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030E78C:
    bnez v0, L0030E7A4
    sw zero, 0x88(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x88
L0030E7A4:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x88(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x0(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030E7CC:
    addiu v0, zero, 0x1
    beql v1, v0, L0030E7F4
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2EC8
    bnel v0, zero, L0030E834
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030E7F4:
    bnez v0, L0030E80C
    sw zero, 0x84(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x84
L0030E80C:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x84(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x10(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030E834:
    addiu v0, zero, 0x2
    beql v1, v0, L0030E85C
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2ED0
    bnel v0, zero, L0030E89C
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030E85C:
    bnez v0, L0030E874
    sw zero, 0x80(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x80
L0030E874:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x80(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x20(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030E89C:
    addiu v0, zero, 0x3
    beql v1, v0, L0030E8C4
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2ED8
    bnel v0, zero, L0030E904
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030E8C4:
    bnez v0, L0030E8DC
    sw zero, 0x7C(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x7C
L0030E8DC:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x7C(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x30(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030E904:
    addiu v0, zero, 0x4
    beql v1, v0, L0030E92C
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2EE0
    bnel v0, zero, L0030E96C
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030E92C:
    bnez v0, L0030E944
    sw zero, 0x78(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x78
L0030E944:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x78(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x4(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030E96C:
    addiu v0, zero, 0x5
    beql v1, v0, L0030E994
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2EE8
    bnel v0, zero, L0030E9D4
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030E994:
    bnez v0, L0030E9AC
    sw zero, 0x74(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x74
L0030E9AC:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x74(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x14(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030E9D4:
    addiu v0, zero, 0x6
    beql v1, v0, L0030E9FC
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2EF0
    bnel v0, zero, L0030EA3C
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030E9FC:
    bnez v0, L0030EA14
    sw zero, 0x70(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x70
L0030EA14:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x70(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x24(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030EA3C:
    addiu v0, zero, 0x7
    beql v1, v0, L0030EA64
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2EF8
    bnel v0, zero, L0030EAA4
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030EA64:
    bnez v0, L0030EA7C
    sw zero, 0x6C(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x6C
L0030EA7C:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x6C(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x34(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030EAA4:
    addiu v0, zero, 0x8
    beql v1, v0, L0030EACC
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2F00
    bnel v0, zero, L0030EB0C
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030EACC:
    bnez v0, L0030EAE4
    sw zero, 0x68(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x68
L0030EAE4:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x68(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x8(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030EB0C:
    addiu v0, zero, 0x9
    beql v1, v0, L0030EB34
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2F08
    bnel v0, zero, L0030EB74
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030EB34:
    bnez v0, L0030EB4C
    sw zero, 0x64(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x64
L0030EB4C:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x64(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x18(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030EB74:
    addiu v0, zero, 0xA
    beql v1, v0, L0030EB9C
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2F10
    bnel v0, zero, L0030EBDC
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030EB9C:
    bnez v0, L0030EBB4
    sw zero, 0x60(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x60
L0030EBB4:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x60(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x28(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030EBDC:
    addiu v0, zero, 0xB
    beql v1, v0, L0030EC04
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2F18
    bnel v0, zero, L0030EC44
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030EC04:
    bnez v0, L0030EC1C
    sw zero, 0x5C(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x5C
L0030EC1C:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x5C(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x38(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030EC44:
    addiu v0, zero, 0xC
    beql v1, v0, L0030EC6C
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2F20
    bnel v0, zero, L0030ECAC
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030EC6C:
    bnez v0, L0030EC84
    sw zero, 0x58(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x58
L0030EC84:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x58(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0xC(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030ECAC:
    addiu v0, zero, 0xD
    beql v1, v0, L0030ECD4
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2F28
    bnel v0, zero, L0030ED14
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030ECD4:
    bnez v0, L0030ECEC
    sw zero, 0x54(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x54
L0030ECEC:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x54(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x1C(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030ED14:
    addiu v0, zero, 0xE
    beql v1, v0, L0030ED3C
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2F30
    bnel v0, zero, L0030ED7C
    lw v1, 0x8C(sp)
    slti v0, s0, 0x3
L0030ED3C:
    bnez v0, L0030ED54
    sw zero, 0x50(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x50
L0030ED54:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x50(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x2C(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030ED7C:
    addiu v0, zero, 0xF
    beql v1, v0, L0030EDA4
    slti v0, s0, 0x3
    lui a1, 0x7D
    addiu a0, sp, 0x40
    jal func_00100740
    addiu a1, a1, 0x2F38
    bnez v0, L0030EDE4
    nop
    slti v0, s0, 0x3
L0030EDA4:
    bnez v0, L0030EDBC
    sw zero, 0x4C(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001191F0
    addiu a2, sp, 0x4C
L0030EDBC:
    lw v0, 0x0(s2)
    lwc1 $f12, 0x4C(sp)
    daddu a0, s1, zero
    jal func_00116D90
    swc1 $f12, 0x3C(v0)
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0030EDF4
    addiu v0, zero, 0x1
L0030EDE4:
    addiu a0, sp, 0x40
L0030EDE8:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, -0x1
L0030EDF4:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

