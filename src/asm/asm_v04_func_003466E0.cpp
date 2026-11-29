/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0034C7B0(void);
#pragma schedule off
extern "C" asm void func_003466E0(void) {
    addiu sp, sp, -0x130
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a0, 0x100(sp)
    sw a1, 0x110(sp)
    swc1 $f12, 0x120(sp)
    daddu s5, zero, zero
    daddu s4, zero, zero
    daddu s1, zero, zero
    b L003467C4
    nop
L0034672C:
    sw s1, 0xEC(sp)
    lw v1, 0x100(sp)
    addiu v1, v1, 0xBC
    sw v1, 0xE4(sp)
    lw a1, 0xE4(sp)
    lw a0, 0xEC(sp)
    sll v1, a0, 2
    addu v1, v1, a0
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0xE0(sp)
    lw v1, 0xE0(sp)
    sw v1, 0xDC(sp)
    lw a0, 0x110(sp)
    lw v1, 0xDC(sp)
    lw v1, 0x48(v1)
    bne a0, v1, L003467C0
    nop
    sw s1, 0xE8(sp)
    lw v0, 0x100(sp)
    addiu v0, v0, 0xBC
    sw v0, 0xD8(sp)
    lw a0, 0xD8(sp)
    lw v1, 0xE8(sp)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0xD4(sp)
    lw v0, 0xD4(sp)
    sw v0, 0xD0(sp)
    lw a0, 0xD0(sp)
    jal func_0034C7B0
    nop
    addu s4, s4, v0
L003467C0:
    addiu s1, s1, 0x1
L003467C4:
    lw v1, 0x100(sp)
    lw v1, 0xB8(v1)
    sw v1, 0xCC(sp)
    lw v1, 0xCC(sp)
    sltu v1, s1, v1
    bnez v1, L0034672C
    nop
    sw s4, 0xF0(sp)
    lw s6, 0xF0(sp)
    lb v1, -0x4BF4(gp)
    bnez v1, L00346808
    nop
    lw v1, 0x100(sp)
    lwc1 $f0, 0xC0(v1)
    swc1 $f0, -0x4BF8(gp)
    addiu v1, zero, 0x1
    sb v1, -0x4BF4(gp)
L00346808:
    lwc1 $f1, 0x120(sp)
    lwc1 $f0, -0x4BF8(gp)
    mul.s $f1, $f1, $f0
    lui v1, 0x4F00
    mtc1 v1, $f0
    nop
    c.le.s $f0, $f1
    bc1t L0034683C
    nop
    cvt.w.s $f1, $f1
    mfc1 s3, $f1
    b L00346850
    nop
L0034683C:
    sub.s $f1, $f1, $f0
    cvt.w.s $f1, $f1
    mfc1 s3, $f1
    lui v1, 0x8000
    or s3, s3, v1
L00346850:
    sltu at, s6, s3
    beqz at, L00346860
    nop
    daddu s3, s6, zero
L00346860:
    sw s3, 0xF8(sp)
    lw v1, 0xF8(sp)
    sw v1, 0xFC(sp)
    daddu s0, zero, zero
    b L0034698C
    nop
L00346878:
    lw v1, 0x100(sp)
    addiu v1, v1, 0xBC
    sw v1, 0xC8(sp)
    lw a1, 0xC8(sp)
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0xC4(sp)
    lw a0, 0x110(sp)
    lw v1, 0xC4(sp)
    lw v1, 0x48(v1)
    bne a0, v1, L00346988
    nop
    lw v0, 0x100(sp)
    addiu v0, v0, 0xBC
    sw v0, 0xC0(sp)
    lw a0, 0xC0(sp)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0xBC(sp)
    lw a0, 0xBC(sp)
    jal func_0034C7B0
    nop
    daddu s7, v0, zero
    daddu s2, zero, zero
    b L00346978
    nop
L003468F8:
    lw v1, 0x100(sp)
    addiu v1, v1, 0xBC
    sw v1, 0xB8(sp)
    lw a1, 0xB8(sp)
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0xB4(sp)
    lw v1, 0xB4(sp)
    addiu v1, v1, 0xC
    sw v1, 0xF4(sp)
    lw v1, 0xF4(sp)
    addiu v1, v1, 0x8
    sw v1, 0xB0(sp)
    lw a1, 0xB0(sp)
    sll v1, s2, 1
    addu v1, v1, s2
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0xAC(sp)
    lw fp, 0xAC(sp)
    addiu v1, zero, 0x1
    sb v1, 0x0(fp)
    addu a0, s5, s2
    lw v1, 0xFC(sp)
    sltu at, a0, v1
    beqz at, L003469A8
    nop
    addiu s2, s2, 0x1
L00346978:
    sltu v1, s2, s7
    bnez v1, L003468F8
    nop
    addu s5, s5, s7
L00346988:
    addiu s0, s0, 0x1
L0034698C:
    lw v1, 0x100(sp)
    lw v1, 0xB8(v1)
    sw v1, 0xA8(sp)
    lw v1, 0xA8(sp)
    sltu v1, s0, v1
    bnez v1, L00346878
    nop
L003469A8:
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    addiu sp, sp, 0x130
    jr ra
    nop
}
#pragma schedule on

