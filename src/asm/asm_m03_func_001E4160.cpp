/* ASM FALLBACK: C attempts left c.eq.s operand order reversed */
#include "common.h"
extern "C" void func_00167510(void);
extern "C" void func_001856C0(void);
extern "C" void func_00193130(void);
#pragma schedule off
extern "C" asm void func_001E4160(void) {
    addiu sp, sp, -0x30
    addiu a3, zero, 0x131
    sd ra, 0x10(sp)
    addiu a1, sp, 0x2C
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    lw a0, 0x114(a0)
    jal func_00167510
    addiu a2, sp, 0x28
    beql v0, zero, L001E41F0
    lbu v0, -0x5030(gp)
    jal func_00193130
    lw a0, 0x2C(sp)
    bltzl v0, L001E41AC
    srl v1, v0, 1
    mtc1 v0, $f0
    b L001E41C4
    cvt.s.w $f2, $f0
    srl v1, v0, 1
L001E41AC:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L001E41C4:
    lwc1 $f1, 0x28(sp)
    mtc1 zero, $f0
    nop
    mul.s $f1, $f1, $f2
    c.eq.s $f1, $f0
    bc1f L001E41F0
    addiu v0, zero, 0x1
    daddu v0, zero, zero
    b L001E41F4
    andi v0, v0, 0xFF
    lbu v0, -0x5030(gp)
L001E41F0:
    andi v0, v0, 0xFF
L001E41F4:
    beql v0, zero, L001E4260
    daddu v0, zero, zero
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x3C
    beql v0, zero, L001E4230
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x14
    beqz v0, L001E425C
    nop
    b L001E4260
    addiu v0, zero, 0x1
    daddu a0, s0, zero
L001E4230:
    jal func_001856C0
    addiu a1, zero, 0x14
    beqz v0, L001E425C
    nop
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x3D
    beqz v0, L001E425C
    nop
    b L001E4260
    addiu v0, zero, 0x1
L001E425C:
    daddu v0, zero, zero
L001E4260:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

