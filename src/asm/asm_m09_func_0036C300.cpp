/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D0230(void);
extern "C" void func_0010CF00(void);
extern "C" void func_0010D210(void);
extern "C" void func_0010D4A0(void);
extern "C" void func_0010D8D0(void);
extern "C" void func_00320790(void);
extern "C" void func_003207B0(void);
extern "C" void func_0036BF40(void);
extern "C" void func_0036C110(void);
extern "C" void func_0036D350(void);
extern "C" void func_00420340(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0036C300(void) {
    addiu sp, sp, -0x70
    lui v1, 0x76
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x4E8(v1)
    slt v1, s3, v1
    bnez v1, L0036C7D4
    daddu s2, a2, zero
    lui v1, 0x76
    lw v1, 0x4EC(v1)
    slt at, v1, s3
    beqz at, L0036C354
    nop
    b L0036C7D8
    ld ra, 0x50(sp)
L0036C354:
    lui v1, 0x76
    lw v1, 0x4F4(v1)
    slt v1, s2, v1
    bnez v1, L0036C7D4
    nop
    lui v1, 0x76
    lw v1, 0x4F8(v1)
    slt at, v1, s2
    beql at, zero, L0036C388
    daddu s1, zero, zero
    b L0036C7D4
    nop
    daddu s1, zero, zero
L0036C388:
    jal func_00420340
    nop
    jal func_00420340
    lw s0, 0x369C(v0)
    lw v1, 0x36A0(v0)
    sltiu at, v1, 0x11
    beql at, zero, L0036C40C
    sltiu at, s2, 0x11
    lui a0, 0x7F
    sll v1, v1, 2
    addiu a0, a0, -0x44C0
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    b L0036C408
    addiu s1, s1, 0x2
    addiu v1, zero, 0xC
    beql s0, v1, L0036C408
    addiu s1, s1, 0x2
    addiu v1, zero, 0xB
    beq s0, v1, L0036C404
    nop
    addiu v1, zero, 0xA
    beq s0, v1, L0036C404
    nop
    addiu v1, zero, 0x9
    beq s0, v1, L0036C404
    nop
    b L0036C408
    nop
L0036C404:
    addiu s1, s1, 0x2
L0036C408:
    sltiu at, s2, 0x11
L0036C40C:
    beqz at, L0036C474
    nop
    lui a0, 0x7F
    sll v1, s2, 2
    addiu a0, a0, -0x4510
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    b L0036C474
    addiu s1, s1, 0x1
    addiu v1, zero, 0xC
    beql s3, v1, L0036C474
    addiu s1, s1, 0x1
    addiu v1, zero, 0xB
    beq s3, v1, L0036C470
    nop
    addiu v1, zero, 0xA
    beq s3, v1, L0036C470
    nop
    addiu v1, zero, 0x9
    beq s3, v1, L0036C470
    nop
    b L0036C474
    nop
L0036C470:
    addiu s1, s1, 0x1
L0036C474:
    lui v1, 0x76
    lw v1, 0x4E8(v1)
    slt v1, s3, v1
    bnel v1, zero, L0036C4DC
    lbu v1, -0x4BB4(gp)
    lui v1, 0x76
    lw v1, 0x4EC(v1)
    slt v1, v1, s3
    bnez v1, L0036C4D8
    nop
    lui v1, 0x76
    lw v1, 0x4F4(v1)
    slt v1, s2, v1
    bnez v1, L0036C4D8
    nop
    lui v1, 0x76
    lw v1, 0x4F8(v1)
    slt v1, v1, s2
    bnez v1, L0036C4D8
    nop
    jal func_00420340
    nop
    jal func_00420340
    sw s3, 0x369C(v0)
    sw s2, 0x36A0(v0)
L0036C4D8:
    lbu v1, -0x4BB4(gp)
L0036C4DC:
    bnez v1, L0036C7D4
    nop
    addiu v1, zero, 0x2
    beql s1, v1, L0036C6CC
    lui v0, 0x1
    addiu v1, zero, 0x3
    beql s1, v1, L0036C51C
    daddu a0, s4, zero
    addiu v1, zero, 0x1
    beq s1, v1, L0036C518
    nop
    beqz s1, L0036C7D4
    nop
    b L0036C7D4
    nop
L0036C518:
    daddu a0, s4, zero
L0036C51C:
    addiu a1, sp, 0x68
    addiu a2, sp, 0x6E
    daddu a3, s3, zero
    daddu t0, s2, zero
    jal func_0036C110
    sh zero, 0x6E(sp)
    lhu a0, 0x6E(sp)
    beql a0, zero, L0036C580
    daddu a2, s3, zero
    lui v0, 0x1
    addiu v1, zero, 0x4
    addu v0, s4, v0
    jal func_0010CF00
    sw v1, -0x5FF4(v0)
    andi a1, v0, 0xFFFF
    addiu v0, zero, 0x6D
    bne a1, v0, L0036C568
    nop
    daddiu a1, zero, 0x6C
L0036C568:
    lui a0, 0x88
    jal func_0010D8D0
    addiu a0, a0, -0x850
    b L0036C7D4
    nop
    daddu a2, s3, zero
L0036C580:
    daddu a3, s2, zero
    daddu a0, s4, zero
    jal func_0036BF40
    addiu a1, sp, 0x68
    lui a0, 0x88
    daddu a1, zero, zero
    jal func_0010D4A0
    addiu a0, a0, -0x850
    lw a1, 0x68(sp)
    lui a0, 0x88
    jal func_0010D210
    addiu a0, a0, -0x850
    lui v0, 0x1
    addiu a0, zero, 0x4
    addu v0, s4, v0
    addiu v1, zero, 0x6
    beq a0, v1, L0036C5D0
    sw a0, -0x5FF4(v0)
    b L0036C644
    lw v0, -0x5368(gp)
L0036C5D0:
    jal func_0036D350
    daddu a0, s4, zero
    addiu v1, zero, 0x1
    beq v0, v1, L0036C640
    nop
    lui v0, 0x76
    lw v0, 0x4E8(v0)
    slti at, v0, 0x9
    beqz at, L0036C640
    nop
    lui v0, 0x76
    lw v0, 0x4EC(v0)
    slti v0, v0, 0x8
    bnez v0, L0036C640
    nop
    lui v0, 0x76
    lw v0, 0x4F4(v0)
    bgtz v0, L0036C640
    nop
    lui v0, 0x76
    lw v0, 0x4F8(v0)
    bltz v0, L0036C640
    nop
    jal func_00420340
    addiu s0, zero, 0x8
    jal func_00420340
    sw s0, 0x369C(v0)
    sw zero, 0x36A0(v0)
L0036C640:
    lw v0, -0x5368(gp)
L0036C644:
    bnel v0, zero, L0036C698
    lw v0, -0x5368(gp)
    lb v0, -0x536C(gp)
    bnez v0, L0036C688
    nop
    lui a0, 0x87
    jal func_000D0230
    addiu a0, a0, 0x4500
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x89
    addiu a0, a0, 0x4500
    addiu a1, a1, 0x2D0
    jal func_00539F80
    addiu a2, a2, 0xC18
    addiu v0, zero, 0x1
    sb v0, -0x536C(gp)
L0036C688:
    lui v0, 0x87
    addiu v0, v0, 0x4500
    sw v0, -0x5368(gp)
    lw v0, -0x5368(gp)
L0036C698:
    addiu v1, zero, 0xF
    jal func_003207B0
    sw v1, 0x2C(v0)
    beqz v0, L0036C7D4
    nop
    jal func_003207B0
    nop
    daddu a0, v0, zero
    jal func_00320790
    addiu a1, zero, 0xF
    b L0036C7D4
    nop
    lui v0, 0x1
L0036C6CC:
    addiu v1, zero, 0x6
    addu v0, s4, v0
    beq v1, v1, L0036C6E4
    sw v1, -0x5FF4(v0)
    b L0036C758
    lw v0, -0x5368(gp)
L0036C6E4:
    jal func_0036D350
    daddu a0, s4, zero
    addiu v1, zero, 0x1
    beq v0, v1, L0036C754
    nop
    lui v0, 0x76
    lw v0, 0x4E8(v0)
    slti at, v0, 0x9
    beqz at, L0036C754
    nop
    lui v0, 0x76
    lw v0, 0x4EC(v0)
    slti v0, v0, 0x8
    bnez v0, L0036C754
    nop
    lui v0, 0x76
    lw v0, 0x4F4(v0)
    bgtz v0, L0036C754
    nop
    lui v0, 0x76
    lw v0, 0x4F8(v0)
    bltz v0, L0036C754
    nop
    jal func_00420340
    addiu s0, zero, 0x8
    jal func_00420340
    sw s0, 0x369C(v0)
    sw zero, 0x36A0(v0)
L0036C754:
    lw v0, -0x5368(gp)
L0036C758:
    bnel v0, zero, L0036C7AC
    lw v0, -0x5368(gp)
    lb v0, -0x536C(gp)
    bnez v0, L0036C79C
    nop
    lui a0, 0x87
    jal func_000D0230
    addiu a0, a0, 0x4500
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x89
    addiu a0, a0, 0x4500
    addiu a1, a1, 0x2D0
    jal func_00539F80
    addiu a2, a2, 0xC18
    addiu v0, zero, 0x1
    sb v0, -0x536C(gp)
L0036C79C:
    lui v0, 0x87
    addiu v0, v0, 0x4500
    sw v0, -0x5368(gp)
    lw v0, -0x5368(gp)
L0036C7AC:
    addiu v1, zero, 0xF
    jal func_003207B0
    sw v1, 0x2C(v0)
    beqz v0, L0036C7D4
    nop
    jal func_003207B0
    nop
    daddu a0, v0, zero
    jal func_00320790
    addiu a1, zero, 0xF
L0036C7D4:
    ld ra, 0x50(sp)
L0036C7D8:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

