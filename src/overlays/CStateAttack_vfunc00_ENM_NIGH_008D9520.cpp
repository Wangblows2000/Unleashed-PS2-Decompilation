/* ASM FALLBACK: best C differs only in flag register (v1 vs v0) and compare-constant reuse */
#include "common.h"
extern "C" void func_002F37D0(void);
extern "C" void func_00680488(void);
extern "C" void func_008D1D70(void);
extern "C" void func_008D2EE0(void);
extern "C" void func_008D4FB0(void);
#pragma schedule off
extern "C" asm void CStateAttack_vfunc00_ENM_NIGH(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    sb zero, 0xA14(a1)
    sb zero, 0xA15(a1)
    lw v0, 0xA5C(a1)
    sltu v0, zero, v0
    beqz v0, L008D9558
    daddu s0, a1, zero
    sw zero, 0xA5C(s0)
    b L008D95A8
    daddu v1, zero, zero
L008D9558:
    jal func_008D4FB0
    daddu a0, s0, zero
    addiu v1, zero, 0x4
    bnel v0, v1, L008D9574
    daddu a0, s0, zero
    b L008D95A8
    daddu v1, zero, zero
L008D9574:
    jal func_008D4FB0
    nop
    addiu v1, zero, 0x5
    bne v0, v1, L008D9590
    nop
    b L008D95A8
    addiu v1, zero, 0x1
L008D9590:
    jal func_00680488
    nop
    andi v0, v0, 0x80
    beql v0, zero, L008D95A8
    addiu v1, zero, 0x1
    daddu v1, zero, zero
L008D95A8:
    addiu v0, zero, 0x1
    beql v1, v0, L008D95CC
    daddu a0, s0, zero
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    jal func_008D1D70
    daddu a2, zero, zero
    b L008D95DC
    daddu v0, zero, zero
L008D95CC:
    addiu a1, zero, 0x2
    jal func_008D1D70
    daddu a2, zero, zero
    addiu v0, zero, 0x1
L008D95DC:
    sw zero, 0xCC0(s0)
    sll v0, v0, 2
    sw zero, 0xCC4(s0)
    daddu a0, s0, zero
    sw zero, 0xCC8(s0)
    addiu a1, zero, 0x1
    lw v1, 0xA78(s0)
    addu v0, v0, v1
    lw v0, 0x18(v0)
    jal func_008D2EE0
    sw v0, 0xA74(s0)
    sb zero, 0xA19(s0)
    addiu a0, s0, 0xA8C
    jal func_002F37D0
    sb zero, 0xA1E(s0)
    sw zero, 0x8(s1)
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
