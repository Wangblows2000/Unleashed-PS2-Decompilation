/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_001DA790(void);
extern "C" void func_001EF220(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_002485E0(void);
extern "C" void func_00248680(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C2C0(void);
extern "C" void func_0024C400(void);
extern "C" void func_002600C0(void);
extern "C" void func_002600E0(void);
extern "C" void func_00272790(void);
extern "C" void func_00272D70(void);
extern "C" void func_00273030(void);
extern "C" void func_00273470(void);
extern "C" void func_002735A0(void);
extern "C" void func_00273890(void);
extern "C" void func_00273B50(void);
extern "C" void func_00274280(void);
extern "C" void func_00274960(void);
extern "C" void func_002F1700(void);
extern "C" void func_003EC5A0(void);
extern "C" void func_003EC5E0(void);
extern "C" void func_003EE0D0(void);
extern "C" void func_00516E00(void);
#pragma schedule off
extern "C" asm void func_00268B80(void) {
    addiu sp, sp, -0x130
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu a0, s2, zero
    swc1 $f21, 0x4(sp)
    jal func_0024C400
    swc1 $f20, 0x0(sp)
    daddu s4, v0, zero
    sw zero, 0x128(sp)
    sw s4, 0x12C(sp)
    lwc1 $f21, -0x7CB4(gp)
    lw a1, 0x3CC(s2)
    addiu a0, sp, 0xE0
    daddu s1, zero, zero
    daddu s0, zero, zero
    jal func_001FA2C0
    daddu s5, zero, zero
    lui a2, 0x88
    addiu a0, sp, 0xD0
    addiu a1, sp, 0xE0
    jal func_001DA790
    addiu a2, a2, 0xF30
    lw v1, 0x2C(s3)
    bnel v1, zero, L00268CA0
    lwc1 $f2, 0x68(s3)
    lbu v0, 0x37E(s2)
    bnez v0, L00268C9C
    nop
    lwc1 $f1, 0x68(s3)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1f L00268C9C
    nop
    lwc1 $f1, 0x60(s3)
    lwc1 $f0, -0x7EF0(gp)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x60(s3)
    lwc1 $f1, 0x1294(s2)
    lwc1 $f0, 0x60(s3)
    c.lt.s $f0, $f1
    bc1fl L00268C50
    lwc1 $f2, 0x140(s3)
    swc1 $f1, 0x60(s3)
    lwc1 $f2, 0x140(s3)
L00268C50:
    lwc1 $f3, -0x7EF0(gp)
    lwc1 $f0, -0x7EC8(gp)
    mtc1 zero, $f1
    mul.s $f2, $f2, $f3
    swc1 $f2, 0x140(s3)
    lwc1 $f2, 0x148(s3)
    mul.s $f2, $f2, $f3
    swc1 $f2, 0x148(s3)
    mula.s $f2, $f2
    lwc1 $f2, 0x140(s3)
    madd.s $f2, $f2, $f2
    c.lt.s $f2, $f0
    bc1fl L00268DC4
    daddu s5, zero, zero
    swc1 $f1, 0x140(s3)
    swc1 $f1, 0x148(s3)
    daddu s5, zero, zero
    b L00268DC4
    nop
L00268C9C:
    lwc1 $f2, 0x68(s3)
L00268CA0:
    mtc1 zero, $f0
    nop
    c.le.s $f2, $f0
    bc1t L00268CD8
    nop
    lwc1 $f0, 0x3DC(s2)
    lui v0, 0x4270
    mtc1 v0, $f1
    nop
    div.s $f0, $f0, $f1
    nop
    sub.s $f0, $f2, $f0
    b L00268DC4
    swc1 $f0, 0x68(s3)
L00268CD8:
    beqz v1, L00268DC4
    nop
    lbu v1, 0x50(s3)
    addiu v0, zero, 0x1
    bnel v1, v0, L00268CF4
    lwc1 $f20, 0x60(s3)
    lwc1 $f20, 0x58(s3)
L00268CF4:
    lwc1 $f1, 0x148(s3)
    lwc1 $f0, 0x140(s3)
    mula.s $f1, $f1
    jal func_00516E00
    madd.s $f12, $f0, $f0
    lw a1, 0x8C(s3)
    jal func_001FA2C0
    addiu a0, sp, 0x90
    lui a2, 0x88
    addiu a0, sp, 0x80
    addiu a1, sp, 0x90
    jal func_001DA790
    addiu a2, a2, 0xF30
    lbu v0, 0x37E(s2)
    beql v0, zero, L00268D38
    lwc1 $f4, 0x12A0(s2)
    lwc1 $f4, 0x12A8(s2)
L00268D38:
    lwc1 $f3, 0x3DC(s2)
    lui v0, 0x4270
    mtc1 v0, $f2
    lwc1 $f0, 0x140(s3)
    mul.s $f3, $f4, $f3
    div.s $f3, $f3, $f2
    mtc1 zero, $f2
    lwc1 $f1, 0x80(sp)
    adda.s $f2, $f0
    madd.s $f0, $f1, $f3
    swc1 $f0, 0x140(s3)
    lwc1 $f0, 0x148(s3)
    lwc1 $f1, 0x88(sp)
    adda.s $f2, $f0
    madd.s $f0, $f1, $f3
    swc1 $f0, 0x148(s3)
    mula.s $f0, $f0
    lwc1 $f0, 0x140(s3)
    jal func_00516E00
    madd.s $f12, $f0, $f0
    c.le.s $f0, $f20
    bc1t L00268DB8
    nop
    nop
    nop
    div.s $f1, $f20, $f0
    lwc1 $f0, 0x140(s3)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x140(s3)
    lwc1 $f0, 0x148(s3)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x148(s3)
L00268DB8:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
L00268DC4:
    beql s5, zero, L00268DF0
    lw v0, 0x8(s3)
    lwc1 $f1, 0xD0(sp)
    lwc1 $f0, 0x60(s3)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x140(s3)
    lwc1 $f1, 0xD8(sp)
    lwc1 $f0, 0x60(s3)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x148(s3)
    lw v0, 0x8(s3)
L00268DF0:
    blezl v0, L00268E4C
    lwc1 $f0, 0x144(s3)
    daddu a0, s3, zero
    daddu a1, s2, zero
    addiu a2, sp, 0x12C
    jal func_00272790
    addiu a3, sp, 0x128
    beqz v0, L00268E48
    nop
    lwc1 $f12, -0x7CB0(gp)
    addiu a0, s3, 0x710
    jal func_00274960
    addiu a1, zero, 0x1
    daddu a0, s2, zero
    jal func_00248680
    addiu a1, zero, 0x2
    jal func_003EE0D0
    addiu a0, s3, 0x7F8
    jal func_002F1700
    lw a0, 0x424(s2)
    b L00268EDC
    addiu s1, zero, 0x1
L00268E48:
    lwc1 $f0, 0x144(s3)
L00268E4C:
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1fl L00268E74
    lw v0, 0xC(s3)
    lwc1 $f0, 0x1A8(s3)
    c.le.s $f0, $f1
    bc1tl L00268EA4
    lbu v0, 0x37E(s2)
    lw v0, 0xC(s3)
L00268E74:
    bnel v0, zero, L00268EE0
    lw v0, 0x12C(sp)
    lbu v0, 0x37E(s2)
    beql v0, zero, L00268E9C
    addiu v0, zero, 0x10
    lwc1 $f21, -0x7CAC(gp)
    addiu v0, zero, 0xA
    addiu s0, zero, 0x1
    b L00268EDC
    sw v0, 0x12C(sp)
L00268E9C:
    b L00268EDC
    sw v0, 0x12C(sp)
L00268EA4:
    beql v0, zero, L00268EB4
    lwc1 $f1, 0x60(s3)
    b L00268EDC
    sw s4, 0x12C(sp)
L00268EB4:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L00268ED8
    addiu v0, zero, 0xC
    addiu v0, zero, 0xD
    b L00268EDC
    sw v0, 0x12C(sp)
L00268ED8:
    sw v0, 0x12C(sp)
L00268EDC:
    lw v0, 0x12C(sp)
L00268EE0:
    beql v0, s4, L00268F38
    daddu a0, s2, zero
    lw v0, 0x430(s2)
    lhu v0, 0x6(v0)
    andi v0, v0, 0x2
    bnez v0, L00268F34
    nop
    beql s0, zero, L00268F14
    lw a1, 0x12C(sp)
    mov.s $f12, $f21
    jal func_0024C2C0
    daddu a0, s2, zero
    lw a1, 0x12C(sp)
L00268F14:
    daddu a0, s2, zero
    jal func_0024BF30
    daddu a2, zero, zero
    lwc1 $f20, 0x128(sp)
    addiu a0, s2, 0x860
    jal func_002600E0
    mov.s $f12, $f20
    swc1 $f20, 0x3F4(s2)
L00268F34:
    daddu a0, s2, zero
L00268F38:
    jal func_001EF220
    nop
    lwc1 $f12, 0x4(v0)
    jal func_003EC5A0
    addiu a0, s3, 0x7A4
    beqz v0, L00268F90
    nop
    daddu a0, s2, zero
    daddu a1, zero, zero
    jal func_002485E0
    daddu a2, zero, zero
    beqz s1, L00268F90
    nop
    addiu v0, zero, 0x1
    addiu a0, s3, 0x7A4
    jal func_003EC5E0
    sb v0, 0x398(s2)
    sb zero, 0x47(s3)
    sb zero, 0x381(s2)
    lw v1, 0x2648(s2)
    addiu v1, v1, 0x1
    sw v1, 0x2648(s2)
L00268F90:
    beql s1, zero, L00268FA8
    lw v0, 0x8(s3)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L002690F0
    sw v1, 0xDC(sp)
L00268FA8:
    bnel v0, zero, L00269030
    lbu v0, 0x50(s3)
    jal func_0024C400
    daddu a0, s2, zero
    addiu v1, zero, 0x10
    bnel v0, v1, L00269000
    addiu v0, zero, 0x1
    jal func_002600C0
    addiu a0, s2, 0x860
    lwc1 $f1, -0x4E74(gp)
    c.lt.s $f0, $f1
    bc1t L002690E4
    nop
    lwc1 $f0, 0x1A8(s3)
    addiu a1, zero, 0x1
    daddu a0, s2, zero
    swc1 $f0, 0x144(s3)
    sb zero, 0x37C(s2)
    jal func_00248680
    sw a1, 0x8(s3)
    b L002690E4
    nop
L00269000:
    sw v0, 0x8(s3)
    mtc1 zero, $f0
    lwc1 $f1, 0x1A8(s3)
    c.le.s $f1, $f0
    bc1tl L00269020
    daddu a0, s2, zero
    swc1 $f1, 0x144(s3)
    daddu a0, s2, zero
L00269020:
    jal func_00248680
    addiu a1, zero, 0x1
    b L002690E4
    nop
L00269030:
    bnel v0, zero, L00269050
    daddu a0, s3, zero
    daddu a0, s3, zero
    jal func_00272D70
    daddu a1, s2, zero
    bnez v0, L002690E4
    nop
    daddu a0, s3, zero
L00269050:
    daddu a1, s2, zero
    jal func_00273470
    daddu a2, zero, zero
    bnez v0, L002690E4
    nop
    daddu a0, s3, zero
    jal func_002735A0
    daddu a1, s2, zero
    bnez v0, L002690E4
    nop
    daddu a0, s3, zero
    jal func_00273890
    daddu a1, s2, zero
    bnez v0, L002690E4
    nop
    daddu a0, s3, zero
    jal func_00273B50
    daddu a1, s2, zero
    bnez v0, L002690E4
    nop
    daddu a0, s3, zero
    jal func_00273030
    daddu a1, s2, zero
    beql v0, zero, L002690C4
    daddu a0, s3, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L002690F0
    sw v1, 0xDC(sp)
L002690C4:
    jal func_00274280
    daddu a1, s2, zero
    beqz v0, L002690E4
    nop
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L002690F0
    sw v1, 0xDC(sp)
L002690E4:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xDC(sp)
L002690F0:
    ld ra, 0x70(sp)
    lwc1 $f21, 0x4(sp)
    lq s5, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x130
}
#pragma schedule on

