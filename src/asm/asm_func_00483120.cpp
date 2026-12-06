/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_00168CE0(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_001835B0(void);
extern "C" void func_001835D0(void);
extern "C" void func_00183720(void);
extern "C" void func_00184230(void);
extern "C" void func_00188FA0(void);
extern "C" void func_00190210(void);
extern "C" void func_001D8920(void);
extern "C" void func_001DC7F0(void);
extern "C" void func_001E6A50(void);
extern "C" void func_001F8BE0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA620(void);
extern "C" void func_00482E80(void);
extern "C" void func_00483BA0(void);
extern "C" void func_0067AFC8(void);
#pragma schedule off
extern "C" asm void func_00483120(void) {
    addiu sp, sp, -0x5F0
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f20, 0x0(sp)
    sb zero, 0x14(a0)
    swc1 $f12, 0x30(a0)
    jal func_00168CE0
    sw zero, 0x34(a0)
    daddu s0, v0, zero
    addiu a0, sp, 0x5C0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x5B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x5A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5AC(sp)
    daddu a0, s2, zero
    addiu a1, sp, 0x5C0
    addiu a2, sp, 0x5B0
    jal func_00482E80
    addiu a3, sp, 0x5A0
    jal func_001E6A50
    daddu a0, s0, zero
    beqz v0, L004832EC
    nop
    addiu a0, sp, 0x440
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x590
    jal func_001F93C0
    addiu a1, sp, 0x440
    lui v0, 0x85
    addiu a0, sp, 0x5A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x590
    jal func_001F9300
    sw v0, 0x44C(sp)
    abs.s $f1, $f0
    lwc1 $f0, -0x7D00(gp)
    c.le.s $f1, $f0
    bc1tl L00483228
    addiu a0, sp, 0x5A0
    addiu a0, sp, 0x430
    jal func_00190210
    daddu a1, s0, zero
    addiu a0, sp, 0x420
    addiu a1, sp, 0x590
    jal func_000DB420
    addiu a2, sp, 0x430
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x42C(sp)
    sw v0, 0x43C(sp)
    addiu a0, sp, 0x5A0
L00483228:
    jal func_001F9300
    addiu a1, sp, 0x5C0
    mov.s $f12, $f0
    addiu a0, sp, 0x410
    jal func_0016F6D0
    addiu a1, sp, 0x5A0
    addiu a0, sp, 0x580
    addiu a1, sp, 0x5C0
    jal func_000ED2F0
    addiu a2, sp, 0x410
    lui v0, 0x85
    addiu a0, sp, 0x5A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x590
    jal func_001F9300
    sw v0, 0x41C(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x400
    jal func_0016F6D0
    addiu a1, sp, 0x5A0
    addiu a0, sp, 0x570
    addiu a1, sp, 0x590
    jal func_000ED2F0
    addiu a2, sp, 0x400
    lui v0, 0x85
    addiu a0, sp, 0x560
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x580
    sw v0, 0x40C(sp)
    jal func_001F8BE0
    addiu a2, sp, 0x570
    addiu a0, sp, 0x3C0
    jal func_001FA1B0
    addiu a1, sp, 0x560
    addiu a0, sp, 0x3B0
    addiu a1, sp, 0x3C0
    jal func_001FA620
    addiu a2, sp, 0x5B0
    addiu a0, sp, 0x3A0
    addiu a1, sp, 0x5B0
    jal func_000DB420
    addiu a2, sp, 0x3B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x3AC(sp)
    sw v0, 0x3BC(sp)
    sw v0, 0x57C(sp)
    sw v0, 0x58C(sp)
    sw v0, 0x59C(sp)
L004832EC:
    lui v0, 0x85
    addiu a0, sp, 0x550
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x55C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x540
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x54C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x530
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x53C(sp)
    jal func_001D8920
    daddu a0, s0, zero
    lw t9, 0x0(v0)
    daddu a0, v0, zero
    daddu a1, zero, zero
    addiu a2, sp, 0x550
    addiu a3, sp, 0x540
    lw t9, 0x38(t9)
    jalr ra, t9
    addiu t0, sp, 0x530
    addiu a0, sp, 0x520
    addiu a1, sp, 0x530
    jal func_001F9310
    addiu a2, sp, 0x540
    addiu a0, sp, 0x390
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x380
    addiu a1, sp, 0x540
    jal func_000DB420
    addiu a2, sp, 0x390
    lui v0, 0x85
    addiu a0, sp, 0x370
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x540
    sw v0, 0x38C(sp)
    addiu a2, sp, 0x520
    jal func_001F9310
    sw v0, 0x39C(sp)
    addiu a0, sp, 0x360
    addiu a1, sp, 0x530
    jal func_000DB420
    addiu a2, sp, 0x370
    lui v0, 0x85
    addiu a0, sp, 0x350
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x530
    sw v0, 0x36C(sp)
    jal func_001F93C0
    sw v0, 0x37C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x340
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0x35C(sp)
    jal func_00183250
    sw v0, 0x52C(sp)
    addiu a0, sp, 0x510
    jal func_001F93C0
    addiu a1, sp, 0x340
    lui v0, 0x85
    addiu a0, sp, 0x530
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x510
    jal func_001F9300
    sw v0, 0x34C(sp)
    lwc1 $f12, -0x7D8C(gp)
    jal func_0067AFC8
    mov.s $f20, $f0
    abs.s $f1, $f20
    c.lt.s $f1, $f0
    bc1fl L00483454
    daddu a0, s0, zero
    addiu a0, sp, 0x330
    jal func_00183720
    daddu a1, s0, zero
    addiu a0, sp, 0x320
    addiu a1, s2, 0x20
    jal func_000DB420
    addiu a2, sp, 0x330
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x32C(sp)
    b L004834A8
    sw v0, 0x33C(sp)
L00483454:
    jal func_00184230
    nop
    mov.s $f12, $f0
    addiu a0, sp, 0x310
    jal func_0016F6D0
    addiu a1, sp, 0x530
    addiu a0, sp, 0x300
    addiu a1, s2, 0x20
    jal func_000DB420
    addiu a2, sp, 0x310
    mtc1 zero, $f0
    lui v0, 0x85
    c.lt.s $f20, $f0
    addiu v0, v0, -0x5D40
    sw v0, 0x30C(sp)
    bc1f L004834A8
    sw v0, 0x31C(sp)
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, s2, 0x20
L004834A8:
    lui v0, 0x85
    addiu a0, sp, 0x500
    addiu v0, v0, -0x5D40
    sw v0, 0x51C(sp)
    sw v0, 0x53C(sp)
    sw v0, 0x54C(sp)
    sw v0, 0x55C(sp)
    jal func_001F94C0
    sw v0, 0x50C(sp)
    beql s1, zero, L004834F4
    addiu a0, sp, 0x2E0
    addiu a0, sp, 0x2F0
    addiu a1, sp, 0x500
    jal func_000DB420
    addiu a2, sp, 0x5B0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0048351C
    sw v0, 0x2FC(sp)
L004834F4:
    jal func_0016FF70
    addiu a1, sp, 0x5B0
    addiu a0, sp, 0x2D0
    addiu a1, sp, 0x500
    jal func_000DB420
    addiu a2, sp, 0x2E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2DC(sp)
    sw v0, 0x2EC(sp)
L0048351C:
    addiu a0, sp, 0x2C0
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x4F0
    addiu a1, sp, 0x2C0
    jal func_001F9310
    addiu a2, sp, 0x500
    lui v0, 0x85
    addiu a0, sp, 0x4F0
    addiu v0, v0, -0x5D40
    jal Vec3_Normalize
    sw v0, 0x2CC(sp)
    addiu a0, sp, 0x2B0
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x2A0
    addiu a1, sp, 0x4F0
    jal func_001F9310
    addiu a2, sp, 0x2B0
    addiu a0, sp, 0x290
    addiu a1, sp, 0x500
    jal func_000DB420
    addiu a2, sp, 0x2A0
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x4E0
    sw v1, 0x29C(sp)
    sw v1, 0x2AC(sp)
    sw v1, 0x2BC(sp)
    sw v1, 0x4FC(sp)
    sb v0, 0x38(s2)
    jal func_001F94C0
    sw v1, 0x4EC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x4D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x4DC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x4C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x4CC(sp)
    jal func_001D8920
    daddu a0, s0, zero
    lw t9, 0x0(v0)
    daddu a0, v0, zero
    daddu a1, zero, zero
    addiu a2, sp, 0x4E0
    addiu a3, sp, 0x4D0
    lw t9, 0x38(t9)
    jalr ra, t9
    addiu t0, sp, 0x4C0
    addiu a0, sp, 0x4B0
    addiu a1, sp, 0x4D0
    jal func_001F9310
    addiu a2, sp, 0x4C0
    addiu a0, sp, 0x280
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x270
    addiu a1, sp, 0x4D0
    jal func_000DB420
    addiu a2, sp, 0x280
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x4D0
    sw v0, 0x27C(sp)
    addiu a2, sp, 0x4B0
    jal func_001F9310
    sw v0, 0x28C(sp)
    addiu a0, sp, 0x250
    addiu a1, sp, 0x4C0
    jal func_000DB420
    addiu a2, sp, 0x260
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x4C0
    sw v0, 0x25C(sp)
    jal func_001F93C0
    sw v0, 0x26C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x4C0
    sw v0, 0x24C(sp)
    jal func_001F9310
    addiu a2, sp, 0x4D0
    addiu a0, sp, 0x220
    addiu a1, sp, 0x4B0
    jal func_000DB420
    addiu a2, sp, 0x230
    lui v0, 0x85
    addiu a0, sp, 0x4A0
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0x22C(sp)
    jal func_0016DE60
    sw v0, 0x23C(sp)
    addiu a0, sp, 0x490
    daddu a1, s0, zero
    addiu a2, sp, 0x4A0
    addiu a3, sp, 0x500
    jal func_001DC7F0
    addiu t0, zero, 0x1
    addiu a0, sp, 0x210
    addiu a1, sp, 0x490
    jal func_000ED2F0
    addiu a2, sp, 0x4A0
    addiu a0, sp, 0x210
    jal func_001F9300
    addiu a1, sp, 0x4B0
    mov.s $f12, $f0
    addiu a0, sp, 0x200
    jal func_0016F6E0
    addiu a1, sp, 0x4B0
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x4A0
    jal func_000ED300
    addiu a2, sp, 0x200
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x490
    jal func_000DB420
    addiu a2, sp, 0x1F0
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x490
    sw v0, 0x1EC(sp)
    addiu a2, sp, 0x4A0
    sw v0, 0x1FC(sp)
    sw v0, 0x20C(sp)
    jal func_000ED2F0
    sw v0, 0x21C(sp)
    jal func_001F93A0
    addiu a0, sp, 0x1D0
    lui v0, 0x85
    addiu a1, sp, 0x5EC
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x5E8
    sw v0, 0x1DC(sp)
    mov.s $f20, $f0
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0xA7
    beql v0, zero, L00483784
    lwc1 $f0, -0x474C(gp)
    jal func_00167660
    lw a0, 0x5EC(sp)
    lwc1 $f1, 0x5E8(sp)
    mul.s $f0, $f1, $f0
L00483784:
    c.lt.s $f20, $f0
    bc1fl L00483830
    addiu a0, sp, 0x160
    addiu a0, sp, 0x1C0
    daddu a1, s0, zero
    addiu a2, sp, 0x4A0
    addiu a3, sp, 0x500
    jal func_001DC7F0
    addiu t0, zero, 0x2
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x490
    jal func_000DB420
    addiu a2, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x490
    sw v0, 0x1BC(sp)
    addiu a2, sp, 0x4A0
    jal func_000ED2F0
    sw v0, 0x1CC(sp)
    addiu a0, sp, 0x1A0
    jal func_001F9300
    addiu a1, sp, 0x4B0
    mov.s $f12, $f0
    addiu a0, sp, 0x190
    jal func_0016F6E0
    addiu a1, sp, 0x4B0
    addiu a0, sp, 0x180
    addiu a1, sp, 0x4A0
    jal func_000ED300
    addiu a2, sp, 0x190
    addiu a0, sp, 0x170
    addiu a1, sp, 0x490
    jal func_000DB420
    addiu a2, sp, 0x180
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x17C(sp)
    sw v0, 0x18C(sp)
    sw v0, 0x19C(sp)
    sw v0, 0x1AC(sp)
    addiu a0, sp, 0x160
L00483830:
    addiu a1, sp, 0x490
    jal func_000ED2F0
    addiu a2, sp, 0x4A0
    jal func_001F93A0
    addiu a0, sp, 0x160
    lui v0, 0x85
    addiu a1, sp, 0x5E4
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x5E0
    sw v0, 0x16C(sp)
    mov.s $f20, $f0
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0xA8
    beql v0, zero, L00483880
    lwc1 $f0, -0x474C(gp)
    jal func_00167660
    lw a0, 0x5E4(sp)
    lwc1 $f1, 0x5E0(sp)
    mul.s $f0, $f1, $f0
L00483880:
    c.le.s $f20, $f0
    bc1tl L00483920
    addiu a0, sp, 0x480
    addiu a0, sp, 0x150
    addiu a1, sp, 0x490
    jal func_000ED2F0
    addiu a2, sp, 0x4A0
    addiu a0, sp, 0x140
    jal func_001F93C0
    addiu a1, sp, 0x150
    lw a0, 0x114(s0)
    addiu a1, sp, 0x5DC
    addiu a2, sp, 0x5D8
    jal func_00167510
    addiu a3, zero, 0xA8
    beql v0, zero, L004838D4
    lwc1 $f12, -0x474C(gp)
    jal func_00167660
    lw a0, 0x5DC(sp)
    lwc1 $f1, 0x5D8(sp)
    mul.s $f12, $f1, $f0
L004838D4:
    addiu a0, sp, 0x130
    jal func_0016F6D0
    addiu a1, sp, 0x140
    addiu a0, sp, 0x120
    addiu a1, sp, 0x130
    jal func_000ED300
    addiu a2, sp, 0x4A0
    addiu a0, sp, 0x110
    addiu a1, sp, 0x490
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
    addiu a0, sp, 0x480
L00483920:
    jal func_00188FA0
    daddu a1, s0, zero
    addiu a0, sp, 0x100
    daddu a1, s2, zero
    jal func_00483BA0
    addiu a2, sp, 0x480
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x480
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0xFC(sp)
    jal func_001835B0
    sw v0, 0x10C(sp)
    addiu a0, sp, 0xD0
    jal func_001835B0
    daddu a1, s0, zero
    addiu a0, sp, 0xE0
    jal func_001F9300
    addiu a1, sp, 0x480
    mov.s $f12, $f0
    addiu a0, sp, 0xC0
    jal func_0016F6E0
    addiu a1, sp, 0xD0
    addiu a0, sp, 0x480
    jal func_001F92F0
    addiu a1, sp, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0x470
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x490
    sw v0, 0xCC(sp)
    addiu a2, sp, 0x4A0
    sw v0, 0xDC(sp)
    jal func_000ED2F0
    sw v0, 0xEC(sp)
    lui v0, 0x4000
    addiu a0, sp, 0xB0
    lwc1 $f20, 0x30(s2)
    mtc1 v0, $f12
    jal func_0016F6E0
    addiu a1, sp, 0x470
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x480
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x90
    addiu a1, sp, 0xA0
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x80
    addiu a1, sp, 0xB0
    jal func_000ED2F0
    addiu a2, sp, 0x90
    lui v0, 0x4000
    addiu a0, sp, 0x460
    mtc1 v0, $f0
    addiu a1, sp, 0x80
    jal func_0016F6F0
    mul.s $f12, $f0, $f20
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x20
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    jal func_001F93C0
    sw v0, 0xBC(sp)
    jal func_001F93B0
    addiu a0, s2, 0x20
    mov.s $f20, $f0
    jal func_001F93B0
    addiu a0, sp, 0x460
    sub.s $f1, $f20, $f0
    mtc1 zero, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L00483A6C
    mov.s $f0, $f1
L00483A6C:
    nop
    nop
    sqrt.s $f12, $f0
    nop
    addiu a0, sp, 0x60
    jal func_0016F6E0
    addiu a1, sp, 0x70
    addiu a0, sp, 0x50
    addiu a1, s2, 0x40
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu a2, s2, 0x40
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x450
    sw v0, 0x5C(sp)
    addiu a1, sp, 0x460
    sw v0, 0x6C(sp)
    jal func_000ED300
    sw v0, 0x7C(sp)
    daddu a0, s0, zero
    jal func_001832D0
    addiu a1, sp, 0x450
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x45C(sp)
    sw v1, 0x46C(sp)
    sw v1, 0x47C(sp)
    sw v1, 0x48C(sp)
    sw v1, 0x49C(sp)
    sw v1, 0x4AC(sp)
    sw v1, 0x4BC(sp)
    sw v1, 0x4CC(sp)
    sw v1, 0x4DC(sp)
    sw v1, 0x4EC(sp)
    sw v1, 0x50C(sp)
    sw v1, 0x5AC(sp)
    sw v1, 0x5BC(sp)
    sw v1, 0x5CC(sp)
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x5F0
}
#pragma schedule on

