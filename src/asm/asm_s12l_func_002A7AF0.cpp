/* ASM FALLBACK: 4 C attempts did not reproduce the original (temporary stack slot placement differs) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00164080(void);
extern "C" void func_0016DE50(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E550(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_001701F0(void);
extern "C" void func_00170A40(void);
extern "C" void func_001733F0(void);
extern "C" void func_0017F480(void);
extern "C" void func_00183720(void);
extern "C" void func_001859B0(void);
extern "C" void func_001873A0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9500(void);
extern "C" void func_0020F470(void);
extern "C" void func_002119A0(void);
extern "C" void func_002119F0(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_002382E0(void);
extern "C" void func_002383A0(void);
extern "C" void func_00238420(void);
extern "C" void func_00238480(void);
extern "C" void func_00238C50(void);
extern "C" void func_0067B2A0(void);
#pragma schedule off
extern "C" asm void func_002A7AF0(void) {
    addiu sp, sp, -0x1B0
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    jal func_0017F480
    daddu a0, s0, zero
    mov.s $f12, $f0
    mtc1 zero, $f13
    jal func_001873A0
    daddu a0, s0, zero
    addiu a0, sp, 0x1A0
    jal func_00183720
    daddu a1, s0, zero
    lw a1, 0x5C(s1)
    addiu a0, sp, 0x190
    jal func_00238C50
    addiu a2, sp, 0x1A0
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x18C(sp)
    lw a0, 0x5C(s1)
    jal func_00238480
    addiu a1, sp, 0x180
    lw s2, 0x5C(s1)
    jal func_0017F480
    daddu a0, s0, zero
    lwc1 $f1, 0x190(sp)
    daddu a0, s2, zero
    jal func_002382E0
    mul.s $f12, $f1, $f0
    jal func_00238420
    lw a0, 0x5C(s1)
    jal func_001733F0
    daddu a0, s1, zero
    lbu v1, 0x6C(s1)
    bnez v1, L002A7F30
    nop
    jal func_00164080
    daddu a0, s1, zero
    lwc1 $f1, 0x64(s1)
    lui v0, 0x3F80
    mtc1 v0, $f2
    div.s $f0, $f0, $f1
    nop
    nop
    c.lt.s $f2, $f0
    bc1fl L002A7BCC
    mov.s $f2, $f0
L002A7BCC:
    lui v0, 0x7C
    lui v1, 0x3F00
    lwc1 $f0, 0x3380(v0)
    mtc1 v1, $f1
    nop
    mula.s $f0, $f2
    neg.s $f0, $f0
    jal func_0067B2A0
    madd.s $f12, $f1, $f0
    lui v0, 0x3F00
    lui v1, 0x3F80
    mtc1 v0, $f3
    addiu a0, sp, 0x170
    mtc1 zero, $f2
    lui v0, 0x85
    adda.s $f2, $f3
    addiu v0, v0, -0x5D40
    mtc1 v1, $f1
    nop
    madd.s $f0, $f3, $f0
    sub.s $f1, $f1, $f0
    lwc1 $f0, 0x68(s1)
    mul.s $f20, $f0, $f1
    jal func_001F94C0
    sw v0, 0x17C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x16C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x15C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x14C(sp)
    lw a0, 0x5C(s1)
    addiu a1, sp, 0x150
    addiu a2, sp, 0x170
    jal func_002383A0
    addiu a3, sp, 0x160
    addiu a0, sp, 0x110
    addiu a1, sp, 0x170
    jal func_001F9310
    addiu a2, sp, 0x160
    addiu a0, sp, 0x100
    addiu a1, sp, 0x140
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0x10C(sp)
    jal func_0016DE60
    sw v0, 0x11C(sp)
    addiu a0, sp, 0xE0
    addiu a1, sp, 0xF0
    jal func_000ED2F0
    addiu a2, sp, 0x150
    addiu a0, sp, 0x140
    jal func_001F9300
    addiu a1, sp, 0xE0
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1t L002A7CF0
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L002A7CF0:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    beqz v1, L002A7D18
    sw v0, 0xFC(sp)
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, sp, 0x140
L002A7D18:
    addiu a0, sp, 0xD0
    jal func_0016DE60
    daddu a1, s0, zero
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x150
    jal func_000ED2F0
    addiu a2, sp, 0xD0
    addiu a0, sp, 0xC0
    jal func_001F9300
    addiu a1, sp, 0x140
    abs.s $f0, $f0
    lui v0, 0x85
    sub.s $f12, $f20, $f0
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    addiu a0, sp, 0xB0
    sw v0, 0xDC(sp)
    jal func_0016F6D0
    addiu a1, sp, 0x140
    lwc1 $f1, 0x154(sp)
    lui v0, 0x85
    lwc1 $f0, 0x184(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    addiu a0, sp, 0x90
    addiu a1, sp, 0xB0
    addiu a2, sp, 0xA0
    sub.s $f0, $f1, $f0
    sw zero, 0xA0(sp)
    sw zero, 0xA8(sp)
    jal func_000ED300
    swc1 $f0, 0xA4(sp)
    jal func_0017F480
    daddu a0, s0, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x130
    jal func_0016F6F0
    addiu a1, sp, 0x90
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    jal func_0016E550
    sw v0, 0xBC(sp)
    daddu s2, v0, zero
    addiu a0, sp, 0x80
    jal func_0016DE60
    daddu a1, s0, zero
    daddu a0, s2, zero
    jal func_00212DD0
    addiu a1, sp, 0x80
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x130
    jal func_002119A0
    sw v0, 0x8C(sp)
    jal func_0017F480
    daddu a0, s0, zero
    mov.s $f12, $f0
    jal func_0020F470
    daddu a0, s2, zero
    addiu a0, sp, 0x70
    jal func_00212E20
    daddu a1, s2, zero
    daddu a0, s0, zero
    jal func_0016DE50
    addiu a1, sp, 0x70
    lui v0, 0x85
    daddu a1, s2, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x120
    jal func_002119F0
    sw v0, 0x7C(sp)
    addiu a0, sp, 0x130
    jal func_001F9500
    addiu a1, sp, 0x120
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L002A7E74
    daddu a0, s0, zero
    addiu v0, zero, 0x1
    sb v0, 0x6C(s1)
    daddu a0, s0, zero
L002A7E74:
    jal func_0017F480
    nop
    daddu a0, s1, zero
    daddu a1, zero, zero
    jal func_001701F0
    mov.s $f12, $f0
    addiu a0, sp, 0x60
    jal func_0016E680
    daddu a1, s0, zero
    addiu a0, sp, 0x160
    jal func_001F9300
    addiu a1, sp, 0x60
    lui v0, 0x7C
    lwc1 $f1, 0x3388(v0)
    abs.s $f2, $f0
    c.lt.s $f2, $f1
    bc1f L002A7EC8
    nop
    mtc1 zero, $f12
    b L002A7EF4
    addiu a0, sp, 0x50
L002A7EC8:
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L002A7EEC
    lui v0, 0xBF80
    lui v0, 0x3F80
    mtc1 v0, $f12
    b L002A7EF0
    nop
L002A7EEC:
    mtc1 v0, $f12
L002A7EF0:
    addiu a0, sp, 0x50
L002A7EF4:
    jal func_0016F6D0
    addiu a1, sp, 0x160
    daddu a0, s0, zero
    jal func_001859B0
    addiu a1, sp, 0x50
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x5C(sp)
    sw v1, 0x6C(sp)
    sw v1, 0x12C(sp)
    sw v1, 0x13C(sp)
    sw v1, 0x14C(sp)
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
L002A7F30:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1B0
}
#pragma schedule on

