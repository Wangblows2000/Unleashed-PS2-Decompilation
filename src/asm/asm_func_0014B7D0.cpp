/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_0014B130(void);
#pragma schedule off
extern "C" asm void func_0014B7D0(void) {
    addiu sp, sp, -0x80
    lui v1, 0x500
    sd ra, 0x50(sp)
    ori v0, v1, 0x2
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a0, 0x0(a1)
    beq a0, v0, L0014B854
    daddu s2, a2, zero
    lui v0, 0x100
    ori v0, v0, 0x8
    beql a0, v0, L0014B864
    lw a1, 0x4(s3)
    ori v0, v1, 0x4
    beql a0, v0, L0014B844
    lwc1 $f0, 0x4(s3)
    lui v0, 0x800
    ori v0, v0, 0x10
    beql a0, v0, L0014B83C
    lw v0, 0x4(s3)
    b L0014B860
    lw v0, 0x4(s3)
L0014B83C:
    b L0014B864
    lw a1, 0x18(v0)
L0014B844:
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    b L0014B864
    nop
L0014B854:
    lw a1, 0x4(s3)
    b L0014B864
    nop
L0014B860:
    sra a1, v0, 3
L0014B864:
    lw v1, 0x24(s4)
    lw v0, 0x20(s4)
    lw a2, 0x4(s3)
    addiu v1, v1, -0x1
    and a3, v1, a1
    sll a1, a3, 2
    addu a1, a1, a3
    sll a1, a1, 2
    addu s0, v0, a1
    daddu a3, s0, zero
    lw a1, 0xC(a3)
L0014B890:
    bnel a1, a2, L0014B8B0
    lw a3, 0x10(a3)
    lw a1, 0x8(a3)
    bne a1, a0, L0014B8AC
    nop
    b L0014B8BC
    nop
L0014B8AC:
    lw a3, 0x10(a3)
L0014B8B0:
    bnel a3, zero, L0014B890
    lw a1, 0xC(a3)
    daddu a3, zero, zero
L0014B8BC:
    beql a3, zero, L0014B93C
    lw a1, 0x8(s0)
    lwc1 $f1, 0x4(a3)
    lw a0, 0x0(a3)
    lwc1 $f0, 0x4(s2)
    lui v0, 0x800
    swc1 $f1, 0x7C(sp)
    swc1 $f0, 0x4(a3)
    lw v1, 0x0(s2)
    and v0, v1, v0
    beqz v0, L0014B8FC
    sw v1, 0x0(a3)
    lw v1, 0x4(a3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014B8FC:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014BD1C
    daddu v0, zero, zero
    lw a0, 0x7C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014B930
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014B930:
    daddu v0, zero, zero
    b L0014BD1C
    nop
L0014B93C:
    lui a3, 0x100
    ori a0, a3, 0x1
    beql a1, a0, L0014BBDC
    lwc1 $f1, 0xC(s0)
    lw a2, 0x8(s0)
    lui a1, 0x500
    ori a0, a1, 0x2
    beq a2, a0, L0014B9A8
    lw s1, 0x1C(s4)
    ori a0, a3, 0x8
    beql a2, a0, L0014B9B8
    lw a0, 0xC(s0)
    ori a0, a1, 0x4
    beql a2, a0, L0014B998
    lwc1 $f0, 0xC(s0)
    lui a0, 0x800
    ori a0, a0, 0x10
    beql a2, a0, L0014B990
    lw a0, 0xC(s0)
    b L0014B9B4
    lw a0, 0xC(s0)
L0014B990:
    b L0014B9B8
    lw a0, 0x18(a0)
L0014B998:
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    b L0014B9B8
    nop
L0014B9A8:
    lw a0, 0xC(s0)
    b L0014B9B8
    nop
L0014B9B4:
    sra a0, a0, 3
L0014B9B8:
    sltu at, s1, s0
    beqz at, L0014BBC8
    and a0, v1, a0
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, v0, v1
    beql v1, s0, L0014BBCC
    lw v0, 0x10(s0)
    b L0014B9EC
    lw v0, 0x10(v1)
L0014B9E4:
    daddu v1, v0, zero
    lw v0, 0x10(v1)
L0014B9EC:
    nop
    nop
    nop
    bne v0, s0, L0014B9E4
    nop
    sw s1, 0x10(v1)
    lui v0, 0x800
    lwc1 $f1, 0xC(s1)
    lw a0, 0x8(s1)
    lwc1 $f0, 0xC(s0)
    swc1 $f1, 0x78(sp)
    swc1 $f0, 0xC(s1)
    lw v1, 0x8(s0)
    and v0, v1, v0
    beqz v0, L0014BA3C
    sw v1, 0x8(s1)
    lw v1, 0xC(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014BA3C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014BA74
    lwc1 $f1, 0x4(s1)
    lw a0, 0x78(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014BA70
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014BA70:
    lwc1 $f1, 0x4(s1)
L0014BA74:
    lw a0, 0x0(s1)
    lwc1 $f0, 0x4(s0)
    lui v0, 0x800
    swc1 $f1, 0x74(sp)
    swc1 $f0, 0x4(s1)
    lw v1, 0x0(s0)
    and v0, v1, v0
    beqz v0, L0014BAA8
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014BAA8:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014BAE0
    lw v1, 0x10(s0)
    lw a0, 0x74(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014BADC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014BADC:
    lw v1, 0x10(s0)
L0014BAE0:
    lui v0, 0x800
    sw v1, 0x10(s1)
    lwc1 $f1, 0xC(s0)
    lw a0, 0x8(s0)
    lwc1 $f0, -0x51AC(gp)
    swc1 $f1, 0x70(sp)
    swc1 $f0, 0xC(s0)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L0014BB1C
    sw v1, 0x8(s0)
    lw v1, 0xC(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014BB1C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014BB54
    lwc1 $f1, 0x4(s0)
    lw a0, 0x70(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014BB50
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014BB50:
    lwc1 $f1, 0x4(s0)
L0014BB54:
    lw a0, 0x0(s0)
    lwc1 $f0, -0x51AC(gp)
    lui v0, 0x800
    swc1 $f1, 0x6C(sp)
    swc1 $f0, 0x4(s0)
    lw v1, -0x51B0(gp)
    and v0, v1, v0
    beqz v0, L0014BB88
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014BB88:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014BBD8
    sw zero, 0x10(s0)
    lw a0, 0x6C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014BBBC
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014BBBC:
    sw zero, 0x10(s0)
    b L0014BBD8
    nop
L0014BBC8:
    lw v0, 0x10(s0)
L0014BBCC:
    sw v0, 0x10(s1)
    sw s1, 0x10(s0)
    daddu s0, s1, zero
L0014BBD8:
    lwc1 $f1, 0xC(s0)
L0014BBDC:
    lw a0, 0x8(s0)
    lwc1 $f0, 0x4(s3)
    lui v0, 0x800
    swc1 $f1, 0x68(sp)
    swc1 $f0, 0xC(s0)
    lw v1, 0x0(s3)
    and v0, v1, v0
    beqz v0, L0014BC10
    sw v1, 0x8(s0)
    lw v1, 0xC(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014BC10:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014BC48
    lw a0, 0x1C(s4)
    lw a0, 0x68(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014BC44
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014BC44:
    lw a0, 0x1C(s4)
L0014BC48:
    lui v0, 0x100
    ori v0, v0, 0x1
    lw v1, 0x8(a0)
    bnel v1, v0, L0014BCEC
    lw v0, 0x20(s4)
    lw v0, 0x10(a0)
    bnez v0, L0014BCE8
    nop
    lwc1 $f1, 0x4(s0)
    lw a0, 0x0(s0)
    lwc1 $f0, 0x4(s2)
    lui v0, 0x800
    swc1 $f1, 0x64(sp)
    swc1 $f0, 0x4(s0)
    lw v1, 0x0(s2)
    and v0, v1, v0
    beqz v0, L0014BCA0
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014BCA0:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014BCD8
    lw v1, 0x28(s4)
    lw a0, 0x64(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014BCD4
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014BCD4:
    lw v1, 0x28(s4)
L0014BCD8:
    addiu v0, zero, 0x1
    addiu v1, v1, 0x1
    b L0014BD1C
    sw v1, 0x28(s4)
L0014BCE8:
    lw v0, 0x20(s4)
L0014BCEC:
    beql a0, v0, L0014BD04
    daddu a0, s4, zero
    lw v0, 0x1C(s4)
    addiu v0, v0, -0x14
    b L0014BC44
    sw v0, 0x1C(s4)
L0014BD04:
    jal func_0014B130
    addiu a1, zero, 0x1
    daddu a0, s4, zero
    daddu a1, s3, zero
    jal func_0014B7D0
    daddu a2, s2, zero
L0014BD1C:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

