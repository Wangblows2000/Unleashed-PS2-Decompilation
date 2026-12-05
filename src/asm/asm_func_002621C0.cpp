/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016E550(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00170A40(void);
extern "C" void func_0017F480(void);
extern "C" void func_00182E50(void);
extern "C" void func_001847F0(void);
extern "C" void func_001856C0(void);
extern "C" void func_00188F90(void);
extern "C" void func_0018A7F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_0020F470(void);
extern "C" void func_00211690(void);
extern "C" void func_002119A0(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E30(void);
extern "C" void func_002131B0(void);
extern "C" void func_002131C0(void);
extern "C" void func_00213240(void);
extern "C" void func_00213680(void);
extern "C" void func_002383A0(void);
#pragma schedule off
extern "C" asm void func_002621C0(void) {
    addiu sp, sp, -0x1A0
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    daddu s6, t1, zero
    sq s4, 0x50(sp)
    daddu s5, t0, zero
    sq s3, 0x40(sp)
    daddu s4, a2, zero
    sq s2, 0x30(sp)
    daddu s3, a3, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f22, 0x8(sp)
    daddu s0, a0, zero
    swc1 $f21, 0x4(sp)
    daddu a0, s1, zero
    mov.s $f21, $f12
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s2, v0, zero
    addiu a0, sp, 0x190
    jal func_001847F0
    daddu a1, s2, zero
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x18C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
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
    lw a0, 0x190(sp)
    addiu a1, sp, 0x160
    addiu a2, sp, 0x180
    jal func_002383A0
    addiu a3, sp, 0x170
    addiu a0, sp, 0x100
    addiu a1, sp, 0x180
    jal func_001F9310
    addiu a2, sp, 0x170
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x150
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    daddu a1, s4, zero
    sw v0, 0xFC(sp)
    addiu a2, sp, 0x160
    jal func_000ED2F0
    sw v0, 0x10C(sp)
    daddu a0, s2, zero
    jal func_001856C0
    addiu a1, zero, 0x34
    beql v0, zero, L00262310
    daddu a0, s1, zero
    lw a0, 0x114(s2)
    addiu a1, sp, 0x19C
    addiu a2, sp, 0x198
    jal func_00167510
    addiu a3, zero, 0x69
    beql v0, zero, L00262308
    lwc1 $f22, -0x4E7C(gp)
    jal func_00167660
    lw a0, 0x19C(sp)
    lwc1 $f1, 0x198(sp)
    mul.s $f22, $f1, $f0
L00262308:
    b L00262404
    nop
L00262310:
    jal func_00170A40
    nop
    daddu a0, v0, zero
    jal func_001856C0
    addiu a1, zero, 0x14
    beql v0, zero, L00262350
    lwc1 $f20, -0x7DE0(gp)
    jal func_00182E50
    daddu a0, s2, zero
    beqz v0, L0026234C
    nop
    lui v0, 0x4000
    mtc1 v0, $f2
    b L00262358
    mov.s $f20, $f2
L0026234C:
    lwc1 $f20, -0x7DE0(gp)
L00262350:
    lui v0, 0x3E80
    mtc1 v0, $f2
L00262358:
    lui v0, 0x4270
    mtc1 v0, $f0
    nop
    c.lt.s $f0, $f21
    bc1fl L00262370
    mov.s $f0, $f21
L00262370:
    lwc1 $f1, -0x7EE4(gp)
    c.le.s $f1, $f0
    bc1tl L00262380
    mov.s $f1, $f0
L00262380:
    lui v0, 0x4270
    addiu a0, sp, 0x140
    mtc1 v0, $f0
    nop
    div.s $f1, $f1, $f0
    mtc1 zero, $f0
    sub.s $f21, $f2, $f20
    adda.s $f0, $f20
    jal func_001F93A0
    madd.s $f22, $f1, $f21
    lui v0, 0x3FC0
    mtc1 v0, $f2
    nop
    c.lt.s $f2, $f0
    bc1fl L002623C0
    mov.s $f2, $f0
L002623C0:
    lwc1 $f1, -0x7EE4(gp)
    c.le.s $f1, $f2
    bc1tl L002623D0
    mov.s $f1, $f2
L002623D0:
    lui v0, 0x3FC0
    mtc1 v0, $f0
    nop
    div.s $f1, $f1, $f0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f20
    madd.s $f0, $f1, $f21
    c.le.s $f22, $f0
    bc1tl L00262404
    mov.s $f22, $f0
    b L00262404
    nop
L00262404:
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x140
    jal func_001F9300
    addiu a1, sp, 0x150
    mul.s $f1, $f0, $f22
    lui v0, 0x3F80
    mov.s $f20, $f0
    abs.s $f0, $f1
    mtc1 v0, $f21
    nop
    c.lt.s $f21, $f0
    bc1fl L00262448
    mov.s $f21, $f0
L00262448:
    addiu a0, sp, 0xE0
    jal func_0016FF70
    addiu a1, sp, 0x150
    addiu a0, sp, 0xD0
    addiu a1, sp, 0xE0
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x130
    jal func_000DB420
    addiu a2, sp, 0xD0
    abs.s $f20, $f20
    lui v0, 0x85
    c.lt.s $f20, $f21
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    bc1f L0026249C
    sw v0, 0xEC(sp)
    b L002624A4
    addiu a0, sp, 0xB0
L0026249C:
    mov.s $f20, $f21
    addiu a0, sp, 0xB0
L002624A4:
    jal func_001F93C0
    addiu a1, sp, 0x130
    mov.s $f12, $f20
    addiu a0, sp, 0xA0
    jal func_0016F6D0
    addiu a1, sp, 0xB0
    addiu a0, sp, 0x90
    addiu a1, sp, 0x130
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    jal func_0016E550
    sw v0, 0xBC(sp)
    daddu s1, v0, zero
    jal func_0017F480
    daddu a0, s2, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x120
    jal func_0016F6F0
    addiu a1, sp, 0x130
    beql s6, zero, L00262598
    daddu a1, s3, zero
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x120
    jal func_001F9760
    sw v0, 0xC(s0)
    lw s0, 0x194(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
    sw v0, 0x16C(sp)
    sw v0, 0x17C(sp)
    beqz s0, L00262590
    sw v0, 0x18C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00262590
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00262590
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00262590:
    b L002626B0
    daddu v0, zero, zero
L00262598:
    jal func_00212E30
    daddu a0, s1, zero
    daddu a1, s4, zero
    jal func_00212DD0
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_002119A0
    addiu a1, sp, 0x120
    daddu a1, s5, zero
    jal func_00211690
    daddu a0, s1, zero
    jal func_00188F90
    daddu a0, s2, zero
    daddu a1, v0, zero
    jal func_002131B0
    daddu a0, s1, zero
    jal func_0018A7F0
    daddu a0, s2, zero
    mov.s $f12, $f0
    jal func_002131C0
    daddu a0, s1, zero
    lwc1 $f12, -0x7E64(gp)
    jal func_00213240
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_00213680
    addiu a1, sp, 0x120
    jal func_0017F480
    daddu a0, s2, zero
    mov.s $f12, $f0
    jal func_0020F470
    daddu a0, s1, zero
    daddu a1, s1, zero
    jal func_00212E20
    addiu a0, sp, 0x110
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x110
    jal func_001F9760
    sw v0, 0xC(s0)
    lw s0, 0x194(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
    sw v0, 0x16C(sp)
    sw v0, 0x17C(sp)
    beqz s0, L002626AC
    sw v0, 0x18C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002626AC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002626AC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002626AC:
    daddu v0, zero, zero
L002626B0:
    ld ra, 0x80(sp)
    lwc1 $f22, 0x8(sp)
    lq s6, 0x70(sp)
    lwc1 $f21, 0x4(sp)
    lq s5, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1A0
}
#pragma schedule on

