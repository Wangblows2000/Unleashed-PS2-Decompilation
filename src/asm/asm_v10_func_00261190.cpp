/* ASM FALLBACK: no C attempt: ~1000-instruction branchy function with dozens of vector temporaries, one-shot C judged infeasible */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_0016DE50(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016DF10(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00170090(void);
extern "C" void func_001701F0(void);
extern "C" void func_00170A40(void);
extern "C" void func_0017F480(void);
extern "C" void func_00182E50(void);
extern "C" void func_00183250(void);
extern "C" void func_00183470(void);
extern "C" void func_001834B0(void);
extern "C" void func_001835B0(void);
extern "C" void func_001835D0(void);
extern "C" void func_00183F10(void);
extern "C" void func_001847F0(void);
extern "C" void func_00184820(void);
extern "C" void CPlayerSpeedContext_Request2DPath(void);
extern "C" void func_001856C0(void);
extern "C" void func_00187980(void);
extern "C" void func_00187B60(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9760(void);
extern "C" void func_002382E0(void);
extern "C" void func_00238390(void);
extern "C" void func_002383A0(void);
extern "C" void func_00238420(void);
extern "C" void func_00238430(void);
extern "C" void func_00238480(void);
extern "C" void func_002384D0(void);
extern "C" void func_002384E0(void);
extern "C" void func_002385B0(void);
extern "C" void func_00238B30(void);
extern "C" void func_00238B40(void);
extern "C" void func_00238C50(void);
extern "C" void func_00238D70(void);
extern "C" void func_002621C0(void);
extern "C" void func_00263FC0(void);
extern "C" void func_00264490(void);
extern "C" void CVector_Destruct40(void);
extern "C" void func_00265780(void);
extern "C" void func_002657D0(void);
extern "C" void func_0067AFC8(void);
#pragma schedule off
extern "C" asm void func_00261190(void) {
    addiu sp, sp, -0x650
    sd ra, 0x80(sp)
    sq s5, 0x70(sp)
    sq s4, 0x60(sp)
    sq s3, 0x50(sp)
    sq s2, 0x40(sp)
    daddu s3, a0, zero
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f26, 0x18(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00170A40
    swc1 $f20, 0x0(sp)
    daddu s2, v0, zero
    addiu a0, sp, 0x648
    jal func_001847F0
    daddu a1, s2, zero
    addiu a0, sp, 0x640
    jal func_00184820
    daddu a1, s2, zero
    addiu a0, sp, 0x610
    jal func_0016DE60
    daddu a1, s2, zero
    addiu a0, sp, 0x600
    jal func_00183250
    daddu a1, s2, zero
    lwc1 $f2, 0x600(sp)
    lui v0, 0x85
    lwc1 $f1, 0x608(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f0, 0x604(sp)
    sw v0, 0x5FC(sp)
    addiu a0, sp, 0x5D0
    sw v0, 0x5EC(sp)
    sw v0, 0x5DC(sp)
    swc1 $f2, 0x5F0(sp)
    swc1 $f1, 0x5F8(sp)
    sw zero, 0x5F4(sp)
    swc1 $f0, 0x5E4(sp)
    sw zero, 0x5E0(sp)
    jal func_001F94C0
    sw zero, 0x5E8(sp)
    daddu a0, s2, zero
    jal func_00182E50
    daddu s0, zero, zero
    beql v0, zero, L0026133C
    andi v0, s0, 0xFF
    lui v0, 0x85
    addiu a0, sp, 0x5C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x5B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x5A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x5AC(sp)
    lw a0, 0x648(sp)
    addiu a1, sp, 0x5C0
    addiu a2, sp, 0x5B0
    jal func_002383A0
    addiu a3, sp, 0x5A0
    lui v0, 0x85
    addiu a0, sp, 0x370
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x5A0
    sw v0, 0x37C(sp)
    lui v0, 0x3F80
    sw zero, 0x370(sp)
    sw v0, 0x374(sp)
    jal func_001F9300
    sw zero, 0x378(sp)
    abs.s $f1, $f0
    lwc1 $f0, -0x7D00(gp)
    c.le.s $f1, $f0
    bc1f L002612EC
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L002612EC:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L00261324
    sw v0, 0x37C(sp)
    addiu a0, sp, 0x5B0
    addiu a1, sp, 0x5F0
    jal func_001F9300
    daddiu s0, zero, 0x1
    swc1 $f0, 0x5D0(sp)
    addiu a0, sp, 0x5A0
    jal func_001F9300
    addiu a1, sp, 0x5F0
    swc1 $f0, 0x5D4(sp)
L00261324:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5AC(sp)
    sw v0, 0x5BC(sp)
    sw v0, 0x5CC(sp)
    andi v0, s0, 0xFF
L0026133C:
    bnel v0, zero, L00261378
    addiu a0, sp, 0x5F0
    lw a1, 0x640(sp)
    addiu a0, sp, 0x360
    jal func_00238C50
    addiu a2, sp, 0x5F0
    addiu a0, sp, 0x350
    addiu a1, sp, 0x5D0
    jal func_000DB420
    addiu a2, sp, 0x360
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x35C(sp)
    sw v0, 0x36C(sp)
    addiu a0, sp, 0x5F0
L00261378:
    jal func_001F93A0
    daddu s1, zero, zero
    lui v0, 0x4234
    mtc1 v0, $f2
    nop
    c.lt.s $f2, $f0
    bc1fl L00261398
    mov.s $f2, $f0
L00261398:
    lwc1 $f1, -0x7EE4(gp)
    c.le.s $f1, $f2
    bc1tl L002613A8
    mov.s $f1, $f2
L002613A8:
    lui v0, 0x4234
    lui v1, 0x4040
    mtc1 v0, $f0
    nop
    div.s $f3, $f1, $f0
    lui v0, 0x3F80
    mtc1 v0, $f1
    mtc1 zero, $f0
    mtc1 v1, $f2
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_0017F480
    daddu a0, s2, zero
    mtc1 s0, $f1
    addiu a0, sp, 0x340
    cvt.s.w $f1, $f1
    daddu a1, s2, zero
    div.s $f24, $f0, $f1
    nop
    nop
    jal func_0016DE60
    nop
    daddu a0, s2, zero
    jal func_001834B0
    addiu a1, sp, 0x340
    lui v0, 0x85
    addiu a0, sp, 0x330
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    jal func_00183250
    sw v0, 0x34C(sp)
    daddu a0, s2, zero
    jal func_00183470
    addiu a1, sp, 0x330
    lui v0, 0x85
    addiu a0, sp, 0x630
    addiu v0, v0, -0x5D40
    sw zero, 0x630(sp)
    sw v0, 0x33C(sp)
    sw zero, 0x634(sp)
    jal func_00265780
    sw zero, 0x638(sp)
    jal func_00182E50
    daddu a0, s2, zero
    beql v0, zero, L002620B4
    slt v0, s1, s0
    lw v1, 0x640(sp)
    lw v0, 0x644(sp)
    sw v1, 0x628(sp)
    beqz v0, L0026148C
    sw v0, 0x62C(sp)
    lw v1, 0x62C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0026148C:
    jal func_0017F480
    daddu a0, s2, zero
    lwc1 $f1, 0x5D0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x580
    sw v0, 0x58C(sp)
    jal func_001F94C0
    mul.s $f23, $f1, $f0
    lui v0, 0x85
    addiu a0, sp, 0x570
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x57C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x560
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x56C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x550
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x55C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x540
    addiu v0, v0, -0x5D40
    mtc1 zero, $f22
    jal func_001F94C0
    sw v0, 0x54C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x530
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x53C(sp)
    jal func_00238420
    lw a0, 0x628(sp)
    lw a0, 0x628(sp)
    jal func_00238430
    addiu a1, sp, 0x530
    lw a0, 0x628(sp)
    jal func_00238480
    addiu a1, sp, 0x540
    lw a0, 0x628(sp)
    addiu a1, sp, 0x570
    addiu a2, sp, 0x550
    jal func_002383A0
    addiu a3, sp, 0x560
    mov.s $f21, $f22
    c.eq.s $f21, $f23
    bc1fl L002615C0
    lui v0, 0x85
    lui a2, 0x7C
    addiu a0, sp, 0x320
    addiu a1, sp, 0x580
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v0, 0x85
    lw a0, 0x628(sp)
    addiu v0, v0, -0x5D40
    sw zero, 0x590(sp)
    sw v0, 0x32C(sp)
    lui v0, 0x3F80
    sb zero, 0x598(sp)
    jal func_00238420
    sw v0, 0x594(sp)
    lw v1, 0x634(sp)
    swc1 $f0, 0x59C(sp)
    lw v0, 0x638(sp)
    addiu a0, sp, 0x630
    addiu a2, zero, 0x1
    addiu a3, sp, 0x580
    sll v1, v1, 5
    jal CVector_Destruct40
    addu a1, v0, v1
    b L002618A0
    lw s4, 0x62C(sp)
L002615C0:
    addiu a0, sp, 0x520
    addiu v0, v0, -0x5D40
    daddu s4, zero, zero
    jal func_001F94C0
    sw v0, 0x52C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x510
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x51C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x500
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x50C(sp)
    lwc1 $f0, -0x7CFC(gp)
    neg.s $f20, $f0
L00261604:
    mtc1 zero, $f0
    nop
    c.lt.s $f23, $f0
    bc1tl L00261658
    lwc1 $f0, -0x7CFC(gp)
    lwc1 $f12, -0x7CFC(gp)
    add.s $f0, $f21, $f12
    c.le.s $f0, $f23
    bc1tl L00261644
    lw a0, 0x628(sp)
    lw a0, 0x628(sp)
    jal func_002382E0
    sub.s $f12, $f23, $f21
    mov.s $f21, $f23
    b L00261690
    daddiu s4, zero, 0x1
L00261644:
    jal func_002382E0
    nop
    lwc1 $f0, -0x7CFC(gp)
    b L00261690
    add.s $f21, $f21, $f0
L00261658:
    sub.s $f0, $f21, $f0
    c.lt.s $f0, $f23
    bc1fl L00261680
    lw a0, 0x628(sp)
    lw a0, 0x628(sp)
    jal func_002382E0
    sub.s $f12, $f23, $f21
    mov.s $f21, $f23
    b L00261690
    daddiu s4, zero, 0x1
L00261680:
    jal func_002382E0
    mov.s $f12, $f20
    lwc1 $f0, -0x7CFC(gp)
    sub.s $f21, $f21, $f0
L00261690:
    jal func_00238420
    lw a0, 0x628(sp)
    mov.s $f26, $f0
    mtc1 zero, $f0
    nop
    c.le.s $f26, $f0
    bc1t L002616C4
    daddu s0, zero, zero
    jal func_00238390
    lw a0, 0x628(sp)
    c.lt.s $f26, $f0
    bc1tl L00261770
    lw a0, 0x628(sp)
L002616C4:
    mtc1 zero, $f0
    nop
    c.lt.s $f23, $f0
    bc1t L00261720
    lwc1 $f25, 0x574(sp)
    lwc1 $f12, -0x7CFC(gp)
    addiu a0, sp, 0x310
    jal func_0016F6D0
    addiu a1, sp, 0x560
    addiu a0, sp, 0x300
    addiu a1, sp, 0x570
    jal func_000ED300
    addiu a2, sp, 0x310
    addiu a0, sp, 0x2F0
    addiu a1, sp, 0x570
    jal func_000DB420
    addiu a2, sp, 0x300
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2FC(sp)
    sw v0, 0x30C(sp)
    b L00261764
    sw v0, 0x31C(sp)
L00261720:
    addiu a0, sp, 0x2E0
    addiu a1, sp, 0x560
    jal func_0016F6D0
    mov.s $f12, $f20
    addiu a0, sp, 0x2D0
    addiu a1, sp, 0x570
    jal func_000ED300
    addiu a2, sp, 0x2E0
    addiu a0, sp, 0x2C0
    addiu a1, sp, 0x570
    jal func_000DB420
    addiu a2, sp, 0x2D0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2CC(sp)
    sw v0, 0x2DC(sp)
    sw v0, 0x2EC(sp)
L00261764:
    swc1 $f25, 0x574(sp)
    b L00261780
    daddiu s0, zero, 0x1
L00261770:
    addiu a1, sp, 0x570
    addiu a2, sp, 0x550
    jal func_002383A0
    addiu a3, sp, 0x560
L00261780:
    addiu a0, sp, 0x2B0
    jal func_001F93C0
    addiu a1, sp, 0x530
    addiu a0, sp, 0x2A0
    jal func_001F93C0
    addiu a1, sp, 0x560
    addiu a0, sp, 0x2B0
    jal func_001F9300
    addiu a1, sp, 0x2A0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f12, -0x7CF8(gp)
    sw v0, 0x2AC(sp)
    mov.s $f25, $f0
    jal func_0067AFC8
    sw v0, 0x2BC(sp)
    c.lt.s $f25, $f0
    bc1tl L002617D8
    addiu a0, sp, 0x290
    beql s4, zero, L0026187C
    sltu v0, zero, s4
    addiu a0, sp, 0x290
L002617D8:
    addiu a1, sp, 0x570
    jal func_000ED2F0
    addiu a2, sp, 0x540
    addiu a0, sp, 0x280
    addiu a1, sp, 0x580
    jal func_000DB420
    addiu a2, sp, 0x290
    sub.s $f0, $f21, $f22
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lw v1, 0x634(sp)
    sw v0, 0x28C(sp)
    addiu a0, sp, 0x630
    sw v0, 0x29C(sp)
    addiu a2, zero, 0x1
    swc1 $f0, 0x590(sp)
    lw v0, 0x638(sp)
    div.s $f0, $f0, $f23
    sll v1, v1, 5
    addiu a3, sp, 0x580
    sb s0, 0x598(sp)
    addu a1, v0, v1
    swc1 $f0, 0x594(sp)
    jal CVector_Destruct40
    swc1 $f26, 0x59C(sp)
    addiu a0, sp, 0x270
    addiu a1, sp, 0x540
    addiu a2, sp, 0x570
    jal func_000DB420
    mov.s $f22, $f21
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x530
    sw v0, 0x27C(sp)
    jal func_000DB420
    addiu a2, sp, 0x560
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x26C(sp)
    sltu v0, zero, s4
L0026187C:
    xori v0, v0, 0x1
    bnez v0, L00261604
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x50C(sp)
    sw v0, 0x51C(sp)
    sw v0, 0x52C(sp)
    lw s4, 0x62C(sp)
L002618A0:
    lui v0, 0x85
    lw s0, 0x634(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x53C(sp)
    sw v0, 0x54C(sp)
    sw v0, 0x55C(sp)
    sw v0, 0x56C(sp)
    sw v0, 0x57C(sp)
    beqz s4, L002620B0
    sw v0, 0x58C(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L002620B0
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L002620B0
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
    b L002620B0
    nop
L00261910:
    addiu a0, sp, 0x4F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x4FC(sp)
    jal func_00182E50
    daddu a0, s2, zero
    beqz v0, L0026198C
    nop
    lw v0, 0x634(sp)
    beqz v0, L0026198C
    nop
    lw v0, 0x638(sp)
    sll s4, s1, 5
    daddu a0, s2, zero
    jal func_0017F480
    addu s5, v0, s4
    lwc1 $f1, 0x14(s5)
    lw v0, 0x638(sp)
    addiu a0, sp, 0x250
    addiu a1, sp, 0x4F0
    mul.s $f24, $f0, $f1
    jal func_000DB420
    addu a2, v0, s4
    lw v0, 0x638(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x25C(sp)
    addu v0, v0, s4
    lbu s5, 0x18(v0)
    b L00261B3C
    lwc1 $f20, 0x1C(v0)
L0026198C:
    lui v0, 0x85
    addiu a0, sp, 0x4E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x4EC(sp)
    jal func_00238420
    lw a0, 0x640(sp)
    lw a0, 0x640(sp)
    mov.s $f20, $f0
    jal func_00238480
    addiu a1, sp, 0x4E0
    lwc1 $f0, 0x5D0(sp)
    lw a0, 0x640(sp)
    jal func_002382E0
    mul.s $f12, $f0, $f24
    jal func_00238420
    lw a0, 0x640(sp)
    lui v0, 0x85
    addiu a0, sp, 0x4D0
    addiu v0, v0, -0x5D40
    mov.s $f21, $f0
    jal func_001F94C0
    sw v0, 0x4DC(sp)
    mtc1 zero, $f0
    nop
    c.le.s $f21, $f0
    bc1t L00261A10
    daddu s5, zero, zero
    jal func_00238390
    lw a0, 0x640(sp)
    c.lt.s $f21, $f0
    bc1tl L00261AFC
    lw a0, 0x640(sp)
L00261A10:
    lui v0, 0x85
    addiu a0, sp, 0x4C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x4CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x4B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x4BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x4A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x4AC(sp)
    lw a0, 0x640(sp)
    mov.s $f12, $f21
    addiu a1, sp, 0x4C0
    addiu a2, sp, 0x4B0
    jal func_002384E0
    addiu a3, sp, 0x4A0
    lwc1 $f12, 0x5D0(sp)
    addiu a0, sp, 0x240
    jal func_0016F6D0
    addiu a1, sp, 0x4A0
    addiu a0, sp, 0x230
    addiu a1, sp, 0x240
    jal func_0016F6D0
    mov.s $f12, $f24
    addiu a0, sp, 0x220
    addiu a1, sp, 0x610
    jal func_000ED300
    addiu a2, sp, 0x230
    addiu a0, sp, 0x210
    addiu a1, sp, 0x4D0
    jal func_000DB420
    addiu a2, sp, 0x220
    lwc1 $f0, 0x4E4(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x200
    sw v0, 0x21C(sp)
    addiu a1, sp, 0x4E0
    sw v0, 0x22C(sp)
    swc1 $f0, 0x4D4(sp)
    addiu a2, sp, 0x610
    sw v0, 0x23C(sp)
    jal func_000DB420
    sw v0, 0x24C(sp)
    lwc1 $f0, 0x4D4(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    daddiu s5, zero, 0x1
    sw v0, 0x20C(sp)
    sw v0, 0x4AC(sp)
    swc1 $f0, 0x4E4(sp)
    sw v0, 0x4BC(sp)
    b L00261B04
    sw v0, 0x4CC(sp)
L00261AFC:
    jal func_00238480
    addiu a1, sp, 0x4D0
L00261B04:
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x4D0
    jal func_000ED2F0
    addiu a2, sp, 0x4E0
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x4F0
    jal func_000DB420
    addiu a2, sp, 0x1F0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1EC(sp)
    sw v0, 0x1FC(sp)
    sw v0, 0x4DC(sp)
    sw v0, 0x4EC(sp)
L00261B3C:
    addiu a0, sp, 0x4F0
    jal func_001F93A0
    addiu s1, s1, 0x1
    lwc1 $f1, -0x7EC8(gp)
    c.le.s $f0, $f1
    bc1tl L00261B80
    addiu a0, sp, 0x4F0
    lui v0, 0x3F80
    addiu a0, sp, 0x4F0
    mtc1 v0, $f0
    nop
    div.s $f12, $f0, $f24
    nop
    nop
    jal func_001F94D0
    nop
    addiu a0, sp, 0x4F0
L00261B80:
    jal func_001F93A0
    nop
    mov.s $f21, $f0
    lui v0, 0x85
    lwc1 $f0, 0x5D4(sp)
    addiu v0, v0, -0x5D40
    lw a1, 0x640(sp)
    addiu a0, sp, 0x1C0
    sw v0, 0x1DC(sp)
    addiu a2, sp, 0x1D0
    swc1 $f0, 0x1D4(sp)
    sw zero, 0x1D0(sp)
    jal func_00238D70
    sw zero, 0x1D8(sp)
    addiu a0, sp, 0x4F0
    jal func_001F92E0
    addiu a1, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x4F0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x5E0
    sw v0, 0x1CC(sp)
    jal func_001F92E0
    sw v0, 0x1DC(sp)
    addiu a0, sp, 0x490
    jal func_001835B0
    daddu a1, s2, zero
    addiu a0, sp, 0x1B0
    jal func_0016DE60
    daddu a1, s2, zero
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x610
    jal func_000DB420
    addiu a2, sp, 0x1B0
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x34
    sw v0, 0x1AC(sp)
    jal func_001856C0
    sw v0, 0x1BC(sp)
    beql v0, zero, L00261DA8
    lui v0, 0x85
    lui v0, 0x85
    addiu s4, sp, 0x410
    addiu v0, v0, -0x5D40
    daddu a0, s4, zero
    jal func_001F94C0
    sw v0, 0x41C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x420
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x42C(sp)
    lui v0, 0x85
    addiu a0, s4, 0x20
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x43C(sp)
    lui v0, 0x85
    addiu a0, s4, 0x30
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x44C(sp)
    lui v0, 0x85
    addiu a0, s4, 0x40
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x45C(sp)
    lui v0, 0x85
    addiu a0, s4, 0x50
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x46C(sp)
    lui v0, 0x85
    addiu a0, s4, 0x60
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x47C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x610
    jal func_001F9760
    sw v0, 0x19C(sp)
    addiu a0, sp, 0x180
    jal func_001835D0
    daddu a1, s2, zero
    addiu a0, sp, 0x170
    jal func_0016DF10
    daddu a1, s2, zero
    mov.s $f12, $f21
    addiu a0, sp, 0x160
    daddu a1, s3, zero
    addiu a2, sp, 0x190
    addiu a3, sp, 0x180
    addiu t0, sp, 0x170
    jal func_002621C0
    addiu t1, zero, 0x1
    addiu a0, sp, 0x4F0
    jal func_001F92E0
    addiu a1, sp, 0x160
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    daddu a1, s4, zero
    sw v0, 0x16C(sp)
    addiu a2, sp, 0x4F0
    sw v0, 0x18C(sp)
    mov.s $f12, $f24
    jal func_00263FC0
    sw v0, 0x19C(sp)
    addiu a0, sp, 0x150
    jal func_0016DE60
    daddu a1, s2, zero
    addiu a0, sp, 0x140
    addiu a1, sp, 0x610
    jal func_000DB420
    addiu a2, sp, 0x150
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    daddu a1, s4, zero
    sw v0, 0x14C(sp)
    addiu a2, sp, 0x4F0
    sw v0, 0x15C(sp)
    jal func_00264490
    mov.s $f12, $f24
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x47C(sp)
    sw v0, 0x46C(sp)
    sw v0, 0x45C(sp)
    sw v0, 0x44C(sp)
    sw v0, 0x43C(sp)
    sw v0, 0x42C(sp)
    b L00261FA8
    sw v0, 0x41C(sp)
L00261DA8:
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x610
    jal func_001F9760
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x120
    jal func_001835D0
    daddu a1, s2, zero
    addiu a0, sp, 0x110
    jal func_0016DF10
    daddu a1, s2, zero
    addiu a0, sp, 0x100
    daddu a1, s3, zero
    mov.s $f12, $f21
    addiu a2, sp, 0x130
    addiu a3, sp, 0x120
    addiu t0, sp, 0x110
    jal func_002621C0
    daddu t1, zero, zero
    daddu a0, s2, zero
    jal func_0016DE50
    addiu a1, sp, 0x100
    lui v0, 0x85
    addiu s4, sp, 0x390
    addiu v0, v0, -0x5D40
    daddu a0, s4, zero
    sw v0, 0x10C(sp)
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    jal func_001F94C0
    sw v0, 0x39C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x3A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3AC(sp)
    lui v0, 0x85
    addiu a0, s4, 0x20
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3BC(sp)
    lui v0, 0x85
    addiu a0, s4, 0x30
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3CC(sp)
    lui v0, 0x85
    addiu a0, s4, 0x40
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3DC(sp)
    lui v0, 0x85
    addiu a0, s4, 0x50
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3EC(sp)
    lui v0, 0x85
    addiu a0, s4, 0x60
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3FC(sp)
    daddu a0, s3, zero
    daddu a1, s4, zero
    addiu a2, sp, 0x4F0
    jal func_00263FC0
    mov.s $f12, $f24
    lw s4, 0x648(sp)
    jal func_00238B30
    lw a0, 0x640(sp)
    daddu a0, s4, zero
    daddu a1, v0, zero
    jal func_00238B40
    addiu a2, sp, 0x3B0
    lw a0, 0x648(sp)
    jal func_002384D0
    mov.s $f12, $f0
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x3B0
    jal func_001F9760
    sw v0, 0xFC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x3A0
    jal func_001F9760
    sw v0, 0xEC(sp)
    lwc1 $f0, 0x408(sp)
    addiu a0, sp, 0xC0
    lwc1 $f2, 0x400(sp)
    daddu a1, s3, zero
    lwc1 $f1, 0x404(sp)
    addiu a2, sp, 0xF0
    swc1 $f0, 0xD8(sp)
    addiu a3, sp, 0xE0
    lwc1 $f0, 0x40C(sp)
    addiu t0, sp, 0xD0
    mov.s $f12, $f21
    daddu t1, zero, zero
    swc1 $f2, 0xD0(sp)
    swc1 $f1, 0xD4(sp)
    jal func_002621C0
    swc1 $f0, 0xDC(sp)
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x3B0
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x390
    sw v0, 0xBC(sp)
    addiu a2, sp, 0x4F0
    sw v0, 0xCC(sp)
    mov.s $f12, $f24
    sw v0, 0xEC(sp)
    jal func_00264490
    sw v0, 0xFC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x3FC(sp)
    sw v0, 0x3EC(sp)
    sw v0, 0x3DC(sp)
    sw v0, 0x3CC(sp)
    sw v0, 0x3BC(sp)
    sw v0, 0x3AC(sp)
    sw v0, 0x39C(sp)
L00261FA8:
    addiu a0, sp, 0xA0
    jal func_0016DE60
    daddu a1, s2, zero
    addiu a0, sp, 0x90
    addiu a1, sp, 0x610
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x380
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    sw v0, 0x9C(sp)
    jal func_001835B0
    sw v0, 0xAC(sp)
    addiu a0, sp, 0x5E0
    jal func_001F9300
    addiu a1, sp, 0x380
    lw a0, 0x640(sp)
    jal func_00238420
    abs.s $f21, $f0
    sub.s $f0, $f20, $f0
    abs.s $f12, $f0
    c.le.s $f12, $f21
    bc1tl L0026200C
    mov.s $f12, $f21
L0026200C:
    lw a0, 0x640(sp)
    addiu a1, sp, 0x610
    jal func_002385B0
    daddu a2, zero, zero
    lw s4, 0x648(sp)
    jal func_00238B30
    lw a0, 0x640(sp)
    daddu a0, s4, zero
    daddu a1, v0, zero
    jal func_00238B40
    addiu a2, sp, 0x610
    lw a0, 0x648(sp)
    jal func_002384D0
    mov.s $f12, $f0
    jal func_00187B60
    daddu a0, s2, zero
    jal func_00187980
    daddu a0, s2, zero
    jal func_00170090
    daddu a0, s3, zero
    jal func_00183F10
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_001856C0
    addiu a1, zero, 0x12
    sltu v0, zero, v0
    daddu a0, s3, zero
    xori a1, v0, 0x1
    jal func_001701F0
    mov.s $f12, $f24
    beqz s5, L0026209C
    nop
    lui v0, 0x41A0
    mtc1 v0, $f12
    jal CPlayerSpeedContext_Request2DPath
    daddu a0, s2, zero
L0026209C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x38C(sp)
    sw v0, 0x49C(sp)
    sw v0, 0x4FC(sp)
L002620B0:
    slt v0, s1, s0
L002620B4:
    bnel v0, zero, L00261910
    lui v0, 0x85
    addiu a0, sp, 0x630
    jal func_002657D0
    daddu a1, zero, zero
    lw s0, 0x644(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x5DC(sp)
    sw v1, 0x5EC(sp)
    sw v1, 0x5FC(sp)
    sw v1, 0x60C(sp)
    beqz s0, L0026212C
    sw v1, 0x61C(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0026212C
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0026212C
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0026212C:
    lw s0, 0x64C(sp)
    beql s0, zero, L0026217C
    ld ra, 0x80(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00262178
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00262178
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00262178:
    ld ra, 0x80(sp)
L0026217C:
    lwc1 $f26, 0x18(sp)
    lq s5, 0x70(sp)
    lwc1 $f25, 0x14(sp)
    lq s4, 0x60(sp)
    lwc1 $f24, 0x10(sp)
    lq s3, 0x50(sp)
    lwc1 $f23, 0xC(sp)
    lq s2, 0x40(sp)
    lwc1 $f22, 0x8(sp)
    lq s1, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x650
}
#pragma schedule on

