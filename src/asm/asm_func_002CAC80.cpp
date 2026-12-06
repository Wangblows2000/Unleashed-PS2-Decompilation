/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_001DA790(void);
extern "C" void func_001F94F0(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_00287E30(void);
extern "C" void func_00288000(void);
extern "C" void func_0029FBA0(void);
extern "C" void func_0029FDA0(void);
extern "C" void func_002B88E0(void);
extern "C" void func_002B9750(void);
extern "C" void CVectorSq_Destruct(void);
extern "C" void func_00317830(void);
extern "C" void func_005182E0(void);
#pragma schedule off
extern "C" asm void func_002CAC80(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    jal func_0029FBA0
    lw a0, 0xC8(a0)
    beql v0, zero, L002CAFC4
    ld ra, 0x60(sp)
    jal func_0029FDA0
    lw a0, 0xC8(s3)
    lw v1, 0x20(s3)
    lw a0, 0x4(v0)
    lw v1, 0x0(v1)
    beqz v1, L002CACE0
    lwc1 $f21, 0xC(a0)
    b L002CACE4
    lw v1, 0x0(v1)
L002CACE0:
    daddu v1, zero, zero
L002CACE4:
    beqz v1, L002CAFC0
    nop
    lw v0, 0xDC(v1)
    addiu a0, sp, 0x90
    jal func_005182E0
    addiu a1, v0, 0x100
    lwc1 $f20, -0x7F0C(gp)
    addiu s2, zero, -0x1
    b L002CAF68
    daddu s1, zero, zero
L002CAD0C:
    lw v0, 0xDC(s3)
    addu v1, v1, s1
    addiu a0, sp, 0x80
    sll s0, v1, 4
    addiu a1, sp, 0x90
    jal func_001DA790
    addu a2, v0, s0
    lw v0, 0xDC(s3)
    addiu a0, sp, 0x70
    addiu a2, sp, 0x80
    addu v0, v0, s0
    jal func_000DB420
    addiu a1, v0, 0x10
    lui v1, 0x85
    lui v0, 0x41A0
    addiu v1, v1, -0x5D40
    mtc1 v0, $f4
    sw v1, 0x7C(sp)
    sw v1, 0x8C(sp)
    lui v0, 0x4000
    mtc1 v0, $f2
    lw v1, 0xDC(s3)
    lui v0, 0xC1A0
    mtc1 v0, $f0
    addu v0, v1, s0
    lwc1 $f5, 0x10(s3)
    lwc1 $f3, 0x10(v0)
    div.s $f1, $f5, $f2
    mul.s $f3, $f5, $f3
    div.s $f3, $f3, $f4
    add.s $f1, $f1, $f3
    swc1 $f1, 0x20(v0)
    lwc1 $f3, 0x14(s3)
    lw v0, 0xDC(s3)
    div.s $f1, $f3, $f2
    addu v0, v0, s0
    lwc1 $f2, 0x14(v0)
    neg.s $f2, $f2
    mul.s $f2, $f3, $f2
    div.s $f2, $f2, $f4
    add.s $f1, $f1, $f2
    swc1 $f1, 0x24(v0)
    lw v0, 0xDC(s3)
    addu v0, v0, s0
    lwc1 $f1, 0x18(v0)
    c.lt.s $f1, $f0
    bc1tl L002CAF48
    addiu v1, v0, 0x30
    addiu v1, v0, 0x30
    lw v0, 0x30(v0)
    andi v0, v0, 0x1
    beql v0, zero, L002CADE4
    addiu a1, v1, 0x1
    lw a1, 0x8(v1)
L002CADE4:
    jal func_00217920
    addiu a0, s3, 0x84
    lw v0, 0xDC(s3)
    addu v0, v0, s0
    addiu v1, v0, 0x30
    lw v0, 0x30(v0)
    andi v0, v0, 0x1
    beql v0, zero, L002CAE0C
    addiu a2, v1, 0x1
    lw a2, 0x8(v1)
L002CAE0C:
    addiu a0, sp, 0xE8
    jal func_002B88E0
    addiu a1, s3, 0x84
    lw v0, 0xDC(s3)
    addiu a0, sp, 0xE8
    jal func_002864C0
    addu s4, v0, s0
    lwc1 $f12, 0x20(s4)
    lwc1 $f13, 0x24(s4)
    jal func_00287E30
    daddu a0, v0, zero
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
    lw v0, 0xDC(s3)
    addu v0, v0, s0
    addiu v1, v0, 0x30
    lw v0, 0x30(v0)
    andi v0, v0, 0x1
    beql v0, zero, L002CAE70
    addiu a2, v1, 0x1
    lw a2, 0x8(v1)
L002CAE70:
    addiu a0, sp, 0xE0
    jal func_002B88E0
    addiu a1, s3, 0x84
    lw v0, 0xDC(s3)
    addiu a0, sp, 0xE0
    jal func_002864C0
    addu s4, v0, s0
    daddu a0, v0, zero
    lui v1, 0x3F00
    lui v0, 0x41A0
    mtc1 v0, $f0
    lwc1 $f1, 0x18(s4)
    lui v0, 0x4060
    add.s $f1, $f0, $f1
    mtc1 v1, $f0
    nop
    mul.s $f0, $f0, $f1
    div.s $f1, $f0, $f21
    nop
    mtc1 v0, $f0
    jal func_00288000
    add.s $f12, $f0, $f1
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE0(sp)
    lw a1, 0xD0(s3)
    jal func_002B9750
    addiu a0, sp, 0xD8
    lw v0, 0xDC(s3)
    addiu a0, sp, 0xD8
    jal func_00317830
    addu s0, v0, s0
    addiu a0, s0, 0x20
    jal func_001F94F0
    daddu a1, v0, zero
    mov.s $f22, $f0
    addiu a0, sp, 0xD8
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    lui v1, 0x4280
    mtc1 v1, $f0
    nop
    c.lt.s $f22, $f0
    bc1fl L002CAF68
    addiu s1, s1, 0x1
    c.le.s $f20, $f22
    bc1t L002CAF64
    nop
    mov.s $f20, $f22
    b L002CAF64
    daddu s2, s1, zero
L002CAF48:
    lw v0, 0x30(v0)
    andi v0, v0, 0x1
    beql v0, zero, L002CAF5C
    addiu a1, v1, 0x1
    lw a1, 0x8(v1)
L002CAF5C:
    jal func_002178B0
    addiu a0, s3, 0x84
L002CAF64:
    addiu s1, s1, 0x1
L002CAF68:
    lw v1, 0xD8(s3)
    sltu v1, s1, v1
    bnel v1, zero, L002CAD0C
    sll v1, s1, 2
    lw v1, 0xE0(s3)
    beq v1, s2, L002CAFC0
    nop
    addiu v0, zero, -0x1
    bne s2, v0, L002CAFAC
    sw s2, 0xE0(s3)
    lw a0, 0xD0(s3)
    lw t9, 0x1C(a0)
    lw t9, 0x38(t9)
    jalr ra, t9
    nop
    b L002CAFC0
    nop
L002CAFAC:
    lw a0, 0xD0(s3)
    lw t9, 0x1C(a0)
    lw t9, 0x34(t9)
    jalr ra, t9
    nop
L002CAFC0:
    ld ra, 0x60(sp)
L002CAFC4:
    lwc1 $f22, 0x8(sp)
    lq s4, 0x50(sp)
    lwc1 $f21, 0x4(sp)
    lq s3, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on

