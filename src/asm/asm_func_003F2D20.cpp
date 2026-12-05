/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F28E0(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_00164070(void);
extern "C" void func_001640A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_00238420(void);
extern "C" void func_002384D0(void);
extern "C" void func_00238560(void);
extern "C" void func_002385B0(void);
extern "C" void func_0027F460(void);
extern "C" void func_00303660(void);
extern "C" void func_003F2720(void);
extern "C" void func_003F27B0(void);
extern "C" void func_0067AFC8(void);
extern "C" void func_0067B2A0(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_003F2D20(void) {
    addiu sp, sp, -0x330
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    jal func_001640A0
    daddu a0, s2, zero
    lw a0, -0x5028(gp)
    mov.s $f20, $f0
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    daddu s1, v0, zero
    addiu a0, sp, 0x320
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x32C(sp)
    lui v0, 0x85
    sw zero, 0x300(sp)
    addiu v0, v0, 0x2918
    sw v0, 0x30C(sp)
    addiu v0, sp, 0x320
    beqz s1, L003F2DAC
    sw v0, 0x310(sp)
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    lw t9, 0xB4(t9)
    jalr ra, t9
    addiu a1, sp, 0x300
L003F2DAC:
    lw a2, 0x310(sp)
    addiu a0, sp, 0x240
    jal func_000DB420
    addiu a1, sp, 0x320
    lui v0, 0x85
    addiu a0, sp, 0x2F0
    addiu v0, v0, -0x5D40
    sw v0, 0x24C(sp)
    jal func_001F94C0
    sw v0, 0x2FC(sp)
    lui v0, 0x85
    sw zero, 0x2D0(sp)
    addiu v0, v0, 0x998
    sw v0, 0x2DC(sp)
    addiu v0, sp, 0x2F0
    beqz s1, L003F2E04
    sw v0, 0x2E0(sp)
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    lw t9, 0xB8(t9)
    jalr ra, t9
    addiu a1, sp, 0x2D0
L003F2E04:
    lw a2, 0x2E0(sp)
    addiu a0, sp, 0x230
    jal func_000DB420
    addiu a1, sp, 0x2F0
    lui a0, 0x85
    addiu v0, zero, 0x1
    addiu a0, a0, -0x5D40
    sw a0, 0x23C(sp)
    lbu v1, 0x70(s2)
    bne v1, v0, L003F3258
    nop
    sw a0, 0x2CC(sp)
    jal func_001F94C0
    addiu a0, sp, 0x2C0
    lw a1, 0x68(s2)
    lwc1 $f12, 0x74(s2)
    jal func_003F2720
    addiu a0, sp, 0x2B0
    lw s1, 0x68(s2)
    lwc1 $f21, 0x74(s2)
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xAC(sp)
    daddu a0, s1, zero
    addiu a1, sp, 0xA0
    jal func_00238560
    mov.s $f12, $f21
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x9C(sp)
    lui v0, 0x4120
    daddu a0, s1, zero
    mtc1 v0, $f0
    addiu a1, sp, 0x90
    jal func_00238560
    add.s $f12, $f0, $f21
    addiu a0, sp, 0x80
    addiu a1, sp, 0x90
    jal func_000ED2F0
    addiu a2, sp, 0xA0
    lwc1 $f13, 0x88(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x80(sp)
    lwc1 $f2, -0x7ED0(gp)
    lui v0, 0x3BB4
    mtc1 v0, $f1
    addiu a0, sp, 0x2A0
    lui v0, 0x85
    mul.s $f0, $f2, $f0
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    cvt.w.s $f0, $f0
    cvt.s.w $f0, $f0
    jal func_003F27B0
    mul.s $f12, $f1, $f0
    addiu a0, sp, 0x290
    addiu a1, sp, 0x320
    jal func_000ED2F0
    addiu a2, sp, 0x2B0
    sw zero, 0x294(sp)
    lwc1 $f1, -0x7E84(gp)
    lwc1 $f0, 0x60(s2)
    jal func_0067AFC8
    mul.s $f12, $f1, $f0
    lwc1 $f1, 0x64(s2)
    addiu a0, sp, 0x290
    addiu a1, sp, 0x2A0
    jal func_001F9300
    mul.s $f21, $f1, $f0
    sub.s $f12, $f0, $f21
    addiu a0, sp, 0x220
    jal func_0016F6D0
    addiu a1, sp, 0x2A0
    addiu a0, sp, 0x210
    addiu a1, sp, 0x2B0
    jal func_000ED300
    addiu a2, sp, 0x220
    addiu a0, sp, 0x200
    addiu a1, sp, 0x2C0
    jal func_000DB420
    addiu a2, sp, 0x210
    lui v0, 0x85
    addiu a0, sp, 0x2F0
    addiu v0, v0, -0x5D40
    sw v0, 0x20C(sp)
    sw v0, 0x21C(sp)
    sw v0, 0x22C(sp)
    sw v0, 0x29C(sp)
    sw v0, 0x2AC(sp)
    jal func_001F93A0
    sw v0, 0x2BC(sp)
    lwc1 $f2, -0x5FF4(gp)
    lwc1 $f1, -0x5FF0(gp)
    mul.s $f21, $f2, $f0
    c.lt.s $f21, $f1
    bc1fl L003F2FA8
    lwc1 $f0, -0x5FEC(gp)
    mov.s $f21, $f1
    lwc1 $f0, -0x5FEC(gp)
L003F2FA8:
    c.lt.s $f0, $f21
    bc1fl L003F2FBC
    lw a0, 0x68(s2)
    mov.s $f21, $f0
    lw a0, 0x68(s2)
L003F2FBC:
    jal func_002384D0
    lwc1 $f12, 0x74(s2)
    mul.s $f12, $f21, $f20
    lw a0, 0x68(s2)
    addiu a1, sp, 0x2C0
    jal func_002385B0
    daddu a2, zero, zero
    jal func_00238420
    lw a0, 0x68(s2)
    swc1 $f0, 0x74(s2)
    lw a1, 0x68(s2)
    lwc1 $f12, 0x74(s2)
    jal func_003F2720
    addiu a0, sp, 0x280
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x280
    jal func_000ED2F0
    addiu a2, s2, 0x80
    lwc1 $f1, -0x5FE8(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L003F3024
    mov.s $f0, $f1
L003F3024:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L003F3038
    mov.s $f12, $f0
L003F3038:
    addiu a0, sp, 0x1E0
    jal func_0016F6D0
    addiu a1, sp, 0x1F0
    addiu a0, s2, 0x80
    jal func_001F92E0
    addiu a1, sp, 0x1E0
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x80
    sw v0, 0x1EC(sp)
    addiu a2, sp, 0x280
    jal func_000ED2F0
    sw v0, 0x1FC(sp)
    jal func_001F93A0
    addiu a0, sp, 0x1D0
    lwc1 $f1, -0x49D4(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    c.lt.s $f1, $f0
    bc1f L003F30F8
    sw v0, 0x1DC(sp)
    addiu a0, sp, 0x1C0
    addiu a1, s2, 0x80
    jal func_000ED2F0
    addiu a2, sp, 0x280
    addiu a0, sp, 0x1B0
    jal func_001F93C0
    addiu a1, sp, 0x1C0
    lwc1 $f12, -0x49D4(gp)
    addiu a0, sp, 0x1A0
    jal func_0016F6D0
    addiu a1, sp, 0x1B0
    addiu a0, sp, 0x190
    addiu a1, sp, 0x280
    jal func_000ED300
    addiu a2, sp, 0x1A0
    addiu a0, sp, 0x180
    addiu a1, s2, 0x80
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x18C(sp)
    sw v0, 0x19C(sp)
    sw v0, 0x1AC(sp)
    sw v0, 0x1BC(sp)
    sw v0, 0x1CC(sp)
L003F30F8:
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    sw v0, 0x28C(sp)
    lw s1, 0x68(s2)
    lwc1 $f21, 0x74(s2)
    jal func_001F94C0
    sw v0, 0x7C(sp)
    daddu a0, s1, zero
    addiu a1, sp, 0x70
    jal func_00238560
    mov.s $f12, $f21
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x6C(sp)
    lui v0, 0x4120
    daddu a0, s1, zero
    mtc1 v0, $f0
    addiu a1, sp, 0x60
    jal func_00238560
    add.s $f12, $f0, $f21
    addiu a0, sp, 0x50
    addiu a1, sp, 0x60
    jal func_000ED2F0
    addiu a2, sp, 0x70
    lwc1 $f13, 0x58(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x50(sp)
    lwc1 $f3, -0x7ED0(gp)
    lui v0, 0x3BB4
    lwc1 $f1, -0x5FE4(gp)
    mtc1 v0, $f2
    nop
    mul.s $f0, $f3, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    cvt.w.s $f0, $f0
    lui v0, 0x3F80
    cvt.s.w $f0, $f0
    mul.s $f21, $f2, $f0
    mul.s $f1, $f1, $f20
    mtc1 v0, $f0
    nop
    c.lt.s $f0, $f1
    bc1fl L003F31C4
    mov.s $f0, $f1
L003F31C4:
    mtc1 zero, $f20
    nop
    c.le.s $f20, $f0
    bc1tl L003F31D8
    mov.s $f20, $f0
L003F31D8:
    lwc1 $f0, 0x90(s2)
    jal func_000F28E0
    sub.s $f12, $f21, $f0
    lwc1 $f2, 0x90(s2)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    jal func_000F28E0
    madd.s $f12, $f0, $f20
    sub.s $f12, $f0, $f21
    jal func_000F28E0
    swc1 $f0, 0x90(s2)
    lwc1 $f2, -0x5FE0(gp)
    abs.s $f1, $f0
    c.lt.s $f2, $f1
    bc1f L003F324C
    nop
    mtc1 zero, $f1
    nop
    c.lt.s $f1, $f0
    bc1fl L003F3240
    sub.s $f12, $f21, $f2
    jal func_000F28E0
    add.s $f12, $f21, $f2
    b L003F324C
    swc1 $f0, 0x90(s2)
L003F3240:
    jal func_000F28E0
    nop
    swc1 $f0, 0x90(s2)
L003F324C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2CC(sp)
L003F3258:
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x27C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x26C(sp)
    addiu a0, sp, 0x250
    addiu a1, sp, 0x320
    jal func_000ED2F0
    addiu a2, s2, 0x80
    addiu a0, sp, 0x250
    jal func_001F93A0
    sw zero, 0x254(sp)
    lwc1 $f12, 0x90(s2)
    addiu a0, sp, 0x170
    jal func_003F27B0
    mov.s $f20, $f0
    addiu a0, sp, 0x160
    addiu a1, sp, 0x170
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x150
    addiu a1, s2, 0x80
    jal func_000ED300
    addiu a2, sp, 0x160
    addiu a0, sp, 0x140
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0x150
    lwc1 $f0, 0x324(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x130
    sw v0, 0x14C(sp)
    addiu a1, sp, 0x270
    sw v0, 0x15C(sp)
    swc1 $f0, 0x264(sp)
    addiu a2, s2, 0x80
    sw v0, 0x16C(sp)
    jal func_000DB420
    sw v0, 0x17C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    lwc1 $f1, -0x7E84(gp)
    lwc1 $f0, 0x60(s2)
    jal func_0067B2A0
    mul.s $f12, $f1, $f0
    lwc1 $f2, 0x264(sp)
    addiu a0, sp, 0x120
    mtc1 zero, $f1
    addiu a1, s2, 0xA0
    addiu a2, sp, 0x270
    adda.s $f1, $f2
    madd.s $f0, $f20, $f0
    jal func_000DB420
    swc1 $f0, 0x274(sp)
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xB0
    sw v0, 0x12C(sp)
    jal func_000DB420
    addiu a2, sp, 0x260
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xA0
    sw v0, 0x11C(sp)
    jal func_001F9760
    sw v0, 0x10C(sp)
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0xF4(sp)
    sw v1, 0xFC(sp)
    addiu a0, sp, 0xE0
    sw v1, 0xEC(sp)
    addiu a1, s2, 0xB0
    sw zero, 0xF0(sp)
    jal func_001F9760
    sw zero, 0xF8(sp)
    jal func_000F6AF0
    daddu a0, s2, zero
    mov.s $f12, $f0
    daddu a0, s0, zero
    addiu a1, sp, 0x100
    addiu a2, sp, 0xF0
    jal func_0027F460
    addiu a3, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xA0
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    jal func_001F9760
    sw v0, 0xDC(sp)
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0xC4(sp)
    sw v1, 0xCC(sp)
    addiu a0, sp, 0xB0
    sw v1, 0xBC(sp)
    addiu a1, s2, 0xB0
    sw zero, 0xC0(sp)
    jal func_001F9760
    sw zero, 0xC8(sp)
    jal func_000F6AF0
    daddu a0, s2, zero
    daddu a0, s0, zero
    addiu a1, sp, 0xD0
    mov.s $f12, $f0
    addiu a2, sp, 0xC0
    jal func_00303660
    addiu a3, sp, 0xB0
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5D40
    addiu v1, v1, -0x59D0
    sw a0, 0xBC(sp)
    sw a0, 0xCC(sp)
    sw a0, 0xDC(sp)
    sw a0, 0x25C(sp)
    sw a0, 0x26C(sp)
    sw a0, 0x27C(sp)
    sw v1, 0x2DC(sp)
    sw v1, 0x30C(sp)
    sw a0, 0x2FC(sp)
    sw a0, 0x32C(sp)
    ld ra, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x330
}
#pragma schedule on

