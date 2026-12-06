/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0010D300(void);
extern "C" void func_0010D330(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_001EF220(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F93C0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F96E0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA490(void);
extern "C" void func_00249620(void);
extern "C" void func_00249640(void);
extern "C" void func_0024ADA0(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C2C0(void);
extern "C" void func_0024C2D0(void);
extern "C" void func_0024C300(void);
extern "C" void func_0024C370(void);
extern "C" void func_0024C3F0(void);
extern "C" void func_0024C400(void);
extern "C" void func_002511C0(void);
extern "C" void func_0025FE00(void);
extern "C" void func_002676B0(void);
extern "C" void func_002726A0(void);
extern "C" void Message_MsgShakeCamera_MakeSharedPtr2(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002AFA80(void);
extern "C" void func_002AFBD0(void);
extern "C" void func_002F1700(void);
extern "C" void func_003EB3B0(void);
extern "C" void func_003EB3C0(void);
extern "C" void func_003EB480(void);
extern "C" void func_003EB490(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067B4B8(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_0026EF00(void) {
    addiu sp, sp, -0x1C0
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, zero, zero
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw v1, 0x8(a0)
    bnez v1, L0026F43C
    daddu s3, a1, zero
    addiu a0, sp, 0x1A0
    addiu a1, s3, 0x1DD0
    jal func_001F93C0
    daddu s2, zero, zero
    addiu a0, sp, 0x1A0
    jal func_001F96E0
    addiu a1, s3, 0x470
    mov.s $f20, $f0
    addiu a0, sp, 0x1A0
    jal func_001F96E0
    addiu a1, s3, 0x460
    addiu v1, zero, -0x1
    addiu v0, zero, 0x3
    sw v1, 0x198(s4)
    mtc1 zero, $f1
    sw zero, 0x24(s4)
    sw zero, 0x1AC(s4)
    lbu v1, 0x38F(s3)
    beql v1, v0, L0026F0F4
    addiu v0, zero, 0x5
    addiu v0, zero, 0x1
    beq v1, v0, L0026EFE4
    nop
    lwc1 $f1, -0x7C20(gp)
    c.lt.s $f20, $f1
    bc1tl L0026EFD8
    addiu s0, zero, 0x1F
    lwc1 $f1, -0x7EFC(gp)
    c.lt.s $f1, $f20
    bc1fl L0026EFC0
    lui v0, 0x8000
    addiu s0, zero, 0x1F
    b L0026EFD8
    nop
L0026EFC0:
    mtc1 v0, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L0026EFD8
    addiu s0, zero, 0x20
    addiu s0, zero, 0x1F
L0026EFD8:
    addiu s1, zero, 0x1
    b L0026F100
    sw s1, 0x8(s4)
L0026EFE4:
    c.lt.s $f0, $f1
    bc1tl L0026F024
    lwc1 $f0, 0x1DD8(s3)
    lwc1 $f0, 0x1DD8(s3)
    addiu s0, zero, 0x22
    lwc1 $f13, 0x1DD0(s3)
    jal func_0067B4B8
    neg.s $f12, $f0
    lwc1 $f1, -0x7C50(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    addiu v0, v0, 0x4000
    b L0026F050
    sw v0, 0x3CC(s3)
L0026F024:
    addiu s0, zero, 0x21
    lwc1 $f13, 0x1DD0(s3)
    jal func_0067B4B8
    neg.s $f12, $f0
    lwc1 $f1, -0x7C50(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    addiu v0, v0, -0x4000
    sw v0, 0x3CC(s3)
L0026F050:
    addiu v1, zero, 0x2
    lui v0, 0x85
    sw v1, 0x8(s4)
    addiu v0, v0, -0x5D40
    sb zero, 0x37C(s3)
    addiu a0, sp, 0x190
    addiu a1, s3, 0x1DD0
    jal func_001F9760
    sw v0, 0x19C(sp)
    jal Vec3_Normalize
    addiu a0, sp, 0x190
    lwc1 $f2, 0x194(sp)
    lwc1 $f1, -0x7C24(gp)
    c.lt.s $f2, $f1
    bc1fl L0026F098
    lui v0, 0x4100
    swc1 $f1, 0x194(sp)
    lui v0, 0x4100
L0026F098:
    mtc1 v0, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L0026F0B4
    mov.s $f12, $f0
    mov.s $f0, $f1
    mov.s $f12, $f0
L0026F0B4:
    addiu a0, sp, 0xD0
    jal func_0016F6E0
    addiu a1, sp, 0x190
    addiu a0, sp, 0xC0
    addiu a1, s3, 0x1DD0
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu s2, zero, 0x1
    addiu v0, v0, -0x5D40
    daddu s1, s2, zero
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sb s2, 0x390(s3)
    b L0026F100
    sw v0, 0x19C(sp)
L0026F0F4:
    addiu s0, zero, 0x8E
    sw v0, 0x8(s4)
    addiu s1, zero, 0x1
L0026F100:
    daddu a1, s0, zero
    daddu a0, s3, zero
    jal func_0024BF30
    addiu a2, zero, 0x1
    lwc1 $f0, 0x1DD0(s3)
    swc1 $f0, 0x140(s4)
    lwc1 $f0, 0x1DD8(s3)
    swc1 $f0, 0x148(s4)
    lbu v0, 0x37C(s3)
    bnel v0, zero, L0026F138
    lw v1, 0x2DD4(s3)
    lwc1 $f0, 0x1DD4(s3)
    swc1 $f0, 0x144(s4)
    lw v1, 0x2DD4(s3)
L0026F138:
    addiu v0, zero, 0x1
    bne v1, v0, L0026F190
    nop
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x140
    jal func_001F9760
    sw v0, 0x18C(sp)
    jal Vec3_Normalize
    addiu a0, sp, 0x180
    lwc1 $f1, 0x180(sp)
    lui v0, 0x85
    lwc1 $f0, 0x2DE8(s3)
    addiu v0, v0, -0x5D40
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x140(s4)
    lwc1 $f1, 0x188(sp)
    lwc1 $f0, 0x2DE8(s3)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x148(s4)
    sw v0, 0x18C(sp)
L0026F190:
    beqz s1, L0026F1A4
    nop
    lhu v0, 0x438(s3)
    andi v0, v0, 0xFFFD
    sh v0, 0x438(s3)
L0026F1A4:
    beql s2, zero, L0026F1B8
    sb zero, 0x37F(s3)
    jal func_00249620
    daddu a0, s3, zero
    sb zero, 0x37F(s3)
L0026F1B8:
    daddu a0, s3, zero
    sb zero, 0x37E(s3)
    sb zero, 0x380(s3)
    jal func_00249640
    sw zero, 0x2658(s3)
    bnel v0, zero, L0026F238
    lbu v1, 0x38F(s3)
    jal func_00680488
    nop
    mtc1 v0, $f0
    lui v1, 0x3000
    cvt.s.w $f1, $f0
    lui v0, 0x3F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L0026F224
    lui v0, 0xA
    lui v0, 0xB
    daddu a0, s3, zero
    jal func_0024ADA0
    ori a1, v0, 0x3FA9
    b L0026F26C
    daddu a0, s3, zero
L0026F224:
    daddu a0, s3, zero
    jal func_0024ADA0
    ori a1, v0, 0x3FA9
    b L0026F268
    nop
L0026F238:
    addiu v0, zero, 0x1
    bnel v1, v0, L0026F25C
    lui v0, 0x1A
    lui v0, 0x1B
    daddu a0, s3, zero
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    b L0026F268
    nop
L0026F25C:
    daddu a0, s3, zero
    jal func_0024ADA0
    ori a1, v0, 0x6A9
L0026F268:
    daddu a0, s3, zero
L0026F26C:
    jal func_002511C0
    nop
    bnel v0, zero, L0026F290
    addiu v0, zero, 0x1
    addiu v1, zero, 0x1
    addiu v0, zero, 0x2
    sb v1, 0x47(s4)
    sw v0, 0x8(s4)
    addiu v0, zero, 0x1
L0026F290:
    lui t0, 0x7D
    addiu a0, sp, 0x1B8
    sb v0, 0x601(s3)
    addiu a1, gp, -0x6BD4
    addiu a2, gp, -0x6BD0
    addiu a3, gp, -0x6BCC
    addiu t0, t0, -0x57E0
    jal Message_MsgShakeCamera_MakeSharedPtr2
    addiu t1, gp, -0x6BC8
    lw v1, 0x1B8(sp)
    lw v0, 0x1BC(sp)
    sw v1, 0x1B0(sp)
    beqz v0, L0026F2D8
    sw v0, 0x1B4(sp)
    lw v1, 0x1B4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0026F2D8:
    lw v0, -0x5028(gp)
    lui a1, 0x7D
    addiu a0, s3, 0x20
    addiu a1, a1, -0x57D0
    addiu a2, zero, 0x1313
    lw a3, 0xC4(v0)
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x1B0
    lw s0, 0x1B4(sp)
    beql s0, zero, L0026F348
    lw s0, 0x1BC(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0026F344
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0026F344
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0026F344:
    lw s0, 0x1BC(sp)
L0026F348:
    beql s0, zero, L0026F394
    lbu a0, 0x38E(s3)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0026F390
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0026F390
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0026F390:
    lbu a0, 0x38E(s3)
L0026F394:
    addiu v1, zero, 0xA
    bne a0, v1, L0026F42C
    nop
    lw a0, 0x198(s4)
    addiu v1, zero, -0x1
    bne a0, v1, L0026F42C
    nop
    addiu a0, sp, 0x140
    jal func_001FA490
    addiu a1, s3, 0x80
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0026F414
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0026F404
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x1230
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0026F404:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0026F414:
    addiu a1, zero, 0x14F
    addiu a2, sp, 0x140
    daddu a3, s3, zero
    jal func_002AF780
    daddu t0, zero, zero
    sw v0, 0x198(s4)
L0026F42C:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0026FA0C
    sw v1, 0x1AC(sp)
L0026F43C:
    lw v1, 0x2DD4(s3)
    beql v1, zero, L0026F4E0
    lbu a0, 0x37C(s3)
    jal func_001EF220
    daddu a0, s3, zero
    lui v1, 0x85
    addiu a0, sp, 0x130
    addiu v1, v1, -0x5D40
    daddu a1, v0, zero
    jal func_001F9760
    sw v1, 0x13C(sp)
    lwc1 $f2, 0x2DD8(s3)
    lwc1 $f1, 0x130(sp)
    lwc1 $f0, 0x138(sp)
    sub.s $f2, $f1, $f2
    swc1 $f2, 0x130(sp)
    lwc1 $f1, 0x2DDC(s3)
    sub.s $f0, $f0, $f1
    mula.s $f0, $f0
    swc1 $f0, 0x138(sp)
    lwc1 $f0, 0x2DE4(s3)
    madd.s $f1, $f2, $f2
    mul.s $f0, $f0, $f0
    c.le.s $f1, $f0
    bc1tl L0026F4AC
    lwc1 $f2, 0x3E0(s3)
    b L0026F4D0
    sw zero, 0x2DD4(s3)
L0026F4AC:
    lui v1, 0x40A0
    lwc1 $f1, 0x2DE0(s3)
    mtc1 v1, $f0
    nop
    add.s $f1, $f1, $f2
    c.le.s $f1, $f0
    bc1t L0026F4D0
    swc1 $f1, 0x2DE0(s3)
    sw zero, 0x2DD4(s3)
L0026F4D0:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0026F508
    sw v1, 0x13C(sp)
L0026F4E0:
    addiu v1, zero, 0x1
    bnel a0, v1, L0026F50C
    lwc1 $f1, 0x3E0(s3)
    lwc1 $f1, -0x6BC4(gp)
    lwc1 $f0, 0x140(s4)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x140(s4)
    lwc1 $f0, 0x148(s4)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x148(s4)
L0026F508:
    lwc1 $f1, 0x3E0(s3)
L0026F50C:
    addiu v1, zero, 0x1
    lwc1 $f0, 0x1AC(s4)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x1AC(s4)
    lw a0, 0x8(s4)
    bnel a0, v1, L0026F5E8
    addiu v1, zero, 0x2
    lui v0, 0x3F80
    daddu a0, s3, zero
    jal func_0024C300
    sw v0, 0x3EC(s3)
    bnel v0, zero, L0026F55C
    daddu a0, s3, zero
    jal func_0024C2D0
    daddu a0, s3, zero
    lwc1 $f1, 0x1AC(s4)
    c.lt.s $f0, $f1
    bc1fl L0026FA10
    lw a0, 0x198(s4)
    daddu a0, s3, zero
L0026F55C:
    jal func_00249640
    nop
    addiu v1, zero, 0x1
    bnel v0, v1, L0026FA0C
    daddu s5, v1, zero
    lbu a0, 0x38E(s3)
    addiu v1, zero, 0x10
    bnel a0, v1, L0026F58C
    addiu v0, zero, 0xF
    addiu v1, zero, 0x5
    b L0026FA0C
    sw v1, 0x8(s4)
L0026F58C:
    bnel a0, v0, L0026F5CC
    daddu a0, s4, zero
    addiu v0, zero, 0x7
    daddu a0, s3, zero
    mtc1 zero, $f12
    jal func_0024C2C0
    sw v0, 0x8(s4)
    daddu a0, s3, zero
    addiu a1, zero, 0xA8
    jal func_0024BF30
    daddu a2, zero, zero
    lwc1 $f12, 0x13CC(s3)
    jal func_003EB490
    daddu a0, s3, zero
    b L0026FA0C
    nop
L0026F5CC:
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s3, zero
    jal func_002F1700
    lw a0, 0x424(s3)
    b L0026FA0C
    sb zero, 0x381(s3)
L0026F5E8:
    bnel a0, v1, L0026F768
    addiu v1, zero, 0x3
    jal func_00249620
    daddu a0, s3, zero
    lui a0, 0x3F80
    lui v1, 0x88
    sw a0, 0x3EC(s3)
    lw v1, -0x850(v1)
    addiu a0, zero, 0x3A
    bnel v1, a0, L0026F6A8
    lbu a0, 0x37C(s3)
    lwc1 $f1, 0x148(s4)
    lui v0, 0x85
    lwc1 $f0, 0x140(s4)
    addiu v0, v0, -0x5D40
    lwc1 $f12, -0x7C1C(gp)
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x120
    sw v0, 0x12C(sp)
    swc1 $f0, 0x120(sp)
    swc1 $f1, 0x128(sp)
    jal func_0016F6D0
    sw zero, 0x124(sp)
    lwc1 $f12, 0x3E0(s3)
    addiu a0, sp, 0xA0
    jal func_0016F6D0
    addiu a1, sp, 0xB0
    lwc1 $f12, -0x7C24(gp)
    addiu a0, sp, 0x90
    jal func_0016F6F0
    addiu a1, sp, 0xA0
    addiu a0, sp, 0x80
    addiu a1, sp, 0x120
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu a0, s4, 0x140
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x120
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    jal func_001F92E0
    sw v0, 0xBC(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x12C(sp)
    lbu a0, 0x37C(s3)
L0026F6A8:
    addiu v1, zero, 0x1
    bne a0, v1, L0026FA0C
    nop
    jal func_0024C400
    daddu a0, s3, zero
    addiu v1, zero, 0x22
    beql v0, v1, L0026F6D0
    addiu s0, zero, 0x28
    addiu v1, zero, 0x21
    addiu s0, zero, 0x27
L0026F6D0:
    mtc1 zero, $f12
    jal func_0024C2C0
    daddu a0, s3, zero
    daddu a1, s0, zero
    daddu a0, s3, zero
    jal func_0024BF30
    daddu a2, zero, zero
    jal func_0024C3F0
    daddu a0, s3, zero
    jal func_00249620
    daddu a0, s3, zero
    addiu v1, zero, 0x3
    addiu v0, zero, 0xA
    sw v1, 0x8(s4)
    lwc1 $f0, 0x13C0(s3)
    swc1 $f0, 0x24(s4)
    lbu v1, 0x38E(s3)
    bnel v1, v0, L0026F728
    lhu v1, 0x438(s3)
    lwc1 $f0, 0x13C4(s3)
    swc1 $f0, 0x24(s4)
    lhu v1, 0x438(s3)
L0026F728:
    lui v0, 0x4000
    mtc1 v0, $f0
    andi v0, v1, 0xFFFD
    sh v0, 0x438(s3)
    sb zero, 0x37C(s3)
    lwc1 $f1, 0x144(s4)
    c.lt.s $f1, $f0
    bc1fl L0026F754
    lui v0, 0x1E
    swc1 $f0, 0x144(s4)
    lui v0, 0x1E
L0026F754:
    daddu a0, s3, zero
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    b L0026FA0C
    nop
L0026F768:
    bnel a0, v1, L0026F82C
    addiu v1, zero, 0x4
    lwc1 $f2, 0x3E0(s3)
    lui v0, 0x3F80
    lwc1 $f1, 0x24(s4)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f2
    swc1 $f1, 0x24(s4)
    sw v0, 0x3EC(s3)
    lwc1 $f1, 0x24(s4)
    c.le.s $f1, $f0
    bc1fl L0026F81C
    daddu a0, s3, zero
    jal func_00249640
    daddu a0, s3, zero
    bnel v0, zero, L0026F7B8
    daddu a0, s3, zero
    b L0026F818
    addiu s5, zero, 0x1
L0026F7B8:
    jal func_0024C400
    nop
    addiu v1, zero, 0x28
    beql v0, v1, L0026F7F8
    addiu a1, zero, 0x24
    addiu v1, zero, 0x26
    beq v0, v1, L0026F7F4
    nop
    addiu v1, zero, 0x27
    beql v0, v1, L0026F7F8
    addiu a1, zero, 0x23
    addiu v1, zero, 0x25
    addiu a1, zero, 0x23
    b L0026F7F8
    nop
L0026F7F4:
    addiu a1, zero, 0x24
L0026F7F8:
    daddu a0, s3, zero
    jal func_0024BF30
    daddu a2, zero, zero
    jal func_00249620
    daddu a0, s3, zero
    sb zero, 0x390(s3)
    addiu v0, zero, 0x4
    sw v0, 0x8(s4)
L0026F818:
    daddu a0, s3, zero
L0026F81C:
    jal func_00249620
    nop
    b L0026FA0C
    nop
L0026F82C:
    bnel a0, v1, L0026F860
    addiu v1, zero, 0x5
    jal func_0024C300
    daddu a0, s3, zero
    beql v0, zero, L0026F850
    daddu a0, s3, zero
    addiu v0, zero, 0x9
    sw v0, 0x8(s4)
    daddu a0, s3, zero
L0026F850:
    jal func_00249620
    nop
    b L0026FA0C
    nop
L0026F860:
    bnel a0, v1, L0026F89C
    addiu v1, zero, 0x6
    daddu a0, s3, zero
    addiu a1, zero, 0x8E
    jal func_0024BF30
    daddu a2, zero, zero
    jal func_00249620
    daddu a0, s3, zero
    addiu v0, zero, 0x6
    sw v0, 0x8(s4)
    lwc1 $f12, 0x13C8(s3)
    jal func_003EB480
    daddu a0, s3, zero
    b L0026FA0C
    nop
L0026F89C:
    bnel a0, v1, L0026F8D8
    addiu v1, zero, 0x7
    jal func_003EB3B0
    addiu a0, s3, 0x2E70
    bnez v0, L0026FA0C
    nop
    daddu a0, s3, zero
    addiu a1, zero, 0x8F
    jal func_0024BF30
    daddu a2, zero, zero
    jal func_00249620
    daddu a0, s3, zero
    addiu v1, zero, 0x4
    b L0026FA0C
    sw v1, 0x8(s4)
L0026F8D8:
    bnel a0, v1, L0026F908
    addiu v1, zero, 0x8
    mtc1 zero, $f12
    jal func_0025FE00
    addiu a0, s3, 0x860
    jal func_003EB3C0
    addiu a0, s3, 0x2E70
    bnez v0, L0026FA0C
    nop
    addiu v1, zero, 0x9
    b L0026FA0C
    sw v1, 0x8(s4)
L0026F908:
    bnel a0, v1, L0026F93C
    addiu v1, zero, 0x9
    lwc1 $f12, 0x3E0(s3)
    jal func_0024C370
    daddu a0, s3, zero
    beqz v0, L0026FA0C
    nop
    mtc1 zero, $f12
    jal func_0025FE00
    addiu a0, s3, 0x860
    addiu v1, zero, 0x9
    b L0026FA0C
    sw v1, 0x8(s4)
L0026F93C:
    bne a0, v1, L0026FA0C
    nop
    lui v0, 0x3F80
    daddu a0, s4, zero
    sw v0, 0x3EC(s3)
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s3, zero
    daddu a0, s3, zero
    daddu a1, zero, zero
    jal func_0024BF30
    daddu a2, zero, zero
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_0025FE00
    addiu a0, s3, 0x860
    jal func_00249620
    daddu a0, s3, zero
    jal func_002F1700
    lw a0, 0x424(s3)
    sb zero, 0x381(s3)
    addiu v1, zero, -0x1
    sb zero, 0x38E(s3)
    lw a0, 0x198(s4)
    beq a0, v1, L0026FA0C
    nop
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0026F9FC
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0026F9EC
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x1230
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0026F9EC:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0026F9FC:
    jal func_002AFBD0
    lw a1, 0x198(s4)
    addiu v1, zero, -0x1
    sw v1, 0x198(s4)
L0026FA0C:
    lw a0, 0x198(s4)
L0026FA10:
    addiu v1, zero, -0x1
    beq a0, v1, L0026FA94
    nop
    addiu a0, sp, 0xE0
    jal func_001FA490
    addiu a1, s3, 0x80
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L0026FA80
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L0026FA70
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x88
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x1230
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0026FA70:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L0026FA80:
    addiu a2, sp, 0xE0
    lw a1, 0x198(s4)
    daddu a3, zero, zero
    jal func_002AFA80
    daddu t0, zero, zero
L0026FA94:
    beql s5, zero, L0026FB5C
    sb zero, 0x37E(s3)
    daddu a0, s4, zero
    jal func_002726A0
    daddu a1, s3, zero
    jal func_00249640
    daddu a0, s3, zero
    bnez v0, L0026FB58
    nop
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    addiu v1, zero, 0x1
    bnel v0, v1, L0026FAE8
    lui a0, 0x88
    daddu a0, s4, zero
    addiu a1, zero, 0x1B
    jal func_002676B0
    daddu a2, s3, zero
    b L0026FB58
    nop
L0026FAE8:
    jal func_0010D300
    addiu a0, a0, -0x850
    addiu v1, zero, 0x1
    bnel v0, v1, L0026FB14
    lbu v0, 0x397(s3)
    daddu a0, s4, zero
    addiu a1, zero, 0x1B
    jal func_002676B0
    daddu a2, s3, zero
    b L0026FB58
    nop
L0026FB14:
    bnel v0, v1, L0026FB4C
    daddu a0, s4, zero
    lw v0, -0x5028(gp)
    lw v0, 0x164(v0)
    slti at, v0, 0x2
    bnez at, L0026FB48
    nop
    daddu a0, s4, zero
    addiu a1, zero, 0x1C
    jal func_002676B0
    daddu a2, s3, zero
    b L0026FB58
    nop
L0026FB48:
    daddu a0, s4, zero
L0026FB4C:
    addiu a1, zero, 0x1B
    jal func_002676B0
    daddu a2, s3, zero
L0026FB58:
    sb zero, 0x37E(s3)
L0026FB5C:
    ld ra, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1C0
}
#pragma schedule on

