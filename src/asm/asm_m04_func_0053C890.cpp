/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00552630(void);
extern "C" void func_00552AF0(void);
#pragma schedule off
extern "C" asm void hkBaseObject_Construct10(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    beqz s1, L0053C9B0
    daddu s0, a1, zero
    lui v0, 0x86
    addiu v0, v0, -0x2940
    sw v0, 0x0(s1)
    lw a2, 0x14(s1)
    beqz a2, L0053C910
    nop
    beqz a2, L0053C910
    lui at, 0x87
    lw a0, 0x2F58(at)
    lw v1, 0x30(a0)
    lw v0, 0x20(a0)
    slt v0, v1, v0
    bnez v0, L0053C8F8
    addiu a1, zero, 0x1
    jal func_00552630
    nop
    b L0053C910
    nop
    nop
L0053C8F8:
    addiu v0, v1, 0x1
    sw v0, 0x30(a0)
    lw v0, 0x2C(a0)
    sw v0, 0x0(a2)
    sw a2, 0x2C(a0)
    nop
L0053C910:
    addiu v0, s1, 0x8
    beqz v0, L0053C958
    nop
    lw v1, 0x10(s1)
    lui v0, 0x8000
    and v0, v1, v0
    bnez v0, L0053C958
    nop
    lw v0, 0x10(s1)
    lui at, 0x87
    lw a0, 0x2F58(at)
    addiu a3, zero, 0x16
    lw a1, 0x8(s1)
    dsll32 v0, v0, 2
    dsrl32 v0, v0, 2
    jal func_00552AF0
    sll a2, v0, 2
    nop
L0053C958:
    beqz s1, L0053C988
    lui v0, 0x86
    addiu v0, v0, -0x2920
    beqz s1, L0053C988
    sw v0, 0x0(s1)
    lui v0, 0x86
    addiu v0, v0, -0x24B0
    beqz s1, L0053C988
    sw v0, 0x0(s1)
    lui v0, 0x85
    addiu v0, v0, -0x5170
    sw v0, 0x0(s1)
L0053C988:
    dsll32 v0, s0, 16
    dsra32 v0, v0, 16
    blez v0, L0053C9B0
    lui at, 0x87
    lhu a2, 0x4(s1)
    lw a0, 0x2F58(at)
    daddu a1, s1, zero
    jal func_00552AF0
    addiu a3, zero, 0x34
    nop
L0053C9B0:
    daddu v0, s1, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on
/* hkBaseObject_Construct10 was func_0053C890 (address 0x0053C890); evidence: analysis/naming/names.csv */
