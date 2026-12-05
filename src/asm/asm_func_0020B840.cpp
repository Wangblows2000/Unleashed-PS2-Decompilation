/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016EF40(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00175B40(void);
extern "C" void func_00175BB0(void);
extern "C" void func_0017F480(void);
extern "C" void func_0017F4C0(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_00183450(void);
extern "C" void func_001834B0(void);
extern "C" void func_00183660(void);
extern "C" void func_001873A0(void);
extern "C" void func_00189010(void);
extern "C" void func_001D7600(void);
extern "C" void func_001E0460(void);
extern "C" void func_001E23D0(void);
extern "C" void func_001E23F0(void);
extern "C" void func_001E2410(void);
extern "C" void func_001E24E0(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_0020C030(void);
extern "C" void func_0020C0A0(void);
extern "C" void func_00539590(void);
extern "C" void func_005395E0(void);
extern "C" void func_00688688(void);
#pragma schedule off
extern "C" asm void func_0020B840(void) {
    addiu sp, sp, -0x300
    sd ra, 0x50(sp)
    sq s2, 0x40(sp)
    sq s1, 0x30(sp)
    daddu s2, a0, zero
    sq s0, 0x20(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00175BB0
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    jal func_0016EF40
    daddu a0, s1, zero
    lwc1 $f12, 0x0(v0)
    jal func_0017F4C0
    daddu a0, s1, zero
    jal func_0017F480
    daddu a0, s1, zero
    mov.s $f12, $f0
    mtc1 zero, $f13
    jal func_001873A0
    daddu a0, s1, zero
    jal func_0016EF40
    daddu a0, s1, zero
    lwc1 $f22, 0x0(v0)
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    jal func_0016DE60
    mov.s $f21, $f22
    b L0020BF6C
    nop
L0020B8C8:
    beql v0, zero, L0020BBF0
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_001D7600
    daddu s0, zero, zero
    mov.s $f20, $f0
    addiu a0, sp, 0x240
    jal func_0016DE60
    daddu a1, s1, zero
    addiu a0, sp, 0x230
    addiu a1, sp, 0x240
    jal func_000ED2F0
    addiu a2, s2, 0x90
    jal func_001F93A0
    addiu a0, sp, 0x230
    lwc1 $f1, 0xA0(s2)
    add.s $f1, $f20, $f1
    c.le.s $f0, $f1
    bc1t L0020B91C
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L0020B91C:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x23C(sp)
    beqz v1, L0020B93C
    sw v0, 0x24C(sp)
    b L0020BBB0
    daddiu s0, zero, 0x1
L0020B93C:
    addiu a0, sp, 0x220
    jal func_00183450
    daddu a1, s1, zero
    addiu a0, sp, 0x210
    addiu a1, sp, 0x220
    jal func_000ED2F0
    addiu a2, s2, 0x90
    jal func_001F93A0
    addiu a0, sp, 0x210
    lwc1 $f1, 0xA0(s2)
    add.s $f1, $f20, $f1
    c.le.s $f0, $f1
    bc1t L0020B978
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L0020B978:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x21C(sp)
    beqz v1, L0020B998
    sw v0, 0x22C(sp)
    b L0020BBB0
    daddiu s0, zero, 0x1
L0020B998:
    sw v0, 0x2DC(sp)
    jal func_001F94C0
    addiu a0, sp, 0x2D0
    lui v0, 0x85
    addiu a0, sp, 0x2C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2AC(sp)
    addiu a0, sp, 0x200
    jal func_0016DE60
    daddu a1, s1, zero
    addiu a0, sp, 0x1F0
    jal func_00183450
    daddu a1, s1, zero
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x200
    jal func_000ED2F0
    addiu a2, sp, 0x1F0
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x2D0
    jal func_000DB420
    addiu a2, sp, 0x1E0
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x1DC(sp)
    sw v0, 0x1EC(sp)
    sw v0, 0x1FC(sp)
    jal func_00183450
    sw v0, 0x20C(sp)
    addiu a0, sp, 0x1B0
    addiu a1, s2, 0x90
    jal func_000ED2F0
    addiu a2, sp, 0x1C0
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x2C0
    jal func_000DB420
    addiu a2, sp, 0x1B0
    lui v0, 0x85
    addiu a0, sp, 0x2D0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2C0
    lwc1 $f25, 0x2D4(sp)
    sw v0, 0x1AC(sp)
    lwc1 $f24, 0x2D0(sp)
    sw v0, 0x1BC(sp)
    lwc1 $f23, 0x2D8(sp)
    jal func_001F9300
    sw v0, 0x1CC(sp)
    mula.s $f25, $f25
    madda.s $f24, $f24
    madd.s $f1, $f23, $f23
    div.s $f23, $f0, $f1
    nop
    nop
    jal func_00688688
    mov.s $f12, $f23
    daddu a0, v0, zero
    jal func_00539590
    daddu a1, zero, zero
    bnel v0, zero, L0020BB98
    daddu s0, zero, zero
    jal func_00688688
    mov.s $f12, $f23
    lui v1, 0x3FF0
    daddu a0, v0, zero
    jal func_005395E0
    dsll32 a1, v1, 0
    beql v0, zero, L0020BAE8
    mov.s $f12, $f23
    daddu s0, zero, zero
    b L0020BB98
    nop
L0020BAE8:
    addiu a0, sp, 0x190
    jal func_0016F6D0
    addiu a1, sp, 0x2D0
    addiu a0, sp, 0x180
    addiu a1, sp, 0x2B0
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x18C(sp)
    jal func_00183450
    sw v0, 0x19C(sp)
    addiu a0, sp, 0x290
    addiu a1, sp, 0x170
    jal func_000ED300
    addiu a2, sp, 0x2B0
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x290
    sw v0, 0x17C(sp)
    jal func_000ED2F0
    addiu a2, s2, 0x90
    addiu a0, sp, 0x150
    addiu a1, sp, 0x2A0
    jal func_000DB420
    addiu a2, sp, 0x160
    lui v0, 0x85
    addiu a0, sp, 0x2A0
    addiu v0, v0, -0x5D40
    sw v0, 0x15C(sp)
    jal func_001F93A0
    sw v0, 0x16C(sp)
    lwc1 $f1, 0xA0(s2)
    add.s $f1, $f20, $f1
    c.le.s $f0, $f1
    bc1f L0020BB8C
    nop
    daddiu s0, zero, 0x1
L0020BB8C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x29C(sp)
L0020BB98:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2AC(sp)
    sw v0, 0x2BC(sp)
    sw v0, 0x2CC(sp)
    sw v0, 0x2DC(sp)
L0020BBB0:
    beqz s0, L0020BBEC
    nop
    lw a1, 0x80(s2)
    jal func_001E24E0
    daddu a0, s1, zero
    lui a2, 0x7C
    addiu a0, sp, 0x60
    addiu a1, s2, 0x90
    addiu a2, a2, 0x2DD0
    jal func_000DB420
    sw zero, 0x80(s2)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    sw zero, 0xA0(s2)
L0020BBEC:
    daddu a0, s1, zero
L0020BBF0:
    jal func_001E0460
    daddu a1, zero, zero
    jal func_001E2410
    daddu a0, s1, zero
    daddu s0, v0, zero
    beql s0, zero, L0020BE8C
    addiu a0, sp, 0x260
    daddu a0, s2, zero
    jal func_0020C030
    daddu a1, s0, zero
    beql v0, zero, L0020BC88
    addiu a0, sp, 0x280
    addiu a0, sp, 0x140
    daddu a1, s1, zero
    jal func_001E23D0
    sw s0, 0x80(s2)
    addiu a0, sp, 0x130
    addiu a1, s2, 0x90
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    jal func_001E23F0
    sw v0, 0x14C(sp)
    swc1 $f0, 0xA0(s2)
    addiu a0, s2, 0xB0
    lw a1, 0xB4(s2)
    addiu a2, zero, 0x1
    lw v0, 0xB8(s2)
    addiu a3, s2, 0x80
    sll v1, a1, 1
    addu v1, v1, a1
    sll v1, v1, 4
    jal func_0020C0A0
    addu a1, v0, v1
    addiu a0, sp, 0x280
L0020BC88:
    jal func_00183250
    daddu a1, s1, zero
    addiu a0, sp, 0x120
    jal func_0016DE60
    daddu a1, s1, zero
    addiu a0, sp, 0x270
    addiu a1, s2, 0x90
    jal func_000ED2F0
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    jal func_001F93A0
    sw v0, 0x12C(sp)
    lwc1 $f1, -0x7DA4(gp)
    c.le.s $f0, $f1
    bc1tl L0020BDB8
    daddu a0, s1, zero
    lui v0, 0x3F80
    addiu a0, sp, 0x270
    mtc1 v0, $f1
    nop
    div.s $f12, $f1, $f0
    nop
    nop
    jal func_001F94D0
    nop
    addiu a0, sp, 0x110
    jal func_00183250
    daddu a1, s1, zero
    lw a0, 0x114(s1)
    addiu a1, sp, 0x2FC
    addiu a2, sp, 0x2F8
    jal func_00167510
    addiu a3, zero, 0xF6
    beql v0, zero, L0020BD2C
    lwc1 $f23, -0x4F04(gp)
    jal func_00167660
    lw a0, 0x2FC(sp)
    lwc1 $f1, 0x2F8(sp)
    mul.s $f23, $f1, $f0
L0020BD2C:
    lw a0, 0x114(s1)
    addiu a1, sp, 0x2F4
    addiu a2, sp, 0x2F0
    jal func_00167510
    addiu a3, zero, 0xF5
    beql v0, zero, L0020BD58
    lwc1 $f20, -0x4F04(gp)
    jal func_00167660
    lw a0, 0x2F4(sp)
    lwc1 $f1, 0x2F0(sp)
    mul.s $f20, $f1, $f0
L0020BD58:
    jal func_001F93A0
    addiu a0, sp, 0x110
    c.lt.s $f23, $f0
    bc1fl L0020BD6C
    mov.s $f23, $f0
L0020BD6C:
    c.le.s $f20, $f23
    bc1tl L0020BD78
    mov.s $f20, $f23
L0020BD78:
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x270
    mov.s $f12, $f20
    jal func_0016F6D0
    sw v0, 0x11C(sp)
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x280
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    daddu a0, s1, zero
L0020BDB8:
    jal func_001832D0
    addiu a1, sp, 0x280
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0x27C(sp)
    jal func_001E23D0
    sw v0, 0x28C(sp)
    addiu a0, sp, 0xD0
    jal func_0016DE60
    daddu a1, s1, zero
    addiu a0, sp, 0xC0
    addiu a1, sp, 0xE0
    jal func_000ED2F0
    addiu a2, sp, 0xD0
    jal func_001F93A0
    addiu a0, sp, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    mov.s $f20, $f0
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    jal func_00183250
    sw v0, 0xEC(sp)
    addiu a0, sp, 0xA0
    addiu a1, sp, 0xB0
    jal func_0016F6D0
    mov.s $f12, $f22
    jal func_001F93A0
    addiu a0, sp, 0xA0
    nop
    nop
    div.s $f20, $f20, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    c.lt.s $f20, $f21
    bc1t L0020BE78
    sw v0, 0xBC(sp)
    mov.s $f12, $f21
    jal func_0017F4C0
    daddu a0, s1, zero
    mtc1 zero, $f21
    b L0020BF5C
    daddu a0, s2, zero
L0020BE78:
    daddu a0, s1, zero
    jal func_0017F4C0
    mov.s $f12, $f20
    b L0020BF58
    sub.s $f21, $f21, $f20
L0020BE8C:
    jal func_00183250
    daddu a1, s1, zero
    addiu a0, sp, 0x90
    jal func_00189010
    daddu a1, s1, zero
    addiu a0, sp, 0x250
    jal func_0016FF70
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x260
    jal func_001F9300
    sw v0, 0x9C(sp)
    mov.s $f20, $f0
    addiu a0, sp, 0x80
    addiu a1, sp, 0x250
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x260
    jal func_001F92F0
    addiu a1, sp, 0x80
    lui v0, 0x4080
    lui v1, 0x85
    mtc1 v0, $f0
    addiu v1, v1, -0x5D40
    c.le.s $f20, $f0
    bc1t L0020BF04
    sw v1, 0x8C(sp)
    mov.s $f20, $f0
L0020BF04:
    mov.s $f12, $f20
    addiu a0, sp, 0x70
    jal func_0016F6D0
    addiu a1, sp, 0x250
    addiu a0, sp, 0x260
    jal func_001F92E0
    addiu a1, sp, 0x70
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x260
    jal func_001832D0
    sw v0, 0x7C(sp)
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    mov.s $f12, $f21
    sw v0, 0x25C(sp)
    jal func_0017F4C0
    sw v0, 0x26C(sp)
    mtc1 zero, $f21
L0020BF58:
    daddu a0, s2, zero
L0020BF5C:
    jal func_00175B40
    nop
    jal func_00183660
    daddu a0, s1, zero
L0020BF6C:
    mtc1 zero, $f0
    nop
    c.le.s $f21, $f0
    bc1fl L0020B8C8
    lw v0, 0x80(s2)
    jal func_0016EF40
    daddu a0, s1, zero
    lwc1 $f12, 0x0(v0)
    jal func_0017F4C0
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_001834B0
    addiu a1, sp, 0x2E0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x2EC(sp)
    ld ra, 0x50(sp)
    lwc1 $f25, 0x14(sp)
    lq s2, 0x40(sp)
    lwc1 $f24, 0x10(sp)
    lq s1, 0x30(sp)
    lwc1 $f23, 0xC(sp)
    lq s0, 0x20(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x300
}
#pragma schedule on

