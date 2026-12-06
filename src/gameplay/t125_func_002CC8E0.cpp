/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void CVector_Destruct(void);
extern "C" void func_000DB420(void);
extern "C" void func_0010B540(void);
extern "C" void func_0029F720(void);
extern "C" void CVector_Destruct50(void);
extern "C" void CVector_Construct43(void);
extern "C" void func_002CE7A0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
extern "C" asm void StdVector_AssignRange_Elem50(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    lw v1, 0x0(a0)
    subu a1, s1, s2
    addiu a0, zero, 0x50
    div a1, a0
    mflo s0
    sltu at, v1, s0
    bnel at, zero, L_002CCA84
    lui at, 0x333
    lw v1, 0x4(s3)
    sltu at, v1, s0
    beql at, zero, L_002CC940
    addiu v1, sp, 0xBC
    addiu v1, s3, 0x4
L_002CC940:
    lw a0, 0x0(v1)
    lw s5, 0x8(s3)
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 4
    b L_002CC9CC
    addu s4, s5, v1
L_002CC95C:
    daddu a1, s5, zero
    jal func_000DB420
    daddu a2, s2, zero
    addiu a0, sp, 0xA0
    jal CVector_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x90
    addiu a1, s5, 0x10
    jal func_000DB420
    addiu a2, s2, 0x10
    addiu a0, sp, 0x90
    jal CVector_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x80
    addiu a1, s5, 0x20
    jal func_000DB420
    addiu a2, s2, 0x20
    addiu a0, sp, 0x80
    jal CVector_Destruct
    addiu a1, zero, -0x1
    addiu a0, s5, 0x30
    jal func_0029F720
    addiu a1, s2, 0x30
    addiu a0, s5, 0x3C
    jal func_0029F720
    addiu a1, s2, 0x3C
    addiu s5, s5, 0x50
    addiu s2, s2, 0x50
L_002CC9CC:
    sltu v1, s5, s4
    bnel v1, zero, L_002CC95C
    addiu a0, sp, 0xA0
    lw a1, 0x4(s3)
    dsll32 v1, s0, 0
    dsra32 v1, v1, 0
    sltu at, v1, a1
    beql at, zero, L_002CCA34
    sltu at, a1, v1
    sll a0, a1, 2
    lw v1, 0x8(s3)
    addu a0, a0, a1
    sll a0, a0, 4
    b L_002CCA18
    addu s1, v1, a0
L_002CCA08:
    daddu a0, s5, zero
    jal CVector_Destruct50
    addiu a1, zero, -0x1
    addiu s5, s5, 0x50
L_002CCA18:
    sltu v1, s5, s1
    bnez v1, L_002CCA08
    nop
    dsll32 v1, s0, 0
    dsra32 v1, v1, 0
    b L_002CCB74
    sw v1, 0x4(s3)
L_002CCA34:
    beql at, zero, L_002CCB78
    ld ra, 0x60(sp)
    b L_002CCA74
    nop
L_002CCA44:
    jal func_0010B540
    daddu a1, s5, zero
    daddu a0, v0, zero
    beql a0, zero, L_002CCA64
    lw v1, 0x4(s3)
    jal CVector_Construct43
    daddu a1, s2, zero
    lw v1, 0x4(s3)
L_002CCA64:
    addiu s2, s2, 0x50
    addiu s5, s5, 0x50
    addiu v1, v1, 0x1
    sw v1, 0x4(s3)
L_002CCA74:
    bnel s2, s1, L_002CCA44
    addiu a0, zero, 0x50
    b L_002CCB74
    nop
L_002CCA84:
    ori at, at, 0x3334
    sltu at, s0, at
    bnel at, zero, L_002CCAB8
    daddu a0, s3, zero
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x1640
    jal func_0067B560
    nop
    daddu a0, s3, zero
L_002CCAB8:
    jal func_002CE7A0
    nop
    lw a0, 0x8(s3)
    beql a0, zero, L_002CCAE0
    dsll32 v1, s0, 0
    jal func_000D6BF0
    nop
    sw zero, 0x8(s3)
    sw zero, 0x0(s3)
    dsll32 v1, s0, 0
L_002CCAE0:
    addiu s5, s3, 0x8
    dsra32 v1, v1, 0
    sll v0, v1, 2
    addu v0, v0, v1
    jal func_000D6BD0
    sll a0, v0, 4
    daddu s4, v0, zero
    bnel s4, zero, L_002CCB28
    dsll32 v1, s0, 0
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x1130
    jal func_0067B560
    nop
    dsll32 v1, s0, 0
L_002CCB28:
    sw s4, 0x0(s5)
    dsra32 v1, v1, 0
    sw v1, 0x0(s3)
    b L_002CCB6C
    lw s0, 0x8(s3)
L_002CCB3C:
    jal func_0010B540
    daddu a1, s0, zero
    daddu a0, v0, zero
    beql a0, zero, L_002CCB5C
    lw v1, 0x4(s3)
    jal CVector_Construct43
    daddu a1, s2, zero
    lw v1, 0x4(s3)
L_002CCB5C:
    addiu s2, s2, 0x50
    addiu s0, s0, 0x50
    addiu v1, v1, 0x1
    sw v1, 0x4(s3)
L_002CCB6C:
    bnel s2, s1, L_002CCB3C
    addiu a0, zero, 0x50
L_002CCB74:
    ld ra, 0x60(sp)
L_002CCB78:
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
/* StdVector_AssignRange_Elem50 was func_002CC8E0 (address 0x002CC8E0); evidence: analysis/naming/names.csv */
