/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001DA790(void);
extern "C" void func_001EF220(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA620(void);
extern "C" void func_00248520(void);
extern "C" void func_00248890(void);
extern "C" void func_002496F0(void);
extern "C" void func_0024A870(void);
extern "C" void func_0024B900(void);
extern "C" void func_0024B910(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C2C0(void);
extern "C" void func_0024C300(void);
extern "C" void func_0024C400(void);
extern "C" void func_002519D0(void);
extern "C" void func_00253AC0(void);
extern "C" void func_0025FE00(void);
extern "C" void func_002600C0(void);
extern "C" void func_00260100(void);
extern "C" void func_002676B0(void);
extern "C" void func_002726C0(void);
extern "C" void func_00273470(void);
extern "C" void func_002735A0(void);
extern "C" void func_00273890(void);
extern "C" void func_00273B50(void);
extern "C" void func_002745E0(void);
extern "C" void func_002AD7A0(void);
extern "C" void func_002ADAF0(void);
extern "C" void func_002ADB50(void);
extern "C" void func_002BD3C0(void);
#pragma schedule off
extern "C" asm void func_0026ADF0(void) {
    addiu sp, sp, -0x220
    lui v1, 0x3F80
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    daddu fp, zero, zero
    sq s6, 0x70(sp)
    daddu s7, zero, zero
    sq s5, 0x60(sp)
    daddu s6, zero, zero
    sq s4, 0x50(sp)
    daddu s5, zero, zero
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, zero, zero
    sq s0, 0x10(sp)
    daddu s1, zero, zero
    swc1 $f23, 0xC(sp)
    sw zero, 0xBC(sp)
    swc1 $f22, 0x8(sp)
    sw zero, 0xB8(sp)
    swc1 $f21, 0x4(sp)
    sw zero, 0xB4(sp)
    swc1 $f20, 0x0(sp)
    lw a1, 0x8(a0)
    mtc1 zero, $f23
    mtc1 v1, $f20
    bnez a1, L0026AEC0
    daddu s0, zero, zero
    addiu s1, zero, 0x1
    sw s1, 0x8(s4)
    sb s1, 0x382(s3)
    lbu v1, 0x4E(s4)
    bne v1, s1, L0026B230
    nop
    addiu v0, zero, 0x7
    sw v0, 0x8(s4)
    lwc1 $f0, 0x1604(s3)
    c.lt.s $f0, $f20
    bc1fl L0026AEAC
    sb s1, 0x718(s4)
    sb zero, 0x718(s4)
    b L0026AEB0
    addiu s0, zero, 0x7F
L0026AEAC:
    addiu s0, zero, 0x80
L0026AEB0:
    jal func_002AD7A0
    addiu a0, s3, 0x14D0
    b L0026B230
    nop
L0026AEC0:
    addiu a0, zero, 0x1
    bnel a1, a0, L0026AEEC
    addiu v1, zero, 0x2
    daddu fp, a0, zero
    daddu s1, a0, zero
    daddu s6, a0, zero
    sw a0, 0xBC(sp)
    daddu s7, a0, zero
    daddu s2, a0, zero
    b L0026B230
    daddu s5, a0, zero
L0026AEEC:
    bnel a1, v1, L0026AF24
    addiu v1, zero, 0x3
    jal func_0024C300
    daddu a0, s3, zero
    beql v0, zero, L0026B230
    addiu s6, zero, 0x1
    addiu v1, zero, 0x1
    sw v1, 0x8(s4)
    lbu v1, 0x718(s4)
    xori v1, v1, 0x1
    sb v1, 0x718(s4)
    addiu s6, zero, 0x1
    b L0026B230
    nop
L0026AF24:
    bnel a1, v1, L0026AFCC
    addiu v1, zero, 0x5
    lbu v1, 0x3E(s4)
    andi v1, v1, 0x1
    sltu v1, zero, v1
    bnel v1, zero, L0026AF70
    addiu a0, s3, 0x14D0
    lbu v1, 0x3D(s4)
    andi v1, v1, 0x1
    sltu v1, zero, v1
    bnez v1, L0026AF6C
    nop
    sw a0, 0x8(s4)
    lbu v1, 0x718(s4)
    bnel v1, zero, L0026AFBC
    addiu s0, zero, 0x89
    b L0026AFBC
    addiu s0, zero, 0x88
L0026AF6C:
    addiu a0, s3, 0x14D0
L0026AF70:
    jal func_002ADAF0
    nop
    addiu v1, zero, 0x1
    bnel v0, v1, L0026AF94
    addiu a0, s3, 0x14D0
    addiu v1, zero, 0x8
    addiu s0, zero, 0x82
    b L0026AFBC
    sw v1, 0x8(s4)
L0026AF94:
    jal func_002ADB50
    nop
    addiu v1, zero, 0x1
    bnel v0, v1, L0026AFB8
    daddu fp, v1, zero
    addiu v1, zero, 0x8
    addiu s0, zero, 0x81
    b L0026AFBC
    sw v1, 0x8(s4)
L0026AFB8:
    daddu s2, v1, zero
L0026AFBC:
    addiu s1, zero, 0x1
    daddu s6, s1, zero
    b L0026B230
    daddu s7, s1, zero
L0026AFCC:
    bnel a1, v1, L0026B018
    addiu v1, zero, 0x6
    daddu s2, a0, zero
    jal func_0024C300
    daddu a0, s3, zero
    beql v0, zero, L0026B230
    addiu s7, zero, 0x1
    daddu v0, s2, zero
    daddu a0, s3, zero
    sw v0, 0x8(s4)
    addiu a1, zero, 0x4
    jal func_0024A870
    daddu a2, zero, zero
    daddu a0, s4, zero
    jal func_002745E0
    daddu a1, s3, zero
    addiu s7, zero, 0x1
    b L0026B230
    nop
L0026B018:
    bnel a1, v1, L0026B04C
    addiu v1, zero, 0x4
    sw a0, 0xB8(sp)
    jal func_0024C300
    daddu a0, s3, zero
    beqz v0, L0026B230
    nop
    daddu a0, s4, zero
    daddu a2, s3, zero
    jal func_002676B0
    addiu a1, zero, 0x6
    b L0026B630
    ld ra, 0xA0(sp)
L0026B04C:
    bnel a1, v1, L0026B05C
    addiu v1, zero, 0x7
    b L0026B230
    daddu s1, a0, zero
L0026B05C:
    bnel a1, v1, L0026B13C
    addiu v1, zero, 0x8
    lbu v0, 0x1673(s3)
    beql v0, zero, L0026B118
    daddu a0, s3, zero
    jal func_00260100
    addiu a0, s3, 0x860
    mov.s $f22, $f0
    jal func_002600C0
    addiu a0, s3, 0x860
    mov.s $f21, $f0
    jal func_001EF220
    daddu a0, s3, zero
    daddu a2, v0, zero
    addiu a0, sp, 0x210
    jal func_000ED2F0
    addiu a1, s3, 0x1620
    jal func_001F93A0
    addiu a0, sp, 0x210
    lbu v1, 0x718(s4)
    addiu v0, zero, 0x1
    bne v1, v0, L0026B0C8
    mov.s $f23, $f0
    lui v0, 0xBF80
    mtc1 v0, $f1
    nop
    mul.s $f23, $f0, $f1
L0026B0C8:
    jal func_0024C300
    daddu a0, s3, zero
    beqz v0, L0026B0E4
    nop
    addiu s5, zero, 0x1
    b L0026B108
    sw s5, 0x8(s4)
L0026B0E4:
    c.lt.s $f21, $f22
    bc1fl L0026B108
    addiu s5, zero, 0x1
    sub.s $f0, $f22, $f21
    addiu s5, zero, 0x1
    div.s $f1, $f23, $f0
    nop
    lwc1 $f0, 0x3E0(s3)
    mul.s $f23, $f1, $f0
L0026B108:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0026B130
    sw v1, 0x21C(sp)
L0026B118:
    jal func_0024C300
    nop
    beql v0, zero, L0026B134
    addiu s1, zero, 0x1
    addiu v1, zero, 0x1
    sw v1, 0x8(s4)
L0026B130:
    addiu s1, zero, 0x1
L0026B134:
    b L0026B230
    daddu s2, s1, zero
L0026B13C:
    bne a1, v1, L0026B230
    nop
    jal func_0024C300
    daddu a0, s3, zero
    beql v0, zero, L0026B22C
    addiu s2, zero, 0x1
    sb zero, 0x37F(s3)
    daddu a0, s4, zero
    daddu a1, zero, zero
    daddu a2, s3, zero
    jal func_002676B0
    sb zero, 0x37C(s3)
    addiu a0, sp, 0x1D0
    jal func_001FA490
    addiu a1, s3, 0x80
    lui a1, 0x7C
    addiu a0, sp, 0x1D0
    jal func_001F9D70
    addiu a1, a1, 0x2DD0
    jal func_0024C400
    daddu a0, s3, zero
    addiu v1, zero, 0x81
    bnel v0, v1, L0026B1A0
    ori s0, zero, 0xC000
    addiu s0, zero, 0x4000
L0026B1A0:
    addiu a0, sp, 0x1D0
    jal func_001F9F50
    daddu a1, s0, zero
    lui a2, 0x88
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x1D0
    jal func_001DA790
    addiu a2, a2, 0xF30
    lw v0, 0x3CC(s3)
    daddu a0, s3, zero
    addiu a2, sp, 0x1C0
    jal func_002519D0
    addu a1, v0, s0
    mtc1 zero, $f12
    jal func_0024C2C0
    daddu a0, s3, zero
    daddu a0, s3, zero
    daddu a1, zero, zero
    jal func_0024BF30
    daddu a2, zero, zero
    lui v0, 0x4000
    mtc1 v0, $f12
    jal func_002BD3C0
    addiu a0, s3, 0x14D0
    daddu a0, s3, zero
    jal func_0024B910
    addiu a1, s3, 0x14D0
    lui v0, 0x4000
    mtc1 v0, $f12
    jal func_002BD3C0
    addiu a0, s3, 0x1680
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0026B62C
    sw v1, 0x1CC(sp)
L0026B22C:
    sw s2, 0xB4(sp)
L0026B230:
    beqz fp, L0026B2AC
    nop
    lbu v1, 0x3E(s4)
    andi v1, v1, 0x1
    sltu a0, zero, v1
    bnel a0, zero, L0026B264
    sltu a0, zero, a0
    lbu v1, 0x3D(s4)
    andi v1, v1, 0x1
    sltu v1, zero, v1
    beqz v1, L0026B2AC
    nop
    sltu a0, zero, a0
L0026B264:
    lbu v1, 0x718(s4)
    xori a0, a0, 0x1
    andi a0, a0, 0xFF
    beql a0, v1, L0026B294
    addiu v1, zero, 0x3
    addiu v1, zero, 0x2
    bnez a0, L0026B28C
    sw v1, 0x8(s4)
    b L0026B2AC
    addiu s0, zero, 0x84
L0026B28C:
    b L0026B2AC
    addiu s0, zero, 0x83
L0026B294:
    bnez a0, L0026B2A4
    sw v1, 0x8(s4)
    b L0026B2A8
    addiu s0, zero, 0x8C
L0026B2A4:
    addiu s0, zero, 0x8D
L0026B2A8:
    lwc1 $f20, 0x1468(s3)
L0026B2AC:
    beql s2, zero, L0026B4B8
    sw zero, 0x140(s4)
    bnez s5, L0026B2D8
    nop
    addiu a0, sp, 0x1B0
    jal func_00248890
    daddu a1, s3, zero
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f23, 0x1B0(sp)
    sw v0, 0x1BC(sp)
L0026B2D8:
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1AC(sp)
    lw v0, 0xB4(sp)
    bnel v0, zero, L0026B3FC
    lui v0, 0x85
    mov.s $f12, $f23
    jal func_002496F0
    daddu a0, s3, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x19C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x1630
    jal func_001F9760
    sw v0, 0x18C(sp)
    addiu a0, sp, 0x120
    daddu a1, s4, zero
    addiu a2, sp, 0x190
    addiu a3, sp, 0x180
    jal func_002726C0
    addiu t0, zero, 0x1
    addiu a0, sp, 0x110
    addiu a1, s4, 0x160
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x180
    lwc1 $f12, -0x6BF4(gp)
    sw v0, 0x11C(sp)
    jal func_0016F6E0
    sw v0, 0x12C(sp)
    addiu a0, sp, 0x170
    addiu a1, s4, 0x160
    jal func_000ED2F0
    addiu a2, sp, 0x100
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    jal func_001EF220
    sw v0, 0x10C(sp)
    daddu a1, v0, zero
    addiu a0, sp, 0x160
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x16C(sp)
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x170
    jal func_000ED2F0
    addiu a2, sp, 0x160
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x1A0
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    sw v0, 0x16C(sp)
    sw v0, 0x17C(sp)
    sw v0, 0x18C(sp)
    b L0026B444
    sw v0, 0x19C(sp)
L0026B3FC:
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x80
    sw v0, 0x15C(sp)
    addiu a2, sp, 0x150
    swc1 $f23, 0x150(sp)
    sw zero, 0x154(sp)
    jal func_001FA620
    sw zero, 0x158(sp)
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x1A0
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0x15C(sp)
L0026B444:
    lwc1 $f12, 0x3E0(s3)
    addiu a0, sp, 0x140
    jal func_0016F6F0
    addiu a1, sp, 0x1A0
    lwc1 $f1, 0x140(sp)
    mtc1 zero, $f0
    nop
    swc1 $f1, 0x140(s4)
    lwc1 $f1, 0x148(sp)
    swc1 $f1, 0x148(s4)
    lwc1 $f1, 0x144(sp)
    c.le.s $f1, $f0
    bc1t L0026B4A4
    nop
    swc1 $f1, 0x144(s4)
    lwc1 $f0, 0x1A4(sp)
    lwc1 $f1, -0x7CBC(gp)
    c.le.s $f0, $f1
    bc1t L0026B4A4
    nop
    lwc1 $f0, 0x3E0(s3)
    nop
    div.s $f0, $f1, $f0
    swc1 $f0, 0x144(s4)
L0026B4A4:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x14C(sp)
    b L0026B4C0
    sw v1, 0x1AC(sp)
L0026B4B8:
    sw zero, 0x144(s4)
    sw zero, 0x148(s4)
L0026B4C0:
    beql s6, zero, L0026B4F8
    lw v1, 0xBC(sp)
    lbu v1, 0x34(s4)
    andi v1, v1, 0x2
    sltu v1, zero, v1
    beqz v1, L0026B4F4
    nop
    addiu v1, zero, 0x5
    sw v1, 0x8(s4)
    lbu v1, 0x718(s4)
    bnel v1, zero, L0026B4F4
    addiu s0, zero, 0x8B
    addiu s0, zero, 0x8A
L0026B4F4:
    lw v1, 0xBC(sp)
L0026B4F8:
    beqz v1, L0026B544
    nop
    lbu v1, 0x1670(s3)
    beqz v1, L0026B544
    nop
    lbu v1, 0x3C(s4)
    andi v1, v1, 0x2
    sltu v1, zero, v1
    beqz v1, L0026B544
    nop
    addiu v0, zero, 0x6
    sw v0, 0x8(s4)
    lbu v0, 0x718(s4)
    bnel v0, zero, L0026B538
    addiu s0, zero, 0x87
    addiu s0, zero, 0x86
L0026B538:
    mtc1 zero, $f12
    jal func_0024C2C0
    daddu a0, s3, zero
L0026B544:
    beql s0, zero, L0026B578
    addiu v1, zero, 0x1
    daddu a1, s0, zero
    daddu a0, s3, zero
    jal func_0024BF30
    daddu a2, zero, zero
    mov.s $f12, $f20
    jal func_0025FE00
    addiu a0, s3, 0x860
    lhu v1, 0x438(s3)
    andi v1, v1, 0xFFFD
    sh v1, 0x438(s3)
    addiu v1, zero, 0x1
L0026B578:
    bnel s1, v1, L0026B5AC
    lw v1, 0xB8(sp)
    addiu a0, sp, 0x130
    jal func_0016FF70
    addiu a1, s3, 0x1630
    lwc1 $f12, -0x7DE0(gp)
    daddu a0, s3, zero
    jal func_00248520
    addiu a1, sp, 0x130
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x13C(sp)
    lw v1, 0xB8(sp)
L0026B5AC:
    addiu a0, zero, 0x1
    bnel v1, a0, L0026B5CC
    addiu a2, zero, 0x1
    addiu a0, s3, 0x1E00
    addiu a1, zero, 0x7
    jal func_00253AC0
    addiu a2, s3, 0x1620
    addiu a2, zero, 0x1
L0026B5CC:
    bne s7, a2, L0026B62C
    nop
    daddu a0, s4, zero
    jal func_00273470
    daddu a1, s3, zero
    beql v0, zero, L0026B5FC
    daddu a0, s4, zero
    daddu a0, s3, zero
    jal func_0024B900
    addiu a1, s3, 0x1830
    b L0026B62C
    nop
L0026B5FC:
    jal func_002735A0
    daddu a1, s3, zero
    bnez v0, L0026B62C
    nop
    daddu a0, s4, zero
    jal func_00273890
    daddu a1, s3, zero
    bnez v0, L0026B62C
    nop
    daddu a0, s4, zero
    jal func_00273B50
    daddu a1, s3, zero
L0026B62C:
    ld ra, 0xA0(sp)
L0026B630:
    lwc1 $f23, 0xC(sp)
    lq fp, 0x90(sp)
    lwc1 $f22, 0x8(sp)
    lq s7, 0x80(sp)
    lwc1 $f21, 0x4(sp)
    lq s6, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x220
}
#pragma schedule on

