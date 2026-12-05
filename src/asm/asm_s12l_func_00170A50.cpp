/* ASM FALLBACK: 4 C attempts did not reproduce the original (float clamp branch and argument evaluation order differ) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED300(void);
extern "C" void func_00164070(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00183320(void);
extern "C" void func_001835B0(void);
extern "C" void func_00183720(void);
extern "C" void func_00184120(void);
extern "C" void func_001841B0(void);
extern "C" void func_00184230(void);
extern "C" void func_001856C0(void);
extern "C" void func_00189010(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F9A20(void);
extern "C" void func_001FA0E0(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA620(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_00170A50(void) {
    addiu sp, sp, -0x280
    sd ra, 0x50(sp)
    sq s2, 0x40(sp)
    sq s1, 0x30(sp)
    daddu s2, a1, zero
    sq s0, 0x20(sp)
    daddu s1, a2, zero
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    mov.s $f23, $f12
    mov.s $f24, $f13
    mov.s $f21, $f14
    jal func_00164070
    mov.s $f20, $f15
    daddu s0, v0, zero
    jal func_001F93B0
    daddu a0, s2, zero
    lwc1 $f1, -0x7EC8(gp)
    c.lt.s $f0, $f1
    bc1tl L00170E8C
    ld ra, 0x50(sp)
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x7
    bnez v0, L00170E88
    nop
    jal func_00184120
    daddu a0, s0, zero
    daddu a1, v0, zero
    jal func_001FA1B0
    addiu a0, sp, 0x230
    jal func_001FA0E0
    addiu a0, sp, 0x230
    addiu a0, sp, 0x140
    jal func_00189010
    daddu a1, s0, zero
    addiu a0, sp, 0x220
    jal func_0016FF70
    addiu a1, sp, 0x140
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    daddu a0, s0, zero
    sw v1, 0x14C(sp)
    sw v1, 0x21C(sp)
    sw v0, 0x214(sp)
    sw zero, 0x210(sp)
    jal func_00184230
    sw zero, 0x218(sp)
    mov.s $f22, $f0
    addiu a0, sp, 0x130
    jal func_001F93C0
    daddu a1, s2, zero
    mov.s $f12, $f23
    addiu a0, sp, 0x200
    jal func_0016F6D0
    addiu a1, sp, 0x130
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    jal func_0016E680
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x230
    jal func_001FA620
    addiu a2, sp, 0x1F0
    lwc1 $f13, 0x1E8(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x1E0(sp)
    mov.s $f23, $f0
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x230
    jal func_001FA620
    addiu a2, sp, 0x200
    lwc1 $f12, -0x7DA4(gp)
    c.le.s $f12, $f22
    bc1tl L00170B98
    mov.s $f12, $f22
L00170B98:
    addiu a0, sp, 0x120
    jal func_0016F6D0
    addiu a1, sp, 0x1E0
    addiu a0, sp, 0x110
    addiu a1, sp, 0x1D0
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0x120
    jal func_000ED300
    addiu a2, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f12, 0x1C0(sp)
    sw v0, 0x11C(sp)
    lwc1 $f13, 0x1C8(sp)
    jal func_0067B4B8
    sw v0, 0x12C(sp)
    swc1 $f0, 0x27C(sp)
    addiu a0, sp, 0x27C
    jal func_001F9A20
    mov.s $f12, $f23
    lwc1 $f2, 0x27C(sp)
    mtc1 zero, $f0
    sub.s $f1, $f2, $f23
    c.le.s $f1, $f0
    bc1tl L00170C24
    mul.s $f0, $f24, $f20
    mul.s $f0, $f24, $f20
    c.lt.s $f1, $f0
    bc1fl L00170C18
    mov.s $f1, $f0
L00170C18:
    add.s $f0, $f23, $f1
    b L00170C3C
    swc1 $f0, 0x27C(sp)
L00170C24:
    sub.s $f1, $f23, $f2
    c.lt.s $f1, $f0
    bc1fl L00170C34
    mov.s $f1, $f0
L00170C34:
    sub.s $f0, $f23, $f1
    swc1 $f0, 0x27C(sp)
L00170C3C:
    lwc1 $f12, 0x27C(sp)
    addiu a0, sp, 0x1B0
    jal func_001F8B20
    addiu a1, sp, 0x220
    daddu a0, s0, zero
    addiu a1, sp, 0x1B0
    jal func_001841B0
    addiu a2, zero, 0x1
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x1CC(sp)
    sw v1, 0x1DC(sp)
    sw v1, 0x1EC(sp)
    sw v1, 0x1FC(sp)
    beqz s1, L00170E78
    sw v1, 0x20C(sp)
    addiu a0, sp, 0x1A0
    jal func_00183720
    daddu a1, s0, zero
    jal func_001F93B0
    addiu a0, sp, 0x1A0
    lwc1 $f1, -0x7EC8(gp)
    c.le.s $f0, $f1
    bc1t L00170E6C
    nop
    addiu a0, sp, 0x190
    addiu a1, sp, 0x230
    jal func_001FA620
    addiu a2, sp, 0x1A0
    daddu a1, s2, zero
    jal func_001F93C0
    addiu a0, sp, 0x100
    mov.s $f12, $f21
    addiu a0, sp, 0x180
    jal func_0016F6D0
    addiu a1, sp, 0x100
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f12, 0x190(sp)
    lwc1 $f13, 0x198(sp)
    jal func_0067B4B8
    sw v0, 0x10C(sp)
    mov.s $f21, $f0
    addiu a0, sp, 0x170
    addiu a1, sp, 0x230
    jal func_001FA620
    addiu a2, sp, 0x180
    mov.s $f12, $f20
    addiu a0, sp, 0xF0
    jal func_0016F6D0
    addiu a1, sp, 0x170
    addiu a0, sp, 0x160
    addiu a1, sp, 0x190
    jal func_000ED300
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f12, 0x160(sp)
    lwc1 $f13, 0x168(sp)
    jal func_0067B4B8
    sw v0, 0xFC(sp)
    swc1 $f0, 0x278(sp)
    addiu a0, sp, 0x278
    jal func_001F9A20
    mov.s $f12, $f21
    lwc1 $f1, 0x278(sp)
    lwc1 $f0, 0x27C(sp)
    sub.s $f1, $f1, $f21
    sub.s $f0, $f0, $f21
    abs.s $f1, $f1
    abs.s $f22, $f0
    c.lt.s $f22, $f1
    bc1fl L00170D64
    mov.s $f22, $f1
L00170D64:
    lwc1 $f1, 0x278(sp)
    lui v0, 0x7C
    lwc1 $f0, 0x3388(v0)
    sub.s $f2, $f1, $f21
    abs.s $f1, $f2
    c.lt.s $f1, $f0
    bc1f L00170D90
    nop
    mtc1 zero, $f20
    b L00170DBC
    addiu a0, sp, 0x90
L00170D90:
    mtc1 zero, $f0
    nop
    c.le.s $f2, $f0
    bc1tl L00170DB4
    lui v0, 0xBF80
    lui v0, 0x3F80
    mtc1 v0, $f20
    b L00170DB8
    nop
L00170DB4:
    mtc1 v0, $f20
L00170DB8:
    addiu a0, sp, 0x90
L00170DBC:
    jal func_001835B0
    daddu a1, s0, zero
    addiu a0, sp, 0x80
    jal func_001F93C0
    addiu a1, sp, 0x1A0
    mul.s $f12, $f20, $f22
    addiu a0, sp, 0xA0
    jal func_001F8B20
    addiu a1, sp, 0x90
    addiu a0, sp, 0xB0
    jal func_001FA1B0
    addiu a1, sp, 0xA0
    addiu a0, sp, 0x150
    addiu a1, sp, 0xB0
    jal func_001FA620
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    jal func_001F93A0
    sw v0, 0x9C(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x70
    jal func_0016F6E0
    addiu a1, sp, 0x150
    addiu a0, sp, 0x60
    addiu a1, sp, 0x1A0
    jal func_000DB420
    addiu a2, sp, 0x70
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1A0
    sw v0, 0x6C(sp)
    jal func_00183320
    sw v0, 0x7C(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
L00170E6C:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x1AC(sp)
L00170E78:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x21C(sp)
    sw v1, 0x22C(sp)
L00170E88:
    ld ra, 0x50(sp)
L00170E8C:
    lwc1 $f24, 0x10(sp)
    lq s2, 0x40(sp)
    lwc1 $f23, 0xC(sp)
    lq s1, 0x30(sp)
    lwc1 $f22, 0x8(sp)
    lq s0, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x280
}
#pragma schedule on

