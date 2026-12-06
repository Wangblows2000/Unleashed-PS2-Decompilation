/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void FadeAdaptor_Construct(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_00216E00(void);
extern "C" void func_00216F00(void);
extern "C" void func_00217140(void);
extern "C" void func_00217220(void);
extern "C" void func_00217920(void);
extern "C" void func_00218430(void);
extern "C" void func_00218A10(void);
extern "C" void func_002194A0(void);
extern "C" void func_00222FE0(void);
extern "C" void LoadNcpFilesFromArchive(void);
extern "C" void func_00282600(void);
extern "C" void func_00282660(void);
extern "C" void CSDLIB_RCPtrAbs_Construct(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_00286520(void);
extern "C" void func_002865A0(void);
extern "C" void CsdmRCPtr_Assign(void);
extern "C" void func_00287870(void);
extern "C" void func_00287E30(void);
extern "C" void func_002C0BE0(void);
extern "C" void func_002C1850(void);
extern "C" void func_002C2510(void);
extern "C" void func_00345A40(void);
extern "C" void func_00364F90(void);
extern "C" void func_003654E0(void);
extern "C" void func_00365570(void);
extern "C" void func_0036A100(void);
extern "C" void func_0036A120(void);
extern "C" void func_00422150(void);
extern "C" void func_004224A0(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DB70(void);
extern "C" void func_004AAA70(void);
extern "C" void func_004AAAD0(void);
extern "C" void func_004AB300(void);
extern "C" void func_004AB6B0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004A9F20(void) {
    addiu sp, sp, -0xF0
    addiu v0, zero, 0x632
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lhu v1, 0x594(a0)
    beq v1, v0, L004AAA24
    addiu a0, zero, 0x1
    addiu v0, zero, 0x5E1
    beql v1, v0, L004AA014
    dsll32 v0, a0, 24
    addiu v0, zero, 0x5D9
    beql v1, v0, L004A9FA4
    dsll32 v0, a0, 24
    beql v1, zero, L004A9F80
    addiu a0, s4, 0x1B8
    b L004AAA3C
    sh zero, 0x594(s4)
L004A9F80:
    addiu a1, zero, 0x28
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu v0, zero, 0x5D9
    daddu a0, zero, zero
    sh v0, 0x594(s4)
    dsll32 v0, a0, 24
L004A9FA4:
    dsra32 v0, v0, 24
    beql v0, zero, L004AAA40
    addiu v0, zero, 0x1
    jal func_000FD610
    addiu a0, s4, 0x1B8
    sltu v0, zero, v0
    beqz v0, L004A9FD0
    nop
    jal func_000FD720
    addiu a0, s4, 0x1B8
    sltu v0, zero, v0
L004A9FD0:
    bnel v0, zero, L004A9FE4
    lw a0, 0x554(s4)
    addiu v0, zero, 0x1
    b L004AAA40
    nop
L004A9FE4:
    jal func_00345A40
    addiu a1, s4, 0x1B8
    addiu a0, s4, 0x18C
    addiu a1, zero, 0x12A9
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    addiu v0, zero, 0x5E1
    daddu a0, zero, zero
    sh v0, 0x594(s4)
    dsll32 v0, a0, 24
L004AA014:
    dsra32 v0, v0, 24
    beql v0, zero, L004AAA40
    addiu v0, zero, 0x1
    jal func_000FD610
    addiu a0, s4, 0x18C
    sltu v0, zero, v0
    beqz v0, L004AA040
    nop
    jal func_000FD720
    addiu a0, s4, 0x18C
    sltu v0, zero, v0
L004AA040:
    bnel v0, zero, L004AA054
    addiu a0, s4, 0x128
    addiu v0, zero, 0x1
    b L004AAA40
    nop
L004AA054:
    jal LoadNcpFilesFromArchive
    addiu a1, s4, 0x18C
    lui a1, 0x80
    addiu a0, s4, 0x128
    jal func_00222FE0
    addiu a1, a1, 0x2808
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s4, 0x228
    jal func_00216F00
    addiu a0, s4, 0x228
    jal func_00217140
    addiu a0, s4, 0x228
    jal func_00217220
    addiu a0, s4, 0x228
    jal func_00218430
    addiu a0, s4, 0x228
    lw v0, 0x57C(s4)
    bltz v0, L004AA0B0
    nop
    slti at, v0, 0x8
    bnel at, zero, L004AA0E0
    lw s6, 0x57C(s4)
L004AA0B0:
    jal func_00364F90
    nop
    jal func_003654E0
    daddu a0, v0, zero
    addiu v0, v0, -0x10
    bltz v0, L004AA0D8
    sw v0, 0x57C(s4)
    slti at, v0, 0x8
    bnez at, L004AA0DC
    nop
L004AA0D8:
    sw zero, 0x57C(s4)
L004AA0DC:
    lw s6, 0x57C(s4)
L004AA0E0:
    daddu s2, zero, zero
    daddu s1, zero, zero
L004AA0E8:
    b L004AA11C
    addu s0, s4, s2
L004AA0F0:
    jal func_00364F90
    sb zero, 0x540(s0)
    daddu a0, v0, zero
    daddu a1, s2, zero
    jal func_00365570
    daddu a2, s1, zero
    beql v0, zero, L004AA11C
    addiu s1, s1, 0x1
    addiu v0, zero, 0x1
    b L004AA140
    sb v0, 0x540(s0)
L004AA11C:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_0036A100
    daddu a1, s2, zero
    andi v0, v0, 0xFFFF
    slt v0, s1, v0
    bnez v0, L004AA0F0
    nop
L004AA140:
    addiu s2, s2, 0x1
    slti v0, s2, 0x8
    bnel v0, zero, L004AA0E8
    daddu s1, zero, zero
    daddu s1, zero, zero
    daddu s0, zero, zero
    sll v0, s0, 2
L004AA15C:
    addu v0, s4, v0
    jal func_00364F90
    sw s1, 0x51C(v0)
    daddu a0, v0, zero
    jal func_0036A100
    daddu a1, s0, zero
    andi v0, v0, 0xFFFF
    addiu s0, s0, 0x1
    addu s1, s1, v0
    slti v0, s0, 0x8
    bnel v0, zero, L004AA15C
    sll v0, s0, 2
    jal func_00364F90
    nop
    jal func_0036A120
    daddu a0, v0, zero
    andi v1, v0, 0xFFFF
    daddu s2, zero, zero
    sll v0, s6, 2
    addiu v1, v1, 0xF
    addu v0, v0, s4
    sw v1, 0x53C(s4)
    lw s3, 0x51C(v0)
    jal func_00364F90
    daddu s1, zero, zero
    daddu a0, v0, zero
    jal func_0036A100
    daddu a1, zero, zero
    andi s5, v0, 0xFFFF
    b L004AA370
    daddu s0, zero, zero
L004AA1D8:
    dsra32 v0, v0, 24
    bnel v0, zero, L004AA248
    sll v0, v0, 1
    addiu v0, s5, 0x1
    sltu at, s0, v0
    beql at, zero, L004AA28C
    addiu v0, s2, 0x1
    bnel s0, zero, L004AA220
    lw v1, 0x518(s4)
    lw v0, 0x518(s4)
    sll a0, s0, 1
    addiu v1, zero, -0x1
    addu v0, v0, a0
    sb s2, 0x0(v0)
    lw v0, 0x518(s4)
    addu v0, v0, a0
    b L004AA36C
    sb v1, 0x1(v0)
L004AA220:
    sll a0, s0, 1
    addiu v0, s1, 0x1
    addu v1, v1, a0
    sb s2, 0x0(v1)
    lw v1, 0x518(s4)
    addu v1, v1, a0
    sb s1, 0x1(v1)
    dsll32 s1, v0, 24
    b L004AA36C
    dsra32 s1, s1, 24
L004AA248:
    addiu v0, v0, 0x1
    addu v0, v0, s5
    sltu at, s0, v0
    beqz at, L004AA288
    nop
    lw v1, 0x518(s4)
    sll a0, s0, 1
    addiu v0, s1, 0x1
    addu v1, v1, a0
    sb s2, 0x0(v1)
    lw v1, 0x518(s4)
    addu v1, v1, a0
    sb s1, 0x1(v1)
    dsll32 s1, v0, 24
    b L004AA36C
    dsra32 s1, s1, 24
L004AA288:
    addiu v0, s2, 0x1
L004AA28C:
    dsll32 s2, v0, 24
    dsra32 s2, s2, 24
    slti at, s2, 0x8
    beqz at, L004AA34C
    daddu s1, zero, zero
    jal func_00364F90
    nop
    jal func_0036A120
    daddu a0, v0, zero
    andi v0, v0, 0xFFFF
    addiu v0, v0, 0xF
    slt at, s0, v0
    beql at, zero, L004AA2E8
    addiu s0, s0, 0x1
    lw v0, 0x518(s4)
    sll a0, s0, 1
    addiu v1, zero, -0x2
    addu v0, v0, a0
    sb s2, 0x0(v0)
    lw v0, 0x518(s4)
    addu v0, v0, a0
    sb v1, 0x1(v0)
    addiu s0, s0, 0x1
L004AA2E8:
    jal func_00364F90
    nop
    jal func_0036A120
    daddu a0, v0, zero
    andi v0, v0, 0xFFFF
    addiu v0, v0, 0xF
    slt at, s0, v0
    beqz at, L004AA32C
    nop
    lw v0, 0x518(s4)
    sll a0, s0, 1
    addiu v1, zero, -0x1
    addu v0, v0, a0
    sb s2, 0x0(v0)
    lw v0, 0x518(s4)
    addu v0, v0, a0
    sb v1, 0x1(v0)
L004AA32C:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_0036A100
    daddu a1, s2, zero
    andi v0, v0, 0xFFFF
    b L004AA36C
    addu s5, s5, v0
L004AA34C:
    lw v0, 0x518(s4)
    sll a0, s0, 1
    addiu v1, zero, -0x2
    addu v0, v0, a0
    sb s2, 0x0(v0)
    lw v0, 0x518(s4)
    addu v0, v0, a0
    sb v1, 0x1(v0)
L004AA36C:
    addiu s0, s0, 0x1
L004AA370:
    jal func_00364F90
    nop
    jal func_0036A120
    daddu a0, v0, zero
    andi v0, v0, 0xFFFF
    addiu v0, v0, 0xF
    slt v0, s0, v0
    bnel v0, zero, L004AA1D8
    dsll32 v0, s2, 24
    addiu v0, s4, 0x268
    addiu a0, s4, 0x128
    sw v0, 0x290(s4)
    addiu a1, s4, 0x18C
    jal LoadNcpFilesFromArchive
    sw v0, 0x294(s4)
    sll v1, s6, 1
    daddu s0, zero, zero
    addu v0, v1, s3
    addiu s5, v1, -0x3
    addiu s2, v0, -0x3
L004AA3C0:
    sll v0, s0, 1
    lui a1, 0x80
    addu v0, v0, s0
    addiu a0, s4, 0x128
    sll v0, v0, 4
    addiu a1, a1, 0x2808
    addu v0, v0, s4
    jal func_00222FE0
    addiu s1, v0, 0x268
    daddu a1, v0, zero
    jal func_00216E00
    daddu a0, s1, zero
    jal func_00216F00
    daddu a0, s1, zero
    jal func_00217140
    daddu a0, s1, zero
    jal func_00217220
    daddu a0, s1, zero
    lui a2, 0x80
    addiu a0, s4, 0x268
    daddu a1, s1, zero
    addiu a2, a2, 0x2B20
    jal func_004AB300
    addiu a3, zero, 0x1
    slti at, s0, 0x3
    beql at, zero, L004AA470
    slti at, s0, 0xC
    bnel s3, zero, L004AA440
    addu a2, s0, s2
    addiu v0, zero, -0x1
    b L004AA44C
    sw v0, 0x18(s1)
L004AA440:
    addiu a0, s4, 0x268
    jal func_004AAAD0
    daddu a1, s1, zero
L004AA44C:
    addiu v0, zero, 0x35
    addiu a0, s4, 0x268
    mult v0, s0, v0
    daddu a1, s1, zero
    mtc1 v0, $f0
    jal func_004AAA70
    cvt.s.w $f12, $f0
    b L004AA4C0
    lw a0, 0x290(s4)
L004AA470:
    beqz at, L004AA4BC
    nop
    bnel s6, zero, L004AA490
    addu v0, s5, s0
    addiu v0, s0, -0x3
    addu v0, s3, v0
    b L004AA494
    addu a2, s6, v0
L004AA490:
    addu a2, v0, s3
L004AA494:
    addiu a0, s4, 0x268
    jal func_004AAAD0
    daddu a1, s1, zero
    addiu v0, zero, 0x35
    addiu a0, s4, 0x268
    mult v0, s0, v0
    daddu a1, s1, zero
    mtc1 v0, $f0
    jal func_004AAA70
    cvt.s.w $f12, $f0
L004AA4BC:
    lw a0, 0x290(s4)
L004AA4C0:
    addiu s0, s0, 0x1
    slti v0, s0, 0xE
    sw a0, 0x28(s1)
    lw v1, 0x2C(a0)
    sw v1, 0x2C(s1)
    sw s1, 0x2C(a0)
    bnez v0, L004AA3C0
    sw s1, 0x290(s4)
    addiu v1, s4, 0x268
    lui a1, 0x80
    sw v1, 0x508(s4)
    addiu v0, s4, 0x2F8
    sw v0, 0x510(s4)
    addiu v1, s4, 0x3E8
    addiu v0, s4, 0x478
    sw v1, 0x514(s4)
    addiu a0, s4, 0x228
    sw v0, 0x50C(s4)
    jal func_00217920
    addiu a1, a1, 0x2818
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xC0
    addiu a1, s4, 0x228
    addiu a2, a2, 0x2818
    addiu a3, a3, 0x2828
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC0(sp)
    lui a1, 0x80
    addiu a0, s4, 0x228
    jal func_00217920
    addiu a1, a1, 0x2830
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0xB8
    addiu a1, s4, 0x228
    addiu a2, a2, 0x2830
    addiu a3, a3, 0x2840
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB8(sp)
    jal CSDLIB_RCPtrAbs_Construct
    addiu a0, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal func_002865A0
    sw v0, 0xE0(sp)
    jal CSDLIB_RCPtrAbs_Construct
    addiu a0, sp, 0xD8
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x380
    daddu a1, zero, zero
    jal func_002865A0
    sw v0, 0xD8(sp)
    lui a2, 0x80
    addiu a0, sp, 0xB0
    addiu a1, s4, 0x228
    jal func_00218A10
    addiu a2, a2, 0x2818
    addiu a0, sp, 0xE0
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
    jal func_00286520
    addiu a0, sp, 0xE0
    beqz v0, L004AA74C
    nop
    jal func_002864C0
    addiu a0, sp, 0xE0
    lui a2, 0x80
    daddu a1, v0, zero
    addiu a0, sp, 0xA8
    jal func_00287870
    addiu a2, a2, 0x2850
    addiu a0, sp, 0xD8
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0xA8
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x380
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    jal func_00286520
    addiu a0, sp, 0xD8
    beql v0, zero, L004AA6B4
    addiu a0, sp, 0xE0
    jal func_002864C0
    addiu a0, sp, 0xD8
    daddu a1, v0, zero
    jal func_00282600
    addiu a0, sp, 0xA0
    lwc1 $f1, 0xA0(sp)
    addiu a0, sp, 0xD8
    lwc1 $f0, 0xA4(sp)
    swc1 $f1, 0xD0(sp)
    jal func_002864C0
    swc1 $f0, 0xD4(sp)
    daddu a0, v0, zero
    lui v0, 0x4000
    lwc1 $f1, 0xD4(sp)
    mtc1 v0, $f0
    lwc1 $f12, 0xD0(sp)
    jal func_00282660
    sub.s $f13, $f1, $f0
    addiu a0, sp, 0xE0
L004AA6B4:
    jal func_002864C0
    nop
    lui a2, 0x80
    daddu a1, v0, zero
    addiu a0, sp, 0x98
    jal func_00287870
    addiu a2, a2, 0x2860
    addiu a0, sp, 0xD8
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0x98
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x380
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    jal func_00286520
    addiu a0, sp, 0xD8
    beqz v0, L004AA74C
    nop
    jal func_002864C0
    addiu a0, sp, 0xD8
    daddu a1, v0, zero
    jal func_00282600
    addiu a0, sp, 0x90
    lwc1 $f1, 0x90(sp)
    addiu a0, sp, 0xD8
    lwc1 $f0, 0x94(sp)
    swc1 $f1, 0xC8(sp)
    jal func_002864C0
    swc1 $f0, 0xCC(sp)
    daddu a0, v0, zero
    lui v0, 0x4000
    lwc1 $f0, 0xCC(sp)
    mtc1 v0, $f1
    lwc1 $f12, 0xC8(sp)
    jal func_00282660
    add.s $f13, $f1, $f0
L004AA74C:
    lui a2, 0x80
    addiu a0, sp, 0x88
    addiu a1, s4, 0x228
    jal func_00218A10
    addiu a2, a2, 0x2830
    addiu a0, sp, 0xE0
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0x88
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    jal func_00286520
    addiu a0, sp, 0xE0
    beqz v0, L004AA7B4
    nop
    jal func_002864C0
    addiu a0, sp, 0xE0
    daddu a0, v0, zero
    lui v0, 0x4000
    mtc1 v0, $f13
    mtc1 zero, $f12
    jal func_00287E30
    nop
L004AA7B4:
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x380
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD8(sp)
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE0(sp)
    addiu a0, s4, 0x128
    jal LoadNcpFilesFromArchive
    addiu a1, s4, 0x18C
    lui a1, 0x80
    addiu a0, s4, 0x128
    jal func_00222FE0
    addiu a1, a1, 0x2808
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s4, 0x210
    jal func_00216F00
    addiu a0, s4, 0x210
    jal func_00217140
    addiu a0, s4, 0x210
    jal func_00217220
    addiu a0, s4, 0x210
    jal func_00218430
    addiu a0, s4, 0x210
    lui a1, 0x80
    addiu a0, s4, 0x210
    jal func_00217920
    addiu a1, a1, 0x2870
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x80
    addiu a1, s4, 0x210
    addiu a2, a2, 0x2870
    addiu a3, a3, 0x2828
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004AA8CC
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004AA8BC
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7C30
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004AA8BC:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004AA8CC:
    jal func_002C1850
    lw a0, 0x8(v0)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004AA92C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004AA91C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7C30
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004AA91C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004AA92C:
    addiu a1, zero, 0x46
    lw a0, 0x8(v0)
    jal func_002C0BE0
    daddu a2, zero, zero
    jal func_000D6BD0
    addiu a0, zero, 0x14
    beqz v0, L004AA960
    daddu s0, v0, zero
    jal FadeAdaptor_Construct
    daddu a0, s0, zero
    lui v0, 0x86
    addiu v0, v0, -0x4390
    sw v0, 0x10(s0)
L004AA960:
    sw s0, 0x590(s4)
    lwc1 $f0, -0x587C(gp)
    swc1 $f0, 0xEC(sp)
    lw a0, 0x590(s4)
    lw t9, 0x10(a0)
    lw t9, 0x24(t9)
    jalr ra, t9
    addiu a1, sp, 0xEC
    lw a0, 0x590(s4)
    lui v0, 0x3F00
    mtc1 v0, $f12
    lw t9, 0x10(a0)
    lw t9, 0x20(t9)
    jalr ra, t9
    nop
    lw a0, 0x590(s4)
    lw t9, 0x10(a0)
    lw t9, 0x1C(t9)
    jalr ra, t9
    nop
    jal func_0047D8A0
    nop
    jal func_0047DB70
    daddu a0, v0, zero
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnez v0, L004AA9EC
    nop
    addiu a0, s4, 0x138
    jal func_004224A0
    daddu a1, zero, zero
    lui a1, 0x80
    addiu a0, s4, 0x138
    jal func_00422150
    addiu a1, a1, 0x2878
L004AA9EC:
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f2, 0x6DB0(v0)
    lwc1 $f1, 0x6DB4(v1)
    lui v0, 0x76
    lwc1 $f0, 0x6DB8(v0)
    swc1 $f2, 0x598(s4)
    swc1 $f1, 0x59C(s4)
    swc1 $f0, 0x5A0(s4)
L004AAA10:
    jal func_004AB6B0
    daddu a0, s4, zero
    addiu v0, zero, 0x632
    daddu a0, zero, zero
    sh v0, 0x594(s4)
L004AAA24:
    dsll32 v0, a0, 24
    dsra32 v0, v0, 24
    bnez v0, L004AAA10
    nop
    b L004AAA40
    addiu v0, zero, 0x1
L004AAA3C:
    addiu v0, zero, 0x3
L004AAA40:
    ld ra, 0x70(sp)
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

