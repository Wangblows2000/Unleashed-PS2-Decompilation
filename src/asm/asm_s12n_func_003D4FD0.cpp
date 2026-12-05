/* ASM FALLBACK: 4 C attempts did not reproduce the original (f20/f21 allocation of the two plane distances) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001DA7A0(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F96E0(void);
#pragma schedule off
extern "C" asm void func_003D4FD0(void) {
    addiu sp, sp, -0x1D0
    addiu v0, zero, 0x1
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    daddu s6, t1, zero
    sq s4, 0x50(sp)
    daddu s5, zero, zero
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    sq s0, 0x10(sp)
    daddu s1, a3, zero
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f1, 0x0(a0)
    lwc1 $f0, 0x0(a1)
    c.eq.s $f1, $f0
    bc1t L003D5030
    daddu s0, t0, zero
    daddu v0, zero, zero
L003D5030:
    beqz v0, L003D5050
    nop
    lwc1 $f1, 0x4(s4)
    lwc1 $f0, 0x4(s3)
    c.eq.s $f1, $f0
    bc1t L003D5050
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L003D5050:
    beqz v0, L003D5070
    nop
    lwc1 $f1, 0x8(s4)
    lwc1 $f0, 0x8(s3)
    c.eq.s $f1, $f0
    bc1t L003D5070
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L003D5070:
    beql v0, zero, L003D5080
    addiu a0, sp, 0x1C0
    b L003D5430
    daddu v0, zero, zero
L003D5080:
    daddu a1, s1, zero
    jal func_000ED2F0
    daddu a2, s2, zero
    addiu a0, sp, 0x1B0
    daddu a1, s0, zero
    jal func_000ED2F0
    daddu a2, s1, zero
    addiu a0, sp, 0x1A0
    daddu a1, s2, zero
    jal func_000ED2F0
    daddu a2, s0, zero
    addiu a0, sp, 0x140
    addiu a1, sp, 0x1C0
    jal func_001DA7A0
    addiu a2, sp, 0x1B0
    addiu a0, sp, 0x190
    jal func_001F93C0
    addiu a1, sp, 0x140
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    daddu a1, s4, zero
    sw v0, 0x14C(sp)
    jal func_000ED2F0
    daddu a2, s2, zero
    addiu a0, sp, 0x130
    jal func_001F96E0
    addiu a1, sp, 0x190
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    daddu a1, s3, zero
    mov.s $f21, $f0
    sw v0, 0x13C(sp)
    jal func_000ED2F0
    daddu a2, s2, zero
    addiu a0, sp, 0x120
    jal func_001F96E0
    addiu a1, sp, 0x190
    mtc1 zero, $f1
    lui v1, 0x85
    c.eq.s $f1, $f21
    addiu v1, v1, -0x5D40
    sw v1, 0x12C(sp)
    bc1f L003D515C
    mov.s $f20, $f0
    c.eq.s $f1, $f0
    bc1fl L003D5160
    mul.s $f1, $f21, $f20
    sw v1, 0x19C(sp)
    daddu v0, zero, zero
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    b L003D5430
    sw v1, 0x1CC(sp)
L003D515C:
    mul.s $f1, $f21, $f20
L003D5160:
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1t L003D5194
    nop
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    b L003D5430
    sw v1, 0x1CC(sp)
L003D5194:
    c.lt.s $f21, $f0
    bc1f L003D51B4
    nop
    c.le.s $f0, $f20
    bc1f L003D51B4
    nop
    b L003D51D8
    addiu s5, zero, 0x1
L003D51B4:
    mtc1 zero, $f0
    nop
    c.le.s $f20, $f0
    bc1fl L003D51DC
    addiu a0, sp, 0x190
    c.lt.s $f0, $f21
    bc1f L003D51D8
    nop
    addiu s5, zero, -0x1
L003D51D8:
    addiu a0, sp, 0x190
L003D51DC:
    jal func_001F93A0
    nop
    abs.s $f1, $f21
    addiu a0, sp, 0x190
    abs.s $f0, $f0
    div.s $f21, $f1, $f0
    nop
    nop
    jal func_001F93A0
    nop
    abs.s $f1, $f0
    lui v0, 0x3F80
    abs.s $f0, $f20
    daddu a1, s4, zero
    div.s $f0, $f0, $f1
    addiu a0, sp, 0x110
    add.s $f0, $f21, $f0
    div.s $f20, $f21, $f0
    nop
    mtc1 v0, $f0
    jal func_0016F6D0
    sub.s $f12, $f0, $f20
    daddu a1, s3, zero
    addiu a0, sp, 0x100
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x180
    addiu a1, sp, 0x110
    jal func_000ED300
    addiu a2, sp, 0x100
    lui v0, 0x85
    daddu a2, s1, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xF0
    sw v0, 0x10C(sp)
    addiu a1, sp, 0x180
    jal func_000ED2F0
    sw v0, 0x11C(sp)
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x1C0
    jal func_001DA7A0
    addiu a2, sp, 0xF0
    addiu a0, sp, 0x170
    jal func_001F93C0
    addiu a1, sp, 0xE0
    lui v0, 0x85
    daddu a2, s0, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xD0
    sw v0, 0xEC(sp)
    addiu a1, sp, 0x180
    jal func_000ED2F0
    sw v0, 0xFC(sp)
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x1B0
    jal func_001DA7A0
    addiu a2, sp, 0xD0
    addiu a0, sp, 0x160
    jal func_001F93C0
    addiu a1, sp, 0xC0
    lui v0, 0x85
    daddu a2, s2, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xB0
    sw v0, 0xCC(sp)
    addiu a1, sp, 0x180
    jal func_000ED2F0
    sw v0, 0xDC(sp)
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x1A0
    jal func_001DA7A0
    addiu a2, sp, 0xB0
    addiu a0, sp, 0x150
    jal func_001F93C0
    addiu a1, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x170
    sw v0, 0xAC(sp)
    jal func_001F96E0
    sw v0, 0xBC(sp)
    lwc1 $f1, -0x7A90(gp)
    c.lt.s $f0, $f1
    bc1fl L003D5364
    addiu a0, sp, 0x190
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    b L003D5430
    sw v1, 0x1CC(sp)
L003D5364:
    jal func_001F96E0
    addiu a1, sp, 0x160
    lwc1 $f1, -0x7A90(gp)
    c.lt.s $f0, $f1
    bc1fl L003D53AC
    addiu a0, sp, 0x190
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    b L003D5430
    sw v1, 0x1CC(sp)
L003D53AC:
    jal func_001F96E0
    addiu a1, sp, 0x150
    lwc1 $f1, -0x7A90(gp)
    c.lt.s $f0, $f1
    bc1fl L003D53F4
    daddu a1, s6, zero
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    b L003D5430
    sw v1, 0x1CC(sp)
L003D53F4:
    addiu a0, sp, 0x90
    jal func_000DB420
    addiu a2, sp, 0x180
    lui v1, 0x85
    daddu v0, s5, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x9C(sp)
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    sw v1, 0x1CC(sp)
L003D5430:
    ld ra, 0x80(sp)
    lwc1 $f21, 0x4(sp)
    lq s6, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1D0
}
#pragma schedule on

