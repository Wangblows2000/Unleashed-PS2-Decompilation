/* ASM FALLBACK: C attempts did not reproduce the original (struct return sets v0=0; register allocation) */
#include "common.h"
extern "C" void func_000ED300(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016E880(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_0018AC00(void);
extern "C" void func_0018AE20(void);
extern "C" void func_0018AE30(void);
extern "C" void func_0018B0B0(void);
extern "C" void func_0018B3B0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93B0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
#pragma schedule off
extern "C" asm void func_0018A850(void) {
    addiu sp, sp, -0xE0
    lui v0, 0x85
    sd ra, 0x40(sp)
    addiu v0, v0, -0x5D40
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f21, 0x4(sp)
    daddu s0, a2, zero
    swc1 $f20, 0x0(sp)
    addiu a0, sp, 0xC0
    jal func_001F94C0
    sw v0, 0xCC(sp)
    daddu a0, s2, zero
    jal func_0016E880
    addiu a1, sp, 0xC0
    jal func_0018AE20
    daddu a0, s2, zero
    mov.s $f21, $f0
    daddu a0, s2, zero
    daddu a1, s0, zero
    jal func_0018AC00
    mov.s $f12, $f21
    lbu v0, 0x3CC(s2)
    beql v0, zero, L0018A9C4
    daddu a0, s2, zero
    lw a0, 0x114(s2)
    addiu a1, sp, 0xDC
    addiu a2, sp, 0xD8
    jal func_00167510
    addiu a3, zero, 0x48
    beql v0, zero, L0018A8EC
    lwc1 $f12, -0x5124(gp)
    jal func_00167660
    lw a0, 0xDC(sp)
    lwc1 $f1, 0xD8(sp)
    mul.s $f12, $f1, $f0
L0018A8EC:
    jal func_0018B3B0
    daddu a0, s2, zero
    mul.s $f20, $f21, $f0
    jal func_001F93B0
    daddu a0, s0, zero
    mul.s $f1, $f20, $f20
    c.lt.s $f0, $f1
    bc1fl L0018A940
    addiu a0, sp, 0x70
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    daddu a0, s1, zero
    sw v0, 0xC(s1)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    b L0018AB3C
    sw v1, 0xCC(sp)
L0018A940:
    jal func_001F93C0
    daddu a1, s0, zero
    lw a0, 0x114(s2)
    addiu a1, sp, 0xD4
    addiu a2, sp, 0xD0
    jal func_00167510
    addiu a3, zero, 0x48
    beql v0, zero, L0018A974
    lwc1 $f12, -0x5124(gp)
    jal func_00167660
    lw a0, 0xD4(sp)
    lwc1 $f1, 0xD0(sp)
    mul.s $f12, $f1, $f0
L0018A974:
    jal func_0018B3B0
    daddu a0, s2, zero
    neg.s $f0, $f0
    addiu a0, sp, 0xB0
    mul.s $f12, $f21, $f0
    jal func_0016F6E0
    addiu a1, sp, 0x70
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    addiu a2, sp, 0xB0
    jal func_000ED300
    sw v0, 0x7C(sp)
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0xBC(sp)
    b L0018AB3C
    sw v1, 0xCC(sp)
L0018A9C4:
    jal func_0018AE30
    nop
    mul.s $f20, $f21, $f0
    jal func_001F93B0
    daddu a0, s0, zero
    mul.s $f1, $f20, $f20
    c.lt.s $f0, $f1
    bc1fl L0018AA7C
    addiu a0, sp, 0x60
    jal func_001F93B0
    addiu a0, sp, 0xC0
    lwc1 $f1, -0x7EC8(gp)
    c.le.s $f0, $f1
    bc1tl L0018AA50
    lui v0, 0x85
    addiu a0, sp, 0xA0
    jal func_001F93C0
    addiu a1, sp, 0xC0
    daddu a0, s0, zero
    jal func_001F9300
    addiu a1, sp, 0xA0
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L0018AA2C
    mov.s $f12, $f0
L0018AA2C:
    daddu a0, s1, zero
    jal func_0016F6E0
    addiu a1, sp, 0xA0
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0xAC(sp)
    b L0018AB3C
    sw v1, 0xCC(sp)
L0018AA50:
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    daddu a0, s1, zero
    sw v0, 0xC(s1)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    b L0018AB3C
    sw v1, 0xCC(sp)
L0018AA7C:
    jal func_001F93C0
    daddu a1, s0, zero
    jal func_0018B0B0
    daddu a0, s2, zero
    neg.s $f0, $f0
    addiu a0, sp, 0x90
    mul.s $f12, $f21, $f0
    jal func_0016F6E0
    addiu a1, sp, 0x60
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    jal func_001F93B0
    sw v0, 0x6C(sp)
    lwc1 $f1, -0x7EC8(gp)
    c.le.s $f0, $f1
    bc1tl L0018AB1C
    daddu a0, s1, zero
    addiu a0, sp, 0x80
    jal func_001F93C0
    addiu a1, sp, 0xC0
    addiu a0, sp, 0x90
    jal func_001F9300
    addiu a1, sp, 0x80
    mtc1 zero, $f12
    nop
    c.lt.s $f12, $f0
    bc1fl L0018AAF0
    mov.s $f12, $f0
L0018AAF0:
    addiu a0, sp, 0x50
    jal func_0016F6E0
    addiu a1, sp, 0x80
    addiu a0, sp, 0x90
    jal func_001F92F0
    addiu a1, sp, 0x50
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    sw v0, 0x8C(sp)
    daddu a0, s1, zero
L0018AB1C:
    daddu a1, s0, zero
    jal func_000ED300
    addiu a2, sp, 0x90
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x9C(sp)
    sw v1, 0xCC(sp)
L0018AB3C:
    ld ra, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

