/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_000FE160(void);
extern "C" void func_000FE1A0(void);
extern "C" void func_003B7D60(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_003B7830(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    beqz s1, L003B7C20
    daddu s0, a3, zero
    lui at, 0x5D1
    ori at, at, 0x745E
    sltu at, s1, at
    beqz at, L003B78A0
    nop
    lui v1, 0x5D1
    lw a0, 0x4(s3)
    ori v1, v1, 0x745D
    subu v1, v1, s1
    sltu at, v1, a0
    beql at, zero, L003B78C4
    lw a2, 0x4(s3)
L003B78A0:
    lui v0, 0x78
    lui a1, 0x7F
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x17D0
    jal func_0067B560
    nop
    lw a2, 0x4(s3)
L003B78C4:
    lw v1, 0x0(s3)
    addu a0, a2, s1
    sltu at, v1, a0
    bnel at, zero, L003B7A6C
    sw zero, 0xA0(sp)
    sll v1, a2, 2
    lw a0, 0x8(s3)
    addu a1, v1, a2
    sll a1, a1, 1
    addiu v1, zero, 0x2C
    addu a1, a1, a2
    sll a1, a1, 2
    addu s4, a0, a1
    subu a0, s4, s2
    div a0, v1
    mflo s7
    sltu at, s7, s1
    beql at, zero, L003B7990
    sll v1, s1, 2
    b L003B7940
    daddu s5, s4, zero
L003B7918:
    beql s5, zero, L003B7930
    lw v1, 0x4(s3)
    daddu a0, s5, zero
    jal func_000FE1A0
    daddu a1, s0, zero
    lw v1, 0x4(s3)
L003B7930:
    addiu s5, s5, 0x2C
    addiu s1, s1, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s3)
L003B7940:
    sltu at, s7, s1
    bnez at, L003B7918
    nop
    b L003B797C
    daddu s6, s2, zero
L003B7954:
    beql s5, zero, L003B796C
    lw v1, 0x4(s3)
    daddu a0, s5, zero
    jal func_000FE1A0
    daddu a1, s6, zero
    lw v1, 0x4(s3)
L003B796C:
    addiu s6, s6, 0x2C
    addiu s5, s5, 0x2C
    addiu v1, v1, 0x1
    sw v1, 0x4(s3)
L003B797C:
    sltu v1, s6, s4
    bnez v1, L003B7954
    nop
    b L003B7A40
    nop
L003B7990:
    daddu s5, s4, zero
    addu v1, v1, s1
    sll v1, v1, 1
    addu v1, v1, s1
    sll fp, v1, 2
    b L003B79D4
    subu s6, s4, fp
L003B79AC:
    beql s5, zero, L003B79C4
    lw v1, 0x4(s3)
    daddu a0, s5, zero
    jal func_000FE1A0
    daddu a1, s6, zero
    lw v1, 0x4(s3)
L003B79C4:
    addiu s6, s6, 0x2C
    addiu s5, s5, 0x2C
    addiu v1, v1, 0x1
    sw v1, 0x4(s3)
L003B79D4:
    sltu v1, s6, s4
    bnez v1, L003B79AC
    nop
    subu a0, s7, s1
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 1
    addu v1, v1, a0
    sll a0, v1, 2
    subu v1, s4, a0
    sltu at, s0, v1
    bnel at, zero, L003B7A34
    addu s3, s2, a0
    sltu at, s0, s4
    beqz at, L003B7A18
    nop
    addu s0, s0, fp
L003B7A18:
    addu s3, s2, a0
    b L003B7A34
    nop
L003B7A24:
    addiu s3, s3, -0x2C
    daddu a0, s4, zero
    jal func_000FE160
    daddu a1, s3, zero
L003B7A34:
    sltu at, s2, s3
    bnel at, zero, L003B7A24
    addiu s4, s4, -0x2C
L003B7A40:
    b L003B7A5C
    nop
L003B7A48:
    daddu a0, s2, zero
    jal func_000FE160
    daddu a1, s0, zero
    addiu s2, s2, 0x2C
    addiu s1, s1, -0x1
L003B7A5C:
    bnez s1, L003B7A48
    nop
    b L003B7C24
    ld ra, 0x90(sp)
L003B7A6C:
    sw zero, 0xA4(sp)
    sw zero, 0xA8(sp)
    lw s5, 0x0(s3)
    beql s5, zero, L003B7A80
    addiu s5, zero, 0x1
L003B7A80:
    lui v0, 0x5D1
    b L003B7AA0
    ori v0, v0, 0x745D
L003B7A8C:
    ori at, at, 0xBA2E
    sltu at, s5, at
    beql at, zero, L003B7AA0
    daddu s5, v0, zero
    sll s5, s5, 1
L003B7AA0:
    sltu at, s5, a0
    bnel at, zero, L003B7A8C
    lui at, 0x2E8
    sll v0, s5, 2
    addu v0, v0, s5
    sll v0, v0, 1
    addu v0, v0, s5
    jal func_000D6BD0
    sll a0, v0, 2
    daddu s4, v0, zero
    bnel s4, zero, L003B7AF4
    sw s5, 0xA0(sp)
    lui v0, 0x78
    lui a1, 0x7F
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1850
    jal func_0067B560
    nop
    sw s5, 0xA0(sp)
L003B7AF4:
    sw s4, 0xA8(sp)
    lw v1, 0x4(s3)
    lw s6, 0x8(s3)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v0, v0, 1
    addu v0, v0, v1
    sll v0, v0, 2
    b L003B7B44
    addu s5, s6, v0
L003B7B1C:
    beql s4, zero, L003B7B34
    lw v0, 0xA4(sp)
    daddu a0, s4, zero
    jal func_000FE1A0
    daddu a1, s6, zero
    lw v0, 0xA4(sp)
L003B7B34:
    addiu s6, s6, 0x2C
    addiu s4, s4, 0x2C
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
L003B7B44:
    sltu v0, s6, s2
    bnez v0, L003B7B1C
    nop
    b L003B7B80
    nop
L003B7B58:
    beql s4, zero, L003B7B70
    lw v0, 0xA4(sp)
    daddu a0, s4, zero
    jal func_000FE1A0
    daddu a1, s0, zero
    lw v0, 0xA4(sp)
L003B7B70:
    addiu s4, s4, 0x2C
    addiu s1, s1, -0x1
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
L003B7B80:
    bnez s1, L003B7B58
    nop
    b L003B7BBC
    sltu v0, s6, s5
L003B7B90:
    beql s4, zero, L003B7BA8
    lw v0, 0xA4(sp)
    daddu a0, s4, zero
    jal func_000FE1A0
    daddu a1, s6, zero
    lw v0, 0xA4(sp)
L003B7BA8:
    addiu s6, s6, 0x2C
    addiu s4, s4, 0x2C
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
    sltu v0, s6, s5
L003B7BBC:
    bnez v0, L003B7B90
    nop
    addiu v0, sp, 0xA0
    beql v0, s3, L003B7C04
    addiu a0, sp, 0xA0
    lw v1, 0xA0(sp)
    lw v0, 0x0(s3)
    sw v0, 0xA0(sp)
    sw v1, 0x0(s3)
    lw v1, 0xA8(sp)
    lw v0, 0x8(s3)
    sw v0, 0xA8(sp)
    sw v1, 0x8(s3)
    lw v1, 0xA4(sp)
    lw v0, 0x4(s3)
    sw v0, 0xA4(sp)
    sw v1, 0x4(s3)
    addiu a0, sp, 0xA0
L003B7C04:
    jal func_003B7D60
    nop
    lw a0, 0xA8(sp)
    beqz a0, L003B7C20
    nop
    jal func_000D6BF0
    nop
L003B7C20:
    ld ra, 0x90(sp)
L003B7C24:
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
    addiu sp, sp, 0xB0
}
#pragma schedule on

