/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_002A37F0(void);
extern "C" void func_002A3DA0(void);
extern "C" void func_002A46F0(void);
extern "C" void func_002A4E10(void);
#pragma schedule off
extern "C" asm void CNutsDarkGaiaEye_vfunc00(void) {
    addiu sp, sp, -0x90
    lui t0, 0x81
    sd ra, 0x70(sp)
    lui v0, 0x76
    sq s6, 0x60(sp)
    mtc1 zero, $f12
    sq s5, 0x50(sp)
    daddu a3, zero, zero
    sq s4, 0x40(sp)
    addiu t0, t0, 0x3F68
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lwc1 $f2, 0x7AC8(v0)
    daddu s0, a1, zero
    lui v0, 0x76
    lwc1 $f1, 0x7ACC(v0)
    swc1 $f2, 0x80(sp)
    lui v0, 0x76
    lwc1 $f0, 0x7AD0(v0)
    swc1 $f1, 0x84(sp)
    lw v0, 0xB4(a0)
    swc1 $f0, 0x88(sp)
    sll v0, v0, 2
    addu v0, v0, sp
    lw s3, 0x80(v0)
    jal func_002A37F0
    daddu a2, s3, zero
    lui v0, 0x4270
    lui t0, 0x81
    swc1 $f0, 0xDC(s1)
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x3F78
    lui v0, 0x42B4
    lui t0, 0x81
    swc1 $f0, 0xE0(s1)
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x3F88
    lui t0, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0xE4(s1)
    daddu a1, s0, zero
    mtc1 zero, $f12
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x3F98
    lui v0, 0x41A0
    lui t0, 0x81
    swc1 $f0, 0xE8(s1)
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x3FA8
    lui v0, 0x41A0
    lui t0, 0x81
    swc1 $f0, 0xEC(s1)
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x3FB8
    lui v0, 0x3FC0
    lui t0, 0x81
    swc1 $f0, 0xF0(s1)
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x3FC8
    lwc1 $f12, -0x7E1C(gp)
    lui t0, 0x81
    swc1 $f0, 0xF4(s1)
    daddu a0, s1, zero
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x3FE0
    lwc1 $f12, -0x7EC0(gp)
    lui t0, 0x81
    swc1 $f0, 0xF8(s1)
    daddu a0, s1, zero
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x3FF8
    lwc1 $f12, -0x7DE4(gp)
    lui t0, 0x81
    swc1 $f0, 0xFC(s1)
    daddu a0, s1, zero
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x4008
    lwc1 $f12, -0x7DE0(gp)
    lui t0, 0x81
    swc1 $f0, 0xC8(s1)
    daddu a0, s1, zero
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x4018
    lui v0, 0x42A0
    lui t0, 0x81
    swc1 $f0, 0xCC(s1)
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x4030
    lui v0, 0x428C
    lui t0, 0x81
    swc1 $f0, 0xD0(s1)
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x4050
    lwc1 $f12, -0x7DA4(gp)
    lui t0, 0x81
    swc1 $f0, 0xD4(s1)
    daddu a0, s1, zero
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x4070
    lui v0, 0x4220
    lui t0, 0x81
    swc1 $f0, 0xD8(s1)
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x4088
    lui v0, 0x4000
    lui t0, 0x81
    swc1 $f0, 0xB8(s1)
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x4098
    lui t0, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0xBC(s1)
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    addiu t0, t0, 0x40A8
    jal func_002A46F0
    addiu t1, zero, 0x7
    sw v0, 0xC0(s1)
    lui t0, 0x81
    lui v0, 0x3F00
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    jal func_002A37F0
    addiu t0, t0, 0x40B8
    lui t0, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0xC4(s1)
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    addiu t0, t0, 0x40C8
    jal func_002A46F0
    addiu t1, zero, 0x1
    lui t0, 0x81
    sw v0, 0xC(s1)
    daddu a0, s1, zero
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, zero, zero
    addiu t0, t0, 0x40D8
    jal func_002A46F0
    addiu t1, zero, 0x1
    sw v0, 0x10(s1)
    b L004E1F3C
    daddu s4, zero, zero
L004E1EA8:
    daddu s5, zero, zero
    addu v1, v1, s4
    sll v1, v1, 3
    b L004E1F28
    addu s6, s1, v1
L004E1EBC:
    lui t0, 0x81
    lui t2, 0x81
    daddu a0, s1, zero
    addu s2, s6, v0
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, s4, zero
    addiu t0, t0, 0x40E8
    daddu t1, s5, zero
    addiu t2, t2, 0x40F8
    jal func_002A4E10
    addiu t3, zero, 0x63
    sw v0, 0x14(s2)
    lui t0, 0x81
    lui v0, 0x42C6
    lui t2, 0x81
    mtc1 v0, $f12
    daddu a0, s1, zero
    daddu a1, s0, zero
    daddu a2, s3, zero
    daddu a3, s4, zero
    addiu t0, t0, 0x40E8
    daddu t1, s5, zero
    jal func_002A3DA0
    addiu t2, t2, 0x4108
    swc1 $f0, 0x18(s2)
    addiu s5, s5, 0x1
L004E1F28:
    lw v1, 0xC(s1)
    sltu v1, s5, v1
    bnel v1, zero, L004E1EBC
    sll v0, s5, 3
    addiu s4, s4, 0x1
L004E1F3C:
    lw v1, 0x10(s1)
    sltu v1, s4, v1
    bnel v1, zero, L004E1EA8
    sll v1, s4, 2
    ld ra, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on
/* CNutsDarkGaiaEye_vfunc00 was func_004E1B50 (address 0x004E1B50); evidence: analysis/naming/names.csv */
