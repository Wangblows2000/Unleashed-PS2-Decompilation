/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_00183F10(void);
extern "C" void func_00184270(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9760(void);
#pragma schedule off
extern "C" asm void func_001869B0(void) {
    addiu sp, sp, -0x180
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    sq s0, 0x10(sp)
    daddu s1, a3, zero
    swc1 $f21, 0x4(sp)
    daddu s0, t0, zero
    swc1 $f20, 0x0(sp)
    daddu a0, s2, zero
    jal func_001F93A0
    mov.s $f20, $f12
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    mov.s $f21, $f0
    jal func_001F94C0
    sw v0, 0x16C(sp)
    lwc1 $f0, -0x7EE4(gp)
    c.le.s $f21, $f0
    bc1tl L00186A50
    addiu a0, sp, 0x110
    mov.s $f12, $f21
    addiu a0, sp, 0x130
    jal func_0016F6F0
    daddu a1, s2, zero
    addiu a0, sp, 0x120
    addiu a1, sp, 0x160
    jal func_000DB420
    addiu a2, sp, 0x130
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x12C(sp)
    b L00186A78
    sw v0, 0x13C(sp)
L00186A50:
    jal func_00184270
    daddu a1, s3, zero
    addiu a0, sp, 0x100
    addiu a1, sp, 0x160
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
L00186A78:
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x15C(sp)
    lbu v0, 0x464(s3)
    beql v0, zero, L00186AA4
    addiu a0, s3, 0x190
    jal func_00183F10
    daddu a0, s3, zero
    addiu a0, s3, 0x190
L00186AA4:
    jal func_001F93A0
    nop
    lui v1, 0x4120
    lui v0, 0x3F80
    mtc1 v1, $f1
    nop
    sub.s $f0, $f0, $f1
    div.s $f1, $f0, $f1
    nop
    mtc1 v0, $f0
    nop
    c.lt.s $f0, $f1
    bc1fl L00186ADC
    mov.s $f0, $f1
L00186ADC:
    mtc1 zero, $f21
    nop
    c.le.s $f21, $f0
    bc1tl L00186AF0
    mov.s $f21, $f0
L00186AF0:
    addiu a0, sp, 0xF0
    jal func_00184270
    daddu a1, s3, zero
    addiu a0, sp, 0xE0
    addiu a1, sp, 0xF0
    jal func_0016F6D0
    mov.s $f12, $f21
    lui v0, 0x3F80
    addiu a0, sp, 0xD0
    mtc1 v0, $f0
    addiu a1, sp, 0x160
    jal func_0016F6D0
    sub.s $f12, $f0, $f21
    addiu a0, sp, 0xC0
    addiu a1, sp, 0xE0
    jal func_000ED300
    addiu a2, sp, 0xD0
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x150
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    jal Vec3_Normalize
    sw v0, 0xFC(sp)
    beql s1, zero, L00186BE8
    daddu a0, s2, zero
    jal func_001F93A0
    daddu a0, s2, zero
    mov.s $f21, $f0
    addiu a0, sp, 0x160
    jal func_001F9300
    addiu a1, sp, 0x150
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1t L00186BA0
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00186BA0:
    bltzl v0, L00186BB4
    srl v1, v0, 1
    mtc1 v0, $f0
    b L00186BCC
    cvt.s.w $f1, $f0
L00186BB4:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L00186BCC:
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1tl L00186C08
    lbu v0, 0x464(s3)
    b L00186C04
    mul.s $f21, $f21, $f1
L00186BE8:
    jal func_001F93A0
    nop
    mov.s $f21, $f0
    addiu a0, sp, 0x160
    jal func_001F9300
    addiu a1, sp, 0x150
    mul.s $f21, $f21, $f0
L00186C04:
    lbu v0, 0x464(s3)
L00186C08:
    beql v0, zero, L00186C1C
    addiu a0, s3, 0x190
    jal func_00183F10
    daddu a0, s3, zero
    addiu a0, s3, 0x190
L00186C1C:
    jal func_001F93A0
    nop
    sub.s $f21, $f21, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lui a1, 0x7C
    sw v0, 0x14C(sp)
    addiu a0, sp, 0x140
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    mtc1 zero, $f0
    nop
    c.lt.s $f21, $f0
    bc1f L00186CE0
    nop
    beqz s0, L00186D54
    nop
    lw a0, 0x114(s3)
    addiu a1, sp, 0x17C
    addiu a2, sp, 0x178
    jal func_00167510
    addiu a3, zero, 0x5
    beql v0, zero, L00186C8C
    lwc1 $f1, -0x5124(gp)
    jal func_00167660
    lw a0, 0x17C(sp)
    lwc1 $f1, 0x178(sp)
    mul.s $f1, $f1, $f0
L00186C8C:
    neg.s $f0, $f21
    nop
    div.s $f0, $f0, $f20
    nop
    nop
    c.lt.s $f0, $f1
    bc1fl L00186CAC
    mov.s $f0, $f1
L00186CAC:
    neg.s $f12, $f0
    addiu a0, sp, 0xA0
    jal func_0016F6E0
    addiu a1, sp, 0x150
    addiu a0, sp, 0x90
    addiu a1, sp, 0x140
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    b L00186D54
    sw v0, 0xAC(sp)
L00186CE0:
    nop
    nop
    div.s $f12, $f21, $f20
    nop
    lwc1 $f0, 0x388(s3)
    c.lt.s $f12, $f0
    bc1fl L00186D00
    mov.s $f12, $f0
L00186D00:
    addiu a0, sp, 0x80
    jal func_0016F6E0
    addiu a1, sp, 0x150
    addiu a0, sp, 0x70
    addiu a1, sp, 0x140
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    lwc1 $f20, 0x384(s3)
    jal func_001F93A0
    daddu a0, s2, zero
    nop
    nop
    div.s $f12, $f0, $f20
    nop
    nop
    jal func_001F94D0
    addiu a0, sp, 0x140
L00186D54:
    lui v0, 0x85
    daddu a0, s4, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x140
    jal func_001F9760
    sw v0, 0xC(s4)
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x14C(sp)
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    ld ra, 0x60(sp)
    lwc1 $f21, 0x4(sp)
    lq s4, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x180
}
#pragma schedule on

