/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000ED2F0(void);
extern "C" void func_0016DE60(void);
extern "C" void func_00183250(void);
extern "C" void func_00184520(void);
extern "C" void func_001847F0(void);
extern "C" void func_00184920(void);
extern "C" void func_00184930(void);
extern "C" void func_001856C0(void);
extern "C" void func_00185700(void);
extern "C" void func_0018E960(void);
extern "C" void func_001C3E20(void);
extern "C" void func_001C57E0(void);
extern "C" void func_001E5890(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_002383A0(void);
extern "C" void func_00238480(void);
#pragma schedule off
extern "C" asm void func_001C5450(void) {
    addiu sp, sp, -0xE0
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    daddu s0, a1, zero
    jal func_001C57E0
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    jal func_001C57E0
    daddu a0, s2, zero
    jal func_0018E960
    daddu a0, v0, zero
    bnel v0, zero, L001C57C0
    ld ra, 0x40(sp)
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0xE
    bnel v0, zero, L001C54B8
    lw a2, 0x18(s0)
    jal func_00184920
    daddu a0, s1, zero
    beqz v0, L001C57BC
    nop
    lw a2, 0x18(s0)
L001C54B8:
    daddu a0, s1, zero
    jal func_00185700
    addiu a1, s0, 0x10
    bnel v0, zero, L001C564C
    lui v0, 0x85
    lw a2, 0x18(s0)
    daddu a0, s1, zero
    lw a3, 0x1C(s0)
    addiu a1, s0, 0x10
    lw t1, 0x60(s0)
    jal func_00184520
    addiu t0, s0, 0x20
    jal func_00184930
    daddu a0, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xCC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xBC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xAC(sp)
    addiu a0, sp, 0xD8
    jal func_001847F0
    daddu a1, s1, zero
    lw a0, 0xD8(sp)
    addiu a1, sp, 0xC0
    addiu a2, sp, 0xB0
    jal func_002383A0
    addiu a3, sp, 0xA0
    lw s0, 0xDC(sp)
    beql s0, zero, L001C559C
    daddu a1, s1, zero
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001C5598
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001C5598
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001C5598:
    daddu a1, s1, zero
L001C559C:
    jal func_00183250
    addiu a0, sp, 0x80
    addiu a0, sp, 0xB0
    jal func_001F9300
    addiu a1, sp, 0x80
    lui v1, 0x3F80
    mtc1 v1, $f1
    nop
    c.le.s $f0, $f1
    bc1f L001C55CC
    addiu a0, zero, 0x1
    daddu a0, zero, zero
L001C55CC:
    lui v1, 0x85
    andi a0, a0, 0xFF
    addiu v1, v1, -0x5D40
    beqz a0, L001C55F0
    sw v1, 0x8C(sp)
    sw v1, 0xAC(sp)
    sw v1, 0xBC(sp)
    b L001C57BC
    sw v1, 0xCC(sp)
L001C55F0:
    jal func_001C57E0
    daddu a0, s2, zero
    daddu s0, v0, zero
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_001E5890
    daddu a0, s0, zero
    jal func_00184920
    daddu a0, s0, zero
    bnez v0, L001C5634
    nop
    addiu a1, zero, 0x1
    daddu a0, s2, zero
    mtc1 zero, $f12
    daddu a2, a1, zero
    jal func_001C3E20
    daddu a3, a1, zero
L001C5634:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xAC(sp)
    sw v1, 0xBC(sp)
    b L001C57BC
    sw v1, 0xCC(sp)
L001C564C:
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x9C(sp)
    addiu a0, sp, 0xD0
    jal func_001847F0
    daddu a1, s1, zero
    lw a0, 0xD0(sp)
    jal func_00238480
    addiu a1, sp, 0x90
    lw s0, 0xD4(sp)
    beql s0, zero, L001C56C4
    addiu a0, sp, 0x70
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001C56C0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001C56C0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001C56C0:
    addiu a0, sp, 0x70
L001C56C4:
    jal func_0016DE60
    daddu a1, s1, zero
    addiu a0, sp, 0x60
    addiu a1, sp, 0x90
    jal func_000ED2F0
    addiu a2, sp, 0x70
    addiu a0, sp, 0x50
    jal func_00183250
    daddu a1, s1, zero
    jal func_001F93A0
    addiu a0, sp, 0x50
    lui v0, 0x4120
    mtc1 v0, $f20
    nop
    c.le.s $f20, $f0
    bc1tl L001C5708
    mov.s $f20, $f0
L001C5708:
    jal func_001F93A0
    addiu a0, sp, 0x60
    lui a0, 0x4270
    lui v1, 0x4120
    mtc1 a0, $f1
    nop
    div.s $f2, $f20, $f1
    mtc1 v1, $f1
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1f L001C5740
    addiu a0, zero, 0x1
    daddu a0, zero, zero
L001C5740:
    lui v1, 0x85
    andi a0, a0, 0xFF
    addiu v1, v1, -0x5D40
    sw v1, 0x5C(sp)
    sw v1, 0x6C(sp)
    beqz a0, L001C57B8
    sw v1, 0x7C(sp)
    jal func_00184930
    daddu a0, s1, zero
    jal func_001C57E0
    daddu a0, s2, zero
    daddu s0, v0, zero
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_001E5890
    daddu a0, s0, zero
    jal func_00184920
    daddu a0, s0, zero
    bnez v0, L001C57A8
    nop
    addiu a1, zero, 0x1
    daddu a0, s2, zero
    mtc1 zero, $f12
    daddu a2, a1, zero
    jal func_001C3E20
    daddu a3, a1, zero
L001C57A8:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L001C57BC
    sw v1, 0x9C(sp)
L001C57B8:
    sw v1, 0x9C(sp)
L001C57BC:
    ld ra, 0x40(sp)
L001C57C0:
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

