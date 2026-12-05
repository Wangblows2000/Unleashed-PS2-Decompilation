/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0011AB80(void);
extern "C" void func_001576B0(void);
extern "C" void func_00157790(void);
extern "C" void func_00682150(void);
extern "C" void func_00682FF8(void);
extern "C" void func_00683350(void);
extern "C" void func_00689188(void);
#pragma schedule off
extern "C" asm void func_0011D340(void) {
    addiu sp, sp, -0x80
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw a1, 0x34(a0)
    jal func_00157790
    daddu s1, a0, zero
    lw a2, 0x0(v0)
    lui a1, 0x100
    ori v1, a1, 0x8
    beql a2, v1, L0011D644
    lw v1, 0x4(v0)
    lui v1, 0x500
    ori a0, v1, 0x4
    beql a2, a0, L0011D5CC
    lui v1, 0x500
    ori v1, v1, 0x2
    beq a2, v1, L0011D5C8
    nop
    lui v1, 0x800
    ori v1, v1, 0x10
    beql a2, v1, L0011D3AC
    lw v0, 0x4(v0)
    b L0011D6B8
    daddu a0, s1, zero
L0011D3AC:
    ori v1, a1, 0x1
    lui a1, 0x7B
    sw v1, 0x70(sp)
    addiu a1, a1, -0x5210
    sw zero, 0x74(sp)
    addiu s2, v0, 0x1C
    jal func_00682150
    daddu a0, s2, zero
    beql v0, zero, L0011D44C
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_00682FF8
    addiu a1, sp, 0x7C
    jal func_00689188
    daddu a0, v0, zero
    lw v0, 0x7C(sp)
    bne s2, v0, L0011D3FC
    mov.s $f20, $f0
    b L0011D4BC
    daddu v1, zero, zero
L0011D3FC:
    lw v1, 0x70(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011D438
    lui v0, 0x500
    lw a0, 0x74(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011D434
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011D434:
    lui v0, 0x500
L0011D438:
    daddiu v1, zero, 0x1
    ori v0, v0, 0x4
    swc1 $f20, 0x74(sp)
    b L0011D4BC
    sw v0, 0x70(sp)
L0011D44C:
    addiu a1, sp, 0x7C
    jal func_00683350
    addiu a2, zero, 0xA
    dsll32 s0, v0, 0
    lw v0, 0x7C(sp)
    bne s2, v0, L0011D470
    dsra32 s0, s0, 0
    b L0011D4BC
    daddu v1, zero, zero
L0011D470:
    lw v1, 0x70(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011D4AC
    lui v0, 0x500
    lw a0, 0x74(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011D4A8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011D4A8:
    lui v0, 0x500
L0011D4AC:
    sw s0, 0x74(sp)
    ori v0, v0, 0x2
    daddiu v1, zero, 0x1
    sw v0, 0x70(sp)
L0011D4BC:
    beql v1, zero, L0011D57C
    lw v1, 0x70(sp)
    lw v1, 0x70(sp)
    lui v0, 0x500
    ori v0, v0, 0x2
    bnel v1, v0, L0011D4E0
    lwc1 $f0, 0x74(sp)
    lwc1 $f0, 0x74(sp)
    cvt.s.w $f0, $f0
L0011D4E0:
    lui v0, 0x500
    sw zero, 0x6C(sp)
    ori v0, v0, 0x4
    daddu a0, s1, zero
    swc1 $f0, 0x6C(sp)
    addiu a1, sp, 0x68
    jal func_001576B0
    sw v0, 0x68(sp)
    lw v1, 0x68(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011D540
    lw v1, 0x70(sp)
    lw v1, 0x6C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011D53C
    sw v0, 0x4(v1)
    lw a0, 0x6C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011D53C:
    lw v1, 0x70(sp)
L0011D540:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011D6C4
    addiu v0, zero, 0x1
    lw a0, 0x74(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011D6C0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L0011D6C0
    nop
L0011D57C:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0011D5B0
    nop
    lw a0, 0x74(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011D5B0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011D5B0:
    lui a1, 0x7B
    daddu a0, s1, zero
    jal func_0011AB80
    addiu a1, a1, -0x5080
    b L0011D6C8
    ld ra, 0x40(sp)
L0011D5C8:
    lui v1, 0x500
L0011D5CC:
    ori v1, v1, 0x2
    bnel a2, v1, L0011D5E0
    lwc1 $f0, 0x4(v0)
    lwc1 $f0, 0x4(v0)
    cvt.s.w $f0, $f0
L0011D5E0:
    lui v0, 0x500
    sw zero, 0x64(sp)
    ori v0, v0, 0x4
    daddu a0, s1, zero
    swc1 $f0, 0x64(sp)
    addiu a1, sp, 0x60
    jal func_001576B0
    sw v0, 0x60(sp)
    lw v1, 0x60(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0011D6C0
    nop
    lw v1, 0x64(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011D6C0
    sw v0, 0x4(v1)
    lw a0, 0x64(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L0011D6C0
    nop
L0011D644:
    daddu a0, s1, zero
    addiu a1, sp, 0x58
    lui v0, 0x500
    sw zero, 0x5C(sp)
    ori v0, v0, 0x4
    sw v0, 0x58(sp)
    sltu v0, zero, v1
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    jal func_001576B0
    swc1 $f0, 0x5C(sp)
    lw v1, 0x58(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0011D6C0
    nop
    lw v1, 0x5C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011D6C0
    sw v0, 0x4(v1)
    lw a0, 0x5C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L0011D6C0
    nop
L0011D6B8:
    jal func_001576B0
    addiu a1, gp, -0x51B0
L0011D6C0:
    addiu v0, zero, 0x1
L0011D6C4:
    ld ra, 0x40(sp)
L0011D6C8:
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

