/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00183250(void);
extern "C" void func_00183720(void);
extern "C" void func_00184920(void);
extern "C" void func_001E47D0(void);
extern "C" void func_001E6A40(void);
extern "C" void func_001E6A50(void);
extern "C" void func_001EF2E0(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F9CF0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA070(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA500(void);
extern "C" void func_001FA620(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002D6230(void);
extern "C" void func_00539F80(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_002E8270(void) {
    addiu sp, sp, -0x2F0
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lbu v1, 0x28(a0)
    beqz v1, L002E88F4
    daddu s2, a0, zero
    lwc1 $f1, 0x0(a1)
    lwc1 $f2, 0x2C(s2)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f2, $f1
    c.le.s $f1, $f0
    bc1f L002E88F4
    swc1 $f1, 0x2C(s2)
    lbu a0, 0x29(s2)
    addiu v1, zero, 0x1
    beql a0, v1, L002E88F8
    ld ra, 0x50(sp)
    jal func_002D6230
    lw a0, 0x20(s2)
    daddu s0, v0, zero
    addiu a0, sp, 0x1E0
    jal func_00183250
    daddu a1, s0, zero
    addiu a0, sp, 0x1D0
    jal func_001F93C0
    addiu a1, sp, 0x1E0
    addiu a0, sp, 0x2A0
    jal func_0016FF70
    addiu a1, sp, 0x1D0
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0x1DC(sp)
    jal func_00183250
    sw v0, 0x1EC(sp)
    jal func_001F93A0
    addiu a0, sp, 0x1C0
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    daddu s1, zero, zero
    mov.s $f23, $f0
    jal func_001E6A50
    sw v0, 0x1CC(sp)
    beql v0, zero, L002E8370
    daddu a0, s0, zero
    jal func_001E6A40
    daddu a0, s0, zero
    lw v0, 0x0(v0)
    addiu v0, v0, -0x1
    sltiu at, v0, 0x3
    beqz at, L002E836C
    nop
    daddiu s1, zero, 0x1
L002E836C:
    daddu a0, s0, zero
L002E8370:
    jal func_001E47D0
    nop
    beql v0, zero, L002E83FC
    daddu a0, s0, zero
    lw a0, 0x114(s0)
    addiu a1, sp, 0x2EC
    addiu a2, sp, 0x2E8
    jal func_00167510
    addiu a3, zero, 0x12A
    beql v0, zero, L002E83AC
    lwc1 $f22, -0x4CC0(gp)
    jal func_00167660
    lw a0, 0x2EC(sp)
    lwc1 $f1, 0x2E8(sp)
    mul.s $f22, $f1, $f0
L002E83AC:
    lw a0, 0x114(s0)
    addiu a1, sp, 0x2E4
    addiu a2, sp, 0x2E0
    jal func_00167510
    addiu a3, zero, 0x12B
    beql v0, zero, L002E83D8
    lwc1 $f20, -0x4CC0(gp)
    jal func_00167660
    lw a0, 0x2E4(sp)
    lwc1 $f1, 0x2E0(sp)
    mul.s $f20, $f1, $f0
L002E83D8:
    jal func_00184920
    daddu a0, s0, zero
    beql v0, zero, L002E83F4
    lwc1 $f5, -0x6720(gp)
    lwc1 $f21, -0x6714(gp)
    b L002E84E4
    lwc1 $f5, -0x6718(gp)
L002E83F4:
    b L002E84E4
    lwc1 $f21, -0x671C(gp)
L002E83FC:
    jal func_00184920
    nop
    bnel v0, zero, L002E8418
    lw a0, 0x114(s0)
    beql s1, zero, L002E8488
    lw a0, 0x114(s0)
    lw a0, 0x114(s0)
L002E8418:
    addiu a1, sp, 0x2DC
    addiu a2, sp, 0x2D8
    jal func_00167510
    addiu a3, zero, 0x12A
    beql v0, zero, L002E8440
    lwc1 $f22, -0x4CC0(gp)
    jal func_00167660
    lw a0, 0x2DC(sp)
    lwc1 $f1, 0x2D8(sp)
    mul.s $f22, $f1, $f0
L002E8440:
    lw a0, 0x114(s0)
    addiu a1, sp, 0x2D4
    addiu a2, sp, 0x2D0
    jal func_00167510
    addiu a3, zero, 0x12B
    beql v0, zero, L002E846C
    lwc1 $f20, -0x4CC0(gp)
    jal func_00167660
    lw a0, 0x2D4(sp)
    lwc1 $f1, 0x2D0(sp)
    mul.s $f20, $f1, $f0
L002E846C:
    beql s1, zero, L002E8480
    lwc1 $f5, -0x6738(gp)
    lwc1 $f21, -0x6724(gp)
    b L002E84E4
    lwc1 $f5, -0x6728(gp)
L002E8480:
    b L002E84E4
    lwc1 $f21, -0x6734(gp)
L002E8488:
    addiu a1, sp, 0x2CC
    addiu a2, sp, 0x2C8
    jal func_00167510
    addiu a3, zero, 0x12C
    beql v0, zero, L002E84B0
    lwc1 $f22, -0x4CC0(gp)
    jal func_00167660
    lw a0, 0x2CC(sp)
    lwc1 $f1, 0x2C8(sp)
    mul.s $f22, $f1, $f0
L002E84B0:
    lw a0, 0x114(s0)
    addiu a1, sp, 0x2C4
    addiu a2, sp, 0x2C0
    jal func_00167510
    addiu a3, zero, 0x12D
    beql v0, zero, L002E84DC
    lwc1 $f20, -0x4CC0(gp)
    jal func_00167660
    lw a0, 0x2C4(sp)
    lwc1 $f1, 0x2C0(sp)
    mul.s $f20, $f1, $f0
L002E84DC:
    lwc1 $f5, -0x6730(gp)
    lwc1 $f21, -0x672C(gp)
L002E84E4:
    c.lt.s $f23, $f22
    bc1f L002E8500
    nop
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L002E88F4
    sw v1, 0x2AC(sp)
L002E8500:
    c.le.s $f23, $f20
    bc1tl L002E8518
    sub.s $f1, $f23, $f22
    lwc1 $f20, -0x673C(gp)
    b L002E8624
    lw s1, -0x6740(gp)
L002E8518:
    lw a0, -0x6744(gp)
    lw v0, -0x6740(gp)
    sub.s $f0, $f20, $f22
    subu v0, v0, a0
    div.s $f4, $f1, $f0
    nop
    nop
    bltz v0, L002E8548
    nop
    mtc1 v0, $f0
    b L002E8564
    cvt.s.w $f0, $f0
L002E8548:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L002E8564:
    mul.s $f1, $f4, $f0
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L002E8590
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L002E85A8
    lwc1 $f3, -0x4CC4(gp)
L002E8590:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    lwc1 $f3, -0x4CC4(gp)
L002E85A8:
    lui v0, 0x3F80
    lwc1 $f2, -0x673C(gp)
    addu s1, a0, v1
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    sub.s $f0, $f2, $f3
    mtc1 v0, $f1
    nop
    c.lt.s $f1, $f4
    bc1f L002E85E0
    madd.s $f20, $f4, $f0
    b L002E85E4
    nop
L002E85E0:
    mov.s $f1, $f4
L002E85E4:
    mtc1 zero, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L002E85F8
    mov.s $f0, $f1
L002E85F8:
    lwc1 $f3, -0x6710(gp)
    lui v0, 0x3F80
    mtc1 v0, $f2
    mul.s $f0, $f0, $f0
    div.s $f2, $f2, $f3
    mul.s $f0, $f3, $f0
    mul.s $f2, $f2, $f0
    mtc1 zero, $f0
    sub.s $f1, $f21, $f5
    adda.s $f0, $f5
    madd.s $f21, $f2, $f1
L002E8624:
    lw a1, 0xD0(s0)
    jal func_001EF2E0
    addiu a0, sp, 0x260
    addiu a0, sp, 0x1A0
    jal func_001F9CF0
    addiu a1, sp, 0x260
    lwc1 $f12, -0x7E68(gp)
    addiu a0, sp, 0x1B0
    jal func_001F8B20
    addiu a1, sp, 0x1A0
    addiu a0, sp, 0x220
    jal func_001F8A30
    addiu a1, sp, 0x1B0
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x260
    jal func_001F9D00
    sw v0, 0x1AC(sp)
    lw a0, 0x114(s0)
    addiu a1, sp, 0x2BC
    addiu a2, sp, 0x2B8
    jal func_00167510
    addiu a3, zero, 0x125
    beql v0, zero, L002E869C
    lwc1 $f0, -0x4CC0(gp)
    jal func_00167660
    lw a0, 0x2BC(sp)
    lwc1 $f1, 0x2B8(sp)
    mul.s $f0, $f1, $f0
L002E869C:
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x260
    swc1 $f0, 0x184(sp)
    sw v0, 0x18C(sp)
    addiu a2, sp, 0x180
    sw zero, 0x180(sp)
    jal func_001FA620
    sw zero, 0x188(sp)
    addiu a0, sp, 0x210
    addiu a1, sp, 0x190
    jal func_000ED300
    addiu a2, sp, 0x170
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    swc1 $f21, 0x200(sp)
    sw v0, 0x17C(sp)
    sw v0, 0x18C(sp)
    swc1 $f21, 0x204(sp)
    sw v0, 0x19C(sp)
    swc1 $f21, 0x208(sp)
    sw v0, 0x20C(sp)
    lw t9, 0x0(s0)
    lw t9, 0x74(t9)
    jalr ra, t9
    daddu a0, s0, zero
    addiu v1, zero, 0x2
    bnel v0, v1, L002E8778
    addiu a0, sp, 0x100
    daddu a1, s0, zero
    jal func_00183720
    addiu a0, sp, 0x160
    addiu a0, sp, 0x150
    jal func_001F93C0
    addiu a1, sp, 0x160
    addiu a0, sp, 0x1F0
    jal func_0016FF70
    addiu a1, sp, 0x150
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1F0
    lwc1 $f12, -0x7EC0(gp)
    sw v0, 0x15C(sp)
    jal func_0016F6D0
    sw v0, 0x16C(sp)
    addiu a0, sp, 0x210
    jal func_001F92E0
    addiu a1, sp, 0x140
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x14C(sp)
    sw v0, 0x1FC(sp)
    addiu a0, sp, 0x100
L002E8778:
    addiu a1, sp, 0x220
    jal func_001FA500
    addiu a2, sp, 0x260
    addiu a0, sp, 0x260
    jal func_001FA490
    addiu a1, sp, 0x100
    b L002E88CC
    daddu s0, zero, zero
L002E8798:
    jal func_001F9CF0
    addiu a1, sp, 0x260
    jal func_00680488
    nop
    mtc1 v0, $f0
    lui a2, 0x3000
    cvt.s.w $f1, $f0
    lui v1, 0x4000
    lui v0, 0x3F80
    addiu a0, sp, 0xB0
    addiu a1, sp, 0xA0
    mtc1 a2, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    sub.s $f0, $f1, $f0
    jal func_001F8B20
    mul.s $f12, $f20, $f0
    addiu a0, sp, 0xC0
    jal func_001F8A30
    addiu a1, sp, 0xB0
    addiu a0, sp, 0x220
    jal func_001FA490
    addiu a1, sp, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x220
    sw v0, 0xAC(sp)
    jal func_001FA500
    addiu a2, sp, 0x260
    addiu a0, sp, 0x260
    jal func_001FA490
    addiu a1, sp, 0x60
    addiu a0, sp, 0x260
    jal func_001F9D70
    addiu a1, sp, 0x210
    addiu a0, sp, 0x260
    jal func_001FA070
    addiu a1, sp, 0x200
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L002E88A0
    lw t9, 0x1C(s2)
    lb v0, -0x5284(gp)
    bnez v0, L002E8890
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
    addiu a2, a2, 0x5DD0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L002E8890:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw t9, 0x1C(s2)
L002E88A0:
    lw s3, -0x4D3C(gp)
    lw t9, 0x48(t9)
    jalr ra, t9
    daddu a0, s2, zero
    daddu a0, s3, zero
    daddu a1, v0, zero
    addiu a2, sp, 0x260
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    addiu s0, s0, 0x1
L002E88CC:
    sltu v1, s0, s1
    bnel v1, zero, L002E8798
    addiu a0, sp, 0xA0
    lwc1 $f0, -0x6748(gp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    swc1 $f0, 0x2C(s2)
    sw v1, 0x20C(sp)
    sw v1, 0x21C(sp)
    sw v1, 0x2AC(sp)
L002E88F4:
    ld ra, 0x50(sp)
L002E88F8:
    lwc1 $f23, 0xC(sp)
    lq s3, 0x40(sp)
    lwc1 $f22, 0x8(sp)
    lq s2, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x2F0
}
#pragma schedule on

