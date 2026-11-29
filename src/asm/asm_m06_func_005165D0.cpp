/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_005157C0(void);
extern "C" void func_005160C0(void);
extern "C" void func_00516800(void);
extern "C" void func_00516C70(void);
#pragma schedule off
extern "C" asm void func_005165D0(void) {
    addiu sp, sp, -0x60
    sll v1, a2, 2
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a3, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    addu s1, a0, v1
    swc1 $f20, 0x0(sp)
    sll v1, a2, 3
    sw a0, -0x4360(gp)
    addu v1, v1, a2
    sw a1, -0x435C(gp)
    sll v1, v1, 4
    lw a0, 0x0(s1)
    addu s0, a1, v1
    andi v1, a0, 0x401
    bnez v1, L005167DC
    daddu s2, t0, zero
    lw v1, 0x0(s0)
    andi v1, v1, 0x10
    beql v1, zero, L0051663C
    lw a1, 0x0(s0)
    ori v1, a0, 0x1
    sw v1, 0x0(s1)
    lw a1, 0x0(s0)
L0051663C:
    andi v1, a1, 0x20
    beqz v1, L00516674
    nop
    lw a0, 0x0(s1)
    addiu v1, zero, -0x1
    ori a0, a0, 0x1
    sw a0, 0x0(s1)
    lh a0, 0x8(s0)
    beql a0, v1, L005167E0
    ld ra, 0x50(sp)
    jal func_00516800
    addiu a1, zero, 0x1
    b L005167DC
    nop
L00516674:
    beqz s2, L005167DC
    nop
    lh a0, 0x4(s0)
    addiu v1, zero, -0x1
    bnel a0, v1, L0051669C
    lui v1, 0x20
    andi v1, s2, 0x8
    beqz v1, L005167DC
    nop
    lui v1, 0x20
L0051669C:
    and v1, a1, v1
    beql v1, zero, L005166F0
    andi v1, s2, 0x10
    lui v1, 0x40
    and v1, a1, v1
    bnez v1, L005166EC
    nop
    andi v1, s2, 0x20
    bnez v1, L005166EC
    nop
    lwc1 $f12, 0x84(s0)
    daddu a1, s3, zero
    lwc1 $f13, 0x88(s0)
    lwc1 $f14, 0x8C(s0)
    jal func_005157C0
    addiu a0, s0, 0x70
    lw v1, 0x0(s1)
    or v1, v1, v0
    b L00516788
    sw v1, 0x0(s1)
L005166EC:
    andi v1, s2, 0x10
L005166F0:
    beql v1, zero, L0051674C
    lwc1 $f1, 0x7C(s0)
    lwc1 $f20, 0x7C(s0)
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f20
    bc1fl L0051671C
    daddu a0, s3, zero
    b L00516738
    daddu a0, zero, zero
    daddu a0, s3, zero
L0051671C:
    jal func_00516C70
    nop
    mul.s $f12, $f20, $f0
    daddu a1, s3, zero
    jal func_005160C0
    addiu a0, s0, 0x70
    daddu a0, v0, zero
L00516738:
    lw v1, 0x0(s1)
    or v1, v1, a0
    b L00516788
    sw v1, 0x0(s1)
    lwc1 $f1, 0x7C(s0)
L0051674C:
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f1
    bc1fl L0051676C
    mul.s $f12, $f1, $f12
    b L0051677C
    daddu a0, zero, zero
    mul.s $f12, $f1, $f12
L0051676C:
    daddu a1, s3, zero
    jal func_005160C0
    addiu a0, s0, 0x70
    daddu a0, v0, zero
L0051677C:
    lw v1, 0x0(s1)
    or v1, v1, a0
    sw v1, 0x0(s1)
L00516788:
    lw a0, 0x0(s1)
    andi v1, a0, 0x10
    beqz v1, L005167DC
    nop
    andi v1, s2, 0x2
    beql v1, zero, L005167B4
    ori v1, a0, 0x1
    ori v1, a0, 0x400
    b L005167B8
    sw v1, 0x0(s1)
    ori v1, a0, 0x1
L005167B4:
    sw v1, 0x0(s1)
L005167B8:
    andi v1, s2, 0x8
    beqz v1, L005167DC
    nop
    lh a0, 0x8(s0)
    addiu v1, zero, -0x1
    beq a0, v1, L005167DC
    nop
    jal func_00516800
    lw a1, 0x0(s1)
L005167DC:
    ld ra, 0x50(sp)
L005167E0:
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

