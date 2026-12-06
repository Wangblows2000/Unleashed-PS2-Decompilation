/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void CVector_Destruct(void);
extern "C" void func_000DB420(void);
extern "C" void CVector_Construct2(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void CMessage_Destruct3(void);
extern "C" void CMessageTypeGet_Construct(void);
extern "C" void func_000F6370(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_00164070(void);
extern "C" void func_00164080(void);
extern "C" void func_001640A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001ECBA0(void);
extern "C" void func_001ECFA0(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9510(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9920(void);
extern "C" void func_001F9A20(void);
extern "C" void func_001F9B80(void);
extern "C" void func_001F9C90(void);
extern "C" void func_001F9EC0(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001FA0F0(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_001FA620(void);
extern "C" void func_00201E80(void);
extern "C" void func_00201EA0(void);
extern "C" void func_0020F470(void);
extern "C" void func_002119A0(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E30(void);
extern "C" void func_00212E80(void);
extern "C" void func_002A9BE0(void);
extern "C" void func_002A9E70(void);
extern "C" void func_002B2AB0(void);
extern "C" void func_00517E30(void);
extern "C" void func_005182E0(void);
extern "C" void func_0067B2A0(void);
extern "C" void func_0067B358(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void CPlayer3DNormalCamera3_vfunc05(void) {
    addiu sp, sp, -0xDE0
    sd ra, 0x90(sp)
    sq s6, 0x80(sp)
    sq s5, 0x70(sp)
    sq s4, 0x60(sp)
    sq s3, 0x50(sp)
    sq s2, 0x40(sp)
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    daddu s1, a0, zero
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s4, v0, zero
    jal func_001640A0
    daddu a0, s1, zero
    lw a0, 0xD4(s1)
    bgez a0, L002B3FAC
    mov.s $f20, $f0
    daddu a0, zero, zero
L002B3FAC:
    lw v0, -0x68B8(gp)
    slt at, a0, v0
    bnel at, zero, L002B3FC4
    sll v0, a0, 3
    daddu a0, zero, zero
    sll v0, a0, 3
L002B3FC4:
    lui v1, 0x76
    addu a0, v0, a0
    addiu v1, v1, -0x1B90
    sll a0, a0, 2
    addiu v0, zero, 0x1
    addu v1, v1, a0
    lbu v1, 0x0(v1)
    bnel v1, v0, L002B3FF8
    lw a0, -0x5028(gp)
    jal func_001ECBA0
    lw a0, -0x5028(gp)
    mov.s $f20, $f0
    lw a0, -0x5028(gp)
L002B3FF8:
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    daddu s0, v0, zero
    addiu a0, sp, 0xDC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xDCC(sp)
    lui v0, 0x85
    sw zero, 0xDA0(sp)
    addiu v0, v0, 0x2918
    sw v0, 0xDAC(sp)
    addiu v0, sp, 0xDC0
    beqz s0, L002B404C
    sw v0, 0xDB0(sp)
    lw t9, 0x1C(s0)
    daddu a0, s0, zero
    lw t9, 0xB4(t9)
    jalr ra, t9
    addiu a1, sp, 0xDA0
L002B404C:
    lw a2, 0xDB0(sp)
    addiu a0, sp, 0x830
    jal func_000DB420
    addiu a1, sp, 0xDC0
    lw v0, -0x5028(gp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0xD60
    sw v1, 0x83C(sp)
    jal func_001FA490
    addiu a1, v0, 0x120
    lui v0, 0x85
    addiu a0, sp, 0xD50
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xD5C(sp)
    lui v0, 0x85
    sw zero, 0xD30(sp)
    addiu v0, v0, 0x998
    sw v0, 0xD3C(sp)
    addiu v0, sp, 0xD50
    beqz s0, L002B40BC
    sw v0, 0xD40(sp)
    lw t9, 0x1C(s0)
    daddu a0, s0, zero
    lw t9, 0xB8(t9)
    jalr ra, t9
    addiu a1, sp, 0xD30
L002B40BC:
    lw a2, 0xD40(sp)
    addiu a0, sp, 0x820
    jal func_000DB420
    addiu a1, sp, 0xD50
    lui v0, 0x85
    addiu a0, sp, 0xD20
    addiu v0, v0, -0x5D40
    sw v0, 0x82C(sp)
    jal func_001F94C0
    sw v0, 0xD2C(sp)
    lui v0, 0x85
    sw zero, 0xD00(sp)
    addiu v0, v0, 0x28F8
    sw v0, 0xD0C(sp)
    addiu v0, sp, 0xD20
    beqz s0, L002B4114
    sw v0, 0xD10(sp)
    lw t9, 0x1C(s0)
    daddu a0, s0, zero
    lw t9, 0xC0(t9)
    jalr ra, t9
    addiu a1, sp, 0xD00
L002B4114:
    lw a2, 0xD10(sp)
    addiu a0, sp, 0x810
    jal func_000DB420
    addiu a1, sp, 0xD20
    lui v0, 0x85
    addiu a0, sp, 0xCF0
    addiu v0, v0, -0x5D40
    sw v0, 0x81C(sp)
    jal func_001F94C0
    sw v0, 0xCFC(sp)
    lui v0, 0x85
    sw zero, 0xCD0(sp)
    addiu v0, v0, 0x2908
    sw v0, 0xCDC(sp)
    addiu v0, sp, 0xCF0
    beqz s0, L002B416C
    sw v0, 0xCE0(sp)
    lw t9, 0x1C(s0)
    daddu a0, s0, zero
    lw t9, 0xC4(t9)
    jalr ra, t9
    addiu a1, sp, 0xCD0
L002B416C:
    lw a2, 0xCE0(sp)
    addiu a0, sp, 0x800
    jal func_000DB420
    addiu a1, sp, 0xCF0
    lui v0, 0x85
    sw zero, 0xCB0(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x80C(sp)
    lui v0, 0x85
    addiu v0, v0, 0x2A58
    sw v0, 0xCBC(sp)
    addiu v0, sp, 0xDDC
    beqz s0, L002B41B8
    sw v0, 0xCC0(sp)
    lw t9, 0x1C(s0)
    daddu a0, s0, zero
    lw t9, 0xC8(t9)
    jalr ra, t9
    addiu a1, sp, 0xCB0
L002B41B8:
    lw v0, 0xCC0(sp)
    addiu a0, sp, 0xC90
    lw v0, 0x0(v0)
    jal CMessageTypeGet_Construct
    sw v0, 0xDDC(sp)
    lui v0, 0x85
    sb zero, 0xCA0(sp)
    addiu v0, v0, 0x2A48
    addiu a1, sp, 0xC90
    sw v0, 0xC9C(sp)
    sb zero, 0xCA1(sp)
    beqz s0, L002B41FC
    sb zero, 0xCA2(sp)
    lw t9, 0x1C(s0)
    lw t9, 0xCC(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002B41FC:
    lui v0, 0x85
    sw zero, 0xC70(sp)
    addiu v0, v0, 0x2A38
    sb zero, 0xC80(sp)
    beqz s0, L002B4228
    sw v0, 0xC7C(sp)
    lw t9, 0x1C(s0)
    daddu a0, s0, zero
    lw t9, 0x208(t9)
    jalr ra, t9
    addiu a1, sp, 0xC70
L002B4228:
    jal CMessageTypeGet_Construct
    addiu a0, sp, 0xC50
    lui v0, 0x85
    sb zero, 0xC60(sp)
    addiu v0, v0, 0x2A28
    sb zero, 0xC61(sp)
    sw v0, 0xC5C(sp)
    beqz s0, L002B4260
    sb zero, 0xC62(sp)
    lw t9, 0x1C(s0)
    daddu a0, s0, zero
    lw t9, 0x20C(t9)
    jalr ra, t9
    addiu a1, sp, 0xC50
L002B4260:
    jal CMessageTypeGet_Construct
    addiu a0, sp, 0xC20
    lui v0, 0x85
    addiu a0, sp, 0xC30
    addiu v0, v0, 0x1D80
    jal CVector_Construct2
    sw v0, 0xC2C(sp)
    beqz s0, L002B4294
    addiu a1, sp, 0xC20
    lw t9, 0x1C(s0)
    lw t9, 0xD0(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002B4294:
    jal CMessageTypeGet_Construct
    addiu a0, sp, 0xBE0
    lui v0, 0x85
    addiu a0, sp, 0xC00
    addiu v0, v0, 0x2A18
    jal CVector_Construct2
    sw v0, 0xBEC(sp)
    beqz s0, L002B42CC
    addiu s6, sp, 0xBE0
    lw t9, 0x1C(s0)
    daddu a0, s0, zero
    lw t9, 0xD4(t9)
    jalr ra, t9
    daddu a1, s6, zero
L002B42CC:
    lui v0, 0x85
    sw zero, 0xBC0(sp)
    addiu v0, v0, -0x5090
    addiu a1, sp, 0xBC0
    sw v0, 0xBCC(sp)
    beqz s0, L002B42F8
    sb zero, 0xBD0(sp)
    lw t9, 0x1C(s0)
    lw t9, 0xB0(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002B42F8:
    lui v0, 0x85
    sw zero, 0xBA0(sp)
    addiu v0, v0, 0x2A08
    addiu a1, sp, 0xBA0
    beqz s0, L002B4320
    sw v0, 0xBAC(sp)
    lw t9, 0x1C(s0)
    lw t9, 0xD8(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002B4320:
    jal CMessageTypeGet_Construct
    addiu a0, sp, 0xB70
    lui v0, 0x85
    addiu a0, sp, 0xB90
    addiu v0, v0, 0x29F8
    jal CVector_Construct2
    sw v0, 0xB7C(sp)
    beqz s0, L002B4358
    nop
    lw t9, 0x1C(s0)
    daddu a0, s0, zero
    lw t9, 0xDC(t9)
    jalr ra, t9
    addiu a1, sp, 0xB70
L002B4358:
    lui v0, 0x85
    sw zero, 0xB50(sp)
    addiu v0, v0, 0x29E8
    addiu a1, sp, 0xB50
    sw v0, 0xB5C(sp)
    beqz s0, L002B4384
    sb zero, 0xB60(sp)
    lw t9, 0x1C(s0)
    lw t9, 0xE0(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002B4384:
    lui v0, 0x85
    sw zero, 0xB30(sp)
    addiu v0, v0, 0x29D8
    addiu a1, sp, 0xB30
    sw v0, 0xB3C(sp)
    beqz s0, L002B43B0
    sb zero, 0xB40(sp)
    lw t9, 0x1C(s0)
    lw t9, 0x1FC(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002B43B0:
    lui v0, 0x85
    addiu a0, sp, 0xB20
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xB2C(sp)
    jal func_001F93A0
    addiu a0, sp, 0xD50
    lwc1 $f22, -0x6A7C(gp)
    mov.s $f21, $f0
    c.lt.s $f21, $f22
    bc1f L002B4400
    lwc1 $f23, -0x6A78(gp)
    addiu a0, sp, 0x7F0
    addiu a1, sp, 0xB20
    jal func_000DB420
    addiu a2, sp, 0xCF0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L002B44B4
    sw v0, 0x7FC(sp)
L002B4400:
    c.lt.s $f23, $f21
    bc1fl L002B4440
    lui v0, 0x85
    mov.s $f12, $f21
    addiu a0, sp, 0x7E0
    jal func_0016F6F0
    addiu a1, sp, 0xD50
    addiu a0, sp, 0x7D0
    addiu a1, sp, 0xB20
    jal func_000DB420
    addiu a2, sp, 0x7E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7DC(sp)
    b L002B44B4
    sw v0, 0x7EC(sp)
L002B4440:
    addiu a0, sp, 0xB10
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xCF0
    jal func_001F9760
    sw v0, 0xB1C(sp)
    addiu a0, sp, 0xB00
    addiu a1, sp, 0xD50
    jal func_0016F6F0
    mov.s $f12, $f21
    sub.s $f1, $f21, $f22
    addiu a0, sp, 0x7C0
    addiu a1, sp, 0xB10
    addiu a2, sp, 0xB00
    sub.s $f0, $f23, $f22
    div.s $f12, $f1, $f0
    nop
    nop
    jal func_001F9510
    nop
    addiu a0, sp, 0x7B0
    addiu a1, sp, 0xB20
    jal func_000DB420
    addiu a2, sp, 0x7C0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7BC(sp)
    sw v0, 0x7CC(sp)
    sw v0, 0xB0C(sp)
    sw v0, 0xB1C(sp)
L002B44B4:
    jal func_001F93A0
    addiu a0, sp, 0xD50
    lbu v0, 0xBB4(sp)
    sltu a0, zero, v0
    beql a0, zero, L002B44D8
    lwc1 $f12, -0x68F0(gp)
    lw v0, 0xBB0(sp)
    sltu a0, zero, v0
    lwc1 $f12, -0x68F0(gp)
L002B44D8:
    addiu a1, s1, 0x158
    lwc1 $f13, -0x68EC(gp)
    addiu a2, s1, 0x15C
    lwc1 $f14, -0x68E8(gp)
    jal func_002B2AB0
    mov.s $f15, $f20
    lbu s3, 0xCA0(sp)
    lwc1 $f12, -0x4D2C(gp)
    lwc1 $f13, -0x68E4(gp)
    addiu a1, s1, 0x160
    lwc1 $f14, -0x68E0(gp)
    addiu a2, s1, 0x164
    jal func_002B2AB0
    daddu a0, s3, zero
    lbu s0, 0xC80(sp)
    addiu v0, zero, 0x1
    bnel s0, v0, L002B4524
    daddu v0, zero, zero
    lbu v0, 0xC61(sp)
L002B4524:
    lwc1 $f12, -0x4D28(gp)
    daddu a0, s0, zero
    lwc1 $f13, -0x68DC(gp)
    addiu a1, s1, 0x168
    lwc1 $f14, -0x68D8(gp)
    addiu a2, s1, 0x16C
    mov.s $f15, $f20
    jal func_002B2AB0
    andi s5, v0, 0xFF
    lbu v0, 0x174(s1)
    bnez v0, L002B456C
    lbu a0, 0xB60(sp)
    andi v1, a0, 0xFF
    addiu v0, zero, 0x1
    bnel v1, v0, L002B4570
    sb a0, 0x174(s1)
    lwc1 $f0, 0x170(s1)
    swc1 $f0, 0x178(s1)
L002B456C:
    sb a0, 0x174(s1)
L002B4570:
    lwc1 $f0, 0xDC4(sp)
    sltu a0, zero, a0
    beqz a0, L002B4598
    swc1 $f0, 0x170(s1)
    lwc1 $f1, 0x178(s1)
    lwc1 $f0, 0xDC4(sp)
    c.le.s $f1, $f0
    bc1t L002B4598
    addiu a0, zero, 0x1
    daddu a0, zero, zero
L002B4598:
    lwc1 $f12, -0x4D24(gp)
    addiu a1, s1, 0x17C
    lwc1 $f13, -0x68D4(gp)
    addiu a2, s1, 0x180
    lwc1 $f14, -0x68D0(gp)
    jal func_002B2AB0
    mov.s $f15, $f20
    lbu v0, 0xBD0(sp)
    bltzl v0, L002B45CC
    srl v1, v0, 1
    mtc1 v0, $f0
    b L002B45E4
    cvt.s.w $f1, $f0
L002B45CC:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L002B45E4:
    lbu a0, 0x184(s1)
    bnez a0, L002B460C
    daddu a1, zero, zero
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.eq.s $f0, $f1
    bc1f L002B460C
    nop
    daddiu a1, zero, 0x1
L002B460C:
    bltzl a1, L002B4620
    srl v1, a1, 1
    mtc1 a1, $f0
    b L002B4638
    cvt.s.w $f22, $f0
L002B4620:
    andi v0, a1, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f22, $f0
    add.s $f22, $f22, $f22
L002B4638:
    xori v0, a0, 0x1
    sltiu v0, v0, 0x1
    beqz v0, L002B4660
    nop
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f1
    bc1t L002B4660
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L002B4660:
    bltzl v0, L002B4674
    srl v1, v0, 1
    mtc1 v0, $f0
    b L002B468C
    cvt.s.w $f21, $f0
L002B4674:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f21, $f0
    add.s $f21, $f21, $f21
L002B468C:
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1f L002B46A4
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L002B46A4:
    sb v0, 0x184(s1)
    andi a0, v0, 0xFF
    lwc1 $f12, -0x4D20(gp)
    addiu a1, s1, 0x188
    lwc1 $f13, -0x68CC(gp)
    addiu a2, s1, 0x18C
    lwc1 $f14, -0x68C8(gp)
    jal func_002B2AB0
    mov.s $f15, $f20
    lbu v0, 0xC44(sp)
    lwc1 $f12, -0x68C4(gp)
    lwc1 $f13, -0x68C0(gp)
    addiu a1, s1, 0x190
    lwc1 $f14, -0x68BC(gp)
    addiu a2, s1, 0x194
    sltu v0, zero, v0
    jal func_002B2AB0
    xori a0, v0, 0x1
    lbu v0, 0xB40(sp)
    beqz v0, L002B46FC
    lbu a0, 0xD0(s1)
    daddu a0, zero, zero
L002B46FC:
    lwc1 $f1, 0x19C(s1)
    lui v0, 0x4416
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L002B4724
    lbu v1, 0x198(s1)
    add.s $f0, $f1, $f20
    swc1 $f0, 0x19C(s1)
    lbu v1, 0x198(s1)
L002B4724:
    andi v0, a0, 0xFF
    beql v1, v0, L002B473C
    daddu a0, s1, zero
    sb a0, 0x198(s1)
    sw zero, 0x19C(s1)
    daddu a0, s1, zero
L002B473C:
    jal func_000F6AF0
    nop
    lw v0, 0x68(s1)
    daddu a0, s1, zero
    jal func_000F6AF0
    swc1 $f0, 0x14(v0)
    lw v0, 0x60(s1)
    mtc1 zero, $f1
    nop
    c.eq.s $f22, $f1
    bc1t L002B4774
    swc1 $f0, 0x14(v0)
    jal func_002A9BE0
    lw a0, 0x60(s1)
L002B4774:
    mtc1 zero, $f0
    nop
    c.eq.s $f21, $f0
    bc1t L002B4790
    nop
    jal func_002A9E70
    lw a0, 0x60(s1)
L002B4790:
    beql s0, zero, L002B47EC
    addiu a0, sp, 0x770
    addiu a0, sp, 0x7A0
    addiu a1, sp, 0xD20
    jal func_000ED2F0
    addiu a2, s1, 0x90
    lwc1 $f12, -0x6A70(gp)
    addiu a0, sp, 0x790
    jal func_0016F6D0
    addiu a1, sp, 0x7A0
    addiu a0, sp, 0x780
    addiu a1, sp, 0x790
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, s1, 0x90
    jal func_001F92E0
    addiu a1, sp, 0x780
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x78C(sp)
    sw v0, 0x79C(sp)
    b L002B4838
    sw v0, 0x7AC(sp)
L002B47EC:
    addiu a1, sp, 0xD20
    jal func_000ED2F0
    addiu a2, s1, 0x90
    lwc1 $f12, -0x6A74(gp)
    addiu a0, sp, 0x760
    jal func_0016F6D0
    addiu a1, sp, 0x770
    addiu a0, sp, 0x750
    addiu a1, sp, 0x760
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, s1, 0x90
    jal func_001F92E0
    addiu a1, sp, 0x750
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x75C(sp)
    sw v0, 0x76C(sp)
    sw v0, 0x77C(sp)
L002B4838:
    jal Vec3_Normalize
    addiu a0, s1, 0x90
    addiu a0, sp, 0xD50
    jal func_001F9300
    addiu a1, s1, 0x90
    mov.s $f12, $f0
    addiu a0, sp, 0x740
    jal func_0016F6E0
    addiu a1, s1, 0x90
    addiu a0, sp, 0xAF0
    addiu a1, sp, 0xD50
    jal func_000ED2F0
    addiu a2, sp, 0x740
    lui v0, 0x85
    addiu a0, sp, 0xA60
    addiu v0, v0, -0x5D40
    sw v0, 0x74C(sp)
    jal func_001F94C0
    sw v0, 0xA6C(sp)
    lui v0, 0x85
    addiu a0, sp, 0xA50
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xA5C(sp)
    addiu a0, sp, 0x730
    addiu a1, sp, 0xA50
    jal func_000DB420
    addiu a2, sp, 0xCF0
    lui v0, 0x85
    addiu a0, sp, 0x720
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xA50
    sw v0, 0x73C(sp)
    jal func_001F9310
    addiu a2, s1, 0x90
    addiu a0, sp, 0x710
    addiu a1, sp, 0xA60
    jal func_000DB420
    addiu a2, sp, 0x720
    lui v0, 0x85
    addiu a0, sp, 0xA60
    addiu v0, v0, -0x5D40
    sw v0, 0x71C(sp)
    jal Vec3_Normalize
    sw v0, 0x72C(sp)
    addiu a0, sp, 0x700
    addiu a1, s1, 0x90
    jal func_001F9310
    addiu a2, sp, 0xA60
    addiu a0, sp, 0x6F0
    addiu a1, sp, 0xA50
    jal func_000DB420
    addiu a2, sp, 0x700
    lui v0, 0x85
    addiu a0, sp, 0xAB0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xA60
    sw v0, 0x6FC(sp)
    addiu a2, s1, 0x90
    sw v0, 0x70C(sp)
    jal func_001F9B80
    addiu a3, sp, 0xA50
    addiu a0, sp, 0x6B0
    jal func_001FA0F0
    addiu a1, sp, 0xAB0
    addiu a0, sp, 0xA70
    jal func_001FA490
    addiu a1, sp, 0x6B0
    lui v0, 0x85
    addiu a0, sp, 0xA40
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xDC0
    sw v0, 0xA5C(sp)
    jal func_001F9760
    sw v0, 0xA4C(sp)
    lw a0, 0xD4(s1)
    bgezl a0, L002B4978
    lw v0, -0x68B8(gp)
    daddu a0, zero, zero
    lw v0, -0x68B8(gp)
L002B4978:
    slt at, a0, v0
    bnez at, L002B4988
    nop
    daddu a0, zero, zero
L002B4988:
    lui v1, 0x85
    sll v0, a0, 3
    addiu v1, v1, -0x5D40
    addu v0, v0, a0
    sw v1, 0x6AC(sp)
    addiu a0, sp, 0x6A0
    sll v1, v0, 2
    lui v0, 0x76
    addiu v0, v0, -0x1BB0
    addu v0, v0, v1
    jal func_00517E30
    addiu a1, v0, 0x4
    addiu a0, sp, 0xA40
    jal func_001F92E0
    addiu a1, sp, 0x6A0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6AC(sp)
    lw s2, 0xD4(s1)
    bgezl s2, L002B49E4
    lw v0, -0x68B8(gp)
    daddu s2, zero, zero
    lw v0, -0x68B8(gp)
L002B49E4:
    slt at, s2, v0
    bnel at, zero, L002B49F8
    addiu a0, sp, 0xA30
    daddu s2, zero, zero
    addiu a0, sp, 0xA30
L002B49F8:
    addiu a1, sp, 0xA40
    jal func_000ED2F0
    addiu a2, s1, 0xE0
    lwc1 $f13, 0xA38(sp)
    jal func_0067B4B8
    lwc1 $f12, 0xA30(sp)
    lwc1 $f2, -0x7E3C(gp)
    lwc1 $f1, -0x7ED8(gp)
    mul.s $f21, $f2, $f0
    neg.s $f0, $f21
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001FA2C0
    addiu a0, sp, 0x660
    addiu a0, sp, 0x650
    addiu a1, sp, 0x660
    jal func_001FA590
    addiu a2, sp, 0xA30
    addiu a0, sp, 0x640
    addiu a1, sp, 0xA30
    jal func_000DB420
    addiu a2, sp, 0x650
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x9F0
    sw v0, 0x64C(sp)
    addiu a1, a1, 0x2DE0
    jal func_001FA490
    sw v0, 0x65C(sp)
    sll v1, s2, 3
    lui v0, 0x76
    addu v1, v1, s2
    addiu v0, v0, -0x1B98
    sll s2, v1, 2
    addu v0, v0, s2
    lwc1 $f0, 0x0(v0)
    lwc1 $f1, -0x7ED8(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9EC0
    addiu a0, sp, 0x9F0
    lui v0, 0x76
    addiu v0, v0, -0x1B94
    addu v0, v0, s2
    lwc1 $f0, 0x0(v0)
    lwc1 $f1, -0x7ED8(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x9F0
    addiu a0, sp, 0x630
    addiu a1, sp, 0x9F0
    jal func_001FA590
    addiu a2, sp, 0xA30
    addiu a0, sp, 0x620
    addiu a1, sp, 0xA30
    jal func_000DB420
    addiu a2, sp, 0x630
    lwc1 $f0, -0x7ED8(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x5E0
    sw v0, 0x62C(sp)
    mul.s $f0, $f0, $f21
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001FA2C0
    sw v0, 0x63C(sp)
    addiu a0, sp, 0x5D0
    addiu a1, sp, 0x5E0
    jal func_001FA590
    addiu a2, sp, 0xA30
    addiu a0, sp, 0x5C0
    addiu a1, sp, 0xA30
    jal func_000DB420
    addiu a2, sp, 0x5D0
    lui v0, 0x85
    addiu a0, sp, 0x5B0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xE0
    sw v0, 0x5CC(sp)
    addiu a2, sp, 0xA30
    jal func_000ED300
    sw v0, 0x5DC(sp)
    addiu a0, sp, 0x5A0
    addiu a1, sp, 0xA40
    jal func_000DB420
    addiu a2, sp, 0x5B0
    lui v0, 0x85
    addiu a0, sp, 0x9E0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x110
    sw v0, 0x5AC(sp)
    addiu a2, s1, 0xE0
    sw v0, 0x5BC(sp)
    jal func_000ED2F0
    sw v0, 0xA3C(sp)
    lwc1 $f13, 0x9E8(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x9E0(sp)
    lwc1 $f1, -0x7E3C(gp)
    addiu a0, sp, 0x9D0
    addiu a1, sp, 0xA40
    addiu a2, s1, 0x110
    jal func_000ED2F0
    mul.s $f24, $f1, $f0
    lwc1 $f0, -0x7ED8(gp)
    neg.s $f1, $f24
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001FA2C0
    addiu a0, sp, 0x560
    addiu a0, sp, 0x550
    addiu a1, sp, 0x560
    jal func_001FA620
    addiu a2, sp, 0x9D0
    addiu a0, sp, 0x540
    addiu a1, sp, 0x9D0
    jal func_000DB420
    addiu a2, sp, 0x550
    lui v0, 0x85
    addiu a0, sp, 0xD50
    addiu v0, v0, -0x5D40
    sw v0, 0x54C(sp)
    jal func_001F93A0
    sw v0, 0x55C(sp)
    lwc1 $f2, -0x6A64(gp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    mul.s $f0, $f2, $f0
    c.lt.s $f1, $f0
    bc1fl L002B4C24
    mov.s $f1, $f0
L002B4C24:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    sub.s $f2, $f0, $f1
    lwc1 $f1, -0x6A68(gp)
    lwc1 $f0, -0x7E84(gp)
    mul.s $f1, $f1, $f2
    jal func_0067B2A0
    mul.s $f12, $f0, $f1
    mov.s $f21, $f0
    jal func_001F93A0
    addiu a0, sp, 0x9E0
    mul.s $f23, $f21, $f0
    lwc1 $f0, -0x6A6C(gp)
    c.lt.s $f23, $f0
    bc1fl L002B4C70
    lwc1 $f21, 0x9D0(sp)
    mov.s $f23, $f0
    lwc1 $f21, 0x9D0(sp)
L002B4C70:
    lbu v0, 0x198(s1)
    beqz v0, L002B4CE0
    mov.s $f22, $f21
    lwc1 $f2, -0x6A54(gp)
    lwc1 $f0, 0x19C(s1)
    c.le.s $f0, $f2
    bc1f L002B4C9C
    lwc1 $f3, -0x6A50(gp)
    mtc1 zero, $f2
    b L002B4CC4
    lwc1 $f0, -0x6A58(gp)
L002B4C9C:
    c.le.s $f3, $f0
    bc1fl L002B4CB8
    sub.s $f1, $f0, $f2
    lui v0, 0x3F80
    mtc1 v0, $f2
    b L002B4CC0
    nop
L002B4CB8:
    sub.s $f0, $f3, $f2
    div.s $f2, $f1, $f0
L002B4CC0:
    lwc1 $f0, -0x6A58(gp)
L002B4CC4:
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    mul.s $f0, $f1, $f0
    mul.s $f0, $f2, $f0
    b L002B4D94
    mul.s $f22, $f22, $f0
L002B4CE0:
    jal func_001F93A0
    addiu a0, sp, 0xD50
    lwc1 $f1, -0x6A5C(gp)
    lui v0, 0x3F80
    mtc1 v0, $f2
    mul.s $f0, $f1, $f0
    c.lt.s $f2, $f0
    bc1fl L002B4D04
    mov.s $f2, $f0
L002B4D04:
    lwc1 $f1, -0x6A60(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    add.s $f4, $f1, $f2
    c.lt.s $f0, $f4
    bc1fl L002B4D2C
    lwc1 $f2, -0x6A4C(gp)
    mov.s $f4, $f0
    lwc1 $f2, -0x6A4C(gp)
L002B4D2C:
    lwc1 $f0, 0x19C(s1)
    c.le.s $f0, $f2
    bc1f L002B4D48
    lwc1 $f3, -0x6A48(gp)
    mtc1 zero, $f1
    b L002B4D70
    lui v0, 0x3F80
L002B4D48:
    c.le.s $f3, $f0
    bc1fl L002B4D64
    sub.s $f1, $f0, $f2
    lui v0, 0x3F80
    mtc1 v0, $f1
    b L002B4D6C
    nop
L002B4D64:
    sub.s $f0, $f3, $f2
    div.s $f1, $f1, $f0
L002B4D6C:
    lui v0, 0x3F80
L002B4D70:
    mtc1 v0, $f0
    nop
    sub.s $f2, $f0, $f1
    mul.s $f1, $f0, $f4
    sub.s $f0, $f0, $f2
    mula.s $f1, $f0
    lwc1 $f0, -0x6A58(gp)
    madd.s $f0, $f0, $f2
    mul.s $f22, $f22, $f0
L002B4D94:
    mtc1 zero, $f0
    nop
    c.lt.s $f0, $f21
    bc1fl L002B4DC0
    add.s $f0, $f21, $f23
    sub.s $f0, $f21, $f23
    c.lt.s $f22, $f0
    bc1fl L002B4DD4
    lwc1 $f0, -0x7ED8(gp)
    b L002B4DD0
    mov.s $f22, $f0
L002B4DC0:
    c.lt.s $f0, $f22
    bc1f L002B4DD0
    nop
    mov.s $f22, $f0
L002B4DD0:
    lwc1 $f0, -0x7ED8(gp)
L002B4DD4:
    addiu a0, sp, 0x500
    mul.s $f0, $f0, $f24
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001FA2C0
    swc1 $f22, 0x9D0(sp)
    addiu a0, sp, 0x4F0
    addiu a1, sp, 0x500
    jal func_001FA620
    addiu a2, sp, 0x9D0
    addiu a0, sp, 0x4E0
    addiu a1, sp, 0x9D0
    jal func_000DB420
    addiu a2, sp, 0x4F0
    lui v0, 0x85
    addiu a0, sp, 0x4D0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x110
    sw v0, 0x4EC(sp)
    addiu a2, sp, 0x9D0
    jal func_000ED300
    sw v0, 0x4FC(sp)
    addiu a0, sp, 0x4C0
    addiu a1, sp, 0xA40
    jal func_000DB420
    addiu a2, sp, 0x4D0
    lui v0, 0x85
    addiu a0, sp, 0x4B0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x110
    sw v0, 0x4CC(sp)
    addiu a2, sp, 0xA40
    sw v0, 0x4DC(sp)
    sw v0, 0x9DC(sp)
    jal func_000DB420
    sw v0, 0x9EC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xD50
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xB20
    jal func_001F9300
    sw v0, 0x4BC(sp)
    mtc1 zero, $f1
    nop
    c.le.s $f1, $f0
    bc1tl L002B4E90
    mov.s $f1, $f0
L002B4E90:
    lwc1 $f0, -0x6A44(gp)
    addiu a0, sp, 0x9C0
    addiu a1, sp, 0xB20
    jal func_0016F6D0
    mul.s $f12, $f1, $f0
    addiu a0, sp, 0x4A0
    addiu a1, sp, 0x9C0
    jal func_000ED2F0
    addiu a2, s1, 0xA0
    lui v1, 0x4000
    lui v0, 0x3F80
    mtc1 v1, $f0
    nop
    div.s $f22, $f20, $f0
    lwc1 $f1, -0x6A40(gp)
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f22
    c.lt.s $f0, $f1
    bc1fl L002B4EE4
    mov.s $f0, $f1
L002B4EE4:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002B4EF8
    mov.s $f12, $f0
L002B4EF8:
    addiu a0, sp, 0x490
    jal func_0016F6D0
    addiu a1, sp, 0x4A0
    addiu a0, s1, 0xA0
    jal func_001F92E0
    addiu a1, sp, 0x490
    lui v0, 0x85
    addiu a0, sp, 0xA40
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xA0
    sw v0, 0x49C(sp)
    jal func_001F92E0
    sw v0, 0x4AC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x9B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xAB0
    sw v0, 0x9CC(sp)
    jal func_001FA620
    addiu a2, s1, 0x80
    addiu a0, sp, 0x9A0
    addiu a1, sp, 0xAB0
    jal func_001FA620
    addiu a2, sp, 0xA40
    lwc1 $f23, 0x9B4(sp)
    addiu a0, sp, 0x480
    lwc1 $f21, 0x9B0(sp)
    addiu a1, sp, 0x9A0
    jal func_000ED2F0
    addiu a2, sp, 0x9B0
    lwc1 $f1, -0x69E0(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f22
    c.lt.s $f0, $f1
    bc1fl L002B4F90
    mov.s $f0, $f1
L002B4F90:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002B4FA4
    mov.s $f12, $f0
L002B4FA4:
    addiu a0, sp, 0x470
    jal func_0016F6D0
    addiu a1, sp, 0x480
    addiu a0, sp, 0x9B0
    jal func_001F92E0
    addiu a1, sp, 0x470
    lui v0, 0x85
    addiu a0, sp, 0x960
    addiu v0, v0, -0x5D40
    swc1 $f23, 0x9B4(sp)
    sw v0, 0x47C(sp)
    swc1 $f21, 0x9B0(sp)
    sw v0, 0x48C(sp)
    lw v0, 0xDC(s4)
    jal func_005182E0
    addiu a1, v0, 0x100
    addiu a0, sp, 0x950
    jal func_001F9C90
    addiu a1, sp, 0x960
    addiu a0, sp, 0xA60
    jal func_001F9300
    addiu a1, sp, 0x950
    lwc1 $f6, 0x158(s1)
    lui v0, 0x3F80
    mtc1 v0, $f3
    abs.s $f7, $f0
    sub.s $f2, $f3, $f6
    lwc1 $f1, -0x69EC(gp)
    lwc1 $f4, -0x69E8(gp)
    sub.s $f0, $f3, $f7
    mula.s $f1, $f2
    madd.s $f1, $f4, $f6
    lwc1 $f5, -0x69F0(gp)
    mula.s $f1, $f0
    madd.s $f0, $f5, $f7
    mul.s $f0, $f0, $f22
    c.lt.s $f3, $f0
    bc1fl L002B5040
    mov.s $f3, $f0
L002B5040:
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f3
    bc1tl L002B5054
    mov.s $f2, $f3
L002B5054:
    lwc1 $f1, 0x9B0(sp)
    lwc1 $f4, 0x9A0(sp)
    mtc1 zero, $f3
    nop
    adda.s $f3, $f1
    sub.s $f1, $f4, $f1
    madd.s $f1, $f1, $f2
    sub.s $f2, $f4, $f1
    swc1 $f1, 0x9B0(sp)
    lwc1 $f0, -0x69E4(gp)
    abs.s $f1, $f2
    c.lt.s $f0, $f1
    bc1fl L002B50AC
    lwc1 $f0, 0x9A4(sp)
    c.lt.s $f3, $f2
    bc1fl L002B50A4
    add.s $f0, $f4, $f0
    sub.s $f0, $f4, $f0
    b L002B50A8
    swc1 $f0, 0x9B0(sp)
L002B50A4:
    swc1 $f0, 0x9B0(sp)
L002B50A8:
    lwc1 $f0, 0x9A4(sp)
L002B50AC:
    lui v0, 0x85
    lwc1 $f1, 0x9B4(sp)
    addiu v0, v0, -0x5D40
    c.lt.s $f1, $f0
    bc1f L002B5124
    sw v0, 0x95C(sp)
    lwc1 $f8, 0x190(s1)
    lui v0, 0x3F80
    mtc1 v0, $f7
    lwc1 $f2, -0x69DC(gp)
    sub.s $f5, $f7, $f8
    lwc1 $f4, 0x17C(s1)
    mula.s $f2, $f5
    lwc1 $f6, -0x69D8(gp)
    sub.s $f2, $f7, $f4
    madd.s $f5, $f6, $f8
    mula.s $f5, $f2
    lwc1 $f5, 0x158(s1)
    lwc1 $f3, -0x69D4(gp)
    sub.s $f2, $f7, $f5
    madd.s $f6, $f3, $f4
    lwc1 $f3, 0x168(s1)
    mula.s $f6, $f2
    lwc1 $f4, -0x69D0(gp)
    sub.s $f2, $f7, $f3
    madd.s $f4, $f4, $f5
    mula.s $f4, $f2
    lwc1 $f2, -0x69CC(gp)
    b L002B5180
    madd.s $f2, $f2, $f3
L002B5124:
    lwc1 $f8, 0x190(s1)
    lui v0, 0x3F80
    mtc1 v0, $f7
    lwc1 $f2, -0x69C8(gp)
    sub.s $f5, $f7, $f8
    lwc1 $f4, 0x17C(s1)
    mula.s $f2, $f5
    lwc1 $f6, -0x69C4(gp)
    sub.s $f2, $f7, $f4
    madd.s $f5, $f6, $f8
    mula.s $f5, $f2
    lwc1 $f5, 0x158(s1)
    lwc1 $f3, -0x69C0(gp)
    sub.s $f2, $f7, $f5
    madd.s $f6, $f3, $f4
    lwc1 $f3, 0x168(s1)
    mula.s $f6, $f2
    lwc1 $f4, -0x69BC(gp)
    sub.s $f2, $f7, $f3
    madd.s $f4, $f4, $f5
    mula.s $f4, $f2
    lwc1 $f2, -0x69B8(gp)
    madd.s $f2, $f2, $f3
L002B5180:
    mul.s $f3, $f2, $f22
    lui v0, 0x3F80
    mtc1 v0, $f2
    nop
    c.lt.s $f2, $f3
    bc1fl L002B519C
    mov.s $f2, $f3
L002B519C:
    mtc1 zero, $f4
    nop
    c.le.s $f4, $f2
    bc1tl L002B51B0
    mov.s $f4, $f2
L002B51B0:
    sub.s $f3, $f0, $f1
    lui v0, 0x3F80
    lwc1 $f2, 0x9B4(sp)
    mtc1 zero, $f1
    mtc1 v0, $f7
    adda.s $f1, $f2
    madd.s $f1, $f3, $f4
    swc1 $f1, 0x9B4(sp)
    lwc1 $f5, 0x190(s1)
    lwc1 $f2, -0x69B4(gp)
    lwc1 $f4, -0x69B0(gp)
    sub.s $f3, $f7, $f5
    mula.s $f2, $f3
    madd.s $f6, $f4, $f5
    lwc1 $f5, 0x17C(s1)
    lwc1 $f3, 0x168(s1)
    lwc1 $f4, -0x69AC(gp)
    sub.s $f2, $f7, $f5
    mula.s $f6, $f2
    sub.s $f2, $f7, $f3
    madd.s $f4, $f4, $f5
    mula.s $f4, $f2
    lwc1 $f2, -0x69A8(gp)
    sub.s $f1, $f0, $f1
    madd.s $f2, $f2, $f3
    c.le.s $f1, $f2
    bc1tl L002B522C
    lwc1 $f1, 0x9B4(sp)
    sub.s $f1, $f0, $f2
    swc1 $f1, 0x9B4(sp)
    lwc1 $f1, 0x9B4(sp)
L002B522C:
    lui v0, 0x3F80
    lwc1 $f8, 0x190(s1)
    mtc1 v0, $f6
    sub.s $f2, $f0, $f1
    sub.s $f5, $f6, $f8
    lwc1 $f1, -0x69A4(gp)
    lwc1 $f4, 0x17C(s1)
    lwc1 $f7, -0x69A0(gp)
    mula.s $f1, $f5
    sub.s $f1, $f6, $f4
    madd.s $f5, $f7, $f8
    lwc1 $f3, -0x699C(gp)
    mula.s $f5, $f1
    madd.s $f5, $f3, $f4
    lwc1 $f4, 0x168(s1)
    lwc1 $f3, -0x6998(gp)
    sub.s $f1, $f6, $f4
    mula.s $f5, $f1
    madd.s $f3, $f3, $f4
    neg.s $f1, $f3
    c.lt.s $f2, $f1
    bc1fl L002B5294
    addiu a0, sp, 0x460
    add.s $f0, $f0, $f3
    swc1 $f0, 0x9B4(sp)
    addiu a0, sp, 0x460
L002B5294:
    addiu a1, sp, 0xA70
    jal func_001FA620
    addiu a2, sp, 0x9B0
    addiu a0, sp, 0x450
    addiu a1, s1, 0x80
    jal func_000DB420
    addiu a2, sp, 0x460
    lui v0, 0x85
    addiu a0, sp, 0x440
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xA40
    sw v0, 0x45C(sp)
    addiu a2, s1, 0x80
    jal func_000DB420
    sw v0, 0x46C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x940
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xE0
    sw v0, 0x44C(sp)
    sw v0, 0x9AC(sp)
    sw v0, 0x9BC(sp)
    jal func_001F9760
    sw v0, 0x94C(sp)
    addiu a0, sp, 0x930
    addiu a1, sp, 0x940
    jal func_000ED2F0
    addiu a2, sp, 0xA40
    addiu a0, sp, 0x920
    addiu a1, sp, 0xAB0
    jal func_001FA620
    addiu a2, sp, 0x930
    lwc1 $f1, 0x928(sp)
    lwc1 $f0, 0x920(sp)
    lwc1 $f12, 0x924(sp)
    mula.s $f1, $f1
    madd.s $f0, $f0, $f0
    sqrt.s $f13, $f0
    nop
    nop
    jal func_0067B4B8
    nop
    lwc1 $f4, -0x7E3C(gp)
    lwc1 $f2, -0x6928(gp)
    mtc1 zero, $f3
    mul.s $f0, $f4, $f0
    sub.s $f2, $f0, $f2
    c.lt.s $f2, $f3
    bc1f L002B5388
    lwc1 $f1, -0x6950(gp)
    lwc1 $f0, -0x694C(gp)
    add.s $f0, $f2, $f0
    c.lt.s $f3, $f0
    bc1fl L002B5370
    mov.s $f3, $f0
L002B5370:
    lwc1 $f2, -0x6948(gp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    b L002B53B0
    madd.s $f1, $f2, $f3
L002B5388:
    lwc1 $f0, -0x694C(gp)
    sub.s $f0, $f2, $f0
    c.le.s $f3, $f0
    bc1tl L002B539C
    mov.s $f3, $f0
L002B539C:
    lwc1 $f2, -0x6944(gp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f1, $f2, $f3
L002B53B0:
    lwc1 $f0, 0x170(s4)
    lui v0, 0x3F80
    lwc1 $f3, -0x757C(gp)
    lwc1 $f5, -0x7ED4(gp)
    cvt.s.w $f0, $f0
    cvt.s.w $f3, $f3
    mul.s $f4, $f5, $f0
    mul.s $f3, $f5, $f3
    div.s $f3, $f3, $f4
    mul.s $f3, $f1, $f3
    lwc1 $f0, -0x6940(gp)
    mtc1 v0, $f2
    lwc1 $f6, 0x158(s1)
    sub.s $f1, $f0, $f2
    mtc1 zero, $f0
    nop
    adda.s $f0, $f2
    madd.s $f0, $f1, $f6
    mul.s $f1, $f3, $f0
    lwc1 $f0, -0x693C(gp)
    c.lt.s $f1, $f0
    bc1fl L002B5414
    lui v0, 0x3F80
    mov.s $f1, $f0
    lui v0, 0x3F80
L002B5414:
    mtc1 v0, $f0
    nop
    sub.s $f2, $f0, $f6
    lwc1 $f0, -0x6938(gp)
    lwc1 $f3, -0x6934(gp)
    mula.s $f0, $f2
    madd.s $f0, $f3, $f6
    c.lt.s $f0, $f1
    bc1fl L002B5444
    lwc1 $f3, 0xD8(s1)
    mov.s $f1, $f0
    lwc1 $f3, 0xD8(s1)
L002B5444:
    lwc1 $f0, -0x6930(gp)
    lwc1 $f2, -0x692C(gp)
    sub.s $f1, $f1, $f3
    mul.s $f1, $f1, $f0
    c.lt.s $f2, $f1
    bc1fl L002B5468
    neg.s $f0, $f2
    mov.s $f1, $f2
    neg.s $f0, $f2
L002B5468:
    c.lt.s $f1, $f0
    bc1fl L002B547C
    lw a0, 0xD4(s1)
    mov.s $f1, $f0
    lw a0, 0xD4(s1)
L002B547C:
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    bgez a0, L002B5494
    madd.s $f21, $f1, $f20
    daddu a0, zero, zero
L002B5494:
    lw v0, -0x68B8(gp)
    slt at, a0, v0
    bnel at, zero, L002B54AC
    sll v1, a0, 3
    daddu a0, zero, zero
    sll v1, a0, 3
L002B54AC:
    lui v0, 0x76
    addu v1, v1, a0
    addiu v0, v0, -0x1BB0
    sll v1, v1, 2
    addiu a0, sp, 0x910
    addu v0, v0, v1
    addiu a1, sp, 0x920
    lwc1 $f0, 0x0(v0)
    add.s $f21, $f21, $f0
    jal func_001F93C0
    swc1 $f21, 0xD8(s1)
    sw zero, 0x914(sp)
    jal func_0067B358
    lwc1 $f12, 0xB8(s1)
    mov.s $f23, $f0
    jal func_001F93A0
    addiu a0, sp, 0x910
    mul.s $f0, $f0, $f23
    addiu a0, sp, 0x910
    jal Vec3_Normalize
    swc1 $f0, 0x914(sp)
    addiu a0, sp, 0x910
    jal func_001F94D0
    mov.s $f12, $f21
    lw v1, 0xD4(s1)
    bgezl v1, L002B5520
    lw v0, -0x68B8(gp)
    daddu v1, zero, zero
    lw v0, -0x68B8(gp)
L002B5520:
    slt at, v1, v0
    bnel at, zero, L002B5534
    sll v0, v1, 3
    daddu v1, zero, zero
    sll v0, v1, 3
L002B5534:
    addiu a1, sp, 0x910
    addu v1, v0, v1
    addiu a2, sp, 0x920
    lui v0, 0x76
    sll a0, v1, 2
    addiu v0, v0, -0x1BA0
    addu v1, v0, a0
    lui v0, 0x76
    addiu v0, v0, -0x1B9C
    addu v0, v0, a0
    lwc1 $f3, 0x914(sp)
    addiu a0, sp, 0x430
    lwc1 $f2, 0x0(v1)
    lwc1 $f1, 0x918(sp)
    lwc1 $f0, 0x0(v0)
    add.s $f2, $f3, $f2
    add.s $f0, $f1, $f0
    lwc1 $f23, 0x924(sp)
    swc1 $f2, 0x914(sp)
    jal func_000ED2F0
    swc1 $f0, 0x918(sp)
    lwc1 $f1, -0x6994(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f22
    c.lt.s $f0, $f1
    bc1fl L002B55A8
    mov.s $f0, $f1
L002B55A8:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002B55BC
    mov.s $f12, $f0
L002B55BC:
    addiu a0, sp, 0x420
    jal func_0016F6D0
    addiu a1, sp, 0x430
    addiu a0, sp, 0x920
    jal func_001F92E0
    addiu a1, sp, 0x420
    lwc1 $f2, 0x914(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mtc1 zero, $f0
    sw v0, 0x42C(sp)
    sub.s $f1, $f2, $f23
    sw v0, 0x43C(sp)
    c.le.s $f1, $f0
    bc1t L002B5690
    swc1 $f23, 0x924(sp)
    lwc1 $f9, 0x190(s1)
    lui v0, 0x3F80
    mtc1 v0, $f7
    lwc1 $f3, -0x6990(gp)
    sub.s $f6, $f7, $f9
    mul.s $f3, $f3, $f6
    lwc1 $f5, 0x17C(s1)
    adda.s $f0, $f3
    lwc1 $f8, -0x698C(gp)
    sub.s $f3, $f7, $f5
    madd.s $f6, $f8, $f9
    mul.s $f3, $f6, $f3
    lwc1 $f4, -0x6988(gp)
    adda.s $f0, $f3
    madd.s $f6, $f4, $f5
    lwc1 $f5, 0x168(s1)
    lwc1 $f4, -0x6984(gp)
    sub.s $f3, $f7, $f5
    mul.s $f3, $f6, $f3
    adda.s $f0, $f3
    madd.s $f0, $f4, $f5
    mul.s $f0, $f0, $f22
    c.lt.s $f7, $f0
    bc1fl L002B5660
    mov.s $f7, $f0
L002B5660:
    mtc1 zero, $f4
    nop
    c.le.s $f4, $f7
    bc1tl L002B5674
    mov.s $f4, $f7
L002B5674:
    lwc1 $f3, 0x924(sp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    madd.s $f0, $f1, $f4
    b L002B5720
    swc1 $f0, 0x924(sp)
L002B5690:
    lwc1 $f9, 0x190(s1)
    lui v0, 0x3F80
    mtc1 v0, $f7
    lwc1 $f3, -0x6980(gp)
    sub.s $f6, $f7, $f9
    mul.s $f3, $f3, $f6
    lwc1 $f5, 0x17C(s1)
    adda.s $f0, $f3
    lwc1 $f8, -0x697C(gp)
    sub.s $f3, $f7, $f5
    madd.s $f6, $f8, $f9
    mul.s $f3, $f6, $f3
    lwc1 $f4, -0x6978(gp)
    adda.s $f0, $f3
    madd.s $f6, $f4, $f5
    lwc1 $f5, 0x168(s1)
    lwc1 $f4, -0x6974(gp)
    sub.s $f3, $f7, $f5
    mul.s $f3, $f6, $f3
    adda.s $f0, $f3
    madd.s $f0, $f4, $f5
    mul.s $f0, $f0, $f22
    c.lt.s $f7, $f0
    bc1fl L002B56F4
    mov.s $f7, $f0
L002B56F4:
    mtc1 zero, $f4
    nop
    c.le.s $f4, $f7
    bc1tl L002B5708
    mov.s $f4, $f7
L002B5708:
    lwc1 $f3, 0x924(sp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    madd.s $f0, $f1, $f4
    swc1 $f0, 0x924(sp)
L002B5720:
    lwc1 $f8, 0x190(s1)
    lui v0, 0x3F80
    mtc1 v0, $f6
    lwc1 $f0, 0x924(sp)
    sub.s $f5, $f6, $f8
    lwc1 $f1, -0x6970(gp)
    lwc1 $f4, 0x17C(s1)
    lwc1 $f7, -0x696C(gp)
    mula.s $f1, $f5
    sub.s $f1, $f6, $f4
    madd.s $f5, $f7, $f8
    lwc1 $f3, -0x6968(gp)
    mula.s $f5, $f1
    sub.s $f0, $f2, $f0
    madd.s $f5, $f3, $f4
    lwc1 $f4, 0x168(s1)
    lwc1 $f3, -0x6964(gp)
    sub.s $f1, $f6, $f4
    mula.s $f5, $f1
    madd.s $f1, $f3, $f4
    c.le.s $f0, $f1
    bc1tl L002B5788
    lwc1 $f0, 0x924(sp)
    sub.s $f0, $f2, $f1
    swc1 $f0, 0x924(sp)
    lwc1 $f0, 0x924(sp)
L002B5788:
    lui v0, 0x3F80
    lwc1 $f8, 0x190(s1)
    mtc1 v0, $f6
    sub.s $f1, $f2, $f0
    sub.s $f5, $f6, $f8
    lwc1 $f0, -0x6960(gp)
    lwc1 $f4, 0x17C(s1)
    lwc1 $f7, -0x695C(gp)
    mula.s $f0, $f5
    sub.s $f0, $f6, $f4
    madd.s $f5, $f7, $f8
    lwc1 $f3, -0x6958(gp)
    mula.s $f5, $f0
    madd.s $f5, $f3, $f4
    lwc1 $f4, 0x168(s1)
    lwc1 $f3, -0x6954(gp)
    sub.s $f0, $f6, $f4
    mula.s $f5, $f0
    madd.s $f3, $f3, $f4
    neg.s $f0, $f3
    c.lt.s $f1, $f0
    bc1f L002B57EC
    nop
    add.s $f0, $f2, $f3
    swc1 $f0, 0x924(sp)
L002B57EC:
    beqz s0, L002B58D4
    nop
    lwc1 $f13, 0x928(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x920(sp)
    mov.s $f23, $f0
    addiu a0, sp, 0xDD8
    lwc1 $f0, -0x7E68(gp)
    mov.s $f12, $f23
    jal func_001F9A20
    swc1 $f0, 0xDD8(sp)
    jal func_001F93A0
    addiu a0, sp, 0xAF0
    lwc1 $f3, -0x6924(gp)
    addiu a0, s1, 0xB4
    lwc1 $f4, -0x6920(gp)
    mtc1 zero, $f2
    nop
    adda.s $f2, $f3
    lwc1 $f1, -0x7E84(gp)
    madd.s $f0, $f4, $f0
    lwc1 $f13, 0xDD8(sp)
    mul.s $f16, $f1, $f0
    lwc1 $f0, -0x691C(gp)
    lwc1 $f14, -0x7E64(gp)
    mov.s $f12, $f23
    mul.s $f15, $f1, $f0
    jal func_001F9920
    mov.s $f17, $f20
    lui v0, 0x85
    sw zero, 0x3C0(sp)
    addiu v0, v0, -0x5D40
    sw zero, 0x3C8(sp)
    sw v0, 0x3CC(sp)
    addiu a0, sp, 0x3D0
    lui v0, 0x3F80
    addiu a1, sp, 0x3C0
    sw v0, 0x3C4(sp)
    lwc1 $f0, 0xB4(s1)
    jal func_001F8B20
    mul.s $f12, $f0, $f20
    addiu a0, sp, 0x3E0
    jal func_001FA1B0
    addiu a1, sp, 0x3D0
    addiu a0, sp, 0x3B0
    addiu a1, sp, 0x3E0
    jal func_001FA620
    addiu a2, sp, 0x920
    addiu a0, sp, 0x3A0
    addiu a1, sp, 0x920
    jal func_000DB420
    addiu a2, sp, 0x3B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x3AC(sp)
    sw v0, 0x3BC(sp)
    b L002B5AA4
    sw v0, 0x3CC(sp)
L002B58D4:
    beql s3, zero, L002B59FC
    lwc1 $f0, -0x690C(gp)
    lwc1 $f13, 0x928(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x920(sp)
    lbu v0, 0xCA2(sp)
    beqz v0, L002B5904
    mov.s $f23, $f0
    lui v0, 0x3F80
    mtc1 v0, $f3
    b L002B5910
    lui v0, 0x4334
L002B5904:
    lui v0, 0xBF80
    mtc1 v0, $f3
    lui v0, 0x4334
L002B5910:
    addiu a0, sp, 0xDD4
    mtc1 v0, $f1
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    lwc1 $f2, -0x4D30(gp)
    lwc1 $f0, -0x7E84(gp)
    mov.s $f12, $f23
    madd.s $f1, $f2, $f3
    mul.s $f0, $f0, $f1
    jal func_001F9A20
    swc1 $f0, 0xDD4(sp)
    jal func_001F93A0
    addiu a0, sp, 0xAF0
    lwc1 $f3, -0x6918(gp)
    addiu a0, s1, 0xB4
    lwc1 $f4, -0x6914(gp)
    mtc1 zero, $f2
    nop
    adda.s $f2, $f3
    lwc1 $f1, -0x7E84(gp)
    madd.s $f0, $f4, $f0
    lwc1 $f13, 0xDD4(sp)
    mul.s $f16, $f1, $f0
    lwc1 $f0, -0x6910(gp)
    lwc1 $f14, -0x7E64(gp)
    mov.s $f12, $f23
    mul.s $f15, $f1, $f0
    jal func_001F9920
    mov.s $f17, $f20
    lui v0, 0x85
    sw zero, 0x340(sp)
    addiu v0, v0, -0x5D40
    sw zero, 0x348(sp)
    sw v0, 0x34C(sp)
    addiu a0, sp, 0x350
    lui v0, 0x3F80
    addiu a1, sp, 0x340
    sw v0, 0x344(sp)
    lwc1 $f0, 0xB4(s1)
    jal func_001F8B20
    mul.s $f12, $f0, $f20
    addiu a0, sp, 0x360
    jal func_001FA1B0
    addiu a1, sp, 0x350
    addiu a0, sp, 0x330
    addiu a1, sp, 0x360
    jal func_001FA620
    addiu a2, sp, 0x920
    addiu a0, sp, 0x320
    addiu a1, sp, 0x920
    jal func_000DB420
    addiu a2, sp, 0x330
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x32C(sp)
    sw v0, 0x33C(sp)
    b L002B5AA4
    sw v0, 0x34C(sp)
L002B59FC:
    lui v0, 0x3F80
    mtc1 v0, $f2
    mul.s $f0, $f0, $f20
    c.lt.s $f2, $f0
    bc1f L002B5A1C
    lwc1 $f3, 0xB4(s1)
    b L002B5A24
    lwc1 $f1, 0xB4(s1)
L002B5A1C:
    mov.s $f2, $f0
    lwc1 $f1, 0xB4(s1)
L002B5A24:
    lui v1, 0x85
    mtc1 zero, $f0
    addiu v1, v1, -0x5D40
    lui v0, 0x3F80
    addiu a0, sp, 0x2D0
    adda.s $f0, $f1
    addiu a1, sp, 0x2C0
    msub.s $f0, $f3, $f2
    swc1 $f0, 0xB4(s1)
    sw v1, 0x2CC(sp)
    sw v0, 0x2C4(sp)
    sw zero, 0x2C0(sp)
    sw zero, 0x2C8(sp)
    lwc1 $f0, 0xB4(s1)
    jal func_001F8B20
    mul.s $f12, $f0, $f20
    addiu a0, sp, 0x2E0
    jal func_001FA1B0
    addiu a1, sp, 0x2D0
    addiu a0, sp, 0x2B0
    addiu a1, sp, 0x2E0
    jal func_001FA620
    addiu a2, sp, 0x920
    addiu a0, sp, 0x2A0
    addiu a1, sp, 0x920
    jal func_000DB420
    addiu a2, sp, 0x2B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2AC(sp)
    sw v0, 0x2BC(sp)
    sw v0, 0x2CC(sp)
L002B5AA4:
    addiu a0, sp, 0x290
    addiu a1, sp, 0xA70
    jal func_001FA620
    addiu a2, sp, 0x920
    addiu a0, sp, 0x280
    addiu a1, sp, 0x930
    jal func_000DB420
    addiu a2, sp, 0x290
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    mtc1 v0, $f23
    sw v1, 0x28C(sp)
    sw v1, 0x29C(sp)
    sw v1, 0x91C(sp)
    lbu v0, 0x198(s1)
    beql v0, zero, L002B5AF8
    lwc1 $f2, -0x6908(gp)
    mtc1 zero, $f23
    b L002B5B38
    daddu a0, s1, zero
L002B5AF8:
    lwc1 $f0, 0x19C(s1)
    c.le.s $f0, $f2
    bc1f L002B5B14
    lwc1 $f3, -0x6904(gp)
    mtc1 zero, $f0
    b L002B5B34
    mul.s $f23, $f23, $f0
L002B5B14:
    c.le.s $f3, $f0
    bc1fl L002B5B28
    sub.s $f1, $f0, $f2
    b L002B5B30
    mov.s $f0, $f23
L002B5B28:
    sub.s $f0, $f3, $f2
    div.s $f0, $f1, $f0
L002B5B30:
    mul.s $f23, $f23, $f0
L002B5B34:
    daddu a0, s1, zero
L002B5B38:
    jal func_000F6AF0
    nop
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.eq.s $f1, $f0
    bc1fl L002B5C40
    addiu a0, sp, 0x260
    jal func_00164080
    daddu a0, s1, zero
    lwc1 $f1, -0x6904(gp)
    c.lt.s $f1, $f0
    bc1f L002B5C3C
    nop
    addiu a0, sp, 0x270
    jal func_0016FF70
    addiu a1, s1, 0x100
    addiu a0, sp, 0x900
    addiu a1, sp, 0xAB0
    jal func_001FA620
    addiu a2, sp, 0x270
    lui v0, 0x85
    addiu a0, sp, 0x8F0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xAB0
    sw v0, 0x27C(sp)
    jal func_001FA620
    addiu a2, sp, 0xD50
    addiu a0, sp, 0x900
    sw zero, 0x904(sp)
    jal Vec3_Normalize
    sw zero, 0x8F4(sp)
    jal Vec3_Normalize
    addiu a0, sp, 0x8F0
    addiu a0, sp, 0x8F0
    jal func_001F9300
    addiu a1, sp, 0x900
    lwc1 $f4, -0x68F8(gp)
    lwc1 $f2, -0x68F4(gp)
    mtc1 zero, $f1
    nop
    sub.s $f3, $f0, $f4
    sub.s $f0, $f2, $f4
    div.s $f2, $f3, $f0
    nop
    nop
    c.lt.s $f2, $f1
    bc1fl L002B5C04
    lui v0, 0x3F80
    mov.s $f2, $f1
    lui v0, 0x3F80
L002B5C04:
    mtc1 v0, $f0
    nop
    c.lt.s $f0, $f2
    bc1f L002B5C1C
    nop
    mov.s $f2, $f0
L002B5C1C:
    c.lt.s $f23, $f2
    bc1f L002B5C2C
    nop
    mov.s $f23, $f2
L002B5C2C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8FC(sp)
    sw v0, 0x90C(sp)
L002B5C3C:
    addiu a0, sp, 0x260
L002B5C40:
    addiu a1, sp, 0x930
    jal func_000ED2F0
    addiu a2, s1, 0x100
    mul.s $f1, $f23, $f22
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.lt.s $f0, $f1
    bc1fl L002B5C68
    mov.s $f0, $f1
L002B5C68:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002B5C7C
    mov.s $f12, $f0
L002B5C7C:
    addiu a0, sp, 0x250
    jal func_0016F6D0
    addiu a1, sp, 0x260
    addiu a0, s1, 0x100
    jal func_001F92E0
    addiu a1, sp, 0x250
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x930
    sw v0, 0x25C(sp)
    addiu a2, s1, 0x100
    jal func_000DB420
    sw v0, 0x26C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xA40
    sw v0, 0x24C(sp)
    jal func_000ED300
    addiu a2, sp, 0x930
    addiu a0, sp, 0x220
    addiu a1, sp, 0x940
    jal func_000DB420
    addiu a2, sp, 0x230
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x214(sp)
    lwc1 $f12, -0x6900(gp)
    sw v1, 0x22C(sp)
    addiu a0, sp, 0x8E0
    sw v1, 0x23C(sp)
    addiu a1, sp, 0x210
    sw v1, 0x21C(sp)
    addiu a2, s1, 0x90
    sw zero, 0x210(sp)
    jal func_001F9510
    sw zero, 0x218(sp)
    lui v0, 0x85
    addiu a0, sp, 0x8E0
    addiu v0, v0, -0x5D40
    jal Vec3_Normalize
    sw v0, 0x21C(sp)
    lwc1 $f5, 0x188(s1)
    lui v0, 0x3F80
    mtc1 v0, $f2
    addiu a0, sp, 0x200
    lwc1 $f4, -0x69F8(gp)
    addiu a1, s1, 0x90
    sub.s $f3, $f2, $f5
    lwc1 $f2, -0x69F4(gp)
    lwc1 $f1, 0x938(sp)
    lwc1 $f0, 0x930(sp)
    mula.s $f2, $f5
    madd.s $f2, $f4, $f3
    mula.s $f1, $f1
    madd.s $f1, $f0, $f0
    div.s $f0, $f2, $f21
    nop
    sqrt.s $f1, $f1
    nop
    nop
    jal func_0016F6E0
    mul.s $f12, $f0, $f1
    addiu a0, sp, 0xA40
    jal func_001F92E0
    addiu a1, sp, 0x200
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x930
    jal func_001F93C0
    sw v0, 0x20C(sp)
    addiu a0, sp, 0x8D0
    jal func_0016FF70
    addiu a1, sp, 0x1F0
    lui v0, 0x85
    addiu a0, sp, 0x8C0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x158
    sw v0, 0x1FC(sp)
    jal func_00517E30
    sw v0, 0x8CC(sp)
    addiu a0, sp, 0x8B0
    addiu a1, sp, 0x8C0
    jal func_001F9310
    addiu a2, sp, 0x930
    jal Vec3_Normalize
    addiu a0, sp, 0x8B0
    lbu v0, 0xC10(sp)
    beql v0, zero, L002B5E1C
    addiu a0, s6, 0x20
    addiu a0, sp, 0x1E0
    jal func_001F93C0
    addiu a1, sp, 0xD50
    addiu a0, sp, 0x1E0
    jal func_001F9300
    addiu a1, sp, 0x8B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mov.s $f21, $f0
    b L002B5E28
    sw v0, 0x1EC(sp)
L002B5E1C:
    jal func_001F9300
    addiu a1, sp, 0x8B0
    mov.s $f21, $f0
L002B5E28:
    addiu a0, sp, 0xD50
    jal func_001F9300
    addiu a1, sp, 0x8D0
    mtc1 zero, $f9
    nop
    c.le.s $f9, $f0
    bc1tl L002B5E48
    mov.s $f9, $f0
L002B5E48:
    lwc1 $f6, 0x160(s1)
    lui v0, 0x3F80
    mtc1 v0, $f3
    lwc1 $f0, -0x6A3C(gp)
    sub.s $f8, $f3, $f6
    lwc1 $f1, -0x6A38(gp)
    mula.s $f0, $f8
    mtc1 zero, $f2
    beqz s5, L002B5E8C
    madd.s $f0, $f1, $f6
    lwc1 $f5, 0x168(s1)
    lwc1 $f1, -0x6A30(gp)
    sub.s $f7, $f3, $f5
    mul.s $f0, $f0, $f7
    adda.s $f2, $f0
    b L002B5EA4
    madd.s $f4, $f1, $f5
L002B5E8C:
    lwc1 $f5, 0x168(s1)
    lwc1 $f1, -0x6A34(gp)
    sub.s $f7, $f3, $f5
    mul.s $f0, $f0, $f7
    adda.s $f2, $f0
    madd.s $f4, $f1, $f5
L002B5EA4:
    lwc1 $f2, -0x6A2C(gp)
    lui v0, 0x3F80
    lwc1 $f3, -0x6A28(gp)
    lwc1 $f0, -0x6A24(gp)
    mula.s $f2, $f8
    madd.s $f2, $f3, $f6
    mula.s $f2, $f7
    madd.s $f0, $f0, $f5
    mul.s $f0, $f9, $f0
    mtc1 v0, $f1
    nop
    c.lt.s $f1, $f0
    bc1fl L002B5EDC
    mov.s $f1, $f0
L002B5EDC:
    mul.s $f0, $f21, $f4
    lui v0, 0x3F80
    mul.s $f4, $f0, $f1
    lwc1 $f2, -0x6A20(gp)
    lwc1 $f3, -0x6A1C(gp)
    lwc1 $f0, -0x6A18(gp)
    mula.s $f2, $f8
    madd.s $f2, $f3, $f6
    mula.s $f2, $f7
    madd.s $f0, $f0, $f5
    mul.s $f0, $f0, $f22
    mtc1 v0, $f1
    nop
    c.lt.s $f1, $f0
    bc1fl L002B5F1C
    mov.s $f1, $f0
L002B5F1C:
    lwc1 $f0, 0x154(s1)
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f1
    bc1t L002B5F3C
    sub.s $f3, $f4, $f0
    b L002B5F44
    lwc1 $f1, 0x154(s1)
L002B5F3C:
    mov.s $f2, $f1
    lwc1 $f1, 0x154(s1)
L002B5F44:
    addiu a0, sp, 0x8A0
    mtc1 zero, $f0
    addiu a1, sp, 0x8B0
    adda.s $f0, $f1
    madd.s $f12, $f3, $f2
    jal func_0016F6D0
    swc1 $f12, 0x154(s1)
    jal func_001F93B0
    addiu a0, s1, 0xC0
    mov.s $f21, $f0
    jal func_001F93B0
    addiu a0, sp, 0x8A0
    c.lt.s $f0, $f21
    bc1fl L002B603C
    lwc1 $f6, 0x160(s1)
    lwc1 $f6, 0x160(s1)
    lui v0, 0x3F80
    mtc1 v0, $f4
    addiu a0, sp, 0x1D0
    lwc1 $f0, -0x6A08(gp)
    addiu a1, sp, 0x8A0
    sub.s $f3, $f4, $f6
    addiu a2, s1, 0xC0
    lwc1 $f2, 0x168(s1)
    mula.s $f0, $f3
    lwc1 $f5, -0x6A04(gp)
    sub.s $f0, $f4, $f2
    madd.s $f3, $f5, $f6
    lwc1 $f1, -0x6A00(gp)
    mula.s $f3, $f0
    jal func_000ED2F0
    madd.s $f21, $f1, $f2
    mul.s $f1, $f21, $f22
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.lt.s $f0, $f1
    bc1fl L002B5FE0
    mov.s $f0, $f1
L002B5FE0:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002B5FF4
    mov.s $f12, $f0
L002B5FF4:
    addiu a0, sp, 0x1C0
    jal func_0016F6D0
    addiu a1, sp, 0x1D0
    addiu a0, s1, 0xC0
    jal func_001F92E0
    addiu a1, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x8A0
    sw v0, 0x1CC(sp)
    addiu a2, s1, 0xC0
    jal func_000DB420
    sw v0, 0x1DC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L002B60F0
    sw v0, 0x1BC(sp)
L002B603C:
    lui v0, 0x3F80
    mtc1 v0, $f4
    addiu a0, sp, 0x1A0
    lwc1 $f0, -0x6A14(gp)
    addiu a1, sp, 0x8A0
    sub.s $f3, $f4, $f6
    addiu a2, s1, 0xC0
    lwc1 $f2, 0x168(s1)
    mula.s $f0, $f3
    lwc1 $f5, -0x6A10(gp)
    sub.s $f0, $f4, $f2
    madd.s $f3, $f5, $f6
    lwc1 $f1, -0x6A0C(gp)
    mula.s $f3, $f0
    jal func_000ED2F0
    madd.s $f21, $f1, $f2
    mul.s $f1, $f21, $f22
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.lt.s $f0, $f1
    bc1fl L002B6098
    mov.s $f0, $f1
L002B6098:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L002B60AC
    mov.s $f12, $f0
L002B60AC:
    addiu a0, sp, 0x190
    jal func_0016F6D0
    addiu a1, sp, 0x1A0
    addiu a0, s1, 0xC0
    jal func_001F92E0
    addiu a1, sp, 0x190
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x8A0
    sw v0, 0x19C(sp)
    addiu a2, s1, 0xC0
    jal func_000DB420
    sw v0, 0x1AC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x18C(sp)
L002B60F0:
    addiu a0, sp, 0xA40
    jal func_001F92E0
    addiu a1, sp, 0x8A0
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x8AC(sp)
    sw v0, 0x8BC(sp)
    sw v0, 0x8CC(sp)
    jal func_00164080
    sw v0, 0x8DC(sp)
    c.le.s $f0, $f20
    bc1tl L002B6394
    daddu a0, s1, zero
    addiu a0, sp, 0x170
    addiu a1, sp, 0x940
    jal func_000ED2F0
    addiu a2, sp, 0xDC0
    jal func_001F93A0
    addiu a0, sp, 0x170
    lui v0, 0x85
    addiu a0, sp, 0x890
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x14C
    mov.s $f22, $f0
    sw v0, 0x17C(sp)
    jal func_00517E30
    sw v0, 0x89C(sp)
    lw a0, 0x70(s1)
    jal func_00212E30
    addiu a1, s1, 0x90
    lw a0, 0x70(s1)
    jal func_00212DD0
    addiu a1, sp, 0x890
    addiu a0, sp, 0x160
    addiu a1, sp, 0x940
    jal func_000ED2F0
    addiu a2, sp, 0x890
    lui v0, 0x4270
    addiu a0, sp, 0x150
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x160
    addiu a0, sp, 0x140
    addiu a1, sp, 0x150
    jal func_0016F6F0
    mov.s $f12, $f20
    lw a0, 0x70(s1)
    jal func_002119A0
    addiu a1, sp, 0x140
    lwc1 $f0, -0x7F04(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
    sw v0, 0x16C(sp)
    lw a0, 0x70(s1)
    jal func_0020F470
    mul.s $f12, $f0, $f20
    lw a1, 0x70(s1)
    jal func_00212E20
    addiu a0, sp, 0x130
    addiu a0, sp, 0x120
    addiu a1, sp, 0x940
    jal func_000DB420
    addiu a2, sp, 0x130
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    jal func_00212E80
    lw a0, 0x70(s1)
    lw v0, 0x4(v0)
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    bnel v0, zero, L002B6384
    sw zero, 0x1A0(s1)
    addiu a0, sp, 0x110
    addiu a1, sp, 0x940
    jal func_000ED2F0
    addiu a2, sp, 0xDC0
    jal func_001F93A0
    addiu a0, sp, 0x110
    lui v0, 0x85
    lw a0, -0x5028(gp)
    addiu v0, v0, -0x5D40
    mov.s $f21, $f0
    jal func_001ECFA0
    sw v0, 0x11C(sp)
    daddu a1, v0, zero
    jal func_00201E80
    addiu a0, sp, 0xDD0
    lui v0, 0x85
    addiu a0, sp, 0x860
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x86C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x870
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x87C(sp)
    lw t0, -0x4F9C(gp)
    addiu a0, sp, 0xDD0
    addiu a1, sp, 0x860
    addiu a2, sp, 0xDC0
    jal func_00201EA0
    addiu a3, sp, 0x940
    andi v1, v0, 0xFF
    addiu v0, zero, 0x1
    bnel v1, v0, L002B636C
    sw zero, 0x1A0(s1)
    lwc1 $f0, 0x1A0(s1)
    add.s $f1, $f0, $f20
    swc1 $f1, 0x1A0(s1)
    lwc1 $f0, -0x68FC(gp)
    c.lt.s $f0, $f1
    bc1fl L002B6370
    addiu a0, sp, 0x870
    lwc1 $f0, -0x7E38(gp)
    mul.s $f0, $f0, $f22
    c.lt.s $f0, $f21
    bc1f L002B636C
    nop
    lui v0, 0x85
    addiu a0, sp, 0x850
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x860
    jal func_001F9760
    sw v0, 0x85C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x840
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x870
    jal func_001F9760
    sw v0, 0x84C(sp)
    addiu a0, sp, 0x100
    jal func_001F93C0
    addiu a1, sp, 0x850
    lwc1 $f12, -0x7EF8(gp)
    addiu a0, sp, 0xF0
    jal func_0016F6D0
    addiu a1, sp, 0x100
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x840
    jal func_000ED300
    addiu a2, sp, 0xF0
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x940
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    sw v0, 0x84C(sp)
    sw v0, 0x85C(sp)
L002B636C:
    addiu a0, sp, 0x870
L002B6370:
    jal CVector_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x860
    jal CVector_Destruct
    addiu a1, zero, -0x1
L002B6384:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x89C(sp)
    daddu a0, s1, zero
L002B6394:
    jal func_000F6AF0
    nop
    daddu a0, s4, zero
    addiu a1, sp, 0x940
    mov.s $f12, $f0
    addiu a2, sp, 0x8E0
    jal func_000F6370
    addiu a3, sp, 0xA40
    addiu a0, sp, 0xC0
    addiu a1, s1, 0xE0
    jal func_000DB420
    addiu a2, sp, 0x940
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xF0
    sw v0, 0xCC(sp)
    jal func_000DB420
    addiu a2, sp, 0xA40
    lui v0, 0x85
    addiu a1, s1, 0x120
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xA0
    sw v0, 0xBC(sp)
    jal func_000DB420
    addiu a2, sp, 0xDC0
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x5D40
    addiu v0, v0, 0x29D8
    sw v0, 0xB3C(sp)
    addiu a0, sp, 0xB30
    sw v1, 0xAC(sp)
    daddu a1, zero, zero
    sw v1, 0x8EC(sp)
    sw v1, 0x92C(sp)
    sw v1, 0x93C(sp)
    sw v1, 0x94C(sp)
    sw v1, 0xA4C(sp)
    sw v1, 0xA6C(sp)
    sw v1, 0xAFC(sp)
    jal CMessage_Destruct3
    sw v1, 0xB2C(sp)
    lui v0, 0x85
    addiu a0, sp, 0xB50
    addiu v0, v0, 0x29E8
    daddu a1, zero, zero
    jal CMessage_Destruct3
    sw v0, 0xB5C(sp)
    lui v0, 0x85
    addiu a0, sp, 0xB90
    addiu v0, v0, 0x29F8
    addiu a1, zero, -0x1
    jal CVector_Destruct
    sw v0, 0xB7C(sp)
    addiu a0, sp, 0xB70
    jal CMessage_Destruct3
    daddu a1, zero, zero
    lui v0, 0x85
    addiu a0, sp, 0xBA0
    addiu v0, v0, 0x2A08
    daddu a1, zero, zero
    jal CMessage_Destruct3
    sw v0, 0xBAC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xBC0
    addiu v0, v0, -0x5090
    daddu a1, zero, zero
    jal CMessage_Destruct3
    sw v0, 0xBCC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xC00
    addiu v0, v0, 0x2A18
    addiu a1, zero, -0x1
    jal CVector_Destruct
    sw v0, 0xBEC(sp)
    addiu a0, sp, 0xBE0
    jal CMessage_Destruct3
    daddu a1, zero, zero
    lui v0, 0x85
    addiu a0, sp, 0xC30
    addiu v0, v0, 0x1D80
    addiu a1, zero, -0x1
    jal CVector_Destruct
    sw v0, 0xC2C(sp)
    addiu a0, sp, 0xC20
    jal CMessage_Destruct3
    daddu a1, zero, zero
    lui v0, 0x85
    addiu a0, sp, 0xC50
    addiu v0, v0, 0x2A28
    daddu a1, zero, zero
    jal CMessage_Destruct3
    sw v0, 0xC5C(sp)
    lui v0, 0x85
    addiu a0, sp, 0xC70
    addiu v0, v0, 0x2A38
    daddu a1, zero, zero
    jal CMessage_Destruct3
    sw v0, 0xC7C(sp)
    lui v0, 0x85
    addiu a0, sp, 0xC90
    addiu v0, v0, 0x2A48
    daddu a1, zero, zero
    jal CMessage_Destruct3
    sw v0, 0xC9C(sp)
    lui v0, 0x85
    addiu a0, sp, 0xCB0
    addiu v0, v0, 0x2A58
    daddu a1, zero, zero
    jal CMessage_Destruct3
    sw v0, 0xCBC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xCD0
    addiu v0, v0, 0x2908
    daddu a1, zero, zero
    jal CMessage_Destruct3
    sw v0, 0xCDC(sp)
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x5D40
    addiu v0, v0, 0x28F8
    sw v1, 0xCFC(sp)
    addiu a0, sp, 0xD00
    sw v0, 0xD0C(sp)
    jal CMessage_Destruct3
    daddu a1, zero, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x5D40
    addiu v0, v0, 0x998
    sw v1, 0xD2C(sp)
    addiu a0, sp, 0xD30
    sw v0, 0xD3C(sp)
    jal CMessage_Destruct3
    daddu a1, zero, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x5D40
    addiu v0, v0, 0x2918
    sw v1, 0xD5C(sp)
    addiu a0, sp, 0xDA0
    sw v0, 0xDAC(sp)
    jal CMessage_Destruct3
    daddu a1, zero, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xDCC(sp)
    ld ra, 0x90(sp)
    lwc1 $f24, 0x10(sp)
    lq s6, 0x80(sp)
    lwc1 $f23, 0xC(sp)
    lq s5, 0x70(sp)
    lwc1 $f22, 0x8(sp)
    lq s4, 0x60(sp)
    lwc1 $f21, 0x4(sp)
    lq s3, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x40(sp)
    lq s1, 0x30(sp)
    lq s0, 0x20(sp)
    jr ra
    addiu sp, sp, 0xDE0
}
#pragma schedule on
/* CPlayer3DNormalCamera3_vfunc05 was func_002B3F50 (address 0x002B3F50); evidence: analysis/naming/names.csv */
