/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BF0(void);
extern "C" void func_000FE5C0(void);
extern "C" void func_002CE8A0(void);
extern "C" void func_003120D0(void);
extern "C" void func_003122C0(void);
extern "C" void func_00312420(void);
extern "C" void func_00539560(void);
extern "C" void func_0053BB10(void);
extern "C" void func_0053BE30(void);
#pragma schedule off
extern "C" asm void func_003115B0(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lhu v0, 0x38(a0)
    andi v0, v0, 0x4000
    andi v0, v0, 0xFFFF
    beqz v0, L003115F0
    daddu s2, a1, zero
    b L003115F4
    addiu v0, zero, 0x45
L003115F0:
    addiu v0, zero, 0x65
L003115F4:
    ld s0, 0x28(s4)
    dsll32 s1, v0, 24
    daddu a0, zero, zero
    daddu a1, s2, zero
    jal func_00539560
    dsra32 s1, s1, 24
    beql v0, zero, L003116DC
    daddu a1, s2, zero
    daddu a0, s3, zero
    jal func_003120D0
    addiu a1, zero, 0x30
    lhu v0, 0x38(s4)
    andi v0, v0, 0x400
    andi v0, v0, 0xFFFF
    bnel v0, zero, L00311640
    daddu a0, s3, zero
    blez s0, L00311648
    nop
    daddu a0, s3, zero
L00311640:
    jal func_00312420
    addiu a1, zero, 0x2E
L00311648:
    blezl s0, L0031168C
    daddu a1, s1, zero
    lw v0, 0x0(s3)
    andi v0, v0, 0x1
    beql v0, zero, L00311668
    lbu v0, 0x0(s3)
    b L00311670
    lw a1, 0x4(s3)
L00311668:
    dsll32 v0, v0, 24
    dsrl32 a1, v0, 25
L00311670:
    dsll32 a3, s0, 0
    daddu a0, s3, zero
    dsra32 a3, a3, 0
    daddu a2, zero, zero
    jal func_002CE8A0
    addiu t0, zero, 0x30
    daddu a1, s1, zero
L0031168C:
    jal func_00312420
    daddu a0, s3, zero
    daddu a0, s3, zero
    jal func_00312420
    addiu a1, zero, 0x2B
    lw v0, 0x0(s3)
    andi v0, v0, 0x1
    beql v0, zero, L003116B8
    lbu v0, 0x0(s3)
    b L003116C0
    lw a1, 0x4(s3)
L003116B8:
    dsll32 v0, v0, 24
    dsrl32 a1, v0, 25
L003116C0:
    daddu a0, s3, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x2
    jal func_002CE8A0
    addiu t0, zero, 0x30
    b L003119F0
    daddu v0, zero, zero
L003116DC:
    jal func_0053BB10
    addiu a0, sp, 0x60
    daddiu v0, s0, 0x1
    addiu a0, sp, 0x70
    dsll32 a2, v0, 0
    addiu a1, sp, 0x60
    dsra32 a2, a2, 0
    jal func_0053BE30
    addiu a3, sp, 0xAC
    lw v0, 0x70(sp)
    andi v0, v0, 0x1
    beql v0, zero, L00311714
    addiu v1, sp, 0x71
    lw v1, 0x78(sp)
L00311714:
    bnel v0, zero, L00311730
    lw a0, 0x78(sp)
    lbu v0, 0x70(sp)
    addiu a0, sp, 0x71
    dsll32 v0, v0, 24
    b L00311734
    dsrl32 v0, v0, 25
L00311730:
    lw v0, 0x74(sp)
L00311734:
    addu a2, a0, v0
    dsll32 a1, v1, 0
    dsra32 a1, a1, 0
    daddu a0, s3, zero
    jal func_003122C0
    daddu a3, zero, zero
    lhu v0, 0x38(s4)
    lw s2, 0xAC(sp)
    andi v0, v0, 0x400
    andi v0, v0, 0xFFFF
    bnez v0, L0031176C
    daddu a2, zero, zero
    blezl s0, L0031179C
    lw v0, 0x0(s3)
L0031176C:
    lw v0, 0x0(s3)
    andi v0, v0, 0x1
    beql v0, zero, L00311780
    addiu v0, s3, 0x1
    lw v0, 0x8(s3)
L00311780:
    addiu a2, v0, 0x1
    addiu a0, sp, 0xA0
    daddu a1, s3, zero
    jal func_000FE5C0
    addiu a3, zero, 0x2E
    daddiu a2, zero, 0x1
    lw v0, 0x0(s3)
L0031179C:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    xori v0, v0, 0x1
    andi a1, v0, 0xFF
    beql a1, zero, L003117C0
    lw a0, 0x4(s3)
    lbu v0, 0x0(s3)
    dsll32 v0, v0, 24
    dsrl32 a0, v0, 25
L003117C0:
    daddiu v1, s0, 0x1
    andi v0, a2, 0xFF
    daddu v1, v1, v0
    dsll32 v0, a0, 0
    dsrl32 v0, v0, 0
    slt at, v0, v1
    beql at, zero, L00311834
    daddu a1, s1, zero
    beql a1, zero, L003117F4
    lw v0, 0x4(s3)
    lbu v0, 0x0(s3)
    dsll32 v0, v0, 24
    dsrl32 v0, v0, 25
L003117F4:
    dsll32 v0, v0, 0
    dsrl32 v0, v0, 0
    dsubu v0, v1, v0
    dsll32 a3, v0, 0
    beqz a1, L0031181C
    dsra32 a3, a3, 0
    lbu v0, 0x0(s3)
    dsll32 v0, v0, 24
    b L00311820
    dsrl32 a1, v0, 25
L0031181C:
    lw a1, 0x4(s3)
L00311820:
    daddu a0, s3, zero
    daddu a2, zero, zero
    jal func_002CE8A0
    addiu t0, zero, 0x30
    daddu a1, s1, zero
L00311834:
    jal func_00312420
    daddu a0, s3, zero
    lw v0, 0xAC(sp)
    bgezl v0, L00311864
    daddu a0, s3, zero
    daddu a0, s3, zero
    jal func_00312420
    addiu a1, zero, 0x2D
    lw v0, 0xAC(sp)
    negu v0, v0
    b L0031186C
    sw v0, 0xAC(sp)
L00311864:
    jal func_00312420
    addiu a1, zero, 0x2B
L0031186C:
    lw v0, 0xAC(sp)
    slti at, v0, 0xA
    beql at, zero, L003118A8
    lw v0, 0x0(s3)
    daddu a0, s3, zero
    jal func_00312420
    addiu a1, zero, 0x30
    lw v0, 0xAC(sp)
    daddu a0, s3, zero
    addiu v0, v0, 0x30
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    b L003119C0
    lw v0, 0x70(sp)
L003118A8:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    xori v0, v0, 0x1
    beql v0, zero, L003118FC
    lw s0, 0x4(s3)
    lbu v0, 0x0(s3)
    dsll32 v0, v0, 24
    b L003118FC
    dsrl32 s0, v0, 25
L003118CC:
    daddu a0, s3, zero
    div v0, v1
    mfhi v0
    addiu v0, v0, 0x30
    dsll32 a1, v0, 24
    jal func_00312420
    dsra32 a1, a1, 24
    lw v1, 0xAC(sp)
    addiu v0, zero, 0xA
    div v1, v0
    mflo v0
    sw v0, 0xAC(sp)
L003118FC:
    lw v0, 0xAC(sp)
    bgtzl v0, L003118CC
    addiu v1, zero, 0xA
    lw v0, 0x0(s3)
    andi v1, v0, 0x1
    bnel v1, zero, L0031192C
    lw a0, 0x8(s3)
    lbu v0, 0x0(s3)
    addiu a0, s3, 0x1
    dsll32 v0, v0, 24
    b L00311930
    dsrl32 v0, v0, 25
L0031192C:
    lw v0, 0x4(s3)
L00311930:
    beqz v1, L00311940
    addu v0, a0, v0
    b L00311944
    lw v1, 0x8(s3)
L00311940:
    addiu v1, s3, 0x1
L00311944:
    addu v1, v1, s0
    dsll32 a0, v0, 0
    sw v1, 0x98(sp)
    dsra32 a0, a0, 0
    lwc1 $f0, 0x98(sp)
    swc1 $f0, 0x90(sp)
    lw v1, 0x90(sp)
    xor v1, v1, a0
    sltiu v1, v1, 0x1
    xori v1, v1, 0x1
    beqz v1, L003119BC
    lw v0, 0x90(sp)
    b L003119A0
    dsll32 a0, a0, 0
L0031197C:
    dsll32 a1, a0, 0
    dsra32 a3, a3, 0
    dsra32 a1, a1, 0
    lb a2, 0x0(a3)
    addiu v0, a3, 0x1
    lb v1, 0x0(a1)
    sb v1, 0x0(a3)
    sb a2, 0x0(a1)
    dsll32 a0, a0, 0
L003119A0:
    dsll32 v1, v0, 0
    dsra32 a0, a0, 0
    dsra32 v1, v1, 0
    addiu a0, a0, -0x1
    sltu v1, v1, a0
    bnel v1, zero, L0031197C
    dsll32 a3, v0, 0
L003119BC:
    lw v0, 0x70(sp)
L003119C0:
    andi v0, v0, 0x1
    beql v0, zero, L003119D8
    lw v0, 0x60(sp)
    jal func_000D6BF0
    lw a0, 0x78(sp)
    lw v0, 0x60(sp)
L003119D8:
    andi v0, v0, 0x1
    beql v0, zero, L003119F0
    daddu v0, s2, zero
    jal func_000D6BF0
    lw a0, 0x68(sp)
    daddu v0, s2, zero
L003119F0:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

