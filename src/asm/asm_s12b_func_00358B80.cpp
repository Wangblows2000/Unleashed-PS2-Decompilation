/* ASM FALLBACK: 4 C attempts did not reproduce the original (madd operand order and fmod register choice) */
#include "common.h"
extern "C" void func_001F7560(void);
extern "C" void func_001F7DE0(void);
extern "C" void func_001F8060(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001F9F90(void);
extern "C" void func_001FA020(void);
extern "C" void func_001FA490(void);
extern "C" void func_003589D0(void);
extern "C" void func_00359650(void);
extern "C" void func_00688688(void);
extern "C" void func_00688B18(void);
extern "C" void func_006891E0(void);
#pragma schedule off
extern "C" asm void func_00358B80(void) {
    addiu sp, sp, -0xB0
    lui v1, 0x4000
    sd ra, 0x50(sp)
    mtc1 v1, $f1
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f0, 0x1A8(a0)
    lw v0, 0x1B8(a0)
    lwc1 $f21, 0x1F4(a0)
    div.s $f22, $f0, $f1
    nop
    nop
    beqz v0, L00358BE0
    nop
    jal func_001F7DE0
    nop
    b L00358BFC
    swc1 $f0, 0x1F8(s2)
L00358BE0:
    lw t9, 0x1C(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lwc1 $f1, 0x1F8(s2)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x1F8(s2)
L00358BFC:
    lw t9, 0x1C(s2)
    lwc1 $f20, 0x1A8(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    lui v1, 0x4000
    lw v0, 0x1AC(s2)
    mtc1 v1, $f1
    nop
    mul.s $f1, $f1, $f20
    bltz v0, L00358C38
    mul.s $f1, $f1, $f0
    mtc1 v0, $f0
    b L00358C54
    cvt.s.w $f0, $f0
L00358C38:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00358C54:
    nop
    nop
    div.s $f5, $f1, $f0
    lui v0, 0x88
    lwc1 $f1, 0x1B0(s2)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L00358C9C
    lw v1, -0x3CCC(v0)
    adda.s $f0, $f20
    lui v0, 0x3F80
    abs.s $f1, $f1
    mtc1 v0, $f0
    nop
    sub.s $f0, $f0, $f1
    b L00358CA0
    madd.s $f4, $f20, $f0
L00358C9C:
    mul.s $f4, $f20, $f1
L00358CA0:
    mtc1 v1, $f0
    lui v0, 0x4000
    cvt.s.w $f2, $f0
    mtc1 zero, $f0
    lwc1 $f3, 0x1F8(s2)
    adda.s $f0, $f4
    mtc1 v0, $f1
    mul.s $f0, $f5, $f3
    madd.s $f0, $f0, $f2
    swc1 $f0, 0x1F4(s2)
    lwc1 $f0, 0x1A8(s2)
    lwc1 $f2, 0x1F4(s2)
    mul.s $f1, $f1, $f0
    c.le.s $f2, $f1
    bc1tl L00358DD0
    lwc1 $f12, 0x1A8(s2)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f2
    bc1tl L00358D08
    sub.s $f0, $f2, $f0
    cvt.w.s $f0, $f2
    mfc1 a2, $f0
    b L00358D20
    lui v0, 0x4F00
L00358D08:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, v0
    lui v0, 0x4F00
L00358D20:
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L00358D44
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L00358D5C
    divu a2, v1
L00358D44:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    divu a2, v1
L00358D5C:
    mfhi v0
    bltzl v0, L00358D74
    srl v1, v0, 1
    mtc1 v0, $f0
    b L00358D8C
    cvt.s.w $f0, $f0
L00358D74:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00358D8C:
    bltz a2, L00358DA0
    swc1 $f0, 0x1F4(s2)
    mtc1 a2, $f0
    b L00358DBC
    cvt.s.w $f0, $f0
L00358DA0:
    srl v1, a2, 1
    andi v0, a2, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00358DBC:
    sub.s $f1, $f2, $f0
    lwc1 $f0, 0x1F4(s2)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x1F4(s2)
    lwc1 $f12, 0x1A8(s2)
L00358DD0:
    jal func_00688688
    nop
    lui v1, 0x3FE0
    daddu a1, v0, zero
    jal func_00688B18
    dsll32 a0, v1, 0
    daddu s1, v0, zero
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f21
    bc1tl L00358E14
    sub.s $f0, $f21, $f0
    cvt.w.s $f0, $f21
    mfc1 s0, $f0
    b L00358E2C
    daddu a0, s1, zero
L00358E14:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    nop
    or s0, s0, v0
    daddu a0, s1, zero
L00358E2C:
    jal func_006891E0
    nop
    divu s0, v0
    lwc1 $f1, 0x1F4(s2)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    mflo s0
    bc1tl L00358E68
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 s3, $f0
    b L00358E80
    daddu a0, s1, zero
L00358E68:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 s3, $f0
    nop
    or s3, s3, v0
    daddu a0, s1, zero
L00358E80:
    jal func_006891E0
    nop
    divu s3, v0
    mflo v1
    beqz s0, L00358EA4
    nop
    addiu v0, zero, 0x2
    bnel s0, v0, L00358EBC
    daddu a0, s2, zero
L00358EA4:
    beq s0, v1, L00358EB8
    nop
    daddu a0, s2, zero
    jal func_00359650
    addiu a1, zero, 0x2
L00358EB8:
    daddu a0, s2, zero
L00358EBC:
    jal func_003589D0
    nop
    mov.s $f20, $f0
    addiu a0, sp, 0xA0
    jal func_001F9D00
    addiu a1, s2, 0xC0
    jal func_001F8060
    daddu a0, s2, zero
    daddu a0, v0, zero
    jal func_001F7560
    addiu a1, sp, 0x60
    addiu a0, s2, 0xC0
    jal func_001FA490
    addiu a1, sp, 0x60
    lwc1 $f1, -0x7F10(gp)
    addiu a0, s2, 0xC0
    lwc1 $f0, 0x1B4(s2)
    jal func_001F9F90
    mul.s $f12, $f1, $f0
    sub.s $f1, $f20, $f22
    addiu a0, s2, 0xC0
    lwc1 $f0, -0x7F10(gp)
    jal func_001FA020
    mul.s $f12, $f0, $f1
    addiu a0, s2, 0xC0
    jal func_001F9D70
    addiu a1, sp, 0xA0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xAC(sp)
    ld ra, 0x50(sp)
    lwc1 $f22, 0x8(sp)
    lq s3, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

