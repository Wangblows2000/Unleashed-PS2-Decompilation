/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00288DA0(void);
extern "C" void func_00288E60(void);
extern "C" void func_0028B220(void);
extern "C" void func_0028B990(void);
#pragma schedule off
extern "C" asm void func_0028A0A0(void) {
    addiu sp, sp, -0xE0
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    addiu s7, zero, 0x7FFF
    sq s5, 0x60(sp)
    daddu s6, a2, zero
    sq s4, 0x50(sp)
    daddu s5, a0, zero
    sq s3, 0x40(sp)
    daddu s4, a1, zero
    sq s2, 0x30(sp)
    daddu s3, zero, zero
    sq s1, 0x20(sp)
    daddu s2, zero, zero
    sq s0, 0x10(sp)
    addiu s1, s5, 0x28
    swc1 $f21, 0x4(sp)
    sw a3, 0xBC(sp)
    swc1 $f20, 0x0(sp)
    sw t0, 0xC0(sp)
    mov.s $f21, $f12
    mov.s $f20, $f13
    b L0028A2EC
    sw s4, 0xC4(sp)
L0028A108:
    addiu a0, zero, 0x1
    sllv s0, a0, s2
    and v1, v1, s0
    beqz v1, L0028A15C
    nop
    lw a0, 0x78(s5)
    sll a1, s2, 2
    addu v1, s1, a1
    addu a0, a0, a1
    lwc1 $f0, 0x0(a0)
    swc1 $f0, 0x0(v1)
    lw v1, 0x7C(s5)
    or v1, v1, s0
    beqz s6, L0028A2CC
    sw v1, 0x7C(s5)
    lw v1, 0x0(s6)
    and v1, v1, s0
    beql v1, zero, L0028A2D0
    lw v1, 0x7C(s5)
    b L0028A2CC
    addiu s3, s3, 0x1
L0028A15C:
    beql s6, zero, L0028A20C
    lw v1, 0x7C(s5)
    lw v1, 0x0(s6)
    and v1, v1, s0
    beqz v1, L0028A208
    nop
    lw v1, 0x7C(s5)
    and v1, v1, s0
    bnel v1, zero, L0028A2CC
    addiu s3, s3, 0x1
    sll v0, s3, 1
    sw a0, 0xDC(sp)
    addu v1, v0, s3
    lw v0, 0x4(s6)
    sll v1, v1, 2
    addu a1, v0, v1
    lw v0, 0xBC(sp)
    beql v0, zero, L0028A1B8
    daddu a2, zero, zero
    lw v0, 0x0(v0)
    sll v1, s3, 2
    addu v0, v0, v1
    lw a2, 0x0(v0)
L0028A1B8:
    addiu a0, sp, 0xD8
    daddu a3, s2, zero
    mov.s $f12, $f21
    addiu t0, sp, 0xDC
    mov.s $f13, $f20
    jal func_0028B220
    addiu t1, sp, 0xC0
    lwc1 $f0, 0xD8(sp)
    sll v1, s2, 2
    addu v1, s1, v1
    swc1 $f0, 0x0(v1)
    lw v1, 0xDC(sp)
    bnez v1, L0028A1FC
    nop
    lw v1, 0x7C(s5)
    or v1, v1, s0
    sw v1, 0x7C(s5)
L0028A1FC:
    addiu s3, s3, 0x1
    b L0028A2CC
    nop
L0028A208:
    lw v1, 0x7C(s5)
L0028A20C:
    and v1, v1, s0
    bnez v1, L0028A2CC
    nop
    jal func_00288DA0
    lw fp, 0x2C(s4)
    bnel fp, v0, L0028A244
    lw a3, 0x30(s4)
    lw v0, 0x30(s4)
    sll a0, s2, 2
    addu v1, s1, a0
    addu v0, v0, a0
    lwc1 $f0, 0x0(v0)
    b L0028A264
    swc1 $f0, 0x0(v1)
L0028A244:
    daddu a2, fp, zero
    addiu a0, sp, 0xD4
    jal func_00288E60
    daddu a1, s2, zero
    lwc1 $f0, 0xD4(sp)
    sll a0, s2, 2
    addu v0, s1, a0
    swc1 $f0, 0x0(v0)
L0028A264:
    addiu v0, zero, 0x1
    bnel s2, v0, L0028A29C
    addu fp, s1, a0
    addu fp, s1, a0
    daddu a1, s2, zero
    lwc1 $f12, 0x0(fp)
    addiu a0, sp, 0xD0
    lwc1 $f13, 0x68(s4)
    addiu a2, sp, 0xC0
    jal func_0028B990
    addiu a3, s4, 0x60
    lwc1 $f0, 0xD0(sp)
    b L0028A2C0
    swc1 $f0, 0x0(fp)
L0028A29C:
    daddu a1, s2, zero
    lwc1 $f12, 0x0(fp)
    addiu a0, sp, 0xCC
    lwc1 $f13, 0x6C(s4)
    addiu a2, sp, 0xC0
    jal func_0028B990
    addiu a3, s4, 0x60
    lwc1 $f0, 0xCC(sp)
    swc1 $f0, 0x0(fp)
L0028A2C0:
    lw v1, 0x7C(s5)
    or v1, v1, s0
    sw v1, 0x7C(s5)
L0028A2CC:
    lw v1, 0x7C(s5)
L0028A2D0:
    not a0, s0
    and s7, s7, a0
    andi v1, v1, 0x7FFF
    and v1, s7, v1
    beql s7, v1, L0028A2FC
    lw a2, 0x7C(s5)
    addiu s2, s2, 0x1
L0028A2EC:
    slti v1, s2, 0xF
    bnel v1, zero, L0028A108
    lw v1, 0x74(s5)
    lw a2, 0x7C(s5)
L0028A2FC:
    lui a1, 0x20
    and v1, a2, a1
    bnel v1, zero, L0028A328
    lw a1, 0x7C(s5)
    andi a0, a2, 0x3E
    addiu v1, zero, 0x3E
    bne a0, v1, L0028A324
    nop
    or v1, a2, a1
    sw v1, 0x7C(s5)
L0028A324:
    lw a1, 0x7C(s5)
L0028A328:
    addiu v1, zero, 0x7FFF
    andi a0, a1, 0x7FFF
    bnel a0, v1, L0028A348
    ld ra, 0xA0(sp)
    lui v1, 0x8
    or v1, a1, v1
    sw v1, 0x7C(s5)
    ld ra, 0xA0(sp)
L0028A348:
    lwc1 $f21, 0x4(sp)
    lq fp, 0x90(sp)
    lwc1 $f20, 0x0(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

