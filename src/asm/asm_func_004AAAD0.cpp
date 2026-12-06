/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_00218A70(void);
extern "C" void func_00218D20(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00364F90(void);
extern "C" void func_00365570(void);
extern "C" void func_003656C0(void);
extern "C" void func_00365720(void);
extern "C" void func_0036A100(void);
extern "C" void func_00420340(void);
extern "C" void func_00420460(void);
extern "C" void func_0067ECC8(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_004AAAD0(void) {
    addiu sp, sp, -0x1C0
    lui a3, 0x76
    sd ra, 0x60(sp)
    sll t0, a2, 1
    sq s5, 0x50(sp)
    addiu a3, a3, 0x6D20
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a2, 0x18(a1)
    lw v1, 0x2B0(a0)
    addiu a2, sp, 0x180
    addiu a1, zero, 0x4
    addu v1, v1, t0
    lb s0, 0x0(v1)
    lb s5, 0x1(v1)
L004AAB20:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    sw v1, 0x4(a2)
    addiu a3, a3, 0x8
    bgtz a1, L004AAB20
    addiu a2, a2, 0x8
    dsll32 s2, s5, 24
    addiu v1, zero, -0x2
    dsra32 s2, s2, 24
    beql s2, v1, L004AB2DC
    ld ra, 0x60(sp)
    addiu v0, zero, -0x1
    bnel s2, v0, L004AAC90
    lui a1, 0x76
    dsll32 s0, s0, 24
    lui a1, 0x80
    dsra32 s0, s0, 24
    lui a2, 0x80
    sll v0, s0, 2
    daddu a0, s3, zero
    addu v0, v0, sp
    addiu a1, a1, 0x2B10
    lw s1, 0x180(v0)
    addiu a2, a2, 0x2B08
    jal func_00218A70
    daddu a3, s1, zero
    lui a1, 0x80
    lui a2, 0x80
    daddu a0, s3, zero
    addiu a1, a1, 0x2AF8
    addiu a2, a2, 0x2AF0
    jal func_00218A70
    daddu a3, s1, zero
    lui a1, 0x80
    lui a2, 0x80
    daddu a0, s3, zero
    addiu a1, a1, 0x2AE0
    addiu a2, a2, 0x2AD0
    jal func_00218A70
    daddu a3, s1, zero
    addu v0, s0, s4
    lbu v0, 0x2D8(v0)
    bnel v0, zero, L004AAC34
    lui a1, 0x80
    lui a1, 0x80
    lui a2, 0x80
    daddu a0, s3, zero
    addiu a1, a1, 0x2AC0
    addiu a2, a2, 0x2AB0
    jal func_00218A70
    daddu a3, zero, zero
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x1A8
    daddu a1, s3, zero
    addiu a2, a2, 0x2AA0
    addiu a3, a3, 0x2A98
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x1A8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1A8(sp)
    b L004AAC88
    sw s0, 0x1C(s3)
L004AAC34:
    lui a2, 0x80
    addiu a3, s1, 0x1
    daddu a0, s3, zero
    addiu a1, a1, 0x2A88
    jal func_00218A70
    addiu a2, a2, 0x2A78
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x1A0
    daddu a1, s3, zero
    addiu a2, a2, 0x2A68
    addiu a3, a3, 0x2A60
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1A0(sp)
    sw s0, 0x1C(s3)
L004AAC88:
    b L004AB2D8
    nop
L004AAC90:
    addiu a0, sp, 0x130
    addiu a1, a1, 0x6D40
    addiu v1, zero, 0x11
L004AAC9C:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L004AAC9C
    nop
    addiu a0, sp, 0xE0
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x44
    addiu v0, zero, 0x20
    dsll32 s1, s0, 24
    sb v0, 0x1B0(sp)
    dsra32 s1, s1, 24
    sb zero, 0x1B1(sp)
    addu v0, s1, s4
    lbu v0, 0x2D8(v0)
    beql v0, zero, L004AACFC
    daddu a3, zero, zero
    sll v0, s1, 2
    addu v0, v0, sp
    lw v0, 0x180(v0)
    addiu a3, v0, 0x1
L004AACFC:
    lui a1, 0x80
    lui a2, 0x80
    daddu a0, s3, zero
    addiu a1, a1, 0x2A50
    jal func_00218A70
    addiu a2, a2, 0x2A40
    jal func_00420340
    nop
    andi a2, s0, 0xFF
    andi a3, s5, 0xFF
    daddu a1, v0, zero
    jal func_00420460
    addiu a0, sp, 0x70
    addiu a2, sp, 0x70
    addiu a1, sp, 0xB0
    addiu a0, zero, 0x6
L004AAD3C:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L004AAD3C
    addiu a1, a1, 0x8
    jal func_00364F90
    nop
    daddu a0, v0, zero
    daddu a1, s1, zero
    jal func_00365720
    daddu a2, s2, zero
    jal func_00364F90
    daddu s0, v0, zero
    daddu a0, v0, zero
    daddu a1, s1, zero
    jal func_00365570
    daddu a2, s2, zero
    beql v0, zero, L004AB280
    addiu v0, zero, 0x1
    addiu a0, zero, 0x2
    beq v0, a0, L004AB138
    nop
    addiu v1, zero, 0x1
    beq v0, v1, L004AADB4
    nop
    b L004AB288
    daddu s0, zero, zero
L004AADB4:
    beql s0, a0, L004AB100
    lbu v0, 0xDE(sp)
    beql s0, v1, L004AADD8
    addiu a1, zero, 0x1
    beqz s0, L004AADD4
    nop
    b L004AB118
    lbu v0, 0xB0(sp)
L004AADD4:
    addiu a1, zero, 0x1
L004AADD8:
    beql s0, a1, L004AAED0
    lbu v0, 0xB0(sp)
    beql s0, zero, L004AADF0
    lbu v0, 0xB0(sp)
    b L004AAF1C
    nop
L004AADF0:
    sw a1, 0xF0(sp)
    sw a1, 0xF4(sp)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnez v0, L004AAE68
    sw a1, 0xF8(sp)
    lbu a0, 0xDE(sp)
    beql a0, a1, L004AAE54
    addiu v0, zero, 0x1
    addiu v1, zero, 0x2
    beql a0, v1, L004AAE40
    addiu v0, zero, 0x1
    addiu v0, zero, 0x3
    beql a0, v0, L004AAE34
    sw v1, 0x104(sp)
    b L004AAF1C
    nop
L004AAE34:
    sw a1, 0x110(sp)
    sw a1, 0x11C(sp)
    addiu v0, zero, 0x1
L004AAE40:
    addiu v1, zero, 0x2
    sw v1, 0x100(sp)
    sw v0, 0x10C(sp)
    sw v0, 0x118(sp)
    addiu v0, zero, 0x1
L004AAE54:
    addiu v1, zero, 0x2
    sw v1, 0xFC(sp)
    sw v0, 0x108(sp)
    b L004AAF1C
    sw v0, 0x114(sp)
L004AAE68:
    lbu v0, 0xC2(sp)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L004AAE8C
    lbu v0, 0xC2(sp)
    sw a1, 0x104(sp)
    sw a1, 0x110(sp)
    sw a1, 0x11C(sp)
    lbu v0, 0xC2(sp)
L004AAE8C:
    dsll32 v0, v0, 30
    dsrl32 v0, v0, 31
    beql v0, zero, L004AAEB0
    lbu v0, 0xC2(sp)
    addiu v0, zero, 0x1
    sw v0, 0x100(sp)
    sw v0, 0x10C(sp)
    sw v0, 0x118(sp)
    lbu v0, 0xC2(sp)
L004AAEB0:
    andi v0, v0, 0x1
    beqz v0, L004AAF1C
    nop
    addiu v0, zero, 0x1
    sw v0, 0xFC(sp)
    sw v0, 0x108(sp)
    b L004AAF1C
    sw v0, 0x114(sp)
L004AAED0:
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnez v0, L004AAF00
    sw a1, 0xF4(sp)
    lbu v0, 0xDE(sp)
    beqz v0, L004AAF1C
    nop
    addiu v0, zero, 0x2
    sw a1, 0x10C(sp)
    sw v0, 0x100(sp)
    b L004AAF1C
    sw a1, 0x118(sp)
L004AAF00:
    lbu v0, 0xC2(sp)
    andi v0, v0, 0x1
    beqz v0, L004AAF1C
    nop
    sw a1, 0x100(sp)
    sw a1, 0x10C(sp)
    sw a1, 0x118(sp)
L004AAF1C:
    lui v1, 0x76
    lui v0, 0x76
    lwc1 $f0, 0x6D90(v1)
    lwc1 $f2, 0x6D94(v0)
    swc1 $f0, 0xA0(sp)
    lui v1, 0x76
    lui v0, 0x76
    lwc1 $f0, 0x6D9C(v0)
    lwc1 $f1, 0x6D98(v1)
    swc1 $f2, 0xA4(sp)
    lbu v0, 0xB0(sp)
    addiu v1, zero, 0x1
    sw v1, 0xE4(sp)
    swc1 $f1, 0xA8(sp)
    sw v1, 0xE8(sp)
    swc1 $f0, 0xAC(sp)
    sw v1, 0xE0(sp)
    andi v1, v0, 0x3
    sll v1, v1, 2
    dsll32 v0, v0, 29
    addu v1, v1, sp
    dsrl32 v0, v0, 31
    lw v1, 0xA0(v1)
    bnez v0, L004AB040
    sw v1, 0xEC(sp)
    lwc1 $f2, 0xD8(sp)
    lui v0, 0x4270
    mtc1 v0, $f1
    lui v0, 0x4F00
    div.s $f1, $f2, $f1
    mtc1 v0, $f0
    nop
    nop
    c.le.s $f0, $f1
    bc1tl L004AAFBC
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L004AAFD4
    addiu v1, zero, 0x3C
L004AAFBC:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
    addiu v1, zero, 0x3C
L004AAFD4:
    lui v0, 0x4F00
    divu a0, v1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f2
    mfhi a2
    bc1tl L004AB004
    sub.s $f0, $f2, $f0
    cvt.w.s $f0, $f2
    mfc1 v1, $f0
    b L004AB01C
    addiu v0, zero, 0x3C
L004AB004:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    addiu v0, zero, 0x3C
L004AB01C:
    lui a1, 0x80
    divu v1, v0
    lhu t0, 0xDC(sp)
    addiu a0, sp, 0x1B0
    mfhi a3
    jal func_00681230
    addiu a1, a1, 0x2A30
    b L004AB114
    nop
L004AB040:
    lwc1 $f2, 0xB4(sp)
    lui v0, 0x4270
    mtc1 v0, $f1
    lui v0, 0x4F00
    div.s $f1, $f2, $f1
    mtc1 v0, $f0
    nop
    nop
    c.le.s $f0, $f1
    bc1tl L004AB07C
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L004AB094
    addiu v1, zero, 0x3C
L004AB07C:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
    addiu v1, zero, 0x3C
L004AB094:
    lui v0, 0x4F00
    divu a0, v1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f2
    mfhi a2
    bc1tl L004AB0C4
    sub.s $f0, $f2, $f0
    cvt.w.s $f0, $f2
    mfc1 v1, $f0
    b L004AB0DC
    addiu v0, zero, 0x3C
L004AB0C4:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    addiu v0, zero, 0x3C
L004AB0DC:
    lui a1, 0x80
    divu v1, v0
    lhu t0, 0xC0(sp)
    addiu a0, sp, 0x1B0
    mfhi a3
    jal func_00681230
    addiu a1, a1, 0x2A20
    b L004AB114
    nop
L004AB100:
    beqz v0, L004AB110
    sw v1, 0xF4(sp)
    b L004AB114
    sw a0, 0x100(sp)
L004AB110:
    sw v1, 0x100(sp)
L004AB114:
    lbu v0, 0xB0(sp)
L004AB118:
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnel v0, zero, L004AB12C
    addiu v0, zero, 0x2
    addiu v0, zero, 0x1
L004AB12C:
    sw v0, 0x120(sp)
    b L004AB284
    sb zero, 0x26(s3)
L004AB138:
    beql s0, a0, L004AB1A0
    addiu v0, zero, 0x1
    addiu v0, zero, 0x1
    beql s0, v0, L004AB160
    addiu v0, zero, 0x1
    beqz s0, L004AB15C
    nop
    b L004AB1A8
    addiu a0, zero, 0x1
L004AB15C:
    addiu v0, zero, 0x1
L004AB160:
    beql s0, v0, L004AB180
    sw v0, 0xF4(sp)
    beql s0, zero, L004AB178
    sw v0, 0xF0(sp)
    b L004AB184
    addiu v0, zero, 0x1
L004AB178:
    sw v0, 0xF4(sp)
    sw v0, 0xF8(sp)
L004AB180:
    addiu v0, zero, 0x1
L004AB184:
    lui a1, 0x80
    addiu a0, sp, 0x1B0
    sw v0, 0xE0(sp)
    jal func_00681230
    addiu a1, a1, 0x2A10
    b L004AB1A4
    nop
L004AB1A0:
    sw v0, 0xF4(sp)
L004AB1A4:
    addiu a0, zero, 0x1
L004AB1A8:
    bne s0, a0, L004AB24C
    nop
    sltiu at, s1, 0x8
    beql at, zero, L004AB284
    sb zero, 0x26(s3)
    lui v1, 0x80
    sll v0, s1, 2
    addiu v1, v1, 0x2880
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    b L004AB274
    sw a0, 0x120(sp)
    addiu v0, zero, 0x2
    b L004AB274
    sw v0, 0x120(sp)
    b L004AB274
    sw a0, 0x120(sp)
    addiu v0, zero, 0x2
    b L004AB274
    sw v0, 0x120(sp)
    addiu v0, zero, 0x2
    b L004AB274
    sw v0, 0x120(sp)
    b L004AB274
    sw a0, 0x120(sp)
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_0036A100
    addiu a1, zero, 0x7
    andi v0, v0, 0xFFFF
    addiu v0, v0, -0x1
    bnel s2, v0, L004AB244
    addiu v0, zero, 0x2
    addiu v0, zero, 0x1
    b L004AB274
    sw v0, 0x120(sp)
L004AB244:
    b L004AB274
    sw v0, 0x120(sp)
L004AB24C:
    jal func_00364F90
    nop
    daddu a1, s1, zero
    daddu a2, s2, zero
    jal func_003656C0
    daddu a0, v0, zero
    bnel v0, zero, L004AB270
    addiu v0, zero, 0x2
    addiu v0, zero, 0x1
L004AB270:
    sw v0, 0x120(sp)
L004AB274:
    sb zero, 0x26(s3)
    b L004AB284
    nop
L004AB280:
    sb v0, 0x26(s3)
L004AB284:
    daddu s0, zero, zero
L004AB288:
    b L004AB2B4
    sltiu v0, s0, 0x11
L004AB290:
    lui a1, 0x80
    addu v0, v0, sp
    daddu a0, s3, zero
    lw a2, 0x130(v0)
    lw a3, 0xE0(v0)
    jal func_00218A70
    addiu a1, a1, 0x2A00
    addiu s0, s0, 0x1
    sltiu v0, s0, 0x11
L004AB2B4:
    bnel v0, zero, L004AB290
    sll v0, s0, 2
    lui a1, 0x80
    lui a2, 0x80
    daddu a0, s3, zero
    addiu a1, a1, 0x29F0
    addiu a2, a2, 0x29E0
    jal func_00218D20
    addiu a3, sp, 0x1B0
L004AB2D8:
    ld ra, 0x60(sp)
L004AB2DC:
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1C0
}
#pragma schedule on

