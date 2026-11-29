/* ASM FALLBACK: C attempts did not reproduce the original (dead branch-likely source copies kept) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_0034F970(void) {
    addiu sp, sp, -0x70
    lui at, 0x3FFF
    sd ra, 0x60(sp)
    ori at, at, 0xFFFF
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a1, zero
    sq s0, 0x0(sp)
    sltu at, s1, at
    bnez at, L0034F9C8
    daddu s0, a0, zero
    lui v0, 0x78
    lui a1, 0x7F
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x6D00
    jal func_0067B560
    nop
L0034F9C8:
    lw a0, 0x0(s0)
    andi v1, a0, 0x1
    sltu s2, zero, v1
    bnel s2, zero, L0034F9F4
    lw s5, 0x4(s0)
    lbu v1, 0x0(s0)
    addiu a1, zero, 0x2
    dsll32 v1, v1, 24
    b L0034F9FC
    dsrl32 s5, v1, 25
    lw s5, 0x4(s0)
L0034F9F4:
    dsll32 v1, a0, 0
    dsrl32 a1, v1, 1
L0034F9FC:
    sltu at, s1, s5
    beql at, zero, L0034FA10
    addiu v1, s1, 0x1
    daddu s1, s5, zero
    addiu v1, s1, 0x1
L0034FA10:
    sltiu at, v1, 0x3
    beql at, zero, L0034FA28
    addiu a0, s1, 0x4
    b L0034FA30
    addiu s1, zero, 0x2
    addiu a0, s1, 0x4
L0034FA28:
    addiu v1, zero, -0x4
    and s1, a0, v1
L0034FA30:
    beql s1, a1, L0034FBA8
    ld ra, 0x60(sp)
    addiu v1, zero, 0x2
    bnel s1, v1, L0034FA58
    sltu at, a1, s1
    lw a0, 0x8(s0)
    addiu s4, s0, 0x4
    b L0034FAF4
    daddu s3, zero, zero
    sltu at, a1, s1
L0034FA58:
    beql at, zero, L0034FAA0
    sll a0, s1, 2
    jal func_000D6BD0
    sll a0, s1, 2
    daddu s4, v0, zero
    bnel s4, zero, L0034FAE0
    daddiu s3, zero, 0x1
    lui v0, 0x78
    lui a1, 0x7F
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x6C90
    jal func_0067B560
    nop
    b L0034FADC
    nop
    sll a0, s1, 2
L0034FAA0:
    jal func_000D6BD0
    nop
    daddu s4, v0, zero
    bnez s4, L0034FAD4
    nop
    lui v0, 0x78
    lui a1, 0x7F
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x6C90
    jal func_0067B560
    nop
L0034FAD4:
    beqz s4, L0034FBA4
    nop
L0034FADC:
    daddiu s3, zero, 0x1
L0034FAE0:
    beql s2, zero, L0034FAF4
    addiu a0, s0, 0x4
    b L0034FAF4
    lw a0, 0x8(s0)
    addiu a0, s0, 0x4
L0034FAF4:
    sll v1, s5, 2
    daddu a2, s4, zero
    daddu a3, a0, zero
    b L0034FB18
    addu a1, a0, v1
L0034FB08:
    lhu v1, 0x0(a3)
    sh v1, 0x0(a2)
    addiu a3, a3, 0x4
    addiu a2, a2, 0x4
L0034FB18:
    sltu v1, a3, a1
    bnez v1, L0034FB08
    nop
    beqz s2, L0034FB34
    sh zero, 0x0(a2)
    jal func_000D6BF0
    nop
L0034FB34:
    lw a1, 0x0(s0)
    addiu v1, zero, -0x2
    andi a0, s3, 0x1
    and v1, a1, v1
    or v1, v1, a0
    bnez s3, L0034FB70
    sw v1, 0x0(s0)
    andi v1, s5, 0x7F
    lbu a1, 0x0(s0)
    sll a0, v1, 1
    addiu v1, zero, -0xFF
    and v1, a1, v1
    or v1, v1, a0
    b L0034FBA4
    sb v1, 0x0(s0)
L0034FB70:
    dsll32 v1, s1, 1
    sw s4, 0x8(s0)
    dsrl32 v1, v1, 1
    sw s5, 0x4(s0)
    sll a1, v1, 1
    lw a2, 0x0(s0)
    addiu v1, zero, -0x1
    dsll32 a0, v1, 0
    addiu v1, zero, 0x1
    or v1, v1, a0
    and v1, a2, v1
    or v1, v1, a1
    sw v1, 0x0(s0)
L0034FBA4:
    ld ra, 0x60(sp)
L0034FBA8:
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

