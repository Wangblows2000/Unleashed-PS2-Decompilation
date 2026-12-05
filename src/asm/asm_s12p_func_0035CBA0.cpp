/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_001701F0(void);
extern "C" void func_00170A40(void);
extern "C" void func_001733F0(void);
extern "C" void func_0017F480(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_001837D0(void);
extern "C" void func_001859B0(void);
extern "C" void func_001873A0(void);
extern "C" void func_001DC820(void);
extern "C" void func_001DC850(void);
extern "C" void func_001DCE50(void);
extern "C" void func_001DD5C0(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F94C0(void);
extern "C" void func_002382E0(void);
extern "C" void func_00238390(void);
extern "C" void func_002383A0(void);
extern "C" void func_00238420(void);
extern "C" void func_002384D0(void);
extern "C" void func_00238B30(void);
extern "C" void func_00238B40(void);
extern "C" void func_00238C50(void);
#pragma schedule off
extern "C" asm void func_0035CBA0(void) {
    addiu sp, sp, -0x1D0
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s2, v0, zero
    jal func_001DD5C0
    daddu a0, s2, zero
    bnel v0, zero, L0035CBF4
    addiu a0, sp, 0x1C8
    daddu a0, s2, zero
    jal func_001DCE50
    addiu a1, zero, 0x1
    b L0035D040
    ld ra, 0x70(sp)
L0035CBF4:
    daddu a1, s2, zero
    jal func_001DC820
    daddu s1, zero, zero
    lw s4, 0x1CC(sp)
    beqz s4, L0035CC4C
    lw s0, 0x1C8(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0035CC4C
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0035CC4C
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L0035CC4C:
    addiu a0, sp, 0x1C0
    jal func_001DC850
    daddu a1, s2, zero
    lw s4, 0x1C4(sp)
    beqz s4, L0035CCA4
    lw s5, 0x1C0(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0035CCA4
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L0035CCA4
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L0035CCA4:
    jal func_0017F480
    daddu a0, s2, zero
    mov.s $f12, $f0
    mtc1 zero, $f13
    jal func_001873A0
    daddu a0, s2, zero
    addiu a0, sp, 0x1B0
    jal func_00183250
    daddu a1, s2, zero
    lwc1 $f2, 0x1B0(sp)
    lui v0, 0x85
    lwc1 $f1, 0x1B8(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f0, 0x1B4(sp)
    sw v0, 0x1AC(sp)
    addiu a0, sp, 0x180
    sw v0, 0x19C(sp)
    daddu a1, s5, zero
    addiu a2, sp, 0x1A0
    swc1 $f2, 0x1A0(sp)
    sw zero, 0x1A4(sp)
    swc1 $f1, 0x1A8(sp)
    sw zero, 0x190(sp)
    swc1 $f0, 0x194(sp)
    jal func_00238C50
    sw zero, 0x198(sp)
    jal func_0017F480
    daddu a0, s2, zero
    lwc1 $f1, 0x180(sp)
    daddu a0, s5, zero
    jal func_002382E0
    mul.s $f12, $f1, $f0
    jal func_00238420
    daddu a0, s5, zero
    mov.s $f20, $f0
    jal func_00238420
    daddu a0, s0, zero
    mtc1 zero, $f0
    nop
    c.le.s $f20, $f0
    bc1tl L0035CD64
    daddiu s1, zero, 0x1
    jal func_00238390
    daddu a0, s5, zero
    c.le.s $f0, $f20
    bc1f L0035CD64
    nop
    daddiu s1, zero, 0x1
L0035CD64:
    bnel s1, zero, L0035D008
    daddu a0, s3, zero
    addiu a0, sp, 0x170
    jal func_0016DE60
    daddu a1, s2, zero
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
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x13C(sp)
    daddu a0, s5, zero
    addiu a1, sp, 0x130
    addiu a2, sp, 0x150
    jal func_002383A0
    addiu a3, sp, 0x140
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x130
    jal func_000ED2F0
    addiu a2, sp, 0x170
    jal func_0017F480
    daddu a0, s2, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x120
    jal func_0016F6F0
    addiu a1, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x190
    sw v0, 0xDC(sp)
    jal func_001F92E0
    sw zero, 0x124(sp)
    daddu a0, s2, zero
    jal func_001832D0
    addiu a1, sp, 0x120
    jal func_001733F0
    daddu a0, s3, zero
    addiu a0, sp, 0xC0
    jal func_0016DE60
    daddu a1, s2, zero
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x170
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    daddu a0, s5, zero
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    jal func_00238B30
    sw v0, 0xCC(sp)
    daddu a1, v0, zero
    daddu a0, s0, zero
    jal func_00238B40
    addiu a2, sp, 0x170
    mov.s $f12, $f0
    jal func_002384D0
    daddu a0, s0, zero
    daddu a0, s0, zero
    addiu a1, sp, 0x160
    addiu a2, sp, 0x150
    jal func_002383A0
    addiu a3, sp, 0x140
    jal func_00238390
    daddu a0, s5, zero
    jal func_00238390
    daddu a0, s0, zero
    lwc1 $f1, 0x164(sp)
    lwc1 $f0, 0x174(sp)
    c.le.s $f0, $f1
    bc1fl L0035CF48
    daddu a0, s2, zero
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sb zero, 0xE0(sp)
    swc1 $f1, 0x174(sp)
    sw v0, 0xF4(sp)
    sw v1, 0xFC(sp)
    sw v1, 0x10C(sp)
    sw zero, 0xF0(sp)
    sw zero, 0xF8(sp)
    sw zero, 0x100(sp)
    sw zero, 0x104(sp)
    beqz s1, L0035CEFC
    sw zero, 0x108(sp)
    b L0035CF04
    sb zero, 0xE0(sp)
L0035CEFC:
    addiu v0, zero, 0x1
    sb v0, 0xE0(sp)
L0035CF04:
    addiu a0, sp, 0xA0
    addiu a1, sp, 0xF0
    jal func_000DB420
    addiu a2, sp, 0x150
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xAC(sp)
    daddu a0, s2, zero
    jal func_001837D0
    addiu a1, sp, 0xE0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    sw v0, 0xFC(sp)
    daddu a0, s2, zero
L0035CF48:
    jal func_0017F480
    nop
    daddu a0, s3, zero
    daddu a1, zero, zero
    jal func_001701F0
    mov.s $f12, $f0
    addiu a0, sp, 0x90
    jal func_0016E680
    daddu a1, s2, zero
    addiu a0, sp, 0x140
    jal func_001F9300
    addiu a1, sp, 0x90
    lui v0, 0x7C
    lwc1 $f1, 0x3388(v0)
    abs.s $f2, $f0
    c.lt.s $f2, $f1
    bc1f L0035CF9C
    nop
    mtc1 zero, $f12
    b L0035CFC8
    addiu a0, sp, 0x80
L0035CF9C:
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L0035CFC0
    lui v0, 0xBF80
    lui v0, 0x3F80
    mtc1 v0, $f12
    b L0035CFC4
    nop
L0035CFC0:
    mtc1 v0, $f12
L0035CFC4:
    addiu a0, sp, 0x80
L0035CFC8:
    jal func_0016F6D0
    addiu a1, sp, 0x140
    daddu a0, s2, zero
    jal func_001859B0
    addiu a1, sp, 0x80
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x8C(sp)
    sw v1, 0x9C(sp)
    sw v1, 0x12C(sp)
    sw v1, 0x13C(sp)
    sw v1, 0x14C(sp)
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    b L0035D010
    sw v1, 0x17C(sp)
L0035D008:
    jal func_001733F0
    nop
L0035D010:
    beqz s1, L0035D024
    nop
    daddu a0, s2, zero
    jal func_001DCE50
    addiu a1, zero, 0x1
L0035D024:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    sw v1, 0x1AC(sp)
    sw v1, 0x1BC(sp)
    ld ra, 0x70(sp)
L0035D040:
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

