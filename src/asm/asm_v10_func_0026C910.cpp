/* ASM FALLBACK: no C attempt: ~1000-instruction branchy function with dozens of vector temporaries, one-shot C judged infeasible */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001DA790(void);
extern "C" void func_001DA7A0(void);
extern "C" void func_001EF220(void);
extern "C" void func_001EF2D0(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F96E0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_001FA490(void);
extern "C" void func_002482F0(void);
extern "C" void func_00248520(void);
extern "C" void func_00248AA0(void);
extern "C" void func_0024ADA0(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C2C0(void);
extern "C" void func_0025FE00(void);
extern "C" void func_002600C0(void);
extern "C" void func_002676B0(void);
extern "C" void func_0026C890(void);
extern "C" void func_0026D970(void);
extern "C" void func_00274520(void);
extern "C" void func_00274EA0(void);
extern "C" void func_00274F20(void);
extern "C" void func_00274F30(void);
extern "C" void Message_MsgCatchBarStatus_MakeSharedPtr(void);
extern "C" void func_002AF160(void);
extern "C" void func_002AF2C0(void);
extern "C" void func_002AF310(void);
extern "C" void func_002BE0C0(void);
extern "C" void func_003EB6D0(void);
extern "C" void func_004E3970(void);
extern "C" void func_00518920(void);
extern "C" void func_005189C0(void);
extern "C" void func_0067B488(void);
#pragma schedule off
extern "C" asm void func_0026C910(void) {
    addiu sp, sp, -0x460
    lui v0, 0x85
    sd ra, 0x90(sp)
    addiu v0, v0, -0x5D40
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    addiu a0, sp, 0x410
    sq s0, 0x10(sp)
    addiu a1, s4, 0x140
    swc1 $f21, 0x4(sp)
    daddu s2, zero, zero
    swc1 $f20, 0x0(sp)
    daddu s1, zero, zero
    sw v0, 0x43C(sp)
    mtc1 zero, $f21
    sw v0, 0x42C(sp)
    sw v0, 0x41C(sp)
    sw zero, 0x430(sp)
    sw zero, 0x434(sp)
    sw zero, 0x438(sp)
    sw zero, 0x420(sp)
    sw zero, 0x424(sp)
    jal func_001F9760
    sw zero, 0x428(sp)
    lw s7, 0x130(s4)
    lui v0, 0x3F80
    mtc1 v0, $f0
    sw zero, 0x45C(sp)
    lwc1 $f20, 0x1AC(s4)
    c.le.s $f20, $f0
    bc1t L0026C9B0
    daddu s0, zero, zero
    mov.s $f20, $f0
L0026C9B0:
    jal func_001EF220
    daddu a0, s3, zero
    daddu a2, v0, zero
    addiu a0, sp, 0x400
    jal func_0026C890
    daddu a1, s4, zero
    jal func_001EF2D0
    daddu a0, s3, zero
    lwc1 $f12, 0x3DC(s3)
    daddu a2, v0, zero
    addiu a0, s4, 0x220
    jal func_002BE0C0
    daddu a1, s3, zero
    addiu a0, sp, 0x3F0
    jal func_001F93C0
    addiu a1, sp, 0x400
    addiu a0, sp, 0x3E0
    addiu a1, sp, 0x3F0
    jal func_001DA7A0
    addiu a2, s4, 0x380
    daddu a0, s3, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    daddu a0, v0, zero
    addiu a1, s4, 0x3C0
    jal func_002AF160
    addiu a2, sp, 0x3E0
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    daddu a0, v0, zero
    addiu a1, s4, 0x3B0
    jal func_002AF160
    addiu a2, sp, 0x3E0
    lw a0, 0x8(s4)
    bnel a0, zero, L0026CB70
    addiu v1, zero, 0x1
    addiu v1, zero, 0x1
    lui v0, 0x3F80
    sw v1, 0x8(s4)
    sw zero, 0x14(s4)
    sw zero, 0x18(s4)
    sw zero, 0x1C(s4)
    sw zero, 0x20(s4)
    sw zero, 0x24(s4)
    sw v0, 0x1AC(s4)
    sw zero, 0x7C(s4)
    lbu v0, 0x37C(s3)
    bnel v0, zero, L0026CA90
    lwc1 $f1, 0x404(sp)
    lw v1, 0x3D8(s4)
    addiu v0, zero, 0x2
    bnel v1, v0, L0026CAC8
    addiu a1, zero, 0x3A
    b L0026CAC8
    addiu a1, zero, 0x79
L0026CA90:
    lwc1 $f0, -0x7C54(gp)
    c.le.s $f1, $f0
    bc1tl L0026CAB8
    lw v1, 0x3D8(s4)
    lw v1, 0x3D8(s4)
    addiu v0, zero, 0x2
    bnel v1, v0, L0026CAC8
    addiu a1, zero, 0x37
    b L0026CAC8
    addiu a1, zero, 0x77
L0026CAB8:
    addiu v0, zero, 0x2
    bnel v1, v0, L0026CAC8
    addiu a1, zero, 0x36
    addiu a1, zero, 0x76
L0026CAC8:
    daddu a0, s3, zero
    jal func_0024BF30
    daddu a2, zero, zero
    lwc1 $f12, -0x6BF0(gp)
    jal func_0025FE00
    addiu a0, s3, 0x860
    addiu a1, zero, 0x1
    daddu a0, s3, zero
    jal func_002482F0
    sb a1, 0x37F(s3)
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    sw zero, 0x260(sp)
    sw v0, 0x26C(sp)
    lui v0, 0x3F80
    sw zero, 0x268(sp)
    jal func_001EF220
    sw v0, 0x264(sp)
    daddu a1, v0, zero
    addiu a0, sp, 0x250
    jal func_000ED300
    addiu a2, sp, 0x260
    lwc1 $f12, 0x1310(s3)
    addiu a0, s4, 0x210
    addiu a1, s4, 0x390
    jal func_00274EA0
    addiu a2, sp, 0x250
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x25C(sp)
    b L0026D330
    sw v0, 0x26C(sp)
L0026CB70:
    bnel a0, v1, L0026CBC0
    addiu v0, zero, 0x2
    jal func_002600C0
    addiu a0, s3, 0x860
    lwc1 $f1, -0x6BEC(gp)
    c.le.s $f0, $f1
    bc1t L0026D330
    nop
    addiu v1, zero, 0x2
    lui v0, 0x3F80
    sw v1, 0x8(s4)
    mtc1 v0, $f12
    jal func_0025FE00
    addiu a0, s3, 0x860
    lui v0, 0xC
    daddu a0, s3, zero
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    b L0026D330
    nop
L0026CBC0:
    bnel a0, v0, L0026CCE8
    slti v0, a0, 0x3
    lwc1 $f12, 0x3DC(s3)
    jal func_00274F20
    addiu a0, s4, 0x210
    jal func_00274F30
    addiu a0, s4, 0x210
    mov.s $f20, $f0
    daddu a0, s3, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    daddu a0, v0, zero
    jal func_002AF2C0
    mov.s $f12, $f20
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    daddu a0, v0, zero
    jal func_002AF2C0
    mov.s $f12, $f20
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.lt.s $f20, $f0
    bc1tl L0026D330
    addiu s0, zero, 0x1
    addiu v0, zero, 0x3
    daddu a0, s3, zero
    sw v0, 0x8(s4)
    lui v0, 0xD
    sw zero, 0x6C(s4)
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    jal func_001EF220
    daddu a0, s3, zero
    daddu a2, v0, zero
    addiu a0, sp, 0x3D0
    jal func_000ED2F0
    addiu a1, s4, 0x390
    jal Vec3_Normalize
    addiu a0, sp, 0x3D0
    addiu a0, s4, 0x370
    jal func_001F96E0
    addiu a1, sp, 0x3D0
    jal func_0067B488
    mov.s $f12, $f0
    lwc1 $f1, -0x7C50(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    sw v0, 0x130(s4)
    lw v0, 0x3D4(s4)
    beql v0, zero, L0026CCAC
    lw v1, 0x130(s4)
    lw v0, 0x130(s4)
    andi v0, v0, 0x7FFF
    b L0026CCB8
    sw v0, 0x130(s4)
L0026CCAC:
    lui v0, 0x1
    subu v0, v0, v1
    sw v0, 0x130(s4)
L0026CCB8:
    lw v1, 0x130(s4)
    addiu v0, zero, 0x1
    addiu a0, zero, 0x7
    sw v1, -0x4E70(gp)
    jal func_004E3970
    sw v0, 0x45C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x3DC(sp)
    addiu s0, zero, 0x1
    b L0026D330
    nop
L0026CCE8:
    bnez v0, L0026D330
    nop
    lwc1 $f12, -0x7C4C(gp)
    sw v1, 0x45C(sp)
    addiu a0, sp, 0x240
    jal func_0016F6E0
    addiu a1, s4, 0x380
    addiu a0, sp, 0x3C0
    addiu a1, s4, 0x390
    jal func_000ED300
    addiu a2, sp, 0x240
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    jal func_001EF220
    sw v0, 0x24C(sp)
    daddu a2, v0, zero
    addiu a0, sp, 0x3B0
    jal func_000ED2F0
    addiu a1, sp, 0x3C0
    jal Vec3_Normalize
    addiu a0, sp, 0x3B0
    lwc1 $f1, 0x131C(s3)
    addiu a0, sp, 0x230
    addiu a1, sp, 0x3B0
    jal func_0016F6D0
    sub.s $f12, $f0, $f1
    addiu a0, sp, 0x220
    addiu a1, sp, 0x430
    jal func_000DB420
    addiu a2, sp, 0x230
    lui v1, 0x85
    addiu v0, zero, 0x3
    addiu v1, v1, -0x5D40
    sw v1, 0x22C(sp)
    sw v1, 0x23C(sp)
    lw v1, 0x8(s4)
    bnel v1, v0, L0026CD98
    lui v0, 0x4248
    lwc1 $f12, 0x1308(s3)
    jal func_001F94D0
    addiu a0, sp, 0x430
    b L0026CDA8
    lwc1 $f0, 0x1308(s3)
L0026CD98:
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, sp, 0x430
    lwc1 $f0, 0x1308(s3)
L0026CDA8:
    daddu a0, s3, zero
    lwc1 $f12, -0x7C48(gp)
    addiu a1, s4, 0x370
    addiu s2, zero, 0x1
    jal func_00248520
    swc1 $f0, 0x6C(s4)
    lwc1 $f1, 0x1320(s3)
    lui v0, 0x41F0
    mtc1 v0, $f2
    lui v1, 0x4780
    mtc1 v1, $f0
    lw v0, 0x130(s4)
    mul.s $f1, $f2, $f1
    div.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    addu v0, v0, v1
    sw v0, 0x130(s4)
    lhu v0, 0x130(s4)
    sw v0, 0x130(s4)
    lwc1 $f21, 0x131C(s3)
    jal func_001EF220
    daddu a0, s3, zero
    daddu a2, v0, zero
    addiu a0, sp, 0x3A0
    jal func_000ED2F0
    addiu a1, s4, 0x390
    jal Vec3_Normalize
    addiu a0, sp, 0x3A0
    lwc1 $f3, 0x131C(s3)
    lw a0, 0x130(s4)
    mtc1 zero, $f1
    lwc1 $f2, -0x7C48(gp)
    sub.s $f0, $f3, $f0
    adda.s $f1, $f21
    jal func_005189C0
    madd.s $f21, $f2, $f0
    lui v1, 0x4620
    lui v0, 0x85
    mtc1 v1, $f1
    addiu v0, v0, -0x5D40
    mul.s $f1, $f1, $f20
    sw v0, 0x39C(sp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s1, $f0
    jal func_001F94C0
    addiu a0, sp, 0x390
    jal func_00518920
    daddu a0, s1, zero
    mul.s $f0, $f21, $f0
    daddu a0, s1, zero
    jal func_005189C0
    swc1 $f0, 0x398(sp)
    neg.s $f1, $f21
    addiu a0, sp, 0x1E0
    mul.s $f0, $f1, $f0
    addiu a1, s4, 0x360
    sw zero, 0x390(sp)
    jal func_001F8A30
    swc1 $f0, 0x394(sp)
    addiu a0, sp, 0x350
    jal func_001FA490
    addiu a1, sp, 0x1E0
    addiu a0, sp, 0x350
    jal func_001F9D70
    addiu a1, s4, 0x390
    addiu a0, sp, 0x340
    addiu a1, sp, 0x350
    jal func_001DA790
    addiu a2, sp, 0x390
    jal func_001EF220
    daddu a0, s3, zero
    daddu a2, v0, zero
    addiu a0, sp, 0x330
    jal func_000ED2F0
    addiu a1, sp, 0x340
    lwc1 $f12, -0x75BC(gp)
    addiu a0, sp, 0x1D0
    jal func_0016F6F0
    addiu a1, sp, 0x330
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x420
    jal func_000DB420
    addiu a2, sp, 0x1D0
    lui v0, 0x40A0
    lui v1, 0x85
    mtc1 v0, $f1
    addiu v1, v1, -0x5D40
    lui v0, 0x3F80
    sw v1, 0x1CC(sp)
    sw v1, 0x1DC(sp)
    mtc1 v0, $f0
    lw v0, 0x14(s4)
    addiu v0, v0, 0x1
    sw v0, 0x14(s4)
    lwc1 $f2, 0x14(s4)
    cvt.s.w $f2, $f2
    div.s $f21, $f2, $f1
    nop
    nop
    c.lt.s $f21, $f0
    bc1fl L0026CF60
    addiu v0, zero, 0x5
    addiu a0, sp, 0x420
    jal func_001F94D0
    mov.s $f12, $f21
    b L0026CF68
    nop
L0026CF60:
    mov.s $f21, $f0
    sw v0, 0x8(s4)
L0026CF68:
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x390
    sw v0, 0x1BC(sp)
    addiu a2, sp, 0x1B0
    lui v0, 0x4040
    sw zero, 0x1B0(sp)
    sw v0, 0x1B4(sp)
    addiu s1, zero, 0x1
    jal func_000ED300
    sw zero, 0x1B8(sp)
    jal func_001EF220
    daddu a0, s3, zero
    daddu a2, v0, zero
    addiu a0, sp, 0x320
    jal func_000ED2F0
    addiu a1, sp, 0x1A0
    lui v0, 0x85
    addiu a0, s4, 0x380
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x320
    sw v0, 0x1AC(sp)
    jal func_001F96E0
    sw v0, 0x1BC(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x310
    jal func_0016F6E0
    addiu a1, s4, 0x380
    addiu a0, sp, 0x300
    addiu a1, sp, 0x320
    jal func_000ED2F0
    addiu a2, sp, 0x310
    daddu a0, s3, zero
    addiu a1, sp, 0x300
    jal func_00248AA0
    daddu a2, s1, zero
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x30C(sp)
    sw v0, 0x31C(sp)
    sw v0, 0x32C(sp)
    sw v0, 0x33C(sp)
    sw v0, 0x34C(sp)
    sw v0, 0x39C(sp)
    sw v0, 0x3AC(sp)
    lw v1, 0x8(s4)
    slti at, v1, 0x5
    beqz at, L0026D038
    daddu s6, zero, zero
    b L0026D050
    daddu s0, s1, zero
L0026D038:
    lbu v0, 0x35(s4)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    bnel v0, zero, L0026D054
    slti v0, v1, 0x5
    daddu s6, s1, zero
L0026D050:
    slti v0, v1, 0x5
L0026D054:
    bnez v0, L0026D098
    daddu s5, zero, zero
    lwc1 $f2, 0x3E0(s3)
    lwc1 $f1, 0x20(s4)
    lwc1 $f0, -0x7DE0(gp)
    add.s $f1, $f1, $f2
    c.le.s $f1, $f0
    bc1t L0026D098
    swc1 $f1, 0x20(s4)
    jal func_001EF220
    daddu a0, s3, zero
    lwc1 $f1, 0x4(v0)
    lwc1 $f0, 0x354(s4)
    c.lt.s $f0, $f1
    bc1fl L0026D09C
    lbu v0, 0x34(s4)
    addiu s5, zero, 0x1
L0026D098:
    lbu v0, 0x34(s4)
L0026D09C:
    andi v0, v0, 0x2
    sltu v0, zero, v0
    bnel v0, zero, L0026D0C0
    daddu a0, s4, zero
    bnez s5, L0026D0BC
    nop
    beql s6, zero, L0026D324
    lui v0, 0x85
L0026D0BC:
    daddu a0, s4, zero
L0026D0C0:
    addiu a1, zero, 0x3
    jal func_002676B0
    daddu a2, s3, zero
    daddu a0, s3, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    jal func_002AF310
    daddu a0, v0, zero
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    jal func_002AF310
    daddu a0, v0, zero
    addiu a0, s4, 0x140
    addiu a1, s4, 0x370
    jal func_001F96E0
    sb zero, 0x37F(s3)
    lui v0, 0x85
    addiu a0, sp, 0x2F0
    addiu v0, v0, -0x5D40
    mov.s $f21, $f0
    jal func_001F94C0
    sw v0, 0x2FC(sp)
    mtc1 zero, $f0
    nop
    c.lt.s $f21, $f0
    bc1fl L0026D160
    addiu a0, sp, 0x170
    addiu a0, sp, 0x190
    jal func_0016FF70
    addiu a1, s4, 0x370
    addiu a0, sp, 0x180
    addiu a1, sp, 0x2F0
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x18C(sp)
    b L0026D188
    sw v1, 0x19C(sp)
L0026D160:
    jal func_0026D970
    addiu a1, s4, 0x370
    addiu a0, sp, 0x160
    addiu a1, sp, 0x2F0
    jal func_000DB420
    addiu a2, sp, 0x170
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
L0026D188:
    lw v1, 0x2C(s4)
    beqz v1, L0026D1E8
    daddu s0, zero, zero
    lw a1, 0x8C(s4)
    jal func_001FA2C0
    addiu a0, sp, 0x2B0
    lui a2, 0x88
    addiu a0, sp, 0x2A0
    addiu a1, sp, 0x2B0
    jal func_001DA790
    addiu a2, a2, 0xF30
    addiu a0, sp, 0x2A0
    jal func_001F96E0
    addiu a1, s4, 0x370
    mul.s $f1, $f0, $f21
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L0026D1DC
    nop
    addiu s0, zero, 0x1
L0026D1DC:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x2AC(sp)
L0026D1E8:
    beqz s5, L0026D208
    nop
    lwc1 $f0, -0x7C9C(gp)
    sw zero, 0x140(s4)
    swc1 $f0, 0x144(s4)
    sw zero, 0x148(s4)
    b L0026D2EC
    sw zero, 0x60(s4)
L0026D208:
    beql s0, zero, L0026D26C
    lwc1 $f12, 0x1324(s3)
    lwc1 $f12, 0x132C(s3)
    addiu a0, sp, 0x150
    jal func_0016F6D0
    addiu a1, sp, 0x2F0
    addiu a0, sp, 0x140
    addiu a1, sp, 0x150
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x130
    addiu a1, s4, 0x140
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x13C(sp)
    sw v1, 0x14C(sp)
    sw v1, 0x15C(sp)
    lwc1 $f0, 0x1330(s3)
    swc1 $f0, 0x144(s4)
    lwc1 $f0, 0x132C(s3)
    mul.s $f0, $f20, $f0
    b L0026D2EC
    swc1 $f0, 0x60(s4)
L0026D26C:
    addiu a0, sp, 0x120
    jal func_0016F6D0
    addiu a1, sp, 0x2F0
    addiu a0, sp, 0x110
    addiu a1, sp, 0x120
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x100
    addiu a1, s4, 0x140
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v1, 0x85
    addiu v0, zero, 0x2
    addiu v1, v1, -0x5D40
    sw v1, 0x10C(sp)
    sw v1, 0x11C(sp)
    sw v1, 0x12C(sp)
    lwc1 $f0, 0x1328(s3)
    swc1 $f0, 0x144(s4)
    lwc1 $f0, 0x1324(s3)
    mul.s $f0, $f20, $f0
    swc1 $f0, 0x60(s4)
    lw v1, 0x3D8(s4)
    bnel v1, v0, L0026D2D4
    addiu a1, zero, 0x3B
    addiu a1, zero, 0x78
L0026D2D4:
    daddu a0, s3, zero
    jal func_0024BF30
    daddu a2, zero, zero
    lhu v1, 0x43A(s3)
    ori v1, v1, 0x2
    sh v1, 0x43A(s3)
L0026D2EC:
    lwc1 $f0, -0x7E44(gp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    swc1 $f0, 0x68(s4)
    sw v1, 0x2FC(sp)
    sw v1, 0x3BC(sp)
    sw v1, 0x3CC(sp)
    sw v1, 0x3EC(sp)
    sw v1, 0x3FC(sp)
    sw v1, 0x40C(sp)
    sw v1, 0x41C(sp)
    sw v1, 0x42C(sp)
    b L0026D934
    sw v1, 0x43C(sp)
L0026D324:
    addiu v0, v0, -0x5D40
    sw v0, 0x3BC(sp)
    sw v0, 0x3CC(sp)
L0026D330:
    lui v0, 0x85
    sw zero, 0x290(sp)
    addiu v0, v0, -0x5D40
    sw zero, 0x294(sp)
    sw v0, 0x29C(sp)
    bnez s2, L0026D390
    sw zero, 0x298(sp)
    bnez s1, L0026D390
    nop
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x290
    jal func_000DB420
    addiu a2, s4, 0x140
    lwc1 $f1, 0x290(sp)
    lui v0, 0x85
    lwc1 $f2, -0x7C44(gp)
    addiu v0, v0, -0x5D40
    lwc1 $f0, 0x298(sp)
    sw v0, 0xFC(sp)
    mul.s $f1, $f1, $f2
    mul.s $f0, $f0, $f2
    swc1 $f1, 0x290(sp)
    b L0026D464
    swc1 $f0, 0x298(sp)
L0026D390:
    beqz s2, L0026D434
    nop
    lwc1 $f12, 0x130C(s3)
    addiu a0, sp, 0xE0
    jal func_0016F6D0
    addiu a1, s4, 0x140
    addiu a0, sp, 0x290
    jal func_001F92E0
    addiu a1, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    lwc1 $f12, 0x3E0(s3)
    jal func_0016F6D0
    addiu a1, sp, 0x430
    addiu a0, sp, 0x290
    jal func_001F92E0
    addiu a1, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x380
    jal func_001F96E0
    sw v0, 0xDC(sp)
    lwc1 $f1, -0x7C40(gp)
    addiu a0, sp, 0x280
    addiu a1, s4, 0x380
    jal func_0016F6D0
    mul.s $f12, $f1, $f0
    addiu a0, sp, 0x290
    jal func_001F92E0
    addiu a1, sp, 0x280
    lui v0, 0x3F80
    addiu a0, sp, 0x290
    mtc1 v0, $f0
    jal func_001F94D0
    sub.s $f12, $f0, $f21
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x28C(sp)
L0026D434:
    beql s1, zero, L0026D468
    addiu a0, sp, 0x290
    mov.s $f12, $f21
    addiu a0, sp, 0xC0
    jal func_0016F6D0
    addiu a1, sp, 0x420
    addiu a0, sp, 0x290
    jal func_001F92E0
    addiu a1, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
L0026D464:
    addiu a0, sp, 0x290
L0026D468:
    jal func_001F93A0
    nop
    mov.s $f20, $f0
    lwc1 $f0, 0x1314(s3)
    c.le.s $f20, $f0
    bc1tl L0026D4CC
    addiu a0, sp, 0xA0
    addiu a0, sp, 0x270
    jal func_001F93C0
    addiu a1, sp, 0x290
    lwc1 $f1, 0x1314(s3)
    addiu a0, sp, 0xB0
    lwc1 $f0, -0x6BE8(gp)
    addiu a1, sp, 0x270
    sub.s $f1, $f1, $f20
    jal func_0016F6D0
    mul.s $f12, $f0, $f1
    addiu a0, sp, 0x290
    jal func_001F92E0
    addiu a1, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw v0, 0x27C(sp)
    addiu a0, sp, 0xA0
L0026D4CC:
    addiu a1, s4, 0x140
    jal func_000DB420
    addiu a2, sp, 0x290
    lui v0, 0x85
    daddu a0, s4, zero
    addiu v0, v0, -0x5D40
    jal func_00274520
    sw v0, 0xAC(sp)
    bnel v0, zero, L0026D510
    lwc1 $f0, 0x1334(s3)
    lwc1 $f0, 0x7C(s4)
    mtc1 zero, $f4
    nop
    c.le.s $f0, $f4
    bc1tl L0026D570
    lwc1 $f2, 0x1338(s3)
    lwc1 $f0, 0x1334(s3)
L0026D510:
    lui v0, 0x3F80
    mtc1 v0, $f3
    lwc1 $f1, 0x1AC(s4)
    div.s $f3, $f3, $f0
    mtc1 zero, $f0
    lwc1 $f2, 0x3E0(s3)
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x1AC(s4)
    lwc1 $f1, 0x133C(s3)
    lwc1 $f0, 0x1AC(s4)
    c.lt.s $f0, $f1
    bc1tl L0026D5A0
    addiu a0, sp, 0x450
    swc1 $f1, 0x1AC(s4)
    jal func_00274520
    daddu a0, s4, zero
    beql v0, zero, L0026D59C
    sw zero, 0x1C(s4)
    lui v0, 0x4040
    sw v0, 0x7C(s4)
    sw zero, 0x1C(s4)
    b L0026D59C
    nop
L0026D570:
    lui v0, 0x3F80
    mtc1 v0, $f3
    lwc1 $f0, 0x1AC(s4)
    div.s $f2, $f3, $f2
    lwc1 $f1, 0x3E0(s3)
    adda.s $f4, $f0
    msub.s $f0, $f2, $f1
    c.lt.s $f0, $f4
    bc1f L0026D59C
    swc1 $f0, 0x1AC(s4)
    swc1 $f4, 0x1AC(s4)
L0026D59C:
    addiu a0, sp, 0x450
L0026D5A0:
    jal Message_MsgCatchBarStatus_MakeSharedPtr
    addiu a1, sp, 0x45C
    lw v1, 0x450(sp)
    lw v0, 0x454(sp)
    sw v1, 0x448(sp)
    beqz v0, L0026D5CC
    sw v0, 0x44C(sp)
    lw v1, 0x44C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0026D5CC:
    lw a3, 0x338(s4)
    lui a1, 0x7D
    addiu a0, s3, 0x20
    addiu a1, a1, -0x57D0
    addiu a2, zero, 0xEFF
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x448
    lw s1, 0x44C(sp)
    beql s1, zero, L0026D638
    lw s1, 0x454(sp)
    ld v1, 0x0(s1)
    daddiu v1, v1, -0x1
    bnez v1, L0026D634
    sd v1, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v1, 0x8(s1)
    daddiu v1, v1, -0x1
    bnez v1, L0026D634
    sd v1, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L0026D634:
    lw s1, 0x454(sp)
L0026D638:
    beql s1, zero, L0026D684
    lw v1, 0x8(s4)
    ld v1, 0x0(s1)
    daddiu v1, v1, -0x1
    bnez v1, L0026D680
    sd v1, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v1, 0x8(s1)
    daddiu v1, v1, -0x1
    bnez v1, L0026D680
    sd v1, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L0026D680:
    lw v1, 0x8(s4)
L0026D684:
    slti at, v1, 0x3
    bnel at, zero, L0026D874
    lwc1 $f1, 0x7C(s4)
    lw a0, 0x130(s4)
    daddu a2, zero, zero
    andi v0, a0, 0x8000
    bnez v0, L0026D6AC
    daddu a1, zero, zero
    b L0026D6B0
    addiu v1, zero, 0x1
L0026D6AC:
    daddu v1, zero, zero
L0026D6B0:
    lw v0, 0x3D4(s4)
    bnez v0, L0026D6C0
    nop
    xori v1, v1, 0x1
L0026D6C0:
    beql v1, zero, L0026D6EC
    lw v0, -0x6BE0(gp)
    lw v0, -0x6BE4(gp)
    addu v1, s7, v0
    addu v0, a0, v0
    andi v1, v1, 0x8000
    andi v0, v0, 0x8000
    beql v1, v0, L0026D70C
    daddu s1, zero, zero
    b L0026D708
    addiu a2, zero, 0x1
L0026D6EC:
    addu v1, s7, v0
    addu v0, a0, v0
    andi v1, v1, 0x8000
    andi v0, v0, 0x8000
    beq v1, v0, L0026D708
    nop
    addiu a1, zero, 0x1
L0026D708:
    daddu s1, zero, zero
L0026D70C:
    beqz a2, L0026D7A0
    nop
    lwc1 $f1, 0x7C(s4)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L0026D770
    lwc1 $f1, -0x7C48(gp)
    lwc1 $f12, -0x6BD8(gp)
    jal func_0024C2C0
    daddu a0, s3, zero
    lw v1, 0x3D8(s4)
    addiu v0, zero, 0x2
    bnel v1, v0, L0026D74C
    addiu a1, zero, 0x35
    addiu a1, zero, 0x7A
L0026D74C:
    daddu a0, s3, zero
    jal func_0024BF30
    addiu a2, zero, 0x1
    lui v0, 0xE
    daddu a0, s3, zero
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    b L0026D82C
    nop
L0026D770:
    lwc1 $f0, 0x133C(s3)
    lwc1 $f2, 0x1AC(s4)
    mul.s $f0, $f1, $f0
    c.lt.s $f2, $f0
    bc1t L0026D82C
    addiu s1, zero, 0x1
    lui v0, 0x54
    daddu a0, s3, zero
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    b L0026D82C
    nop
L0026D7A0:
    beqz a1, L0026D82C
    nop
    lwc1 $f1, 0x7C(s4)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L0026D804
    lwc1 $f1, -0x7C48(gp)
    lwc1 $f12, -0x6BDC(gp)
    jal func_0024C2C0
    daddu a0, s3, zero
    lw v1, 0x3D8(s4)
    addiu v0, zero, 0x2
    bnel v1, v0, L0026D7E0
    addiu a1, zero, 0x34
    addiu a1, zero, 0x7B
L0026D7E0:
    daddu a0, s3, zero
    jal func_0024BF30
    addiu a2, zero, 0x1
    lui v0, 0xE
    daddu a0, s3, zero
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    b L0026D82C
    nop
L0026D804:
    lwc1 $f0, 0x133C(s3)
    lwc1 $f2, 0x1AC(s4)
    mul.s $f0, $f1, $f0
    c.lt.s $f2, $f0
    bc1t L0026D82C
    addiu s1, zero, 0x1
    lui v0, 0x54
    daddu a0, s3, zero
    jal func_0024ADA0
    ori a1, v0, 0x6A9
L0026D82C:
    beql s1, zero, L0026D868
    addiu a0, s3, 0x2820
    lw v1, 0x3D8(s4)
    addiu v0, zero, 0x2
    bnel v1, v0, L0026D848
    addiu s1, zero, 0x39
    addiu s1, zero, 0x7E
L0026D848:
    lwc1 $f12, -0x7D08(gp)
    jal func_0024C2C0
    daddu a0, s3, zero
    daddu a1, s1, zero
    daddu a0, s3, zero
    jal func_0024BF30
    daddu a2, zero, zero
    addiu a0, s3, 0x2820
L0026D868:
    jal func_003EB6D0
    addiu a1, zero, 0x2
    lwc1 $f1, 0x7C(s4)
L0026D874:
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L0026D898
    addiu a0, zero, 0x1
    lwc1 $f0, 0x3E0(s3)
    sub.s $f0, $f1, $f0
    swc1 $f0, 0x7C(s4)
    addiu a0, zero, 0x1
L0026D898:
    bne s0, a0, L0026D910
    nop
    lbu v1, 0x35(s4)
    andi v1, v1, 0x1
    sltu v1, zero, v1
    bnez v1, L0026D910
    nop
    lbu v0, 0x37C(s3)
    bnel v0, a0, L0026D8D8
    daddu a0, s4, zero
    daddu a0, s4, zero
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s3, zero
    b L0026D8E8
    daddu a0, s3, zero
L0026D8D8:
    addiu a1, zero, 0x3
    jal func_002676B0
    daddu a2, s3, zero
    daddu a0, s3, zero
L0026D8E8:
    jal func_002482F0
    addiu a1, zero, 0x1
    jal func_002AF310
    daddu a0, v0, zero
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    jal func_002AF310
    daddu a0, v0, zero
    sb zero, 0x37F(s3)
L0026D910:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x29C(sp)
    sw v1, 0x3EC(sp)
    sw v1, 0x3FC(sp)
    sw v1, 0x40C(sp)
    sw v1, 0x41C(sp)
    sw v1, 0x42C(sp)
    sw v1, 0x43C(sp)
L0026D934:
    ld ra, 0x90(sp)
    lwc1 $f21, 0x4(sp)
    lq s7, 0x80(sp)
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x460
}
#pragma schedule on

