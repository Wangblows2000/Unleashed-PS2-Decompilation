/* ASM FALLBACK: C matches except MW short-loop nop padding and beql delay-slot fill at two loop guards */
#include "common.h"
extern "C" void func_005374F0(void);
extern "C" void func_005379A0(void);
extern "C" void func_006584E0(void);
extern "C" void func_00658510(void);
extern "C" void func_00672898(void);
#pragma schedule off
extern "C" asm void func_00537650(void) {
    addiu sp, sp, -0x70
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, zero, zero
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, 0x1C(a0)
    beqz v0, L005376A8
    daddu s3, a1, zero
    beqz v0, L005376A8
    nop
L0053768C:
    lw v0, 0x1C(v0)
    nop
    nop
    nop
    nop
    bnez v0, L0053768C
    nop
L005376A8:
    andi s1, s3, 0x10
    beql s1, zero, L005376C8
    lhu v0, 0x4(s4)
    lhu v0, 0x6(s4)
    sll v0, v0, 6
    addu v0, s4, v0
    b L005376D4
    addiu s0, v0, 0x20
L005376C8:
    sll v0, v0, 6
    addu v0, s4, v0
    addiu s0, v0, 0x20
L005376D4:
    beql s1, zero, L005376F4
    andi v0, s3, 0x1
    lw v0, 0x2C(s0)
    bnez v0, L005376F0
    nop
    b L00537934
    addiu v0, zero, -0xA
L005376F0:
    andi v0, s3, 0x1
L005376F4:
    bnel v0, zero, L00537848
    lw v1, 0x20(s0)
    andi v0, s3, 0x8
    beql v0, zero, L00537748
    lw v0, 0x0(s0)
    lw v0, 0x0(s0)
    dsll32 v0, v0, 4
    dsrl32 v0, v0, 4
    bnez s1, L00537784
    addiu s2, v0, 0x20
    lw v1, 0x4(s0)
    addiu v0, zero, 0x7000
    sq zero, 0x0(v1)
    sh v0, 0x2(v1)
    lw v0, 0x4(s0)
    addiu v0, v0, 0x10
    sw v0, 0x4(s0)
    lw v0, 0x1C(s0)
    addiu v0, v0, 0x1
    b L00537784
    sw v0, 0x1C(s0)
L00537748:
    dsll32 s2, v0, 4
    bnez s1, L00537784
    dsrl32 s2, s2, 4
    lw a0, 0x4(s0)
    addiu v1, zero, 0x6000
    lui v0, 0x1100
    sq zero, 0x0(a0)
    sh v1, 0x2(a0)
    sw v0, 0x8(a0)
    lw v0, 0x4(s0)
    addiu v0, v0, 0x10
    sw v0, 0x4(s0)
    lw v0, 0x1C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x1C(s0)
L00537784:
    andi v0, s3, 0x4
    bnel v0, zero, L005377A0
    sw s2, -0x4008(gp)
    daddu a0, zero, zero
    jal func_00672898
    daddu a1, zero, zero
    sw s2, -0x4008(gp)
L005377A0:
    lui v0, 0x1001
    sw zero, -0x6FE0(v0)
    addiu a0, zero, 0x2
    sw s2, -0x6FD0(v0)
    andi v1, s3, 0x20
    beqz v1, L005377CC
    sw a0, -0x1FF0(v0)
    jal func_00658510
    daddu a0, zero, zero
    b L005377E4
    lw v0, -0x4020(gp)
L005377CC:
    andi v0, s3, 0x2
    bnez v0, L005377E0
    nop
    jal func_006584E0
    daddu a0, zero, zero
L005377E0:
    lw v0, -0x4020(gp)
L005377E4:
    beql v0, zero, L005377FC
    andi v0, s3, 0x200
    jalr ra, v0
    daddu a0, s2, zero
    daddu s5, v0, zero
    andi v0, s3, 0x200
L005377FC:
    beql v0, zero, L00537810
    andi v0, s3, 0x80
    addiu v0, zero, 0x1
    sw v0, -0x400C(gp)
    andi v0, s3, 0x80
L00537810:
    bnel v0, zero, L00537834
    sw s4, -0x3FFC(gp)
    sync
    bnez s5, L00537830
    nop
    addiu v1, zero, 0x145
    lui v0, 0x1001
    sw v1, -0x7000(v0)
L00537830:
    sw s4, -0x3FFC(gp)
L00537834:
    sw zero, 0x2C(s0)
    lhu v0, 0x6(s4)
    xori v0, v0, 0x1
    sh v0, 0x6(s4)
    lw v1, 0x20(s0)
L00537848:
    lw v0, 0xC(s4)
    sltu at, v0, v1
    beql at, zero, L00537860
    lw v1, 0x1C(s0)
    sw v1, 0xC(s4)
    lw v1, 0x1C(s0)
L00537860:
    lw v0, 0x8(s4)
    sltu at, v0, v1
    beqz at, L00537874
    nop
    sw v1, 0x8(s4)
L00537874:
    bnez s1, L00537930
    nop
    lw v1, 0x0(s4)
    addiu v0, zero, 0x2
    andi v1, v1, 0x3
    bnel v1, v0, L00537900
    lw s0, 0x1C(s4)
    lhu v0, 0x4(s4)
    xori v0, v0, 0x1
    sh v0, 0x4(s4)
    sw zero, 0x1C(s0)
    sw zero, 0x20(s0)
    lw v0, 0x8(s0)
    sw v0, 0xC(s0)
    lw v0, 0x0(s0)
    sw v0, 0x4(s0)
    lhu v0, 0x4(s4)
    sll v0, v0, 6
    addu v0, s4, v0
    addiu s0, v0, 0x20
    lw v0, 0x20(v0)
    daddu a0, s0, zero
    jal func_005379A0
    addiu a1, v0, 0x20
    lw v1, 0x4(s0)
    addiu v0, zero, 0x7000
    sq zero, 0x0(v1)
    sh v0, 0x2(v1)
    lw v0, 0x4(s0)
    addiu v0, v0, 0x10
    sw v0, 0x4(s0)
    lw v0, 0x1C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x1C(s0)
    lw s0, 0x1C(s4)
L00537900:
    beqz s0, L00537930
    nop
    beqz s0, L00537930
    nop
L00537910:
    jal func_005374F0
    daddu a0, s0, zero
    lw s0, 0x1C(s0)
    nop
    nop
    bnez s0, L00537910
    nop
    nop
L00537930:
    daddu v0, zero, zero
L00537934:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

