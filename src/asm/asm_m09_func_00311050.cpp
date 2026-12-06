/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BF0(void);
extern "C" void BasicString_ReplaceRange(void);
extern "C" void func_002CE8A0(void);
extern "C" void func_003120D0(void);
extern "C" void func_00312190(void);
extern "C" void func_003122C0(void);
extern "C" void func_00312420(void);
extern "C" void func_00539560(void);
extern "C" void func_0053BB10(void);
extern "C" void func_0053BD90(void);
extern "C" void func_0053BE30(void);
#pragma schedule off
extern "C" asm void func_00311050(void) {
    addiu sp, sp, -0x90
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    ld s0, 0x28(a0)
    jal func_00539560
    daddu a0, zero, zero
    beql v0, zero, L003110A8
    daddu a1, s3, zero
    daddu a0, s2, zero
    daddu a3, s1, zero
    addiu a1, zero, 0x30
    jal func_00312190
    addiu a2, zero, 0x2E
    b L00311594
    ld ra, 0x40(sp)
    daddu a1, s3, zero
L003110A8:
    jal func_0053BB10
    addiu a0, sp, 0x50
    lh v1, 0x5C(sp)
    daddu v0, s0, v1
    daddiu v0, v0, 0x1
    dsll32 a2, v0, 0
    dsra32 a2, a2, 0
    bgez a2, L00311100
    sw v1, 0x8C(sp)
    daddu a0, s2, zero
    daddu a3, s1, zero
    addiu a1, zero, 0x30
    jal func_00312190
    addiu a2, zero, 0x2E
    lw v1, 0x50(sp)
    andi v1, v1, 0x1
    beqz v1, L00311590
    nop
    jal func_000D6BF0
    lw a0, 0x58(sp)
    b L00311590
    nop
L00311100:
    bnel a2, zero, L00311230
    addiu a0, sp, 0x70
    addiu v0, zero, -0x1
    bnel v1, v0, L00311178
    daddu a0, s1, zero
    addiu a0, sp, 0x50
    jal func_0053BD90
    daddu a1, zero, zero
    addiu v1, zero, 0x1
    bnel v0, v1, L00311144
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_003120D0
    addiu a1, zero, 0x31
    b L00311150
    lhu v1, 0x38(s2)
    daddu a0, s1, zero
L00311144:
    jal func_003120D0
    addiu a1, zero, 0x30
    lhu v1, 0x38(s2)
L00311150:
    andi v1, v1, 0x400
    andi v1, v1, 0xFFFF
    beql v1, zero, L00311210
    lw v1, 0x50(sp)
    daddu a0, s1, zero
    jal func_00312420
    addiu a1, zero, 0x2E
    b L0031120C
    nop
    daddu a0, s1, zero
L00311178:
    jal func_003120D0
    addiu a1, zero, 0x30
    daddu a0, s1, zero
    jal func_00312420
    addiu a1, zero, 0x2E
    lw a0, 0x8C(sp)
    slti at, a0, -0x2
    beql at, zero, L003111D8
    addiu a0, sp, 0x50
    lw v0, 0x0(s1)
    addiu v1, zero, -0x2
    andi v0, v0, 0x1
    beqz v0, L003111B8
    subu a3, v1, a0
    b L003111C4
    lw a1, 0x4(s1)
L003111B8:
    lbu v0, 0x0(s1)
    dsll32 v0, v0, 24
    dsrl32 a1, v0, 25
L003111C4:
    daddu a0, s1, zero
    daddu a2, zero, zero
    jal func_002CE8A0
    addiu t0, zero, 0x30
    addiu a0, sp, 0x50
L003111D8:
    jal func_0053BD90
    daddu a1, zero, zero
    addiu v1, zero, 0x1
    bnel v0, v1, L00311204
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_00312420
    addiu a1, zero, 0x31
    b L0031120C
    nop
    daddu a0, s1, zero
L00311204:
    jal func_00312420
    addiu a1, zero, 0x30
L0031120C:
    lw v1, 0x50(sp)
L00311210:
    andi v1, v1, 0x1
    beqz v1, L00311590
    nop
    jal func_000D6BF0
    lw a0, 0x58(sp)
    b L00311590
    nop
    addiu a0, sp, 0x70
L00311230:
    addiu a1, sp, 0x50
    jal func_0053BE30
    addiu a3, sp, 0x8C
    lw v0, 0x70(sp)
    andi v0, v0, 0x1
    beql v0, zero, L00311258
    addiu v1, sp, 0x71
    b L00311258
    lw v1, 0x78(sp)
    addiu v1, sp, 0x71
L00311258:
    bnel v0, zero, L00311278
    lw a0, 0x78(sp)
    lbu v0, 0x70(sp)
    addiu a0, sp, 0x71
    dsll32 v0, v0, 24
    b L0031127C
    dsrl32 v0, v0, 25
    lw a0, 0x78(sp)
L00311278:
    lw v0, 0x74(sp)
L0031127C:
    addu a2, a0, v0
    dsll32 a1, v1, 0
    dsra32 a1, a1, 0
    daddu a0, s1, zero
    jal func_003122C0
    daddu a3, zero, zero
    lw v1, 0x8C(sp)
    daddu v0, s0, v1
    daddiu v0, v0, 0x1
    dsll32 a0, v0, 0
    bgez v1, L003114CC
    dsra32 a0, a0, 0
    addiu v1, sp, 0x60
    daddu a0, zero, zero
L003112B4:
    sll v0, a0, 2
    addu v0, v1, v0
    addiu a0, a0, 0x1
    sw zero, 0x0(v0)
    sltiu v0, a0, 0x3
    bnez v0, L003112B4
    nop
    addiu a0, sp, 0x60
    jal func_003120D0
    addiu a1, zero, 0x30
    addiu a0, sp, 0x60
    jal func_00312420
    addiu a1, zero, 0x2E
    lw a0, 0x8C(sp)
    slti at, a0, -0x1
    beql at, zero, L00311334
    lw v0, 0x60(sp)
    lw v0, 0x60(sp)
    addiu v1, zero, -0x1
    andi v0, v0, 0x1
    beqz v0, L00311314
    subu a3, v1, a0
    b L00311320
    lw a1, 0x64(sp)
L00311314:
    lbu v0, 0x60(sp)
    dsll32 v0, v0, 24
    dsrl32 a1, v0, 25
L00311320:
    addiu a0, sp, 0x60
    daddu a2, zero, zero
    jal func_002CE8A0
    addiu t0, zero, 0x30
    lw v0, 0x60(sp)
L00311334:
    andi v0, v0, 0x1
    beql v0, zero, L0031134C
    lbu v0, 0x60(sp)
    b L00311354
    lw a1, 0x64(sp)
    lbu v0, 0x60(sp)
L0031134C:
    dsll32 v0, v0, 24
    dsrl32 a1, v0, 25
L00311354:
    lw v0, 0x0(s1)
    andi v0, v0, 0x1
    bnel v0, zero, L0031137C
    lw a3, 0x8(s1)
    lbu v0, 0x0(s1)
    addiu a3, s1, 0x1
    dsll32 v0, v0, 24
    b L00311380
    dsrl32 v0, v0, 25
    lw a3, 0x8(s1)
L0031137C:
    lw v0, 0x4(s1)
L00311380:
    lb t1, 0x80(sp)
    addu t0, a3, v0
    addiu a0, sp, 0x60
    jal BasicString_ReplaceRange
    daddu a2, zero, zero
    lw v1, 0x0(s1)
    andi v1, v1, 0x1
    sltu a0, zero, v1
    bnez a0, L003113D4
    nop
    lw v1, 0x60(sp)
    andi v1, v1, 0x1
    bnez v1, L003113D4
    nop
    lwc1 $f2, 0x60(sp)
    lwc1 $f1, 0x64(sp)
    lwc1 $f0, 0x68(sp)
    swc1 $f2, 0x0(s1)
    swc1 $f1, 0x4(s1)
    b L00311430
    swc1 $f0, 0x8(s1)
L003113D4:
    beql a0, zero, L003113E8
    lbu v0, 0x0(s1)
    b L003113F0
    lw a2, 0x4(s1)
    lbu v0, 0x0(s1)
L003113E8:
    dsll32 v0, v0, 24
    dsrl32 a2, v0, 25
L003113F0:
    lw v0, 0x60(sp)
    andi v0, v0, 0x1
    bnel v0, zero, L00311418
    lw a3, 0x68(sp)
    lbu v0, 0x60(sp)
    addiu a3, sp, 0x61
    dsll32 v0, v0, 24
    b L0031141C
    dsrl32 v0, v0, 25
    lw a3, 0x68(sp)
L00311418:
    lw v0, 0x64(sp)
L0031141C:
    lb t1, 0x7C(sp)
    addu t0, a3, v0
    daddu a0, s1, zero
    jal BasicString_ReplaceRange
    daddu a1, zero, zero
L00311430:
    lw v1, 0x60(sp)
    andi v1, v1, 0x1
    beql v1, zero, L0031144C
    lbu v1, 0x60(sp)
    b L00311454
    lw v1, 0x64(sp)
    lbu v1, 0x60(sp)
L0031144C:
    dsll32 v1, v1, 24
    dsrl32 v1, v1, 25
L00311454:
    dsll32 a0, v1, 0
    dsrl32 a0, a0, 0
    daddiu v1, s0, 0x2
    dsubu a0, v1, a0
    addiu v1, zero, 0x1
    bnel a0, v1, L00311480
    lw v1, 0x60(sp)
    daddu a0, s1, zero
    jal func_00312420
    addiu a1, zero, 0x30
    lw v1, 0x60(sp)
L00311480:
    andi v1, v1, 0x1
    beql v1, zero, L00311498
    lw v1, 0x70(sp)
    jal func_000D6BF0
    lw a0, 0x68(sp)
    lw v1, 0x70(sp)
L00311498:
    andi v1, v1, 0x1
    beql v1, zero, L003114B0
    lw v1, 0x50(sp)
    jal func_000D6BF0
    lw a0, 0x78(sp)
    lw v1, 0x50(sp)
L003114B0:
    andi v1, v1, 0x1
    beqz v1, L00311590
    nop
    jal func_000D6BF0
    lw a0, 0x58(sp)
    b L00311590
    nop
L003114CC:
    lw v0, 0x0(s1)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    xori v0, v0, 0x1
    andi v1, v0, 0xFF
    beql v1, zero, L003114FC
    lw v0, 0x4(s1)
    lbu v0, 0x0(s1)
    dsll32 v0, v0, 24
    b L003114FC
    dsrl32 v0, v0, 25
    lw v0, 0x4(s1)
L003114FC:
    beqz v1, L00311514
    subu a3, a0, v0
    lbu v0, 0x0(s1)
    dsll32 v0, v0, 24
    b L00311518
    dsrl32 a1, v0, 25
L00311514:
    lw a1, 0x4(s1)
L00311518:
    daddu a0, s1, zero
    daddu a2, zero, zero
    jal func_002CE8A0
    addiu t0, zero, 0x30
    lhu v1, 0x38(s2)
    andi v1, v1, 0x400
    andi v1, v1, 0xFFFF
    bnel v1, zero, L00311548
    lw v0, 0x8C(sp)
    blezl s0, L00311564
    lw v1, 0x70(sp)
    lw v0, 0x8C(sp)
L00311548:
    daddu a0, s1, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x1
    addiu t0, zero, 0x2E
    jal func_002CE8A0
    addiu a1, v0, 0x1
    lw v1, 0x70(sp)
L00311564:
    andi v1, v1, 0x1
    beql v1, zero, L0031157C
    lw v1, 0x50(sp)
    jal func_000D6BF0
    lw a0, 0x78(sp)
    lw v1, 0x50(sp)
L0031157C:
    andi v1, v1, 0x1
    beqz v1, L00311590
    nop
    jal func_000D6BF0
    lw a0, 0x58(sp)
L00311590:
    ld ra, 0x40(sp)
L00311594:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

