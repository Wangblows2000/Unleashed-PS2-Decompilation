/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_0017D1C0(void);
extern "C" void func_0017D800(void);
extern "C" void func_0017D850(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_0017D370(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    beqz s1, L0017D738
    daddu s0, a3, zero
    lui at, 0x1000
    sltu at, s1, at
    beqz at, L0017D3DC
    nop
    lui v1, 0xFFF
    lw a0, 0x4(s3)
    ori v1, v1, 0xFFFF
    subu v1, v1, s1
    sltu at, v1, a0
    beql at, zero, L0017D400
    lw a1, 0x4(s3)
L0017D3DC:
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x6D0
    jal func_0067B560
    nop
    lw a1, 0x4(s3)
L0017D400:
    lw v1, 0x0(s3)
    addu a0, a1, s1
    sltu at, v1, a0
    bnel at, zero, L0017D5A0
    sw zero, 0xA0(sp)
    lw v1, 0x8(s3)
    sll a0, a1, 4
    addu s4, v1, a0
    subu v1, s4, s2
    bgez v1, L0017D434
    sra s7, v1, 4
    addiu v1, v1, 0xF
    sra s7, v1, 4
L0017D434:
    sltu at, s7, s1
    beql at, zero, L0017D4D0
    sll fp, s1, 4
    b L0017D478
    daddu s5, s4, zero
L0017D448:
    beql s5, zero, L0017D468
    lw v1, 0x4(s3)
    lwc1 $f0, 0x0(s0)
    addiu a0, s5, 0x4
    addiu a1, s0, 0x4
    jal func_0017D850
    swc1 $f0, 0x0(s5)
    lw v1, 0x4(s3)
L0017D468:
    addiu s5, s5, 0x10
    addiu s1, s1, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s3)
L0017D478:
    sltu at, s7, s1
    bnez at, L0017D448
    nop
    b L0017D4BC
    daddu s6, s2, zero
L0017D48C:
    beql s5, zero, L0017D4AC
    lw v1, 0x4(s3)
    lwc1 $f0, 0x0(s6)
    addiu a0, s5, 0x4
    addiu a1, s6, 0x4
    jal func_0017D850
    swc1 $f0, 0x0(s5)
    lw v1, 0x4(s3)
L0017D4AC:
    addiu s6, s6, 0x10
    addiu s5, s5, 0x10
    addiu v1, v1, 0x1
    sw v1, 0x4(s3)
L0017D4BC:
    sltu v1, s6, s4
    bnez v1, L0017D48C
    nop
    b L0017D570
    nop
L0017D4D0:
    daddu s5, s4, zero
    b L0017D50C
    subu s6, s4, fp
L0017D4DC:
    beql s5, zero, L0017D4FC
    lw v1, 0x4(s3)
    lwc1 $f0, 0x0(s6)
    addiu a0, s5, 0x4
    addiu a1, s6, 0x4
    jal func_0017D850
    swc1 $f0, 0x0(s5)
    lw v1, 0x4(s3)
L0017D4FC:
    addiu s6, s6, 0x10
    addiu s5, s5, 0x10
    addiu v1, v1, 0x1
    sw v1, 0x4(s3)
L0017D50C:
    sltu v1, s6, s4
    bnez v1, L0017D4DC
    nop
    subu v1, s7, s1
    sll a0, v1, 4
    subu v1, s4, a0
    sltu at, s0, v1
    bnel at, zero, L0017D564
    addu s3, s2, a0
    sltu at, s0, s4
    beqz at, L0017D540
    nop
    addu s0, s0, fp
L0017D540:
    addu s3, s2, a0
    b L0017D564
    nop
L0017D54C:
    addiu s4, s4, -0x10
    lwc1 $f0, 0x0(s3)
    addiu a0, s4, 0x4
    addiu a1, s3, 0x4
    jal func_0017D800
    swc1 $f0, 0x0(s4)
L0017D564:
    sltu at, s2, s3
    bnel at, zero, L0017D54C
    addiu s3, s3, -0x10
L0017D570:
    b L0017D590
    nop
L0017D578:
    addiu a0, s2, 0x4
    addiu a1, s0, 0x4
    jal func_0017D800
    swc1 $f0, 0x0(s2)
    addiu s2, s2, 0x10
    addiu s1, s1, -0x1
L0017D590:
    bnel s1, zero, L0017D578
    lwc1 $f0, 0x0(s0)
    b L0017D73C
    ld ra, 0x90(sp)
L0017D5A0:
    sw zero, 0xA4(sp)
    sw zero, 0xA8(sp)
    lw s4, 0x0(s3)
    beql s4, zero, L0017D5B4
    addiu s4, zero, 0x1
L0017D5B4:
    lui v0, 0xFFF
    b L0017D5D4
    ori v0, v0, 0xFFFF
L0017D5C0:
    ori at, at, 0xFFFF
    sltu at, s4, at
    beql at, zero, L0017D5D4
    daddu s4, v0, zero
    sll s4, s4, 1
L0017D5D4:
    sltu at, s4, a0
    bnel at, zero, L0017D5C0
    lui at, 0x7FF
    jal func_000D6BD0
    sll a0, s4, 4
    daddu s5, v0, zero
    bnel s5, zero, L0017D618
    sw s4, 0xA0(sp)
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x730
    jal func_0067B560
    nop
    sw s4, 0xA0(sp)
L0017D618:
    sw s5, 0xA8(sp)
    lw v0, 0x4(s3)
    lw s4, 0x8(s3)
    sll v0, v0, 4
    b L0017D660
    addu s6, s4, v0
L0017D630:
    beql s5, zero, L0017D650
    lw v0, 0xA4(sp)
    lwc1 $f0, 0x0(s4)
    addiu a0, s5, 0x4
    addiu a1, s4, 0x4
    jal func_0017D850
    swc1 $f0, 0x0(s5)
    lw v0, 0xA4(sp)
L0017D650:
    addiu s4, s4, 0x10
    addiu s5, s5, 0x10
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
L0017D660:
    sltu v0, s4, s2
    bnez v0, L0017D630
    nop
    b L0017D6A4
    nop
L0017D674:
    beql s5, zero, L0017D694
    lw v0, 0xA4(sp)
    lwc1 $f0, 0x0(s0)
    addiu a0, s5, 0x4
    addiu a1, s0, 0x4
    jal func_0017D850
    swc1 $f0, 0x0(s5)
    lw v0, 0xA4(sp)
L0017D694:
    addiu s5, s5, 0x10
    addiu s1, s1, -0x1
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
L0017D6A4:
    bnez s1, L0017D674
    nop
    b L0017D6E8
    sltu v0, s4, s6
L0017D6B4:
    beql s5, zero, L0017D6D4
    lw v0, 0xA4(sp)
    lwc1 $f0, 0x0(s4)
    addiu a0, s5, 0x4
    addiu a1, s4, 0x4
    jal func_0017D850
    swc1 $f0, 0x0(s5)
    lw v0, 0xA4(sp)
L0017D6D4:
    addiu s4, s4, 0x10
    addiu s5, s5, 0x10
    addiu v0, v0, 0x1
    sw v0, 0xA4(sp)
    sltu v0, s4, s6
L0017D6E8:
    bnez v0, L0017D6B4
    nop
    addiu v0, sp, 0xA0
    beql v0, s3, L0017D730
    addiu a0, sp, 0xA0
    lw v1, 0xA0(sp)
    lw v0, 0x0(s3)
    sw v0, 0xA0(sp)
    sw v1, 0x0(s3)
    lw v1, 0xA8(sp)
    lw v0, 0x8(s3)
    sw v0, 0xA8(sp)
    sw v1, 0x8(s3)
    lw v1, 0xA4(sp)
    lw v0, 0x4(s3)
    sw v0, 0xA4(sp)
    sw v1, 0x4(s3)
    addiu a0, sp, 0xA0
L0017D730:
    jal func_0017D1C0
    addiu a1, zero, -0x1
L0017D738:
    ld ra, 0x90(sp)
L0017D73C:
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

