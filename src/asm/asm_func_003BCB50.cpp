/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_001699C0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00170A40(void);
extern "C" void func_0017F480(void);
extern "C" void func_00182E50(void);
extern "C" void func_001834F0(void);
extern "C" void func_001835F0(void);
extern "C" void func_00183720(void);
extern "C" void func_00184210(void);
extern "C" void func_001856C0(void);
extern "C" void func_001869B0(void);
extern "C" void func_001873A0(void);
extern "C" void func_00189010(void);
extern "C" void func_00190210(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_00261160(void);
extern "C" void func_002D62C0(void);
extern "C" void func_002D6320(void);
#pragma schedule off
extern "C" asm void func_003BCB50(void) {
    addiu sp, sp, -0x1A0
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x19C(sp)
    daddu a0, s1, zero
    jal func_001699C0
    addiu a1, sp, 0x190
    addiu a0, sp, 0x180
    jal func_001F93C0
    addiu a1, sp, 0x190
    jal func_00184210
    daddu a0, s0, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x170
    jal func_0016F6D0
    addiu a1, sp, 0x190
    jal func_00182E50
    daddu a0, s0, zero
    sltu v0, zero, v0
    daddu a0, s0, zero
    xori v0, v0, 0x1
    jal func_0017F480
    andi s2, v0, 0xFF
    mov.s $f12, $f0
    daddu a0, s0, zero
    lwc1 $f1, -0x7E84(gp)
    lwc1 $f0, -0x6244(gp)
    jal func_001873A0
    mul.s $f13, $f1, $f0
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x160
    sw v0, 0x16C(sp)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x150
    sw v0, 0x15C(sp)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    beql s2, zero, L003BCC64
    daddu a0, s0, zero
    addiu a0, sp, 0x140
    jal func_00189010
    daddu a1, s0, zero
    addiu a0, sp, 0x130
    jal func_0016FF70
    addiu a1, sp, 0x140
    daddu a0, s0, zero
    jal func_001835F0
    addiu a1, sp, 0x130
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
    daddu a0, s0, zero
L003BCC64:
    jal func_001856C0
    addiu a1, zero, 0x37
    bnel v0, zero, L003BCD30
    addiu a0, sp, 0xB0
    jal func_001F93A0
    addiu a0, sp, 0x190
    lwc1 $f1, -0x7DE0(gp)
    c.lt.s $f0, $f1
    bc1tl L003BCCD8
    addiu a0, sp, 0xF0
    addiu a0, sp, 0x120
    jal func_001F93C0
    addiu a1, sp, 0x190
    jal func_00184210
    daddu a0, s0, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x110
    jal func_0016F6D0
    addiu a1, sp, 0x120
    addiu a0, sp, 0x100
    addiu a1, sp, 0x170
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    b L003BCD84
    sw v0, 0x12C(sp)
L003BCCD8:
    jal func_00190210
    daddu a1, s0, zero
    addiu a0, sp, 0xE0
    jal func_001F93C0
    addiu a1, sp, 0xF0
    jal func_00184210
    daddu a0, s0, zero
    mov.s $f12, $f0
    addiu a0, sp, 0xD0
    jal func_0016F6D0
    addiu a1, sp, 0xE0
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x170
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    b L003BCD84
    sw v0, 0xFC(sp)
L003BCD30:
    jal func_00190210
    daddu a1, s0, zero
    addiu a0, sp, 0xA0
    jal func_001F93C0
    addiu a1, sp, 0xB0
    jal func_00184210
    daddu a0, s0, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x90
    jal func_0016F6D0
    addiu a1, sp, 0xA0
    addiu a0, sp, 0x80
    addiu a1, sp, 0x170
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
L003BCD84:
    jal func_0017F480
    daddu a0, s0, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x70
    daddu a1, s0, zero
    addiu a2, sp, 0x170
    daddu a3, zero, zero
    jal func_001869B0
    addiu t0, zero, 0x1
    addiu a0, sp, 0x150
    jal func_001F92E0
    addiu a1, sp, 0x70
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    jal func_00182E50
    sw v0, 0x7C(sp)
    beql v0, zero, L003BCDE4
    lwc1 $f12, -0x7EFC(gp)
    addiu a0, sp, 0x160
    jal func_001F92E0
    addiu a1, sp, 0x150
    b L003BCE0C
    daddu a0, s0, zero
L003BCDE4:
    addiu a0, sp, 0x60
    jal func_0016F6E0
    addiu a1, sp, 0x150
    addiu a0, sp, 0x160
    jal func_001F92E0
    addiu a1, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    daddu a0, s0, zero
L003BCE0C:
    jal func_0017F480
    nop
    mov.s $f12, $f0
    daddu a0, s0, zero
    jal func_001834F0
    addiu a1, sp, 0x160
    addiu a0, sp, 0x50
    jal func_00183720
    daddu a1, s0, zero
    jal func_001F93A0
    addiu a0, sp, 0x50
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    jal func_00182E50
    sw v0, 0x5C(sp)
    sltu v0, zero, v0
    xori v0, v0, 0x1
    andi v0, v0, 0xFF
    bnel v0, zero, L003BCE94
    addiu a0, s0, 0x3FC
    lui v0, 0x4040
    mtc1 v0, $f0
    nop
    c.le.s $f20, $f0
    bc1t L003BCE90
    nop
    addiu a0, s0, 0x3FC
    jal func_002D62C0
    addiu a1, zero, 0xC
    b L003BCEA0
    daddu a0, s1, zero
L003BCE90:
    addiu a0, s0, 0x3FC
L003BCE94:
    jal func_002D6320
    addiu a1, zero, 0xC
    daddu a0, s1, zero
L003BCEA0:
    jal func_00261160
    nop
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1A0
}
#pragma schedule on

