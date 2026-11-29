/* ASM FALLBACK: inlined boost shared_ptr construction and release not reproduced in C */
#include "common.h"
extern "C" void func_000D15C0(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000E9D30(void);
extern "C" void func_00163E30(void);
extern "C" void func_00163F80(void);
extern "C" void func_00164070(void);
extern "C" void func_00164080(void);
extern "C" void func_001640A0(void);
extern "C" void func_001F9920(void);
extern "C" void func_002AA130(void);
#pragma schedule off
extern "C" asm void func_002AA350(void) {
    addiu sp, sp, -0x70
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    lwc1 $f1, -0x7E84(gp)
    daddu s0, v0, zero
    lwc1 $f0, -0x6AFC(gp)
    daddu a0, s2, zero
    jal func_001640A0
    mul.s $f20, $f1, $f0
    mov.s $f17, $f0
    addiu a0, s0, 0x34
    lwc1 $f3, -0x7E84(gp)
    lwc1 $f2, -0x6AF8(gp)
    lwc1 $f1, -0x6B00(gp)
    lwc1 $f0, -0x6AF4(gp)
    mul.s $f14, $f3, $f2
    mul.s $f15, $f3, $f1
    mul.s $f16, $f3, $f0
    lwc1 $f12, 0x30(s0)
    jal func_001F9920
    mov.s $f13, $f20
    jal func_001640A0
    daddu a0, s2, zero
    lwc1 $f2, 0x30(s0)
    lwc1 $f3, 0x34(s0)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    madd.s $f0, $f3, $f0
    swc1 $f0, 0x30(s0)
    lwc1 $f0, 0x34(s0)
    c.lt.s $f1, $f0
    bc1fl L002AA404
    lwc1 $f0, 0x30(s0)
    lwc1 $f0, 0x30(s0)
    c.lt.s $f20, $f0
    bc1fl L002AA418
    daddu a0, s2, zero
    b L002AA414
    swc1 $f20, 0x30(s0)
L002AA404:
    c.lt.s $f0, $f20
    bc1f L002AA414
    nop
    swc1 $f20, 0x30(s0)
L002AA414:
    daddu a0, s2, zero
L002AA418:
    jal func_00164080
    nop
    lwc1 $f1, -0x6AF0(gp)
    lui v0, 0x3F80
    mtc1 v0, $f12
    div.s $f0, $f0, $f1
    nop
    nop
    c.lt.s $f12, $f0
    bc1fl L002AA444
    mov.s $f12, $f0
L002AA444:
    jal func_002AA130
    daddu a0, s0, zero
    jal func_00164080
    daddu a0, s2, zero
    lwc1 $f1, -0x6AF0(gp)
    c.le.s $f0, $f1
    bc1tl L002AA650
    ld ra, 0x40(sp)
    jal func_000D6BD0
    addiu a0, zero, 0x5C
    beqz v0, L002AA494
    daddu s1, v0, zero
    jal func_00163E30
    daddu a0, s1, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x2660
    addiu v0, v0, 0x2580
    sw v1, 0x0(s1)
    sw v0, 0x0(s1)
L002AA494:
    addiu a0, zero, 0x20
    sw s1, 0x60(sp)
    addiu s0, sp, 0x60
    jal func_000D6BD0
    sw zero, 0x64(sp)
    beql v0, zero, L002AA4DC
    sw v0, 0x64(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, 0x25B0
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x64(sp)
L002AA4DC:
    bnel v0, zero, L002AA524
    addiu a0, s0, 0x4
    beqz s1, L002AA500
    nop
    lw t9, 0x0(s1)
    daddu a0, s1, zero
    lw t9, 0x14(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L002AA500:
    lui v0, 0x85
    addiu a0, sp, 0x6C
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x6C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x6C(sp)
    addiu a0, s0, 0x4
L002AA524:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw v1, 0x60(sp)
    lw v0, 0x64(sp)
    sw v1, 0x58(sp)
    beqz v0, L002AA554
    sw v0, 0x5C(sp)
    lw v1, 0x5C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002AA554:
    daddu a1, s2, zero
    addiu a0, sp, 0x50
    mtc1 zero, $f12
    jal func_00163F80
    addiu a2, sp, 0x58
    lw s0, 0x54(sp)
    beql s0, zero, L002AA5B8
    lw s0, 0x5C(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L002AA5B4
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L002AA5B4
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002AA5B4:
    lw s0, 0x5C(sp)
L002AA5B8:
    beql s0, zero, L002AA604
    lw s0, 0x64(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L002AA600
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L002AA600
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002AA600:
    lw s0, 0x64(sp)
L002AA604:
    beqz s0, L002AA64C
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L002AA64C
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L002AA64C
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002AA64C:
    ld ra, 0x40(sp)
L002AA650:
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

