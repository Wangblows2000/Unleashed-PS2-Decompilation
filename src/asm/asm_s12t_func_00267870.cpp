/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001EF220(void);
extern "C" void func_00274540(void);
extern "C" void func_00274580(void);
extern "C" void func_002745E0(void);
extern "C" void func_00274970(void);
extern "C" void func_002BD3E0(void);
extern "C" void func_002F1550(void);
extern "C" void func_002F1700(void);
extern "C" void func_003EB340(void);
extern "C" void func_003EB3B0(void);
extern "C" void func_003EB3C0(void);
extern "C" void func_003EB6C0(void);
extern "C" void func_003EB6D0(void);
extern "C" void func_003ED680(void);
extern "C" void func_0053A030(void);
#pragma schedule off
extern "C" asm void func_00267870(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    lw s0, 0x4(a0)
    lbu v1, 0x3A(a0)
    lbu a2, 0x38(a0)
    lbu a1, 0x39(a0)
    xori v0, s0, 0x7
    andi v1, v1, 0x2
    sltiu v0, v0, 0x1
    sltu t0, zero, v1
    andi a0, a2, 0x2
    sltu a2, zero, a0
    andi a0, a1, 0x2
    bnez v0, L002678DC
    sltu a3, zero, a0
    lwc1 $f1, 0x78(s2)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1f L002678DC
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L002678DC:
    lw a0, 0x424(s1)
    lwc1 $f12, 0x3DC(s1)
    andi t1, v0, 0xFF
    daddu a1, s1, zero
    jal func_002F1550
    daddu t2, s0, zero
    jal func_001EF220
    daddu a0, s1, zero
    daddu a1, v0, zero
    jal func_003ED680
    addiu a0, s1, 0x34B0
    lbu v0, 0x3F(s2)
    beql v0, zero, L00267AB8
    sw zero, 0x144(s2)
    lbu v0, 0x37C(s1)
    beql v0, zero, L002679B4
    lbu v1, 0x40(s2)
    lwc1 $f3, 0x14C4(s1)
    lwc1 $f2, -0x75BC(gp)
    lwc1 $f1, 0x1484(s1)
    lwc1 $f0, -0x7B44(gp)
    c.le.s $f1, $f0
    bc1t L00267944
    mul.s $f3, $f3, $f2
    b L00267998
    swc1 $f3, 0x144(s2)
L00267944:
    lwc1 $f0, -0x7B40(gp)
    c.le.s $f1, $f0
    bc1tl L00267990
    lwc1 $f0, 0x144(s2)
    lwc1 $f2, 0x144(s2)
    c.le.s $f2, $f3
    bc1tl L0026796C
    lui v0, 0x3F80
    b L00267998
    swc1 $f3, 0x144(s2)
L0026796C:
    mtc1 v0, $f0
    nop
    sub.s $f1, $f0, $f1
    mtc1 zero, $f0
    nop
    adda.s $f0, $f2
    madd.s $f0, $f3, $f1
    b L00267998
    swc1 $f0, 0x144(s2)
L00267990:
    add.s $f0, $f0, $f3
    swc1 $f0, 0x144(s2)
L00267998:
    lwc1 $f1, 0x14C4(s1)
    lwc1 $f0, 0x144(s2)
    c.lt.s $f0, $f1
    bc1fl L00267ABC
    addiu a0, s1, 0x2820
    b L00267AB8
    swc1 $f1, 0x144(s2)
L002679B4:
    addiu v0, zero, 0x1
    bnel v1, v0, L00267A54
    lb v0, 0x265D(s1)
    lwc1 $f1, 0x1318(s1)
    lwc1 $f4, 0x144(s2)
    c.le.s $f4, $f1
    bc1tl L002679F8
    lui v0, 0x3F80
    lwc1 $f3, -0x7C9C(gp)
    mtc1 zero, $f0
    lwc1 $f2, 0x14C4(s1)
    adda.s $f0, $f4
    lwc1 $f1, -0x75BC(gp)
    mul.s $f0, $f3, $f2
    madd.s $f0, $f0, $f1
    b L00267AA0
    swc1 $f0, 0x144(s2)
L002679F8:
    mtc1 v0, $f0
    nop
    sub.s $f0, $f1, $f0
    c.lt.s $f4, $f0
    bc1fl L00267A3C
    lwc1 $f2, 0x14C4(s1)
    sub.s $f2, $f1, $f4
    lui v0, 0x40C0
    lwc1 $f1, 0x3DC(s1)
    mtc1 v0, $f0
    nop
    mul.s $f1, $f2, $f1
    div.s $f0, $f1, $f0
    nop
    add.s $f0, $f4, $f0
    b L00267AA0
    swc1 $f0, 0x144(s2)
L00267A3C:
    mtc1 zero, $f0
    lwc1 $f1, -0x75BC(gp)
    adda.s $f0, $f4
    madd.s $f0, $f2, $f1
    b L00267AA0
    swc1 $f0, 0x144(s2)
L00267A54:
    beql v0, zero, L00267A88
    lwc1 $f1, 0x144(s2)
    lwc1 $f3, 0x14C4(s1)
    lwc1 $f0, 0x13B4(s1)
    lwc1 $f1, 0x144(s2)
    lwc1 $f2, -0x75BC(gp)
    mul.s $f3, $f3, $f0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f2, $f3
    b L00267AA0
    swc1 $f0, 0x144(s2)
L00267A88:
    lwc1 $f3, 0x14C4(s1)
    mtc1 zero, $f0
    lwc1 $f2, -0x75BC(gp)
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x144(s2)
L00267AA0:
    lwc1 $f1, 0x3FC(s1)
    lwc1 $f0, 0x144(s2)
    c.lt.s $f0, $f1
    bc1f L00267AB8
    nop
    swc1 $f1, 0x144(s2)
L00267AB8:
    addiu a0, s1, 0x2820
L00267ABC:
    jal func_003EB6C0
    nop
    lw a2, 0x4(s2)
    lui v0, 0x88
    addiu v0, v0, 0x1090
    daddu a0, s2, zero
    daddu a1, s1, zero
    sll v1, a2, 1
    addu v1, v1, a2
    sll v1, v1, 2
    jal func_0053A030
    addu t9, v0, v1
    lw v0, 0x4(s2)
    bnel v0, s0, L00267B08
    lbu v0, 0x38(s2)
    lw v0, 0xC(s2)
    addiu v0, v0, 0x1
    sw v0, 0xC(s2)
    lbu v0, 0x38(s2)
L00267B08:
    andi v0, v0, 0x2
    sltu v0, zero, v0
    beql v0, zero, L00267B34
    lw v0, 0x180(s2)
    lw v0, 0x180(s2)
    slti at, v0, 0x5
    bnez at, L00267B30
    nop
    b L00267B3C
    sw zero, 0x180(s2)
L00267B30:
    lw v0, 0x180(s2)
L00267B34:
    addiu v0, v0, 0x1
    sw v0, 0x180(s2)
L00267B3C:
    lbu v0, 0x39(s2)
    andi v0, v0, 0x2
    sltu v0, zero, v0
    beql v0, zero, L00267B6C
    lw v0, 0x188(s2)
    lw v0, 0x188(s2)
    slti at, v0, 0x5
    bnez at, L00267B68
    nop
    b L00267B74
    sw zero, 0x188(s2)
L00267B68:
    lw v0, 0x188(s2)
L00267B6C:
    addiu v0, v0, 0x1
    sw v0, 0x188(s2)
L00267B74:
    jal func_003EB3B0
    addiu a0, s1, 0x2E70
    bnel v0, zero, L00267B98
    addiu a0, s1, 0x2820
    jal func_003EB3C0
    addiu a0, s1, 0x2E70
    beql v0, zero, L00267BC0
    lwc1 $f1, 0x64(s2)
    addiu a0, s1, 0x2820
L00267B98:
    jal func_003EB6D0
    addiu a1, zero, 0x4
    jal func_00274540
    daddu a0, s2, zero
    beqz v0, L00267BBC
    nop
    addiu a0, s1, 0x2E70
    jal func_003EB340
    daddu a1, s1, zero
L00267BBC:
    lwc1 $f1, 0x64(s2)
L00267BC0:
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1f L00267BD8
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00267BD8:
    bnel v0, zero, L00267BF0
    andi v0, v0, 0xFF
    lbu v0, 0x47(s2)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    andi v0, v0, 0xFF
L00267BF0:
    beql v0, zero, L00267C28
    lwc1 $f1, 0x74(s2)
    lwc1 $f2, 0x3E0(s1)
    lwc1 $f1, 0x64(s2)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f2
    c.lt.s $f1, $f0
    bc1f L00267C1C
    swc1 $f1, 0x64(s2)
    swc1 $f0, 0x64(s2)
L00267C1C:
    jal func_002F1700
    lw a0, 0x424(s1)
    lwc1 $f1, 0x74(s2)
L00267C28:
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1f L00267C40
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00267C40:
    andi v0, v0, 0xFF
    beql v0, zero, L00267C7C
    lwc1 $f2, 0x1A4(s2)
    lwc1 $f2, 0x3E0(s1)
    lwc1 $f1, 0x74(s2)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f2
    c.lt.s $f1, $f0
    bc1f L00267C70
    swc1 $f1, 0x74(s2)
    swc1 $f0, 0x74(s2)
L00267C70:
    jal func_002F1700
    lw a0, 0x424(s1)
    lwc1 $f2, 0x1A4(s2)
L00267C7C:
    mtc1 zero, $f1
    nop
    c.le.s $f2, $f1
    bc1tl L00267CAC
    daddu a0, s2, zero
    lwc1 $f0, 0x3E0(s1)
    sub.s $f0, $f2, $f0
    c.lt.s $f0, $f1
    bc1f L00267CA8
    swc1 $f0, 0x1A4(s2)
    swc1 $f1, 0x1A4(s2)
L00267CA8:
    daddu a0, s2, zero
L00267CAC:
    jal func_00274580
    daddu a1, s1, zero
    lwc1 $f12, 0x3E0(s1)
    jal func_00274970
    addiu a0, s2, 0x710
    addiu v1, zero, 0x1
    beql v0, v1, L00267CD4
    daddu a0, s2, zero
    b L00267CE0
    lwc1 $f2, 0x740(s2)
L00267CD4:
    jal func_002745E0
    daddu a1, s1, zero
    lwc1 $f2, 0x740(s2)
L00267CE0:
    mtc1 zero, $f1
    nop
    c.le.s $f2, $f1
    bc1tl L00267D14
    lbu v0, 0x4B(s2)
    lwc1 $f0, 0x3E0(s1)
    sub.s $f0, $f2, $f0
    c.le.s $f0, $f1
    bc1f L00267D10
    swc1 $f0, 0x740(s2)
    swc1 $f1, 0x740(s2)
    sw zero, 0x730(s2)
L00267D10:
    lbu v0, 0x4B(s2)
L00267D14:
    beql v0, zero, L00267D40
    lwc1 $f12, 0x3E0(s1)
    lbu v0, 0x37C(s1)
    addiu v1, zero, 0x1
    beql v0, v1, L00267D3C
    sb zero, 0x4B(s2)
    lbu v0, 0x37F(s1)
    bne v0, v1, L00267D3C
    nop
    sb zero, 0x4B(s2)
L00267D3C:
    lwc1 $f12, 0x3E0(s1)
L00267D40:
    jal func_002BD3E0
    addiu a0, s2, 0x590
    lwc1 $f12, 0x3E0(s1)
    jal func_002BD3E0
    addiu a0, s1, 0x14D0
    lwc1 $f12, 0x3E0(s1)
    jal func_002BD3E0
    addiu a0, s1, 0x1680
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

