/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000F98C0(void);
extern "C" void func_000FE4A0(void);
extern "C" void func_000FEB50(void);
extern "C" void func_0027BDD0(void);
extern "C" void func_0027C7B0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_0027C0D0(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    beqz s3, L0027C70C
    sq s0, 0x0(sp)
    lui at, 0x800
    sltu at, s3, at
    beqz at, L0027C13C
    nop
    lui v1, 0x7FF
    lw a0, 0x4(s5)
    ori v1, v1, 0xFFFF
    subu v1, v1, s3
    sltu at, v1, a0
    beql at, zero, L0027C160
    lw a1, 0x4(s5)
L0027C13C:
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x51B0
    jal func_0067B560
    nop
    lw a1, 0x4(s5)
L0027C160:
    lw v1, 0x0(s5)
    addu a0, a1, s3
    sltu at, v1, a0
    bnel at, zero, L0027C4CC
    sw zero, 0xA0(sp)
    lw v1, 0x8(s5)
    sll a0, a1, 5
    addu s0, v1, a0
    subu v1, s0, s4
    bgez v1, L0027C194
    sra s7, v1, 5
    addiu v1, v1, 0x1F
    sra s7, v1, 5
L0027C194:
    sltu at, s7, s3
    beql at, zero, L0027C2A0
    sll fp, s3, 5
    b L0027C210
    daddu s1, s0, zero
L0027C1A8:
    beql s1, zero, L0027C200
    lw v1, 0x4(s5)
    daddu a0, s1, zero
    jal func_000F98C0
    daddu a1, s2, zero
    sw zero, 0xC(s1)
    addiu a0, s1, 0xC
    sw zero, 0x10(s1)
    sw zero, 0x14(s1)
    lw v1, 0x10(s2)
    lw a1, 0x14(s2)
    lb a3, 0xCC(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    jal func_000FE4A0
    addu a2, a1, v0
    lbu v1, 0x18(s2)
    sb v1, 0x18(s1)
    lw v1, 0x1C(s2)
    sw v1, 0x1C(s1)
    lw v1, 0x4(s5)
L0027C200:
    addiu s1, s1, 0x20
    addiu s3, s3, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L0027C210:
    sltu at, s7, s3
    bnez at, L0027C1A8
    nop
    b L0027C28C
    daddu s6, s4, zero
L0027C224:
    beql s1, zero, L0027C27C
    lw v1, 0x4(s5)
    daddu a0, s1, zero
    jal func_000F98C0
    daddu a1, s6, zero
    sw zero, 0xC(s1)
    addiu a0, s1, 0xC
    sw zero, 0x10(s1)
    sw zero, 0x14(s1)
    lw v1, 0x10(s6)
    lw a1, 0x14(s6)
    lb a3, 0xC8(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    jal func_000FE4A0
    addu a2, a1, v0
    lbu v1, 0x18(s6)
    sb v1, 0x18(s1)
    lw v1, 0x1C(s6)
    sw v1, 0x1C(s1)
    lw v1, 0x4(s5)
L0027C27C:
    addiu s6, s6, 0x20
    addiu s1, s1, 0x20
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L0027C28C:
    sltu v1, s6, s0
    bnez v1, L0027C224
    nop
    b L0027C408
    nop
L0027C2A0:
    daddu s1, s0, zero
    b L0027C314
    subu s6, s0, fp
L0027C2AC:
    beql s1, zero, L0027C304
    lw v1, 0x4(s5)
    daddu a0, s1, zero
    jal func_000F98C0
    daddu a1, s6, zero
    sw zero, 0xC(s1)
    addiu a0, s1, 0xC
    sw zero, 0x10(s1)
    sw zero, 0x14(s1)
    lw v1, 0x10(s6)
    lw a1, 0x14(s6)
    lb a3, 0xC4(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    jal func_000FE4A0
    addu a2, a1, v0
    lbu v1, 0x18(s6)
    sb v1, 0x18(s1)
    lw v1, 0x1C(s6)
    sw v1, 0x1C(s1)
    lw v1, 0x4(s5)
L0027C304:
    addiu s6, s6, 0x20
    addiu s1, s1, 0x20
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L0027C314:
    sltu v1, s6, s0
    bnez v1, L0027C2AC
    nop
    subu v1, s7, s3
    sll a0, v1, 5
    subu v1, s0, a0
    sltu at, s2, v1
    bnel at, zero, L0027C3FC
    addu s1, s4, a0
    sltu at, s2, s0
    beqz at, L0027C348
    nop
    addu s2, s2, fp
L0027C348:
    addu s1, s4, a0
    b L0027C3FC
    nop
L0027C354:
    lw v1, 0x0(s0)
    andi v1, v1, 0x1
    sltu a0, zero, v1
    bnez a0, L0027C394
    addiu s1, s1, -0x20
    lw v1, 0x0(s1)
    andi v1, v1, 0x1
    bnez v1, L0027C394
    nop
    lwc1 $f2, 0x0(s1)
    lwc1 $f1, 0x4(s1)
    lwc1 $f0, 0x8(s1)
    swc1 $f2, 0x0(s0)
    swc1 $f1, 0x4(s0)
    b L0027C3BC
    swc1 $f0, 0x8(s0)
L0027C394:
    beql a0, zero, L0027C3A4
    lbu v0, 0x0(s0)
    b L0027C3AC
    lw a2, 0x4(s0)
L0027C3A4:
    dsll32 v0, v0, 24
    dsrl32 a2, v0, 25
L0027C3AC:
    daddu a0, s0, zero
    daddu a1, zero, zero
    jal func_000FEB50
    daddu a3, s1, zero
L0027C3BC:
    addiu a0, s0, 0xC
    addiu v1, s1, 0xC
    beql a0, v1, L0027C3F0
    lbu v1, 0x18(s1)
    lw v1, 0x10(s1)
    lw a1, 0x14(s1)
    lb a3, 0xB4(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    jal func_0027BDD0
    addu a2, a1, v0
    lbu v1, 0x18(s1)
L0027C3F0:
    sb v1, 0x18(s0)
    lw v1, 0x1C(s1)
    sw v1, 0x1C(s0)
L0027C3FC:
    sltu at, s4, s1
    bnel at, zero, L0027C354
    addiu s0, s0, -0x20
L0027C408:
    b L0027C4BC
    nop
L0027C410:
    andi v1, v1, 0x1
    sltu a0, zero, v1
    bnez a0, L0027C44C
    nop
    lw v1, 0x0(s2)
    andi v1, v1, 0x1
    bnez v1, L0027C44C
    nop
    lwc1 $f2, 0x0(s2)
    lwc1 $f1, 0x4(s2)
    lwc1 $f0, 0x8(s2)
    swc1 $f2, 0x0(s4)
    swc1 $f1, 0x4(s4)
    b L0027C474
    swc1 $f0, 0x8(s4)
L0027C44C:
    beql a0, zero, L0027C45C
    lbu v0, 0x0(s4)
    b L0027C464
    lw a2, 0x4(s4)
L0027C45C:
    dsll32 v0, v0, 24
    dsrl32 a2, v0, 25
L0027C464:
    daddu a0, s4, zero
    daddu a1, zero, zero
    jal func_000FEB50
    daddu a3, s2, zero
L0027C474:
    addiu a0, s4, 0xC
    addiu v1, s2, 0xC
    beql a0, v1, L0027C4A8
    lbu v1, 0x18(s2)
    lw v1, 0x10(s2)
    lw a1, 0x14(s2)
    lb a3, 0xB0(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    jal func_0027BDD0
    addu a2, a1, v0
    lbu v1, 0x18(s2)
L0027C4A8:
    addiu s3, s3, -0x1
    sb v1, 0x18(s4)
    lw v1, 0x1C(s2)
    sw v1, 0x1C(s4)
    addiu s4, s4, 0x20
L0027C4BC:
    bnel s3, zero, L0027C410
    lw v1, 0x0(s4)
    b L0027C710
    ld ra, 0x90(sp)
L0027C4CC:
    sw zero, 0xA4(sp)
    sw zero, 0xA8(sp)
    lw s0, 0x0(s5)
    beql s0, zero, L0027C4E0
    addiu s0, zero, 0x1
L0027C4E0:
    lui v0, 0x7FF
    b L0027C500
    ori v0, v0, 0xFFFF
L0027C4EC:
    ori at, at, 0xFFFF
    sltu at, s0, at
    beql at, zero, L0027C500
    daddu s0, v0, zero
    sll s0, s0, 1
L0027C500:
    sltu at, s0, a0
    bnel at, zero, L0027C4EC
    lui at, 0x3FF
    jal func_000D6BD0
    sll a0, s0, 5
    daddu s1, v0, zero
    bnel s1, zero, L0027C544
    sw s0, 0xA0(sp)
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x5190
    jal func_0067B560
    nop
    sw s0, 0xA0(sp)
L0027C544:
    sw s1, 0xA8(sp)
    lw v0, 0x4(s5)
    lw s0, 0x8(s5)
    sll v0, v0, 5
    b L0027C5C4
    addu s6, s0, v0
L0027C55C:
    beql s1, zero, L0027C5B4
    lw v0, 0xA4(sp)
    daddu a0, s1, zero
    jal func_000F98C0
    daddu a1, s0, zero
    sw zero, 0xC(s1)
    addiu a0, s1, 0xC
    sw zero, 0x10(s1)
    sw zero, 0x14(s1)
    lw v1, 0x10(s0)
    lw a1, 0x14(s0)
    lb a3, 0xC0(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    jal func_000FE4A0
    addu a2, a1, v0
    lbu v0, 0x18(s0)
    sb v0, 0x18(s1)
    lw v0, 0x1C(s0)
    sw v0, 0x1C(s1)
    lw v0, 0xA4(sp)
L0027C5B4:
    addiu s0, s0, 0x20
    addiu s1, s1, 0x20
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
L0027C5C4:
    sltu v0, s0, s4
    bnez v0, L0027C55C
    nop
    b L0027C640
    nop
L0027C5D8:
    beql s1, zero, L0027C630
    lw v0, 0xA4(sp)
    daddu a0, s1, zero
    jal func_000F98C0
    daddu a1, s2, zero
    sw zero, 0xC(s1)
    addiu a0, s1, 0xC
    sw zero, 0x10(s1)
    sw zero, 0x14(s1)
    lw v1, 0x10(s2)
    lw a1, 0x14(s2)
    lb a3, 0xBC(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    jal func_000FE4A0
    addu a2, a1, v0
    lbu v0, 0x18(s2)
    sb v0, 0x18(s1)
    lw v0, 0x1C(s2)
    sw v0, 0x1C(s1)
    lw v0, 0xA4(sp)
L0027C630:
    addiu s1, s1, 0x20
    addiu s3, s3, -0x1
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
L0027C640:
    bnez s3, L0027C5D8
    nop
    b L0027C6BC
    sltu v0, s0, s6
L0027C650:
    beql s1, zero, L0027C6A8
    lw v0, 0xA4(sp)
    daddu a0, s1, zero
    jal func_000F98C0
    daddu a1, s0, zero
    sw zero, 0xC(s1)
    addiu a0, s1, 0xC
    sw zero, 0x10(s1)
    sw zero, 0x14(s1)
    lw v1, 0x10(s0)
    lw a1, 0x14(s0)
    lb a3, 0xB8(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    jal func_000FE4A0
    addu a2, a1, v0
    lbu v0, 0x18(s0)
    sb v0, 0x18(s1)
    lw v0, 0x1C(s0)
    sw v0, 0x1C(s1)
    lw v0, 0xA4(sp)
L0027C6A8:
    addiu s0, s0, 0x20
    addiu s1, s1, 0x20
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
    sltu v0, s0, s6
L0027C6BC:
    bnez v0, L0027C650
    nop
    addiu v0, sp, 0xA0
    beql v0, s5, L0027C704
    addiu a0, sp, 0xA0
    lw v1, 0xA0(sp)
    lw v0, 0x0(s5)
    sw v0, 0xA0(sp)
    sw v1, 0x0(s5)
    lw v1, 0xA8(sp)
    lw v0, 0x8(s5)
    sw v0, 0xA8(sp)
    sw v1, 0x8(s5)
    lw v1, 0xA4(sp)
    lw v0, 0x4(s5)
    sw v0, 0xA4(sp)
    sw v1, 0x4(s5)
    addiu a0, sp, 0xA0
L0027C704:
    jal func_0027C7B0
    addiu a1, zero, -0x1
L0027C70C:
    ld ra, 0x90(sp)
L0027C710:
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
    addiu sp, sp, 0xD0
}
#pragma schedule on

