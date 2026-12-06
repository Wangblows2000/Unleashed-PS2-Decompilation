/* ASM FALLBACK: 4 C attempts did not reproduce the original (capacity reload and register allocation in vector insert) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void Vec3Vector_InsertFill(void) {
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
    beqz s1, L000DC604
    daddu s0, a3, zero
    lui at, 0x1555
    ori at, at, 0x5556
    sltu at, s1, at
    beqz at, L000DC254
    nop
    lui v1, 0x1555
    lw a0, 0x4(s3)
    ori v1, v1, 0x5555
    subu v1, v1, s1
    sltu at, v1, a0
    beql at, zero, L000DC278
    lw a1, 0x4(s3)
L000DC254:
    lui v0, 0x78
    lui a1, 0x7A
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x6A10
    jal func_0067B560
    nop
    lw a1, 0x4(s3)
L000DC278:
    lw v1, 0x0(s3)
    addu a0, a1, s1
    sltu at, v1, a0
    bnel at, zero, L000DC440
    lw s5, 0x0(s3)
    sll a0, a1, 1
    lw v1, 0x8(s3)
    addu a1, a0, a1
    sll a1, a1, 2
    addiu a0, zero, 0xC
    addu v1, v1, a1
    subu a1, v1, s2
    div a1, a0
    mflo a1
    sltu at, a1, s1
    beql at, zero, L000DC354
    sll a0, s1, 1
    b L000DC2F8
    daddu a2, v1, zero
L000DC2C4:
    beql a2, zero, L000DC2E8
    lw a0, 0x4(s3)
    lwc1 $f2, 0x0(s0)
    lwc1 $f1, 0x4(s0)
    lwc1 $f0, 0x8(s0)
    swc1 $f2, 0x0(a2)
    swc1 $f1, 0x4(a2)
    swc1 $f0, 0x8(a2)
    lw a0, 0x4(s3)
L000DC2E8:
    addiu a2, a2, 0xC
    addiu s1, s1, -0x1
    addiu a0, a0, 0x1
    sw a0, 0x4(s3)
L000DC2F8:
    sltu at, a1, s1
    bnez at, L000DC2C4
    nop
    b L000DC340
    daddu a1, s2, zero
L000DC30C:
    beql a2, zero, L000DC330
    lw a0, 0x4(s3)
    lwc1 $f2, 0x0(a1)
    lwc1 $f1, 0x4(a1)
    lwc1 $f0, 0x8(a1)
    swc1 $f2, 0x0(a2)
    swc1 $f1, 0x4(a2)
    swc1 $f0, 0x8(a2)
    lw a0, 0x4(s3)
L000DC330:
    addiu a1, a1, 0xC
    addiu a2, a2, 0xC
    addiu a0, a0, 0x1
    sw a0, 0x4(s3)
L000DC340:
    sltu a0, a1, v1
    bnez a0, L000DC30C
    nop
    b L000DC40C
    nop
L000DC354:
    daddu a3, v1, zero
    addu a0, a0, s1
    sll a2, a0, 2
    b L000DC39C
    subu t0, v1, a2
L000DC368:
    beql a3, zero, L000DC38C
    lw a0, 0x4(s3)
    lwc1 $f2, 0x0(t0)
    lwc1 $f1, 0x4(t0)
    lwc1 $f0, 0x8(t0)
    swc1 $f2, 0x0(a3)
    swc1 $f1, 0x4(a3)
    swc1 $f0, 0x8(a3)
    lw a0, 0x4(s3)
L000DC38C:
    addiu t0, t0, 0xC
    addiu a3, a3, 0xC
    addiu a0, a0, 0x1
    sw a0, 0x4(s3)
L000DC39C:
    sltu a0, t0, v1
    bnez a0, L000DC368
    nop
    subu a1, a1, s1
    sll a0, a1, 1
    addu a0, a0, a1
    sll a1, a0, 2
    subu a0, v1, a1
    sltu at, s0, a0
    bnel at, zero, L000DC400
    addu a1, s2, a1
    sltu at, s0, v1
    beqz at, L000DC3D8
    nop
    addu s0, s0, a2
L000DC3D8:
    addu a1, s2, a1
    b L000DC400
    nop
L000DC3E4:
    addiu v1, v1, -0xC
    lbu a0, 0x0(a1)
    sb a0, 0x0(v1)
    lw a0, 0x4(a1)
    sw a0, 0x4(v1)
    lw a0, 0x8(a1)
    sw a0, 0x8(v1)
L000DC400:
    sltu at, s2, a1
    bnel at, zero, L000DC3E4
    addiu a1, a1, -0xC
L000DC40C:
    b L000DC430
    nop
L000DC414:
    addiu s1, s1, -0x1
    sb v1, 0x0(s2)
    lw v1, 0x4(s0)
    sw v1, 0x4(s2)
    lw v1, 0x8(s0)
    sw v1, 0x8(s2)
    addiu s2, s2, 0xC
L000DC430:
    bnel s1, zero, L000DC414
    lbu v1, 0x0(s0)
    b L000DC608
    ld ra, 0x60(sp)
L000DC440:
    sw zero, 0x70(sp)
    sw zero, 0x74(sp)
    beqz s5, L000DC458
    sw zero, 0x78(sp)
    b L000DC460
    lui v0, 0x1555
L000DC458:
    addiu s5, zero, 0x1
    lui v0, 0x1555
L000DC460:
    b L000DC47C
    ori v0, v0, 0x5555
L000DC468:
    ori at, at, 0xAAAA
    sltu at, s5, at
    beql at, zero, L000DC47C
    daddu s5, v0, zero
    sll s5, s5, 1
L000DC47C:
    sltu at, s5, a0
    bnel at, zero, L000DC468
    lui at, 0xAAA
    sll v0, s5, 1
    addu v0, v0, s5
    jal func_000D6BD0
    sll a0, v0, 2
    daddu s4, v0, zero
    bnel s4, zero, L000DC4C8
    lw a0, 0x4(s3)
    lui v0, 0x78
    lui a1, 0x7A
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x6A30
    jal func_0067B560
    nop
    lw a0, 0x4(s3)
L000DC4C8:
    lw a1, 0x8(s3)
    sw s5, 0x70(sp)
    sll v1, a0, 1
    sw s4, 0x78(sp)
    addu v1, v1, a0
    sll v1, v1, 2
    b L000DC51C
    addu a0, a1, v1
L000DC4E8:
    beql s4, zero, L000DC50C
    lw v1, 0x74(sp)
    lwc1 $f2, 0x0(a1)
    lwc1 $f1, 0x4(a1)
    lwc1 $f0, 0x8(a1)
    swc1 $f2, 0x0(s4)
    swc1 $f1, 0x4(s4)
    swc1 $f0, 0x8(s4)
    lw v1, 0x74(sp)
L000DC50C:
    addiu a1, a1, 0xC
    addiu s4, s4, 0xC
    addiu v1, v1, 0x1
    sw v1, 0x74(sp)
L000DC51C:
    sltu v1, a1, s2
    bnez v1, L000DC4E8
    nop
    b L000DC564
    nop
L000DC530:
    beql s4, zero, L000DC554
    lw v1, 0x74(sp)
    lwc1 $f2, 0x0(s0)
    lwc1 $f1, 0x4(s0)
    lwc1 $f0, 0x8(s0)
    swc1 $f2, 0x0(s4)
    swc1 $f1, 0x4(s4)
    swc1 $f0, 0x8(s4)
    lw v1, 0x74(sp)
L000DC554:
    addiu s4, s4, 0xC
    addiu s1, s1, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x74(sp)
L000DC564:
    bnez s1, L000DC530
    nop
    b L000DC5AC
    sltu v1, a1, a0
L000DC574:
    beql s4, zero, L000DC598
    lw v1, 0x74(sp)
    lwc1 $f2, 0x0(a1)
    lwc1 $f1, 0x4(a1)
    lwc1 $f0, 0x8(a1)
    swc1 $f2, 0x0(s4)
    swc1 $f1, 0x4(s4)
    swc1 $f0, 0x8(s4)
    lw v1, 0x74(sp)
L000DC598:
    addiu a1, a1, 0xC
    addiu s4, s4, 0xC
    addiu v1, v1, 0x1
    sw v1, 0x74(sp)
    sltu v1, a1, a0
L000DC5AC:
    bnez v1, L000DC574
    nop
    addiu v1, sp, 0x70
    beql v1, s3, L000DC5F4
    lw a0, 0x78(sp)
    lw a2, 0x70(sp)
    lw v1, 0x0(s3)
    lw a1, 0x78(sp)
    lw a0, 0x74(sp)
    sw v1, 0x70(sp)
    sw a2, 0x0(s3)
    lw v1, 0x8(s3)
    sw v1, 0x78(sp)
    sw a1, 0x8(s3)
    lw v1, 0x4(s3)
    sw a0, 0x4(s3)
    sw v1, 0x74(sp)
    lw a0, 0x78(sp)
L000DC5F4:
    beqz a0, L000DC604
    sw zero, 0x74(sp)
    jal func_000D6BF0
    nop
L000DC604:
    ld ra, 0x60(sp)
L000DC608:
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
/* Vec3Vector_InsertFill was func_000DC1F0 (address 0x000DC1F0); evidence: analysis/naming/names.csv */
