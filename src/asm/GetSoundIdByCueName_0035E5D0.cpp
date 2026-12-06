/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00100740(void);
#pragma schedule off
extern "C" asm void GetSoundIdByCueName(void) {
    addiu sp, sp, -0x30
    sd ra, 0x10(sp)
    addiu a0, sp, 0x20
    jal func_000DCC90
    sq s0, 0x0(sp)
    lui a1, 0x7F
    addiu a0, sp, 0x20
    addiu a1, a1, -0x60F8
    jal func_00100740
    daddu s0, zero, zero
    bnel v0, zero, L0035E608
    lui a1, 0x7F
    b L0035EB34
    addiu a0, sp, 0x20
L0035E608:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x60F0
    bnel v0, zero, L0035E624
    lui a1, 0x7F
    b L0035EB30
    addiu s0, zero, 0x4A9
L0035E624:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x60C0
    bnel v0, zero, L0035E644
    lui a1, 0x7F
    lui v0, 0x1
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E644:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x6090
    bnel v0, zero, L0035E664
    lui a1, 0x7F
    lui v0, 0x2
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E664:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x6060
    bnel v0, zero, L0035E684
    lui a1, 0x7F
    lui v0, 0x3
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E684:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x6030
    bnel v0, zero, L0035E6A4
    lui a1, 0x7F
    lui v0, 0x4
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E6A4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x6000
    bnel v0, zero, L0035E6C4
    lui a1, 0x7F
    lui v0, 0x5
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E6C4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5FD0
    bnel v0, zero, L0035E6E4
    lui a1, 0x7F
    lui v0, 0x6
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E6E4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5FA0
    bnel v0, zero, L0035E704
    lui a1, 0x7F
    lui v0, 0x7
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E704:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5F70
    bnel v0, zero, L0035E724
    lui a1, 0x7F
    lui v0, 0x8
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E724:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5F40
    bnel v0, zero, L0035E744
    lui a1, 0x7F
    lui v0, 0x9
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E744:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5F10
    bnel v0, zero, L0035E764
    lui a1, 0x7F
    lui v0, 0xA
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E764:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5EE0
    bnel v0, zero, L0035E784
    lui a1, 0x7F
    lui v0, 0xB
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E784:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5EB0
    bnel v0, zero, L0035E7A4
    lui a1, 0x7F
    lui v0, 0xC
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E7A4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5E80
    bnel v0, zero, L0035E7C4
    lui a1, 0x7F
    lui v0, 0xD
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E7C4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5E50
    bnel v0, zero, L0035E7E4
    lui a1, 0x7F
    lui v0, 0xE
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E7E4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5E20
    bnel v0, zero, L0035E804
    lui a1, 0x7F
    lui v0, 0xF
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E804:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5DF0
    bnel v0, zero, L0035E824
    lui a1, 0x7F
    lui v0, 0x10
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E824:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5DC0
    bnel v0, zero, L0035E840
    lui a1, 0x7F
    b L0035EB30
    nop
L0035E840:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5DB0
    bnel v0, zero, L0035E860
    lui a1, 0x7F
    lui v0, 0x11
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E860:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5D80
    bnel v0, zero, L0035E880
    lui a1, 0x7F
    lui v0, 0x12
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E880:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5DC0
    bnel v0, zero, L0035E89C
    lui a1, 0x7F
    b L0035EB30
    nop
L0035E89C:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5D50
    bnel v0, zero, L0035E8BC
    lui a1, 0x7F
    lui v0, 0x13
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E8BC:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5DC0
    bnel v0, zero, L0035E8D8
    lui a1, 0x7F
    b L0035EB30
    nop
L0035E8D8:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5D20
    bnel v0, zero, L0035E8F8
    lui a1, 0x7F
    lui v0, 0x14
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E8F8:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5CF0
    bnel v0, zero, L0035E918
    lui a1, 0x7F
    lui v0, 0x15
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E918:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5CC0
    bnel v0, zero, L0035E938
    lui a1, 0x7F
    lui v0, 0x16
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E938:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5C90
    bnel v0, zero, L0035E958
    lui a1, 0x7F
    lui v0, 0x17
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E958:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5C60
    bnel v0, zero, L0035E978
    lui a1, 0x7F
    lui v0, 0x1F
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E978:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5C30
    bnel v0, zero, L0035E998
    lui a1, 0x7F
    lui v0, 0x4
    b L0035EB30
    ori s0, v0, 0x2A9
L0035E998:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5DC0
    bnel v0, zero, L0035E9B4
    lui a1, 0x7F
    b L0035EB30
    nop
L0035E9B4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5C00
    bnel v0, zero, L0035E9D4
    lui a1, 0x7F
    lui v0, 0x20
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E9D4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5BD0
    bnel v0, zero, L0035E9F4
    lui a1, 0x7F
    lui v0, 0x21
    b L0035EB30
    ori s0, v0, 0x4A9
L0035E9F4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5BA0
    bnel v0, zero, L0035EA14
    lui a1, 0x7F
    lui v0, 0x3
    b L0035EB30
    ori s0, v0, 0x2A9
L0035EA14:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5B80
    bnel v0, zero, L0035EA34
    lui a1, 0x7F
    lui v0, 0x8
    b L0035EB30
    ori s0, v0, 0x4A9
L0035EA34:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5B60
    bnel v0, zero, L0035EA54
    lui a1, 0x7F
    lui v0, 0x16
    b L0035EB30
    ori s0, v0, 0x4A9
L0035EA54:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5B40
    bnel v0, zero, L0035EA74
    lui a1, 0x7F
    lui v0, 0x17
    b L0035EB30
    ori s0, v0, 0x4A9
L0035EA74:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5B20
    bnel v0, zero, L0035EA94
    lui a1, 0x7F
    lui v0, 0x2
    b L0035EB30
    ori s0, v0, 0x2A9
L0035EA94:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5B08
    bnel v0, zero, L0035EAB4
    lui a1, 0x7F
    lui v0, 0x8
    b L0035EB30
    ori s0, v0, 0x4A9
L0035EAB4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5AF0
    bnel v0, zero, L0035EAD4
    lui a1, 0x7F
    lui v0, 0x17
    b L0035EB30
    ori s0, v0, 0x4A9
L0035EAD4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5AD0
    bnel v0, zero, L0035EAF4
    lui a1, 0x7F
    lui v0, 0x16
    b L0035EB30
    ori s0, v0, 0x4A9
L0035EAF4:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5AB0
    bnel v0, zero, L0035EB14
    lui a1, 0x7F
    lui v0, 0x8
    b L0035EB30
    ori s0, v0, 0x4A9
L0035EB14:
    addiu a0, sp, 0x20
    jal func_00100740
    addiu a1, a1, -0x5A90
    bnez v0, L0035EB30
    nop
    lui v0, 0x3
    ori s0, v0, 0x2A9
L0035EB30:
    addiu a0, sp, 0x20
L0035EB34:
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu v0, s0, zero
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on
/* GetSoundIdByCueName was func_0035E5D0 (address 0x0035E5D0); evidence: analysis/naming/names.csv */
