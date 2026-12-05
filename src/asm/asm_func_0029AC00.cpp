/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_002485E0(void);
extern "C" void func_002495B0(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C260(void);
extern "C" void func_0024C2C0(void);
extern "C" void func_0024C300(void);
extern "C" void func_0024C3F0(void);
extern "C" void func_00252840(void);
extern "C" void func_0025FE00(void);
extern "C" void func_002600C0(void);
extern "C" void func_002676B0(void);
extern "C" void func_00273300(void);
extern "C" void func_00273470(void);
extern "C" void func_002735A0(void);
extern "C" void func_00273890(void);
extern "C" void func_0029B9B0(void);
extern "C" void func_0029BAB0(void);
extern "C" void func_002F1700(void);
extern "C" void func_003EB850(void);
extern "C" void func_003EB9F0(void);
extern "C" void func_003EBA40(void);
extern "C" void func_003ECEC0(void);
extern "C" void func_004E3970(void);
extern "C" void func_005395E0(void);
extern "C" void func_00688688(void);
#pragma schedule off
extern "C" asm void func_0029AC00(void) {
    addiu sp, sp, -0xB0
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lb v0, 0x33B4(a1)
    slt v0, zero, v0
    beqz v0, L0029AC58
    daddu s2, zero, zero
    lwc1 $f1, -0x7DE0(gp)
    lwc1 $f0, -0x6B54(gp)
    b L0029AC5C
    add.s $f20, $f1, $f0
L0029AC58:
    lwc1 $f20, -0x6B54(gp)
L0029AC5C:
    lw v0, 0xC(s4)
    beql v0, zero, L0029B200
    addiu v0, zero, 0x1
    lw v0, 0x424(s3)
    lb v0, 0x1(v0)
    xori v0, v0, 0x3
    sltu v0, zero, v0
    bnez v0, L0029AC98
    nop
    lwc1 $f1, 0x78(s4)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L0029B20C
    sb zero, 0x37E(s3)
L0029AC98:
    addiu v0, zero, 0x1
    b L0029B200
    nop
L0029ACA4:
    bnel v0, zero, L0029ACF8
    lw s0, 0x1B8(s4)
    lwc1 $f1, 0x78(s4)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1f L0029ACF4
    nop
    sw zero, 0x18(s4)
    addiu a0, s3, 0x33B0
    jal func_003ECEC0
    sw zero, 0x1BC(s4)
    lw v0, 0x424(s3)
    lb v0, 0x0(v0)
    sb v0, 0x71C(s4)
    sb zero, 0x71A(s4)
    sb zero, 0x71B(s4)
    sw zero, 0x1B4(s4)
    sw zero, 0x1B8(s4)
    sw zero, 0x78(s4)
L0029ACF4:
    lw s0, 0x1B8(s4)
L0029ACF8:
    beqz s0, L0029AD18
    daddu s1, zero, zero
    lw v0, 0x424(s3)
    lbu v0, 0x3(v0)
    bnel v0, zero, L0029AD1C
    lw s5, 0xC(s4)
    b L0029AD88
    addiu v0, zero, 0x1
L0029AD18:
    lw s5, 0xC(s4)
L0029AD1C:
    beql s5, zero, L0029AD44
    addiu s1, zero, 0x1
    jal func_00688688
    lwc1 $f12, 0x78(s4)
    daddu a0, v0, zero
    jal func_005395E0
    daddu a1, zero, zero
    beql v0, zero, L0029AD50
    lw a2, 0x424(s3)
    addiu s1, zero, 0x1
L0029AD44:
    sb s1, 0x46(s4)
    b L0029AD84
    sw zero, 0x78(s4)
L0029AD50:
    addiu v1, zero, 0x1
    lbu a2, 0x3(a2)
    bne a2, v1, L0029AD6C
    nop
    sb v1, 0x46(s4)
    b L0029AD84
    daddu s1, v1, zero
L0029AD6C:
    bnez s0, L0029AD7C
    nop
    b L0029AD84
    daddu s1, v1, zero
L0029AD7C:
    beql s5, zero, L0029B980
    ld ra, 0xA0(sp)
L0029AD84:
    addiu v0, zero, 0x1
L0029AD88:
    bnel s1, v0, L0029B200
    daddu v0, zero, zero
    lw v0, 0xC(s4)
    blez v0, L0029ADC4
    lb s5, 0x71A(s4)
    lw v0, 0x1B8(s4)
    bnel v0, zero, L0029ADC8
    lbu v0, 0x2720(s3)
    lw v0, 0x424(s3)
    lbu v0, 0x3(v0)
    bnel v0, zero, L0029ADC4
    lb s5, 0x71B(s4)
    addiu v0, s5, 0x1
    sb v0, 0x71B(s4)
    lb s5, 0x71B(s4)
L0029ADC4:
    lbu v0, 0x2720(s3)
L0029ADC8:
    beqz v0, L0029ADD8
    daddu s6, zero, zero
    ori v0, s6, 0x1
    andi s6, v0, 0xFF
L0029ADD8:
    lbu v0, 0x37E(s3)
    beql v0, zero, L0029ADF0
    lbu v1, 0x44(s4)
    ori v0, s6, 0x4
    andi s6, v0, 0xFF
    lbu v1, 0x44(s4)
L0029ADF0:
    addiu v0, zero, 0x1
    bnel v1, v0, L0029AE48
    lb v1, 0x71C(s4)
    ori v0, s6, 0x2
    daddu a0, s4, zero
    andi s6, v0, 0xFF
    jal func_0029BAB0
    daddu a1, s3, zero
    bnez v0, L0029AE44
    nop
    lw v0, 0xC(s4)
    bnez v0, L0029B208
    nop
    daddu a0, s4, zero
    addiu a1, zero, 0x3
    jal func_002676B0
    daddu a2, s3, zero
    jal func_002F1700
    lw a0, 0x424(s3)
    b L0029B97C
    nop
L0029AE44:
    lb v1, 0x71C(s4)
L0029AE48:
    addiu v0, zero, 0x1
    beql v1, v0, L0029AE60
    andi s7, v0, 0xFF
    beql v1, zero, L0029AE60
    daddiu s7, zero, 0x2
    daddiu s7, zero, 0x3
L0029AE60:
    lw v0, 0x424(s3)
    addiu s0, zero, 0x2
    lb v1, 0x0(v0)
    beql v1, s0, L0029AEA0
    addiu s1, zero, 0x3
    lw v0, 0x1B4(s4)
    beql v0, zero, L0029AE94
    addiu s1, zero, 0x1
    lw v0, 0x0(v0)
    bnel v0, s0, L0029AE9C
    daddu s1, s0, zero
    b L0029AE9C
    addiu s1, zero, 0x1
L0029AE94:
    bnel v1, s1, L0029AE9C
    daddu s1, s0, zero
L0029AE9C:
    addiu s0, zero, 0x1
L0029AEA0:
    lw v0, 0xC(s4)
    bnel v0, zero, L0029AEC8
    lbu a3, 0x2F10(s3)
    lwc1 $f12, 0x13F8(s3)
    mtc1 zero, $f13
    jal func_003EB9F0
    addiu a0, s4, 0x790
    sb zero, 0x49(s4)
    sb zero, 0x48(s4)
    lbu a3, 0x2F10(s3)
L0029AEC8:
    andi t2, s6, 0xFF
    lui t8, 0x7D
    andi t0, s7, 0xFF
    daddu t6, zero, zero
    andi t1, t2, 0x2
    addiu t8, t8, -0x3D60
    addiu a2, zero, 0x1
    b L0029B038
    addiu fp, zero, -0x1
L0029AEEC:
    daddu t4, zero, zero
    b L0029AFDC
    sllv t9, a2, s5
L0029AEF8:
    bnel t1, zero, L0029AF18
    lbu t3, 0x17(t5)
    lbu t3, 0x17(t5)
    andi v0, t3, 0x2
    beql v0, zero, L0029AF28
    andi v0, t3, 0x2
    b L0029AFDC
    addiu t5, t5, 0x28
L0029AF18:
    andi v0, t3, 0x42
    beqz v0, L0029AFD8
    nop
    andi v0, t3, 0x2
L0029AF28:
    beql v0, zero, L0029AF3C
    lbu v0, 0x14(t5)
    beqz t1, L0029AFD8
    nop
    lbu v0, 0x14(t5)
L0029AF3C:
    and v1, v0, t0
    beqz v1, L0029AFD8
    nop
    lbu v0, 0x8(t5)
    slt s6, a3, v0
    bnez s6, L0029AFD8
    nop
    andi s6, t4, 0xFF
    slt at, v0, s6
    bnez at, L0029AFD8
    nop
    lw s6, 0x1B4(s4)
    beql s6, zero, L0029AF88
    lw s6, 0x1B8(s4)
    lh s6, 0x6(s6)
    lh s7, 0x6(t5)
    beq s7, s6, L0029AFD8
    nop
    lw s6, 0x1B8(s4)
L0029AF88:
    beql s6, zero, L0029AFA4
    lw s6, 0x0(t5)
    lh s6, 0x6(s6)
    lh s7, 0x6(t5)
    beq s7, s6, L0029AFD8
    nop
    lw s6, 0x0(t5)
L0029AFA4:
    bne s6, s1, L0029AFD8
    nop
    and t7, t7, t9
    beqz t7, L0029AFD8
    nop
    beqz v1, L0029AFD8
    nop
    andi t3, t3, 0x7
    and v1, t3, t2
    bne t3, v1, L0029AFD8
    nop
    andi t4, v0, 0xFF
    daddu t6, t5, zero
L0029AFD8:
    addiu t5, t5, 0x28
L0029AFDC:
    lh t7, 0x4(t5)
    bne t7, fp, L0029AEF8
    nop
    bnez t6, L0029B040
    nop
    addiu v0, zero, 0x3
    bnel s1, v0, L0029B038
    addiu s0, s0, -0x1
    lw v1, 0x424(s3)
    lbu v0, 0x3(v1)
    bne v0, a2, L0029B034
    nop
    lb v0, 0x2(v1)
    beql v0, zero, L0029B030
    addiu s1, zero, 0x2
    beql v0, a2, L0029B028
    daddu s1, a2, zero
    b L0029B034
    daddu s0, zero, zero
L0029B028:
    b L0029B034
    addiu s5, s5, 0x1
L0029B030:
    addiu s5, s5, 0x1
L0029B034:
    addiu s0, s0, -0x1
L0029B038:
    bgtzl s0, L0029AEEC
    daddu t5, t8, zero
L0029B040:
    beql t6, zero, L0029B18C
    lw a2, 0x424(s3)
    lw a0, 0x1B4(s4)
    bnel a0, zero, L0029B060
    lw v1, 0x1B8(s4)
    sb zero, 0x45(s4)
    b L0029B09C
    addiu s2, zero, 0x1
L0029B060:
    bnel v1, zero, L0029B0A0
    lw v0, 0x1B8(s4)
    lw v0, 0x424(s3)
    lbu v0, 0x3(v0)
    beqz v0, L0029B09C
    nop
    lbu v0, 0x16(a0)
    addiu s2, zero, 0x1
    beql v0, s2, L0029B09C
    daddu s2, zero, zero
    bnez v1, L0029B098
    nop
    b L0029B09C
    nop
L0029B098:
    daddu s2, zero, zero
L0029B09C:
    lw v0, 0x1B8(s4)
L0029B0A0:
    bnel v0, zero, L0029B0C8
    sw t6, 0x1B8(s4)
    lbu v1, 0x44(s4)
    addiu v0, zero, 0x1
    bne v1, v0, L0029B0C4
    nop
    lbu v0, 0x4A(s4)
    addiu v0, v0, 0x1
    sb v0, 0x4A(s4)
L0029B0C4:
    sw t6, 0x1B8(s4)
L0029B0C8:
    lw v0, 0x1B4(s4)
    beqz v0, L0029B100
    daddu s0, zero, zero
    lbu a0, 0x15(v0)
    sll v1, a0, 2
    lw v0, 0x560(s3)
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    addiu s0, v0, 0x230
    lw v0, 0x240(v0)
    bnel v0, zero, L0029B104
    sb zero, 0x53(s4)
    daddu s0, zero, zero
L0029B100:
    sb zero, 0x53(s4)
L0029B104:
    lh v0, 0x4(t6)
    andi v0, v0, 0x1
    beqz v0, L0029B120
    nop
    addiu v0, zero, 0x1
    b L0029B170
    sb v0, 0x53(s4)
L0029B120:
    beql s0, zero, L0029B15C
    lw v1, 0x0(t6)
    jal func_002600C0
    addiu a0, s3, 0x860
    lwc1 $f1, 0x0(s0)
    c.le.s $f1, $f0
    bc1fl L0029B174
    daddu a0, s3, zero
    lwc1 $f1, 0x8(s0)
    c.le.s $f0, $f1
    bc1f L0029B170
    nop
    addiu v0, zero, 0x1
    b L0029B170
    sb v0, 0x53(s4)
L0029B15C:
    addiu v0, zero, 0x3
    bne v1, v0, L0029B170
    nop
    addiu v0, zero, 0x1
    sb v0, 0x53(s4)
L0029B170:
    daddu a0, s3, zero
L0029B174:
    addiu a1, zero, 0x3
    daddu a2, zero, zero
    jal func_002485E0
    sb zero, 0x42(s4)
    b L0029B1FC
    sb s5, 0x71A(s4)
L0029B18C:
    lbu v0, 0x3(a2)
    bnez v0, L0029B1FC
    nop
    lw v0, 0x1B4(s4)
    bnez v0, L0029B1FC
    nop
    lbu v0, 0x44(s4)
    addiu v1, zero, 0x1
    beq v0, v1, L0029B1FC
    nop
    lb v0, 0x0(a2)
    beql v0, zero, L0029B1E8
    lui v0, 0x7D
    beql v0, v1, L0029B1D0
    lui v0, 0x7D
    b L0029B1FC
    nop
L0029B1D0:
    daddu s2, v1, zero
    addiu v0, v0, -0x3D60
    sw v0, 0x1B8(s4)
    sb v1, 0x71C(s4)
    b L0029B1FC
    sb zero, 0x71A(s4)
L0029B1E8:
    daddu s2, v1, zero
    addiu v0, v0, -0x3C98
    sw v0, 0x1B8(s4)
    sb zero, 0x71C(s4)
    sb zero, 0x71A(s4)
L0029B1FC:
    daddu v0, zero, zero
L0029B200:
    bnel v0, zero, L0029ACA4
    lw v0, 0xC(s4)
L0029B208:
    sb zero, 0x37E(s3)
L0029B20C:
    lw v0, 0x1B4(s4)
    beql v0, zero, L0029B25C
    lbu v0, 0x45(s4)
    lw v0, 0x1B8(s4)
    beqz v0, L0029B258
    nop
    lw v0, 0x1BC(s4)
    beqz v0, L0029B258
    nop
    jal func_002600C0
    addiu a0, s3, 0x860
    lwc1 $f1, 0x3E0(s3)
    lw v0, 0x1BC(s4)
    add.s $f1, $f0, $f1
    lwc1 $f0, 0x4(v0)
    c.lt.s $f1, $f0
    bc1t L0029B258
    nop
    addiu s2, zero, 0x1
L0029B258:
    lbu v0, 0x45(s4)
L0029B25C:
    bnel v0, zero, L0029B338
    lbu v1, 0x38(s4)
    lw v0, 0x1B4(s4)
    beqz v0, L0029B334
    nop
    lbu v1, 0x16(v0)
    addiu v0, zero, 0x1
    beq v1, v0, L0029B334
    nop
    lw v0, 0x1BC(s4)
    beql v0, zero, L0029B2E0
    addiu a0, s3, 0x860
    jal func_002600C0
    addiu a0, s3, 0x860
    lw v0, 0x1BC(s4)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f0
    lwc1 $f3, 0x13D8(s3)
    lwc1 $f2, -0x7CE4(gp)
    lwc1 $f0, 0x4(v0)
    madd.s $f1, $f2, $f3
    c.lt.s $f1, $f0
    bc1t L0029B334
    nop
    jal func_00252840
    daddu a0, s3, zero
    daddu a0, s4, zero
    jal func_0029B9B0
    daddu a1, s3, zero
    addiu v0, zero, 0x1
    b L0029B334
    sb v0, 0x45(s4)
L0029B2E0:
    jal func_002600C0
    nop
    lui v0, 0x3F00
    mtc1 v0, $f2
    lw v0, 0x1B4(s4)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f0
    lwc1 $f3, 0x13D8(s3)
    lwc1 $f0, 0x10(v0)
    madd.s $f1, $f2, $f3
    c.lt.s $f1, $f0
    bc1t L0029B334
    nop
    jal func_00252840
    daddu a0, s3, zero
    daddu a0, s4, zero
    jal func_0029B9B0
    daddu a1, s3, zero
    addiu v0, zero, 0x1
    sb v0, 0x45(s4)
L0029B334:
    lbu v1, 0x38(s4)
L0029B338:
    addiu a0, s4, 0x790
    lbu v0, 0x39(s4)
    andi v1, v1, 0x2
    andi v0, v0, 0x2
    sltu a1, zero, v1
    jal func_003EB850
    sltu a2, zero, v0
    lbu v0, 0x37C(s3)
    beqz v0, L0029B37C
    nop
    lwc1 $f0, 0x140(s4)
    lwc1 $f1, -0x7C9C(gp)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x140(s4)
    lwc1 $f0, 0x148(s4)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x148(s4)
L0029B37C:
    beql s2, zero, L0029B534
    lw v0, 0x1BC(s4)
    lw v0, 0x1B8(s4)
    daddu a0, s3, zero
    lh a1, 0x6(v0)
    jal func_0024BF30
    addiu a2, zero, 0x1
    lw v0, 0x1B8(s4)
    addiu a0, s3, 0x860
    lwc1 $f0, 0x18(v0)
    jal func_0025FE00
    mul.s $f12, $f0, $f20
    mtc1 zero, $f12
    jal func_0024C2C0
    daddu a0, s3, zero
    lw v0, 0x1B8(s4)
    sw v0, 0x1B4(s4)
    sw zero, 0x1B8(s4)
    sb zero, 0x48(s4)
    lw v1, 0x1B4(s4)
    lw v0, 0x560(s3)
    lbu a0, 0x15(v1)
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, v0, v1
    addiu v0, v1, 0x230
    sw v0, 0x1BC(s4)
    lw v0, 0x240(v1)
    bnel v0, zero, L0029B400
    lw v0, 0x1B4(s4)
    sw zero, 0x1BC(s4)
    lw v0, 0x1B4(s4)
L0029B400:
    lbu a1, 0x15(v0)
    jal func_0024C260
    daddu a0, s3, zero
    lw v0, 0x2648(s3)
    addiu a0, s4, 0x790
    addiu v0, v0, 0x1
    sw v0, 0x2648(s3)
    jal func_003EBA40
    sb zero, 0x45(s4)
    lbu v0, 0x53(s4)
    addiu a0, zero, 0x9
    sb v0, 0x2661(s3)
    lw v0, 0x1B4(s4)
    lbu v1, 0x15(v0)
    beql v1, a0, L0029B510
    addiu a0, zero, 0x13
    addiu v0, zero, 0x4
    beq v1, v0, L0029B50C
    nop
    addiu v0, zero, 0x1C
    beql v1, v0, L0029B4FC
    addiu a0, zero, 0x14
    addiu v0, zero, 0x12
    beql v1, v0, L0029B4EC
    addiu a0, zero, 0x10
    addiu v0, zero, 0xE
    beq v1, v0, L0029B4E8
    nop
    addiu v0, zero, 0xF
    beql v1, v0, L0029B4D8
    addiu a0, zero, 0xF
    addiu v0, zero, 0xB
    beq v1, v0, L0029B4D4
    nop
    addiu v0, zero, 0xA
    beql v1, v0, L0029B51C
    lw v0, 0x1B4(s4)
    addiu v0, zero, 0x7
    beq v1, v0, L0029B4C4
    nop
    addiu v0, zero, 0x2
    beql v1, v0, L0029B4B4
    addiu a0, zero, 0x8
    b L0029B518
    nop
L0029B4B4:
    jal func_004E3970
    nop
    b L0029B518
    nop
L0029B4C4:
    jal func_004E3970
    nop
    b L0029B518
    nop
L0029B4D4:
    addiu a0, zero, 0xF
L0029B4D8:
    jal func_004E3970
    nop
    b L0029B518
    nop
L0029B4E8:
    addiu a0, zero, 0x10
L0029B4EC:
    jal func_004E3970
    nop
    b L0029B518
    nop
L0029B4FC:
    jal func_004E3970
    nop
    b L0029B518
    nop
L0029B50C:
    addiu a0, zero, 0x13
L0029B510:
    jal func_004E3970
    nop
L0029B518:
    lw v0, 0x1B4(s4)
L0029B51C:
    lbu v0, 0x17(v0)
    andi v0, v0, 0x8
    beql v0, zero, L0029B900
    daddu a0, s4, zero
    b L0029B8FC
    sb zero, 0x3F(s4)
L0029B534:
    beqz v0, L0029B584
    daddu s2, zero, zero
    jal func_002600C0
    addiu a0, s3, 0x860
    lw v0, 0x1BC(s4)
    lwc1 $f1, 0x8(v0)
    c.lt.s $f0, $f1
    bc1tl L0029B588
    daddu a0, s3, zero
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_002495B0
    daddu a0, s3, zero
    beqz v0, L0029B584
    nop
    jal func_0024C300
    daddu a0, s3, zero
    bnez v0, L0029B584
    nop
    addiu s2, zero, 0x1
L0029B584:
    daddu a0, s3, zero
L0029B588:
    jal func_0024C300
    nop
    bnel v0, zero, L0029B5C0
    lw v0, 0x1B4(s4)
    lw v0, 0x1B4(s4)
    bnel v0, zero, L0029B5B4
    addiu v0, zero, 0x1
    lw v0, 0x1B8(s4)
    beqz v0, L0029B5BC
    nop
    addiu v0, zero, 0x1
L0029B5B4:
    bne s2, v0, L0029B8FC
    nop
L0029B5BC:
    lw v0, 0x1B4(s4)
L0029B5C0:
    beqz v0, L0029B7A8
    addiu s0, zero, 0x1
    lbu v1, 0x15(v0)
    addiu v0, zero, 0xA
    beql v1, v0, L0029B5E0
    addiu a0, zero, 0xB
    b L0029B5EC
    lw a0, 0x1B4(s4)
L0029B5E0:
    jal func_004E3970
    nop
    lw a0, 0x1B4(s4)
L0029B5EC:
    addiu v0, zero, 0x1
    lbu v1, 0x16(a0)
    bne v1, v0, L0029B7A8
    nop
    lbu v0, 0x48(s4)
    sll v0, v0, 1
    addu v0, v0, a0
    lh a1, 0x1C(v0)
    blezl a1, L0029B7A0
    lw a0, 0x424(s3)
    daddu a0, s3, zero
    jal func_0024BF30
    daddu a2, zero, zero
    lw v0, 0x1B4(s4)
    addiu a0, s3, 0x860
    lwc1 $f0, 0x18(v0)
    jal func_0025FE00
    mul.s $f12, $f0, $f20
    lbu v1, 0x48(s4)
    addiu v0, zero, 0x1
    beql v1, v0, L0029B714
    lw v1, 0x1B4(s4)
    beql v1, zero, L0029B654
    lbu v1, 0x49(s4)
    b L0029B77C
    lbu v0, 0x48(s4)
L0029B654:
    addiu v0, zero, 0xE
    addiu v1, v1, 0x1
    sb v1, 0x49(s4)
    lw v1, 0x1B4(s4)
    lbu v1, 0x15(v1)
    beql v1, v0, L0029B6F8
    lbu v0, 0x48(s4)
    addiu v0, zero, 0x12
    beq v1, v0, L0029B6F4
    nop
    addiu v0, zero, 0xD
    beql v1, v0, L0029B6A0
    lbu v0, 0x790(s4)
    addiu v0, zero, 0x11
    beq v1, v0, L0029B69C
    nop
    b L0029B78C
    lw v0, 0x2648(s3)
L0029B69C:
    lbu v0, 0x790(s4)
L0029B6A0:
    bnel v0, zero, L0029B6B8
    lbu v1, 0x49(s4)
    lbu v0, 0x48(s4)
    addiu v0, v0, 0x1
    b L0029B6E0
    sb v0, 0x48(s4)
L0029B6B8:
    lw v0, 0x13FC(s3)
    slt v0, v1, v0
    bnel v0, zero, L0029B6D8
    daddu a0, s3, zero
    lbu v0, 0x48(s4)
    addiu v0, v0, 0x1
    b L0029B6E0
    sb v0, 0x48(s4)
L0029B6D8:
    jal func_0024C3F0
    nop
L0029B6E0:
    daddu a0, s3, zero
    jal func_0024C260
    addiu a1, zero, 0x13
    b L0029B788
    nop
L0029B6F4:
    lbu v0, 0x48(s4)
L0029B6F8:
    daddu a0, s3, zero
    addiu a1, zero, 0x15
    addiu v0, v0, 0x1
    jal func_0024C260
    sb v0, 0x48(s4)
    b L0029B788
    nop
L0029B714:
    addiu v0, zero, 0xE
    lbu v1, 0x15(v1)
    beql v1, v0, L0029B768
    daddu a0, s3, zero
    addiu v0, zero, 0x12
    beq v1, v0, L0029B764
    nop
    addiu v0, zero, 0xD
    beql v1, v0, L0029B754
    daddu a0, s3, zero
    addiu v0, zero, 0x11
    beq v1, v0, L0029B750
    nop
    b L0029B778
    nop
L0029B750:
    daddu a0, s3, zero
L0029B754:
    jal func_0024C260
    addiu a1, zero, 0x14
    b L0029B778
    nop
L0029B764:
    daddu a0, s3, zero
L0029B768:
    jal func_0024C260
    addiu a1, zero, 0x16
    jal func_004E3970
    addiu a0, zero, 0x11
L0029B778:
    lbu v0, 0x48(s4)
L0029B77C:
    addiu v0, v0, 0x1
    sb v0, 0x48(s4)
    sw zero, 0x1BC(s4)
L0029B788:
    lw v0, 0x2648(s3)
L0029B78C:
    daddu s0, zero, zero
    addiu v0, v0, 0x1
    sw v0, 0x2648(s3)
    b L0029B7A8
    sb zero, 0x45(s4)
L0029B7A0:
    jal func_002F1700
    nop
L0029B7A8:
    beqz s0, L0029B8FC
    nop
    lbu v1, 0x44(s4)
    addiu v0, zero, 0x1
    bne v1, v0, L0029B7DC
    lw s0, 0x1B4(s4)
    daddu a0, s4, zero
    addiu a1, zero, 0x3
    jal func_002676B0
    daddu a2, s3, zero
    addiu v0, zero, 0x1
    b L0029B8C8
    sb v0, 0x4B(s4)
L0029B7DC:
    daddu a0, s4, zero
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s3, zero
    beql s0, zero, L0029B8CC
    lui v0, 0x3F80
    lbu v0, 0x16(s0)
    addiu a0, zero, 0x1
    bnel v0, a0, L0029B81C
    lb v1, 0x71A(s4)
    daddu a0, s3, zero
    daddu a1, zero, zero
    jal func_0024BF30
    daddu a2, zero, zero
    b L0029B8C8
    sw zero, 0x78(s4)
L0029B81C:
    lui a3, 0x7D
    lbu a1, 0x2F10(s3)
    daddu s1, zero, zero
    addiu a3, a3, -0x3D60
    addiu v0, zero, -0x1
    sllv v1, a0, v1
    dsll32 a2, v1, 16
    b L0029B874
    dsra32 a2, a2, 16
L0029B840:
    andi a0, a0, 0x2
    bnel a0, zero, L0029B874
    addiu a3, a3, 0x28
    slt at, a2, v1
    beqz at, L0029B870
    nop
    lbu v1, 0x8(a3)
    slt at, a1, v1
    bnez at, L0029B870
    nop
    b L0029B880
    addiu s1, zero, 0x1
L0029B870:
    addiu a3, a3, 0x28
L0029B874:
    lh v1, 0x4(a3)
    bnel v1, v0, L0029B840
    lbu a0, 0x17(a3)
L0029B880:
    lw v0, 0x0(s0)
    andi v0, v0, 0x1
    bnel v0, zero, L0029B894
    addiu a1, zero, 0x75
    addiu a1, zero, 0x74
L0029B894:
    daddu a0, s3, zero
    jal func_0024BF30
    daddu a2, zero, zero
    addiu v1, zero, 0x1
    bnel s1, v1, L0029B8BC
    sw zero, 0x78(s4)
    lwc1 $f0, 0x143C(s3)
    swc1 $f0, 0x78(s4)
    b L0029B97C
    sw v1, 0xC(s4)
L0029B8BC:
    sw v1, 0xC(s4)
    sh zero, 0x436(s3)
    sh zero, 0x438(s3)
L0029B8C8:
    lui v0, 0x3F80
L0029B8CC:
    mtc1 v0, $f12
    jal func_0025FE00
    addiu a0, s3, 0x860
    beqz s2, L0029B8E8
    sw zero, 0x1BC(s4)
    addiu v0, zero, 0x1
    sb v0, 0x51(s4)
L0029B8E8:
    jal func_002F1700
    lw a0, 0x424(s3)
    sb zero, 0x71A(s4)
    addiu v0, zero, 0x3
    sb v0, 0x71C(s4)
L0029B8FC:
    daddu a0, s4, zero
L0029B900:
    jal func_00273300
    daddu a1, s3, zero
    beql v0, zero, L0029B918
    daddu a0, s4, zero
    b L0029B950
    lw a0, 0x4(s4)
L0029B918:
    daddu a1, s3, zero
    jal func_00273470
    daddu a2, zero, zero
    bnez v0, L0029B94C
    nop
    daddu a0, s4, zero
    jal func_002735A0
    daddu a1, s3, zero
    bnez v0, L0029B94C
    nop
    daddu a0, s4, zero
    jal func_00273890
    daddu a1, s3, zero
L0029B94C:
    lw a0, 0x4(s4)
L0029B950:
    addiu v1, zero, 0x7
    beq a0, v1, L0029B97C
    nop
    jal func_002F1700
    lw a0, 0x424(s3)
    sw zero, 0x2650(s3)
    sw zero, 0x2658(s3)
    sw zero, 0x78(s4)
    sb zero, 0x71A(s4)
    sb zero, 0x71B(s4)
    sw zero, 0x1B4(s4)
L0029B97C:
    ld ra, 0xA0(sp)
L0029B980:
    lwc1 $f20, 0x0(sp)
    lq fp, 0x90(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

