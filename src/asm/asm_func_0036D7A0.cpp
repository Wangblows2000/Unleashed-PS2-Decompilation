/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00100740(void);
#pragma schedule off
extern "C" asm void func_0036D7A0(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a1, zero
    sq s0, 0x0(sp)
    lui a1, 0x7F
    daddu s0, a2, zero
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4FC8
    bnel v0, zero, L0036D7D8
    lui a1, 0x7F
    b L0036DB14
    sw zero, 0x0(s0)
L0036D7D8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x43A8
    bnel v0, zero, L0036D7F8
    lui a1, 0x7F
    addiu v1, zero, 0x1
    b L0036DB14
    sw v1, 0x0(s0)
L0036D7F8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4398
    bnel v0, zero, L0036D818
    lui a1, 0x7F
    addiu v1, zero, 0x2
    b L0036DB14
    sw v1, 0x0(s0)
L0036D818:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4388
    bnel v0, zero, L0036D838
    lui a1, 0x7F
    addiu v1, zero, 0x3
    b L0036DB14
    sw v1, 0x0(s0)
L0036D838:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4378
    bnel v0, zero, L0036D858
    lui a1, 0x7F
    addiu v1, zero, 0x4
    b L0036DB14
    sw v1, 0x0(s0)
L0036D858:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4368
    bnel v0, zero, L0036D878
    lui a1, 0x7F
    addiu v1, zero, 0x5
    b L0036DB14
    sw v1, 0x0(s0)
L0036D878:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4358
    bnel v0, zero, L0036D898
    lui a1, 0x7F
    addiu v1, zero, 0x6
    b L0036DB14
    sw v1, 0x0(s0)
L0036D898:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4348
    bnel v0, zero, L0036D8B8
    lui a1, 0x7F
    addiu v1, zero, 0x7
    b L0036DB14
    sw v1, 0x0(s0)
L0036D8B8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4338
    bnel v0, zero, L0036D8D8
    lui a1, 0x7F
    addiu v1, zero, 0x8
    b L0036DB14
    sw v1, 0x0(s0)
L0036D8D8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4328
    bnel v0, zero, L0036D8F8
    lui a1, 0x7F
    addiu v1, zero, 0x9
    b L0036DB14
    sw v1, 0x0(s0)
L0036D8F8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4318
    bnel v0, zero, L0036D918
    lui a1, 0x7F
    addiu v1, zero, 0xA
    b L0036DB14
    sw v1, 0x0(s0)
L0036D918:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4308
    bnel v0, zero, L0036D938
    lui a1, 0x7F
    addiu v1, zero, 0xB
    b L0036DB14
    sw v1, 0x0(s0)
L0036D938:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x42F8
    bnel v0, zero, L0036D958
    lui a1, 0x7F
    addiu v1, zero, 0xC
    b L0036DB14
    sw v1, 0x0(s0)
L0036D958:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x42E8
    bnel v0, zero, L0036D978
    lui a1, 0x7F
    addiu v1, zero, 0xD
    b L0036DB14
    sw v1, 0x0(s0)
L0036D978:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x42E0
    bnel v0, zero, L0036D998
    lui a1, 0x7F
    addiu v1, zero, 0xE
    b L0036DB14
    sw v1, 0x0(s0)
L0036D998:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x42D0
    bnel v0, zero, L0036D9B8
    lui a1, 0x7F
    addiu v1, zero, 0xF
    b L0036DB14
    sw v1, 0x0(s0)
L0036D9B8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x42C8
    bnel v0, zero, L0036D9D8
    lui a1, 0x7F
    addiu v1, zero, 0x10
    b L0036DB14
    sw v1, 0x0(s0)
L0036D9D8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4830
    bnel v0, zero, L0036D9F8
    lui a1, 0x7F
    addiu v1, zero, 0x11
    b L0036DB14
    sw v1, 0x0(s0)
L0036D9F8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4828
    bnel v0, zero, L0036DA18
    lui a1, 0x7F
    addiu v1, zero, 0x12
    b L0036DB14
    sw v1, 0x0(s0)
L0036DA18:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4820
    bnel v0, zero, L0036DA38
    lui a1, 0x7F
    addiu v1, zero, 0x13
    b L0036DB14
    sw v1, 0x0(s0)
L0036DA38:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4818
    bnel v0, zero, L0036DA58
    lui a1, 0x7F
    addiu v1, zero, 0x14
    b L0036DB14
    sw v1, 0x0(s0)
L0036DA58:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4810
    bnel v0, zero, L0036DA78
    lui a1, 0x7F
    addiu v1, zero, 0x15
    b L0036DB14
    sw v1, 0x0(s0)
L0036DA78:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4808
    bnel v0, zero, L0036DA98
    lui a1, 0x7F
    addiu v1, zero, 0x16
    b L0036DB14
    sw v1, 0x0(s0)
L0036DA98:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x4800
    bnel v0, zero, L0036DAB8
    lui a1, 0x7F
    addiu v1, zero, 0x17
    b L0036DB14
    sw v1, 0x0(s0)
L0036DAB8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x47F0
    bnel v0, zero, L0036DAD8
    lui a1, 0x7F
    addiu v1, zero, 0x18
    b L0036DB14
    sw v1, 0x0(s0)
L0036DAD8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x42B8
    bnel v0, zero, L0036DAF8
    lui a1, 0x7F
    addiu v1, zero, 0x19
    b L0036DB14
    sw v1, 0x0(s0)
L0036DAF8:
    daddu a0, s1, zero
    jal func_00100740
    addiu a1, a1, -0x42A8
    bnel v0, zero, L0036DB14
    sw zero, 0x0(s0)
    addiu v1, zero, 0x1A
    sw v1, 0x0(s0)
L0036DB14:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

