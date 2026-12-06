/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001ED790(void);
extern "C" void func_00218A70(void);
extern "C" void CockpitHud_PlayVitalMpOpen(void);
extern "C" void CockpitHud_PlayVitalMpDamage(void);
extern "C" void func_003A4260(void);
extern "C" void func_003A4430(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_003A45B0(void) {
    addiu sp, sp, -0xE0
    daddu a1, zero, zero
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    lw a0, -0x5028(gp)
    jal func_001ED790
    daddu a2, zero, zero
    daddu a0, v0, zero
    beql a0, zero, L003A4884
    ld ra, 0x70(sp)
    lui v0, 0x85
    sw zero, 0xB0(sp)
    addiu v0, v0, 0x6348
    sw v0, 0xBC(sp)
    lw t9, 0x1C(a0)
    lw t9, 0x13C(t9)
    jalr ra, t9
    addiu a1, sp, 0xB0
    lw v1, 0x50(s0)
    lwc1 $f2, 0xC8(sp)
    lbu v0, -0x6360(gp)
    lwc1 $f1, 0xC4(sp)
    lwc1 $f0, 0xC0(sp)
    beqz v0, L003A4654
    addiu v1, v1, 0xC38
    div.s $f1, $f1, $f2
    lui v0, 0x42C8
    swc1 $f0, 0x0(v1)
    mtc1 v0, $f0
    nop
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x4(v1)
    b L003A4660
    swc1 $f2, 0x8(v1)
L003A4654:
    swc1 $f0, 0x0(v1)
    swc1 $f1, 0x4(v1)
    swc1 $f2, 0x8(v1)
L003A4660:
    lw a0, 0x50(s0)
    lw v1, 0xCC(sp)
    lbu v0, -0x4B18(gp)
    lw s2, 0xB90(a0)
    lbu s6, 0xBA4(a0)
    beqz v0, L003A4688
    sw v1, 0xB90(a0)
    lw v1, -0x4B14(gp)
    lw v0, 0x50(s0)
    sw v1, 0xB90(v0)
L003A4688:
    lw v1, 0x50(s0)
    addiu v0, zero, 0xB
    lw v1, 0xA4C(v1)
    beql v1, v0, L003A47EC
    lwc1 $f0, 0xD0(sp)
    lui v1, 0x76
    lui v0, 0x76
    lwc1 $f0, 0x1580(v1)
    daddu s4, zero, zero
    lwc1 $f2, 0x1584(v0)
    lui v1, 0x76
    swc1 $f0, 0x80(sp)
    lui v0, 0x76
    lwc1 $f1, 0x1588(v1)
    swc1 $f2, 0x84(sp)
    lwc1 $f0, 0x158C(v0)
    swc1 $f1, 0x88(sp)
    swc1 $f0, 0x8C(sp)
L003A46D0:
    b L003A4730
    daddu s3, zero, zero
L003A46D8:
    addiu a2, s4, 0x1
    addiu a0, sp, 0x90
    jal func_00681230
    addiu a1, a1, 0x4A0
    lw v1, 0x50(s0)
    lw v0, 0xB8C(v1)
    addiu v0, v0, 0x1
    sltu at, v0, s4
    bnel at, zero, L003A471C
    lw a0, 0x86C(v1)
    lw a0, 0x86C(v1)
    daddu a1, s1, zero
    addiu a2, sp, 0x90
    jal func_00218A70
    addiu a3, zero, 0x3
    b L003A4730
    addiu s3, s3, 0x1
L003A471C:
    daddu a1, s1, zero
    addiu a2, sp, 0x90
    jal func_00218A70
    daddu a3, zero, zero
    addiu s3, s3, 0x1
L003A4730:
    sll v0, s3, 2
    addu v0, v0, sp
    lw s1, 0x80(v0)
    bnel s1, zero, L003A46D8
    lui a1, 0x7F
    addiu s4, s4, 0x1
    sltiu v0, s4, 0x6
    bnez v0, L003A46D0
    nop
    lw v0, 0x50(s0)
    daddu s5, zero, zero
    lw v0, 0xB90(v0)
    b L003A47DC
    addiu s1, v0, 0x1
L003A4768:
    b L003A47C4
    daddu s4, zero, zero
L003A4770:
    addiu a2, s5, 0x1
    addiu a0, sp, 0x90
    jal func_00681230
    addiu a1, a1, 0x4A0
    addiu v0, s5, 0x1
    bnel s1, v0, L003A47AC
    lw v0, 0x50(s0)
    lw v0, 0x50(s0)
    daddu a1, s3, zero
    addiu a2, sp, 0x90
    lw a0, 0x86C(v0)
    jal func_00218A70
    addiu a3, zero, 0x2
    b L003A47C4
    addiu s4, s4, 0x1
L003A47AC:
    daddu a1, s3, zero
    addiu a2, sp, 0x90
    lw a0, 0x86C(v0)
    jal func_00218A70
    addiu a3, zero, 0x1
    addiu s4, s4, 0x1
L003A47C4:
    sll v0, s4, 2
    addu v0, v0, sp
    lw s3, 0x80(v0)
    bnel s3, zero, L003A4770
    lui a1, 0x7F
    addiu s5, s5, 0x1
L003A47DC:
    sltu v0, s5, s1
    bnez v0, L003A4768
    nop
    lwc1 $f0, 0xD0(sp)
L003A47EC:
    lw v1, 0x50(s0)
    andi v0, s6, 0xFF
    swc1 $f0, 0xB9C(v1)
    lwc1 $f0, 0xD4(sp)
    lw v1, 0x50(s0)
    swc1 $f0, 0xBA0(v1)
    lw a0, 0xD8(sp)
    lw v1, 0x50(s0)
    sltu a0, zero, a0
    sb a0, 0xBA4(v1)
    lw a0, 0x50(s0)
    lbu v1, 0xBA4(a0)
    beql v0, v1, L003A4838
    lw a0, 0x50(s0)
    beqz v1, L003A4834
    nop
    jal func_003A4260
    nop
L003A4834:
    lw a0, 0x50(s0)
L003A4838:
    lw v0, 0xB90(a0)
    beql s2, v0, L003A486C
    lw a0, 0x50(s0)
    sltu at, s2, v0
    beqz at, L003A4860
    nop
    jal CockpitHud_PlayVitalMpOpen
    nop
    b L003A4868
    nop
L003A4860:
    jal CockpitHud_PlayVitalMpDamage
    nop
L003A4868:
    lw a0, 0x50(s0)
L003A486C:
    jal func_003A4430
    nop
    lui v1, 0x85
    addiu v1, v1, -0x59D0
    sw v1, 0xBC(sp)
    ld ra, 0x70(sp)
L003A4884:
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

