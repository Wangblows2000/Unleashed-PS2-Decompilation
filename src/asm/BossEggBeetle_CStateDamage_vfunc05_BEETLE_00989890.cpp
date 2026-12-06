/* ASM FALLBACK: C attempts did not reproduce the original (dead delay-slot duplicates at shared if/else blocks) */
#include "common.h"
extern "C" void func_001620C0(void);
extern "C" void func_00447460(void);
extern "C" void func_00447520(void);
extern "C" void func_00447FE0(void);
extern "C" void func_0098D2F0(void);
extern "C" void func_0098F3A0(void);
#pragma schedule off
extern "C" asm void BossEggBeetle_CStateDamage_vfunc05_BEETLE(void) {
    addiu sp, sp, -0x80
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, 0x5C(a0)
    lw v1, 0xD6C(v0)
    bnez v1, L009898CC
    daddu s0, a0, zero
    lw a0, 0x64(s0)
    mtc1 zero, $f12
    addiu a1, zero, 0x1
    jal func_00447FE0
    daddu a2, zero, zero
    b L009898F0
    lw v0, 0x5C(s0)
L009898CC:
    addiu v0, zero, 0x1
    bne v1, v0, L009898EC
    nop
    lw a0, 0x64(s0)
    mtc1 zero, $f12
    addiu a1, zero, 0x6
    jal func_00447FE0
    daddu a2, zero, zero
L009898EC:
    lw v0, 0x5C(s0)
L009898F0:
    lwc1 $f0, -0x787C(gp)
    lwc1 $f1, 0xD7C(v0)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0xD7C(v0)
    lw a0, 0x5C(s0)
    lw t9, 0x1C(a0)
    lw t9, 0x78(t9)
    jalr ra, t9
    nop
    beql v0, zero, L00989B14
    lw v1, 0x5C(s0)
    lw v1, 0x5C(s0)
    lw a0, 0xD6C(v1)
    bnel a0, zero, L00989A60
    addiu v1, zero, 0x1
    lw v0, 0xDA0(v1)
    bnez v0, L009899D4
    addiu a0, v1, 0xDA0
    addiu v0, zero, -0x1
    lui a1, 0x99
    sw v0, 0x0(a0)
    addiu v1, zero, 0x2
    lw v0, 0x5C(s0)
    addiu a0, sp, 0x70
    addiu a1, a1, 0x7958
    jal func_0098D2F0
    sw v1, 0xD70(v0)
    lw v0, 0x5C(s0)
    mtc1 zero, $f12
    addiu a0, sp, 0x68
    addiu a2, sp, 0x70
    jal func_001620C0
    addiu a1, v0, 0x9DC
    lw s1, 0x6C(sp)
    beql s1, zero, L009899C4
    addiu a0, sp, 0x70
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L009899C0
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L009899C0
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L009899C0:
    addiu a0, sp, 0x70
L009899C4:
    jal func_0098F3A0
    addiu a1, zero, -0x1
    b L00989AEC
    lw a0, 0x5C(s0)
L009899D4:
    lui a1, 0x99
    addiu a0, sp, 0x58
    jal func_0098D2F0
    addiu a1, a1, 0x7938
    lw v0, 0x5C(s0)
    mtc1 zero, $f12
    addiu a0, sp, 0x50
    addiu a2, sp, 0x58
    jal func_001620C0
    addiu a1, v0, 0x9DC
    lw s1, 0x54(sp)
    beql s1, zero, L00989A4C
    addiu a0, sp, 0x58
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00989A48
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00989A48
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00989A48:
    addiu a0, sp, 0x58
L00989A4C:
    jal func_0098F3A0
    addiu a1, zero, -0x1
    b L00989AE8
    nop
    addiu v1, zero, 0x1
L00989A60:
    bne a0, v1, L00989AE8
    nop
    lui a1, 0x99
    addiu a0, sp, 0x40
    jal func_0098D2F0
    addiu a1, a1, 0x7958
    lw v0, 0x5C(s0)
    mtc1 zero, $f12
    addiu a0, sp, 0x38
    addiu a2, sp, 0x40
    jal func_001620C0
    addiu a1, v0, 0x9DC
    lw s1, 0x3C(sp)
    beql s1, zero, L00989AE0
    addiu a0, sp, 0x40
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00989ADC
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00989ADC
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00989ADC:
    addiu a0, sp, 0x40
L00989AE0:
    jal func_0098F3A0
    addiu a1, zero, -0x1
L00989AE8:
    lw a0, 0x5C(s0)
L00989AEC:
    addiu v1, zero, -0x1
    addiu a1, a0, 0xDA0
    lw a0, 0xDA0(a0)
    bnel a0, v1, L00989B44
    ld ra, 0x20(sp)
    addiu v1, zero, -0x2
    sw v1, 0x0(a1)
    b L00989B40
    nop
    lw v1, 0x5C(s0)
L00989B14:
    lw v0, 0xD6C(v1)
    bnel v0, zero, L00989B38
    lw a0, 0x64(s0)
    lwc1 $f12, 0xD7C(v1)
    jal func_00447460
    lw a0, 0x64(s0)
    b L00989B40
    nop
    lw a0, 0x64(s0)
L00989B38:
    jal func_00447520
    lwc1 $f12, 0xD7C(v1)
L00989B40:
    ld ra, 0x20(sp)
L00989B44:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

