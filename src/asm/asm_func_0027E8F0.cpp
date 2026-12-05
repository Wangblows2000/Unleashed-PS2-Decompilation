/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D7590(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F28E0(void);
extern "C" void func_000F6370(void);
extern "C" void func_000F68B0(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_000F6BC0(void);
extern "C" void func_00164070(void);
extern "C" void func_00164080(void);
extern "C" void func_001640A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_001ED790(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9EC0(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001F9F90(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_0020F470(void);
extern "C" void func_002119A0(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E30(void);
extern "C" void func_0027DD00(void);
extern "C" void func_0027F460(void);
extern "C" void func_00299DC0(void);
extern "C" void func_003BAB40(void);
extern "C" void func_00517E30(void);
extern "C" void func_0067A730(void);
extern "C" void func_0067B4B8(void);
extern "C" void func_00688688(void);
extern "C" void func_00689188(void);
#pragma schedule off
extern "C" asm void func_0027E8F0(void) {
    addiu sp, sp, -0x4D0
    sd ra, 0x60(sp)
    sq s3, 0x50(sp)
    sq s2, 0x40(sp)
    daddu s3, a0, zero
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    jal func_001640A0
    daddu a0, s3, zero
    lw a0, -0x5028(gp)
    mov.s $f20, $f0
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    sltu s0, zero, v0
    addiu v0, zero, 0x1
    bnel s0, v0, L0027EA04
    lw a0, -0x5028(gp)
    jal func_000F6BC0
    daddu a0, s3, zero
    andi v1, v0, 0xFF
    addiu v0, zero, 0x1
    bne v1, v0, L0027EA00
    nop
    lw v1, 0x1E4(s1)
    addiu v0, zero, 0x11
    bne v1, v0, L0027EA00
    nop
    lui v0, 0x85
    addiu a0, sp, 0x360
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xA0
    jal func_001F9760
    sw v0, 0x36C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x350
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xB0
    jal func_001F9760
    sw v0, 0x35C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x340
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xC0
    jal func_001F9760
    sw v0, 0x34C(sp)
    jal func_000F6AF0
    daddu a0, s3, zero
    daddu a0, s1, zero
    addiu a1, sp, 0x360
    mov.s $f12, $f0
    addiu a2, sp, 0x350
    jal func_0027F460
    addiu a3, sp, 0x340
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x34C(sp)
    sw v1, 0x35C(sp)
    b L0027F424
    sw v1, 0x36C(sp)
L0027EA00:
    lw a0, -0x5028(gp)
L0027EA04:
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    daddu s2, v0, zero
    addiu a0, sp, 0x4B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x4BC(sp)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x330
    addiu a1, sp, 0x4B0
    jal func_000DB420
    addiu a2, v0, 0xD0
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x5D40
    addiu v0, v0, 0x1D80
    sw v1, 0x33C(sp)
    addiu a0, sp, 0x490
    sw v0, 0x48C(sp)
    sw v1, 0x49C(sp)
    jal func_001F94C0
    sw zero, 0x480(sp)
    beql s2, zero, L0027EA84
    addiu a0, sp, 0x320
    lw t9, 0x1C(s2)
    daddu a0, s2, zero
    lw t9, 0xD0(t9)
    jalr ra, t9
    addiu a1, sp, 0x480
    addiu a0, sp, 0x320
L0027EA84:
    addiu a1, sp, 0x4B0
    jal func_000ED2F0
    addiu a2, s3, 0xE0
    lwc1 $f1, -0x6B88(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L0027EAB0
    mov.s $f0, $f1
L0027EAB0:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L0027EAC4
    mov.s $f12, $f0
L0027EAC4:
    addiu a0, sp, 0x310
    jal func_0016F6D0
    addiu a1, sp, 0x320
    addiu a0, s3, 0xE0
    jal func_001F92E0
    addiu a1, sp, 0x310
    lui v0, 0x85
    addiu a0, sp, 0x470
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xE0
    sw v0, 0x31C(sp)
    addiu a2, sp, 0x4B0
    jal func_000ED2F0
    sw v0, 0x32C(sp)
    jal func_001F93A0
    addiu a0, sp, 0x470
    lwc1 $f1, -0x6B84(gp)
    c.lt.s $f1, $f0
    bc1fl L0027EB70
    addiu a0, sp, 0x2C0
    mov.s $f12, $f0
    addiu a0, sp, 0x300
    jal func_0016F6F0
    addiu a1, sp, 0x470
    lwc1 $f12, -0x6B84(gp)
    addiu a0, sp, 0x2F0
    jal func_0016F6D0
    addiu a1, sp, 0x300
    addiu a0, sp, 0x2E0
    addiu a1, sp, 0x4B0
    jal func_000ED300
    addiu a2, sp, 0x2F0
    addiu a0, sp, 0x2D0
    addiu a1, s3, 0xE0
    jal func_000DB420
    addiu a2, sp, 0x2E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2DC(sp)
    sw v0, 0x2EC(sp)
    sw v0, 0x2FC(sp)
    sw v0, 0x30C(sp)
    addiu a0, sp, 0x2C0
L0027EB70:
    addiu a1, sp, 0x4B0
    jal func_000DB420
    addiu a2, s3, 0xE0
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x464(sp)
    sw v1, 0x2CC(sp)
    addiu a0, sp, 0x450
    sw v1, 0x47C(sp)
    addiu a1, sp, 0x4B0
    sw v1, 0x46C(sp)
    sw v1, 0x45C(sp)
    sw zero, 0x460(sp)
    jal func_001F9760
    sw zero, 0x468(sp)
    lwc1 $f1, 0x454(sp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    addiu a0, sp, 0x440
    lui v0, 0x85
    addiu a1, s3, 0x90
    add.s $f0, $f1, $f0
    addiu v0, v0, -0x5D40
    sw v0, 0x44C(sp)
    jal func_001F9760
    swc1 $f0, 0x454(sp)
    addiu a0, sp, 0x430
    addiu a1, sp, 0x450
    jal func_000ED2F0
    addiu a2, sp, 0x440
    addiu a0, sp, 0x430
    addiu a1, sp, 0x4CC
    jal func_000D7590
    addiu a2, sp, 0x4C8
    lwc1 $f1, 0x4CC(sp)
    lui v0, 0x3BB4
    lwc1 $f0, 0x4C8(sp)
    addiu a0, sp, 0x430
    mtc1 v0, $f2
    cvt.s.w $f1, $f1
    cvt.s.w $f0, $f0
    mul.s $f22, $f2, $f1
    jal func_001F93A0
    mul.s $f21, $f2, $f0
    lwc1 $f24, 0x70(s3)
    mov.s $f20, $f0
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f24
    bc1fl L0027EC9C
    lwc1 $f25, 0x64(s3)
    lwc1 $f22, 0x64(s3)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x2B0
    addiu a1, sp, 0x450
    jal func_001F9760
    sw v0, 0x2BC(sp)
    addiu a0, sp, 0x2A0
    addiu a1, sp, 0x2B0
    mov.s $f12, $f22
    mov.s $f13, $f21
    jal func_0027DD00
    mov.s $f14, $f20
    addiu a0, sp, 0x290
    addiu a1, sp, 0x440
    jal func_000DB420
    addiu a2, sp, 0x2A0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x29C(sp)
    sw v0, 0x2AC(sp)
    b L0027ED50
    sw v0, 0x2BC(sp)
L0027EC9C:
    jal func_000F28E0
    sub.s $f12, $f22, $f25
    mov.s $f23, $f0
    jal func_00688688
    mov.s $f12, $f23
    jal func_0067A730
    daddu a0, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    c.lt.s $f24, $f0
    bc1fl L0027ED54
    lwc1 $f24, 0x74(s3)
    mtc1 zero, $f0
    nop
    c.lt.s $f0, $f23
    bc1fl L0027ECF0
    sub.s $f12, $f25, $f24
    jal func_000F28E0
    add.s $f12, $f25, $f24
    b L0027ECFC
    mov.s $f22, $f0
L0027ECF0:
    jal func_000F28E0
    nop
    mov.s $f22, $f0
L0027ECFC:
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x450
    jal func_001F9760
    sw v0, 0x28C(sp)
    addiu a0, sp, 0x270
    addiu a1, sp, 0x280
    mov.s $f12, $f22
    mov.s $f13, $f21
    jal func_0027DD00
    mov.s $f14, $f20
    addiu a0, sp, 0x260
    addiu a1, sp, 0x440
    jal func_000DB420
    addiu a2, sp, 0x270
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x26C(sp)
    sw v0, 0x27C(sp)
    sw v0, 0x28C(sp)
L0027ED50:
    lwc1 $f24, 0x74(s3)
L0027ED54:
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f24
    bc1fl L0027EDC4
    lwc1 $f25, 0x68(s3)
    lwc1 $f21, 0x68(s3)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x250
    addiu a1, sp, 0x450
    jal func_001F9760
    sw v0, 0x25C(sp)
    addiu a0, sp, 0x240
    addiu a1, sp, 0x250
    mov.s $f12, $f22
    mov.s $f13, $f21
    jal func_0027DD00
    mov.s $f14, $f20
    addiu a0, sp, 0x230
    addiu a1, sp, 0x440
    jal func_000DB420
    addiu a2, sp, 0x240
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x23C(sp)
    sw v0, 0x24C(sp)
    b L0027EE78
    sw v0, 0x25C(sp)
L0027EDC4:
    jal func_000F28E0
    sub.s $f12, $f21, $f25
    mov.s $f23, $f0
    jal func_00688688
    mov.s $f12, $f23
    jal func_0067A730
    daddu a0, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    c.lt.s $f24, $f0
    bc1fl L0027EE7C
    lwc1 $f23, 0x80(s3)
    mtc1 zero, $f0
    nop
    c.lt.s $f0, $f23
    bc1fl L0027EE18
    sub.s $f12, $f25, $f24
    jal func_000F28E0
    add.s $f12, $f25, $f24
    b L0027EE24
    mov.s $f21, $f0
L0027EE18:
    jal func_000F28E0
    nop
    mov.s $f21, $f0
L0027EE24:
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x450
    jal func_001F9760
    sw v0, 0x22C(sp)
    addiu a0, sp, 0x210
    addiu a1, sp, 0x220
    mov.s $f12, $f22
    mov.s $f13, $f21
    jal func_0027DD00
    mov.s $f14, $f20
    addiu a0, sp, 0x200
    addiu a1, sp, 0x440
    jal func_000DB420
    addiu a2, sp, 0x210
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x20C(sp)
    sw v0, 0x21C(sp)
    sw v0, 0x22C(sp)
L0027EE78:
    lwc1 $f23, 0x80(s3)
L0027EE7C:
    c.lt.s $f23, $f20
    bc1fl L0027EEE0
    lwc1 $f23, 0x7C(s3)
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x450
    jal func_001F9760
    sw v0, 0x1FC(sp)
    mov.s $f12, $f22
    addiu a0, sp, 0x1E0
    mov.s $f13, $f21
    addiu a1, sp, 0x1F0
    jal func_0027DD00
    mov.s $f14, $f23
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x440
    jal func_000DB420
    addiu a2, sp, 0x1E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1DC(sp)
    sw v0, 0x1EC(sp)
    b L0027EF40
    sw v0, 0x1FC(sp)
L0027EEE0:
    c.lt.s $f20, $f23
    bc1f L0027EF40
    nop
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x450
    jal func_001F9760
    sw v0, 0x1CC(sp)
    mov.s $f12, $f22
    addiu a0, sp, 0x1B0
    mov.s $f13, $f21
    addiu a1, sp, 0x1C0
    jal func_0027DD00
    mov.s $f14, $f23
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x440
    jal func_000DB420
    addiu a2, sp, 0x1B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
    sw v0, 0x1BC(sp)
    sw v0, 0x1CC(sp)
L0027EF40:
    lui v0, 0x85
    addiu a0, sp, 0x420
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x440
    jal func_001F9760
    sw v0, 0x42C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x410
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x460
    jal func_001F9760
    sw v0, 0x41C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x400
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x450
    jal func_001F9760
    sw v0, 0x40C(sp)
    lwc1 $f0, -0x757C(gp)
    lui v1, 0x3BB4
    mtc1 v1, $f1
    lw v0, -0x5288(gp)
    cvt.s.w $f0, $f0
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x4C4(sp)
    lw a0, 0x6F8(v0)
    beql a0, zero, L0027EFDC
    addiu a0, sp, 0x190
    jal func_00299DC0
    nop
    beqz v0, L0027EFD8
    nop
    daddu a0, v0, zero
    addiu a1, sp, 0x420
    addiu a2, sp, 0x410
    addiu a3, sp, 0x400
    jal func_003BAB40
    addiu t0, sp, 0x4C4
L0027EFD8:
    addiu a0, sp, 0x190
L0027EFDC:
    addiu a1, sp, 0x440
    jal func_000DB420
    addiu a2, sp, 0x420
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x460
    sw v0, 0x19C(sp)
    jal func_000DB420
    addiu a2, sp, 0x410
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x450
    sw v0, 0x18C(sp)
    jal func_000DB420
    addiu a2, sp, 0x400
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x17C(sp)
    sw v0, 0x40C(sp)
    sw v0, 0x41C(sp)
    jal func_00164080
    sw v0, 0x42C(sp)
    mov.s $f20, $f0
    jal func_001640A0
    daddu a0, s3, zero
    c.le.s $f20, $f0
    bc1tl L0027F15C
    addiu a0, sp, 0x3E0
    lui v0, 0x85
    addiu a0, sp, 0x3F0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x14C
    jal func_00517E30
    sw v0, 0x3FC(sp)
    lui v0, 0x85
    sw zero, 0x160(sp)
    addiu v0, v0, -0x5D40
    sw zero, 0x168(sp)
    sw v0, 0x16C(sp)
    lui v0, 0x3F80
    sw v0, 0x164(sp)
    lw a0, 0x5C(s3)
    jal func_00212E30
    addiu a1, sp, 0x160
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x16C(sp)
    lw a0, 0x5C(s3)
    jal func_00212DD0
    addiu a1, sp, 0x3F0
    addiu a0, sp, 0x150
    addiu a1, sp, 0x440
    jal func_000ED2F0
    addiu a2, sp, 0x3F0
    lui v0, 0x4270
    addiu a0, sp, 0x140
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x150
    jal func_001640A0
    daddu a0, s3, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x130
    jal func_0016F6F0
    addiu a1, sp, 0x140
    lw a0, 0x5C(s3)
    jal func_002119A0
    addiu a1, sp, 0x130
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
    lw s2, 0x5C(s3)
    jal func_001640A0
    daddu a0, s3, zero
    lwc1 $f1, -0x7F04(gp)
    daddu a0, s2, zero
    jal func_0020F470
    mul.s $f12, $f1, $f0
    lw a1, 0x5C(s3)
    jal func_00212E20
    addiu a0, sp, 0x120
    addiu a0, sp, 0x110
    addiu a1, sp, 0x440
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    sw v0, 0x3FC(sp)
    addiu a0, sp, 0x3E0
L0027F15C:
    addiu a1, sp, 0x450
    jal func_000ED2F0
    addiu a2, sp, 0x440
    lwc1 $f13, 0x3E8(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x3E0(sp)
    lui a1, 0x7C
    addiu a0, sp, 0x3A0
    mov.s $f20, $f0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x3A0
    jal func_001F9F90
    mov.s $f12, $f20
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x88(s3)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x3A0
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x84(s3)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9EC0
    addiu a0, sp, 0x3A0
    neg.s $f12, $f20
    jal func_001F9F90
    addiu a0, sp, 0x3A0
    addiu a0, sp, 0x100
    addiu a1, sp, 0x3A0
    jal func_001FA590
    addiu a2, sp, 0x3E0
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x3E0
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x440
    sw v0, 0xFC(sp)
    addiu a2, sp, 0x3E0
    jal func_000ED300
    sw v0, 0x10C(sp)
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x450
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    bnez s0, L0027F2A0
    sw v0, 0x3EC(sp)
    jal func_000F6BC0
    daddu a0, s3, zero
    andi v1, v0, 0xFF
    addiu v0, zero, 0x1
    bne v1, v0, L0027F2A0
    nop
    lw v1, 0x1E4(s1)
    addiu v0, zero, 0x11
    bne v1, v0, L0027F2A0
    nop
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x440
    jal func_000DB420
    addiu a2, s3, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x460
    sw v0, 0xCC(sp)
    jal func_000DB420
    addiu a2, s3, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
L0027F2A0:
    lui v0, 0x85
    addiu a0, sp, 0x390
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x440
    jal func_001F9760
    sw v0, 0x39C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x380
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x460
    jal func_001F9760
    sw v0, 0x38C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x370
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x450
    jal func_001F9760
    sw v0, 0x37C(sp)
    lwc1 $f0, -0x757C(gp)
    lui v1, 0x3BB4
    mtc1 v1, $f1
    lw v0, -0x5288(gp)
    cvt.s.w $f0, $f0
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x4C0(sp)
    lw a0, 0x6F8(v0)
    beql a0, zero, L0027F33C
    daddu a0, s3, zero
    jal func_00299DC0
    nop
    beqz v0, L0027F338
    nop
    daddu a0, v0, zero
    addiu a1, sp, 0x390
    addiu a2, sp, 0x380
    addiu a3, sp, 0x370
    jal func_003BAB40
    addiu t0, sp, 0x4C0
L0027F338:
    daddu a0, s3, zero
L0027F33C:
    jal func_000F6AF0
    nop
    mov.s $f12, $f0
    daddu a0, s1, zero
    addiu a1, sp, 0x440
    addiu a2, sp, 0x460
    jal func_000F6370
    addiu a3, sp, 0x450
    jal func_000F6AF0
    daddu a0, s3, zero
    mov.s $f13, $f0
    daddu a0, s1, zero
    lwc1 $f1, -0x7E84(gp)
    lwc1 $f0, 0x4C0(sp)
    jal func_000F68B0
    mul.s $f12, $f1, $f0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x90
    sw v0, 0x37C(sp)
    addiu a2, sp, 0x440
    sw v0, 0x38C(sp)
    jal func_000DB420
    sw v0, 0x39C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xA0
    sw v0, 0xAC(sp)
    jal func_000DB420
    addiu a2, sp, 0x440
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0xB0
    sw v0, 0x9C(sp)
    jal func_000DB420
    addiu a2, sp, 0x460
    lui v0, 0x85
    addiu a1, s3, 0xC0
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x70
    sw v0, 0x8C(sp)
    jal func_000DB420
    addiu a2, sp, 0x450
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5D40
    addiu v1, v1, -0x59D0
    sw v1, 0x48C(sp)
    sw a0, 0x7C(sp)
    sw a0, 0x43C(sp)
    sw a0, 0x44C(sp)
    sw a0, 0x45C(sp)
    sw a0, 0x46C(sp)
    sw a0, 0x49C(sp)
    sw a0, 0x4BC(sp)
L0027F424:
    ld ra, 0x60(sp)
    lwc1 $f25, 0x14(sp)
    lq s3, 0x50(sp)
    lwc1 $f24, 0x10(sp)
    lq s2, 0x40(sp)
    lwc1 $f23, 0xC(sp)
    lq s1, 0x30(sp)
    lwc1 $f22, 0x8(sp)
    lq s0, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x4D0
}
#pragma schedule on

