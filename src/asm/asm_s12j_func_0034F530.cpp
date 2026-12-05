/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0034FBD0(void);
extern "C" void func_0034FC50(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_0034F530(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, t0, zero
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    sq s0, 0x0(sp)
    sw a2, 0xD8(sp)
    lw v1, 0x0(a0)
    andi v0, v1, 0x1
    sltu v0, zero, v0
    bnez v0, L0034F59C
    sq v0, 0xB0(sp)
    lbu v0, 0x0(s4)
    addiu s1, s4, 0x4
    addiu s7, zero, 0x2
    dsll32 v0, v0, 24
    b L0034F5AC
    dsrl32 s5, v0, 25
L0034F59C:
    lw s1, 0x8(s4)
    dsll32 v0, v1, 0
    lw s5, 0x4(s4)
    dsrl32 s7, v0, 1
L0034F5AC:
    sltu at, s5, s3
    beql at, zero, L0034F5DC
    lw v0, 0xD8(sp)
    lui v0, 0x78
    lui a1, 0x7F
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x6CD0
    jal func_0067B560
    nop
    lw v0, 0xD8(sp)
L0034F5DC:
    subu v1, s5, s3
    sltu at, v1, v0
    beqz at, L0034F5F4
    sw v1, 0xEC(sp)
    b L0034F5F8
    addiu v0, sp, 0xEC
L0034F5F4:
    addiu v0, sp, 0xD8
L0034F5F8:
    lw v0, 0x0(v0)
    sq v0, 0xA0(sp)
    subu v0, fp, s2
    bgez v0, L0034F614
    sra s0, v0, 2
    addiu v0, v0, 0x3
    sra s0, v0, 2
L0034F614:
    lui at, 0x3FFF
    ori at, at, 0xFFFF
    sltu at, s0, at
    beqz at, L0034F648
    nop
    lq v0, 0xA0(sp)
    subu v1, s5, v0
    lui v0, 0x3FFF
    ori v0, v0, 0xFFFE
    subu v0, v0, s0
    sltu at, v0, v1
    beql at, zero, L0034F66C
    lq v0, 0xA0(sp)
L0034F648:
    lui v0, 0x78
    lui a1, 0x7F
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x6CB0
    jal func_0067B560
    nop
    lq v0, 0xA0(sp)
L0034F66C:
    subu v1, s5, v0
    addu v0, s3, v0
    addu s6, s0, v1
    subu v0, s5, v0
    sw v0, 0xC0(sp)
    sltu v0, s6, s7
    bnel v0, zero, L0034F81C
    addiu v1, sp, 0xE0
    addiu v0, s7, 0x3
    addiu a0, zero, -0x4
    and s5, v0, a0
    b L0034F6AC
    addiu v1, s6, 0x1
L0034F6A0:
    sll v0, s5, 1
    addiu v0, v0, 0x3
    and s5, v0, a0
L0034F6AC:
    sltu v0, s5, v1
    nop
    bnez v0, L0034F6A0
    nop
    jal func_000D6BD0
    sll a0, s5, 2
    daddu s7, v0, zero
    bnez s7, L0034F6F0
    nop
    lui v0, 0x78
    lui a1, 0x7F
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x6C90
    jal func_0067B560
    nop
L0034F6F0:
    beql s3, zero, L0034F72C
    sll v1, s3, 2
    daddu a1, s1, zero
    daddu a2, s7, zero
    b L0034F71C
    daddu a0, zero, zero
L0034F708:
    daddu v1, a2, zero
    addiu a2, a2, 0x4
    addiu a0, a0, 0x1
    addiu a1, a1, 0x4
    sh v0, 0x0(v1)
L0034F71C:
    sltu v0, a0, s3
    bnel v0, zero, L0034F708
    lhu v0, 0x0(a1)
    sll v1, s3, 2
L0034F72C:
    addu a0, s7, v1
    b L0034F748
    daddu a1, a0, zero
L0034F738:
    lhu v0, 0x0(s2)
    sh v0, 0x0(a1)
    addiu s2, s2, 0x4
    addiu a1, a1, 0x4
L0034F748:
    sltu v0, s2, fp
    bnez v0, L0034F738
    nop
    lw v0, 0xC0(sp)
    beql v0, zero, L0034F7A8
    lhu v1, -0x6498(gp)
    lq v0, 0xA0(sp)
    addu v1, s1, v1
    sll v0, v0, 2
    addu a1, v1, v0
    sll v0, s0, 2
    addu a2, a0, v0
    b L0034F794
    daddu a0, zero, zero
L0034F780:
    daddu v1, a2, zero
    addiu a2, a2, 0x4
    addiu a0, a0, 0x1
    addiu a1, a1, 0x4
    sh v0, 0x0(v1)
L0034F794:
    lw v0, 0xC0(sp)
    sltu v0, a0, v0
    bnel v0, zero, L0034F780
    lhu v0, 0x0(a1)
    lhu v1, -0x6498(gp)
L0034F7A8:
    sll v0, s6, 2
    addu v0, s7, v0
    sh v1, 0x0(v0)
    lq v0, 0xB0(sp)
    beql v0, zero, L0034F7D0
    lw a0, 0x0(s4)
    jal func_000D6BF0
    daddu a0, s1, zero
    b L0034F7E8
    dsll32 v0, s5, 1
L0034F7D0:
    addiu v0, zero, -0x2
    daddiu v1, zero, 0x1
    and v0, a0, v0
    or v0, v0, v1
    sw v0, 0x0(s4)
    dsll32 v0, s5, 1
L0034F7E8:
    sw s7, 0x8(s4)
    dsrl32 v0, v0, 1
    sw s6, 0x4(s4)
    sll a0, v0, 1
    lw a1, 0x0(s4)
    addiu v0, zero, -0x1
    dsll32 v1, v0, 0
    addiu v0, zero, 0x1
    or v0, v0, v1
    and v0, a1, v0
    or v0, v0, a0
    b L0034F93C
    sw v0, 0x0(s4)
L0034F81C:
    daddu a0, zero, zero
L0034F820:
    sll v0, a0, 2
    addu v0, v1, v0
    addiu a0, a0, 0x1
    sw zero, 0x0(v0)
    sltiu v0, a0, 0x3
    bnez v0, L0034F820
    nop
    lw v0, 0xC0(sp)
    beql v0, zero, L0034F8AC
    lw v0, 0xC0(sp)
    sll v1, s3, 2
    sll v0, s0, 2
    addu v1, s1, v1
    addu v0, v1, v0
    sltu at, v0, fp
    beqz at, L0034F8A8
    nop
    sll v0, s5, 2
    addu v0, s1, v0
    sltu at, v0, fp
    bnez at, L0034F8A8
    nop
    daddu a1, s2, zero
    daddu a2, fp, zero
    addiu a0, sp, 0xE0
    jal func_0034FC50
    daddu a3, zero, zero
    lw v0, 0xE0(sp)
    andi v0, v0, 0x1
    bnez v0, L0034F8A4
    addiu v1, sp, 0xE0
    b L0034F8A8
    addiu s2, v1, 0x4
L0034F8A4:
    lw s2, 0xE8(sp)
L0034F8A8:
    lw v0, 0xC0(sp)
L0034F8AC:
    beql v0, zero, L0034F8DC
    sll v0, s3, 2
    lq v0, 0xA0(sp)
    sll a0, s3, 2
    lw a2, 0xC0(sp)
    sll v1, s0, 2
    addu a1, s1, a0
    sll v0, v0, 2
    addu a0, a1, v1
    jal func_0034FBD0
    addu a1, a1, v0
    sll v0, s3, 2
L0034F8DC:
    daddu a1, s2, zero
    addu a0, s1, v0
    jal func_0034FBD0
    daddu a2, s0, zero
    lhu v1, -0x6494(gp)
    sll v0, s6, 2
    addu v0, s1, v0
    sh v1, 0x0(v0)
    lq v0, 0xB0(sp)
    bnel v0, zero, L0034F924
    sw s6, 0x4(s4)
    andi v0, s6, 0x7F
    lbu a0, 0x0(s4)
    sll v1, v0, 1
    addiu v0, zero, -0xFF
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x0(s4)
L0034F924:
    lw v0, 0xE0(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0034F940
    daddu v0, s4, zero
    jal func_000D6BF0
    lw a0, 0xE8(sp)
L0034F93C:
    daddu v0, s4, zero
L0034F940:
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
    addiu sp, sp, 0xF0
}
#pragma schedule on

