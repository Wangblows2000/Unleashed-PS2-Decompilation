/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_00163F10(void);
extern "C" void func_00164070(void);
extern "C" void func_00164080(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016E010(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0016E3B0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00182E50(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_001835D0(void);
extern "C" void func_001843F0(void);
extern "C" void func_001856C0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
#pragma schedule off
extern "C" asm void func_00178130(void) {
    addiu sp, sp, -0x120
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    jal func_00182E50
    daddu a0, s0, zero
    beql v0, zero, L001781E0
    daddu a0, s0, zero
    lw a1, -0x73F0(gp)
    jal func_000DCC90
    addiu a0, sp, 0x100
    daddu a1, s1, zero
    addiu a0, sp, 0xF8
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x100
    lw s0, 0xFC(sp)
    beql s0, zero, L001781D0
    addiu a0, sp, 0x100
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001781CC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001781CC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001781CC:
    addiu a0, sp, 0x100
L001781D0:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L001784D4
    ld ra, 0x30(sp)
L001781E0:
    jal func_0016E010
    addiu a1, zero, 0x1
    beql v0, zero, L001781FC
    lbu v1, 0x6E(s1)
    jal func_001843F0
    daddu a0, s0, zero
    lbu v1, 0x6E(s1)
L001781FC:
    bnel v1, zero, L00178350
    lbu v1, 0x6C(s1)
    lbu v1, 0x6D(s1)
    bnel v1, zero, L00178268
    lbu v1, 0x6D(s1)
    addiu a0, sp, 0xC0
    jal func_00183250
    daddu a1, s0, zero
    addiu a0, sp, 0xB0
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0xC0
    jal func_001F9300
    addiu a1, sp, 0xB0
    mtc1 zero, $f1
    lui v1, 0x85
    c.le.s $f0, $f1
    addiu v1, v1, -0x5D40
    sw v1, 0xBC(sp)
    bc1f L00178264
    sw v1, 0xCC(sp)
    addiu v0, zero, 0x1
    daddu a0, s1, zero
    jal func_00164080
    sb v0, 0x6D(s1)
    swc1 $f0, 0x74(s1)
L00178264:
    lbu v1, 0x6D(s1)
L00178268:
    beqz v1, L0017834C
    nop
    addiu a0, sp, 0xA0
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0xE0
    jal func_001F93C0
    addiu a1, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    jal func_00183250
    sw v0, 0xAC(sp)
    addiu a0, sp, 0x90
    jal func_00183250
    daddu a1, s0, zero
    addiu a0, sp, 0x90
    jal func_001F9300
    addiu a1, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xE0
    mov.s $f12, $f0
    jal func_0016F6D0
    sw v0, 0x9C(sp)
    addiu a0, sp, 0x70
    addiu a1, sp, 0xD0
    jal func_000ED2F0
    addiu a2, sp, 0x80
    addiu a0, sp, 0x60
    addiu a1, sp, 0xD0
    jal func_000DB420
    addiu a2, sp, 0x70
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xD0
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    jal func_001832D0
    sw v0, 0x8C(sp)
    jal func_00164080
    daddu a0, s1, zero
    lwc1 $f2, 0x74(s1)
    lwc1 $f1, -0x7DA4(gp)
    sub.s $f0, $f0, $f2
    c.le.s $f0, $f1
    bc1t L0017833C
    nop
    addiu v1, zero, 0x1
    sb v1, 0x6E(s1)
L0017833C:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xDC(sp)
    sw v1, 0xEC(sp)
L0017834C:
    lbu v1, 0x6C(s1)
L00178350:
    beql v1, zero, L0017844C
    lbu v1, 0x6C(s1)
    addiu a0, sp, 0x50
    jal func_00183250
    daddu a1, s0, zero
    addiu a0, sp, 0x40
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x50
    jal func_001F9300
    addiu a1, sp, 0x40
    lui v0, 0x85
    addiu a1, sp, 0x11C
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x118
    sw v0, 0x4C(sp)
    mov.s $f20, $f0
    sw v0, 0x5C(sp)
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0x1C
    beql v0, zero, L001783BC
    lwc1 $f0, -0x5134(gp)
    jal func_00167660
    lw a0, 0x11C(sp)
    lwc1 $f1, 0x118(sp)
    mul.s $f0, $f1, $f0
L001783BC:
    c.lt.s $f20, $f0
    bc1f L00178448
    nop
    jal func_0016E3B0
    daddu a0, s0, zero
    lui v1, 0x40B0
    mtc1 v1, $f1
    nop
    c.le.s $f1, $f0
    bc1f L00178400
    nop
    lui v1, 0x40E0
    mtc1 v1, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L00178430
    daddu a0, s0, zero
L00178400:
    mtc1 zero, $f1
    nop
    c.le.s $f1, $f0
    bc1f L00178448
    nop
    lui v1, 0x3F00
    mtc1 v1, $f1
    nop
    c.le.s $f0, $f1
    bc1f L00178448
    nop
    daddu a0, s0, zero
L00178430:
    jal func_0016E2C0
    addiu a1, zero, 0x6
    daddu a0, s1, zero
    jal func_00164080
    sb zero, 0x6C(s1)
    swc1 $f0, 0x78(s1)
L00178448:
    lbu v1, 0x6C(s1)
L0017844C:
    bnez v1, L001784D0
    nop
    lbu v1, 0x6F(s1)
    bnez v1, L001784D0
    nop
    lw a0, 0x114(s0)
    addiu a1, sp, 0x114
    addiu a2, sp, 0x110
    jal func_00167510
    addiu a3, zero, 0x6D
    beql v0, zero, L0017848C
    lwc1 $f20, -0x5134(gp)
    jal func_00167660
    lw a0, 0x114(sp)
    lwc1 $f1, 0x110(sp)
    mul.s $f20, $f1, $f0
L0017848C:
    jal func_00164080
    daddu a0, s1, zero
    lwc1 $f1, 0x78(s1)
    sub.s $f0, $f0, $f1
    c.le.s $f0, $f20
    bc1t L001784D0
    nop
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x28
    bnel v0, zero, L001784CC
    addiu v1, zero, 0x1
    daddu a0, s0, zero
    jal func_0016E2C0
    addiu a1, zero, 0x7
    addiu v1, zero, 0x1
L001784CC:
    sb v1, 0x6F(s1)
L001784D0:
    ld ra, 0x30(sp)
L001784D4:
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

