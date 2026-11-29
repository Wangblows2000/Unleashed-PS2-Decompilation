/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0010B540(void);
extern "C" void func_0034B110(void);
extern "C" void func_0034BB40(void);
extern "C" void func_0034BEF0(void);
extern "C" void func_0034C3D0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_00357AA0(void) {
    addiu sp, sp, -0x80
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
    bnel at, zero, L00357C84
    lui at, 0x333
    lw v1, 0x4(s3)
    sltu at, v1, s0
    beql at, zero, L00357B00
    addiu v1, sp, 0x7C
    addiu v1, s3, 0x4
L00357B00:
    lw a0, 0x0(v1)
    lw s5, 0x8(s3)
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 4
    b L00357BB4
    addu s4, s5, v1
L00357B1C:
    addiu a0, s5, 0xC
    addiu a1, s2, 0xC
    sw v0, 0x0(s5)
    lw v0, 0x4(s2)
    sw v0, 0x4(s5)
    lbu v0, 0x8(s2)
    jal func_0034B110
    sb v0, 0x8(s5)
    lwc1 $f0, 0x18(s2)
    swc1 $f0, 0x18(s5)
    lwc1 $f0, 0x1C(s2)
    swc1 $f0, 0x1C(s5)
    lwc1 $f0, 0x20(s2)
    swc1 $f0, 0x20(s5)
    lwc1 $f0, 0x24(s2)
    swc1 $f0, 0x24(s5)
    lwc1 $f0, 0x28(s2)
    swc1 $f0, 0x28(s5)
    lwc1 $f0, 0x2C(s2)
    swc1 $f0, 0x2C(s5)
    lwc1 $f0, 0x30(s2)
    swc1 $f0, 0x30(s5)
    lwc1 $f0, 0x34(s2)
    swc1 $f0, 0x34(s5)
    lwc1 $f0, 0x38(s2)
    swc1 $f0, 0x38(s5)
    lwc1 $f0, 0x3C(s2)
    swc1 $f0, 0x3C(s5)
    lwc1 $f0, 0x40(s2)
    swc1 $f0, 0x40(s5)
    lwc1 $f0, 0x44(s2)
    swc1 $f0, 0x44(s5)
    lw v1, 0x48(s2)
    sw v1, 0x48(s5)
    lbu v1, 0x4C(s2)
    sb v1, 0x4C(s5)
    addiu s2, s2, 0x50
    addiu s5, s5, 0x50
L00357BB4:
    sltu v1, s5, s4
    bnel v1, zero, L00357B1C
    lw v0, 0x0(s2)
    lw a1, 0x4(s3)
    dsll32 v1, s0, 0
    dsra32 v1, v1, 0
    sltu at, v1, a1
    beql at, zero, L00357C34
    sltu at, a1, v1
    sll a0, a1, 2
    lw v1, 0x8(s3)
    addu a0, a0, a1
    sll a0, a0, 4
    b L00357C18
    addu s1, v1, a0
L00357BF0:
    beql s5, zero, L00357C18
    addiu s5, s5, 0x50
    addiu a0, s5, 0xC
    beqz a0, L00357C14
    nop
    beqz a0, L00357C14
    nop
    jal func_0034BEF0
    daddu a1, zero, zero
L00357C14:
    addiu s5, s5, 0x50
L00357C18:
    sltu v1, s5, s1
    bnez v1, L00357BF0
    nop
    dsll32 v1, s0, 0
    dsra32 v1, v1, 0
    b L00357D74
    sw v1, 0x4(s3)
L00357C34:
    beql at, zero, L00357D78
    ld ra, 0x60(sp)
    b L00357C74
    nop
L00357C44:
    jal func_0010B540
    daddu a1, s5, zero
    daddu a0, v0, zero
    beql a0, zero, L00357C64
    lw v1, 0x4(s3)
    jal func_0034BB40
    daddu a1, s2, zero
    lw v1, 0x4(s3)
L00357C64:
    addiu s2, s2, 0x50
    addiu s5, s5, 0x50
    addiu v1, v1, 0x1
    sw v1, 0x4(s3)
L00357C74:
    bnel s2, s1, L00357C44
    addiu a0, zero, 0x50
    b L00357D74
    nop
L00357C84:
    ori at, at, 0x3334
    sltu at, s0, at
    bnel at, zero, L00357CB8
    daddu a0, s3, zero
    lui v0, 0x78
    lui a1, 0x7F
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x6740
    jal func_0067B560
    nop
    daddu a0, s3, zero
L00357CB8:
    jal func_0034C3D0
    nop
    lw a0, 0x8(s3)
    beql a0, zero, L00357CE0
    dsll32 v1, s0, 0
    jal func_000D6BF0
    nop
    sw zero, 0x8(s3)
    sw zero, 0x0(s3)
    dsll32 v1, s0, 0
L00357CE0:
    addiu s5, s3, 0x8
    dsra32 v1, v1, 0
    sll v0, v1, 2
    addu v0, v0, v1
    jal func_000D6BD0
    sll a0, v0, 4
    daddu s4, v0, zero
    bnel s4, zero, L00357D28
    dsll32 v1, s0, 0
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x5880
    jal func_0067B560
    nop
    dsll32 v1, s0, 0
L00357D28:
    sw s4, 0x0(s5)
    dsra32 v1, v1, 0
    sw v1, 0x0(s3)
    b L00357D6C
    lw s0, 0x8(s3)
L00357D3C:
    jal func_0010B540
    daddu a1, s0, zero
    daddu a0, v0, zero
    beql a0, zero, L00357D5C
    lw v1, 0x4(s3)
    jal func_0034BB40
    daddu a1, s2, zero
    lw v1, 0x4(s3)
L00357D5C:
    addiu s2, s2, 0x50
    addiu s0, s0, 0x50
    addiu v1, v1, 0x1
    sw v1, 0x4(s3)
L00357D6C:
    bnel s2, s1, L00357D3C
    addiu a0, zero, 0x50
L00357D74:
    ld ra, 0x60(sp)
L00357D78:
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

