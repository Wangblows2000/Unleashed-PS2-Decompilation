/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_00122880(void);
extern "C" void func_00135B70(void);
extern "C" void func_0013EBC0(void);
extern "C" void func_0013ECD0(void);
extern "C" void func_0013F4D0(void);
extern "C" void func_0014BD40(void);
extern "C" void func_0014DF20(void);
extern "C" void func_00155790(void);
extern "C" void func_001572A0(void);
extern "C" void SQVM_Push(void);
#pragma schedule off
extern "C" asm void SQVM_FOREACH(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    daddu s7, t1, zero
    sq s5, 0x50(sp)
    daddu s6, t2, zero
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    lui a0, 0x800
    sq s2, 0x20(sp)
    daddu s4, a1, zero
    sq s1, 0x10(sp)
    ori v0, a0, 0x400
    sq s0, 0x0(sp)
    daddu s1, t0, zero
    lw a1, 0x0(a1)
    daddu s0, t3, zero
    daddu s3, a2, zero
    beq a1, v0, L0014FD30
    daddu s2, a3, zero
    lui v1, 0xA00
    ori v0, v1, 0x8000
    beql a1, v0, L0014FA8C
    lw v0, 0x4(s4)
    ori v0, v1, 0x80
    beq a1, v0, L0014FA88
    nop
    ori v0, a0, 0x4000
    beql a1, v0, L0014FA10
    lw a0, 0x4(s4)
    ori v0, a0, 0x10
    beql a1, v0, L0014F998
    lw a0, 0x4(s4)
    ori v0, a0, 0x40
    beql a1, v0, L0014F820
    lw s5, 0x4(s4)
    ori v0, v1, 0x20
    beql a1, v0, L0014F79C
    lw a0, 0x4(s4)
    b L0014FE2C
    lw a0, 0x0(s4)
L0014F79C:
    daddu a3, s3, zero
    daddu t0, s2, zero
    daddu a1, zero, zero
    jal func_0014BD40
    daddu a2, s1, zero
    daddu s2, v0, zero
    addiu v0, zero, -0x1
    bnel s2, v0, L0014F7CC
    lw v1, 0x0(s1)
    sw s6, 0x0(s0)
    b L0014FE4C
    addiu v0, zero, 0x1
L0014F7CC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014F808
    lui v0, 0x500
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014F804
    sw v0, 0x4(v1)
    lw a0, 0x4(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F804:
    lui v0, 0x500
L0014F808:
    sw s2, 0x4(s1)
    ori v1, v0, 0x2
    addiu v0, zero, 0x1
    sw v1, 0x0(s1)
    b L0014FE4C
    sw v0, 0x0(s0)
L0014F820:
    jal func_0013ECD0
    daddu a0, s1, zero
    b L0014F918
    daddu s4, v0, zero
L0014F830:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014F86C
    lui v0, 0x500
    lw v1, 0x4(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014F868
    sw v0, 0x4(v1)
    lw a0, 0x4(s3)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F868:
    lui v0, 0x500
L0014F86C:
    sw s4, 0x4(s3)
    ori v0, v0, 0x2
    sll a0, s4, 3
    sw v0, 0x0(s3)
    lw v1, 0x18(s5)
    lui v0, 0x801
    addu a1, v1, a0
    lw v1, 0x0(a1)
    beql v1, v0, L0014F89C
    lw v0, 0x4(a1)
    b L0014F8A4
    lwc1 $f1, 0x4(s2)
L0014F89C:
    addiu a1, v0, 0xC
    lwc1 $f1, 0x4(s2)
L0014F8A4:
    lw a0, 0x0(s2)
    lwc1 $f0, 0x4(a1)
    lui v0, 0x800
    swc1 $f1, 0xA8(sp)
    swc1 $f0, 0x4(s2)
    lw v1, 0x0(a1)
    and v0, v1, v0
    beqz v0, L0014F8D8
    sw v1, 0x0(s2)
    lw v1, 0x4(s2)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014F8D8:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014F92C
    addiu s2, s4, 0x1
    lw a0, 0xA8(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014F90C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F90C:
    addiu s2, s4, 0x1
    b L0014F92C
    nop
L0014F918:
    lw v0, 0x1C(s5)
    sltu v0, s4, v0
    bnel v0, zero, L0014F830
    lw v1, 0x0(s3)
    addiu s2, zero, -0x1
L0014F92C:
    addiu v0, zero, -0x1
    bnel s2, v0, L0014F944
    lw v1, 0x0(s1)
    sw s6, 0x0(s0)
    b L0014FE4C
    addiu v0, zero, 0x1
L0014F944:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014F980
    lui v0, 0x500
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014F97C
    sw v0, 0x4(v1)
    lw a0, 0x4(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F97C:
    lui v0, 0x500
L0014F980:
    sw s2, 0x4(s1)
    ori v1, v0, 0x2
    addiu v0, zero, 0x1
    sw v1, 0x0(s1)
    b L0014FE4C
    sw v0, 0x0(s0)
L0014F998:
    jal func_0013EBC0
    daddu a1, s1, zero
    daddu s2, v0, zero
    addiu v0, zero, -0x1
    bnel s2, v0, L0014F9BC
    lw v1, 0x0(s1)
    sw s6, 0x0(s0)
    b L0014FE4C
    addiu v0, zero, 0x1
L0014F9BC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014F9F8
    lui v0, 0x500
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014F9F4
    sw v0, 0x4(v1)
    lw a0, 0x4(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014F9F4:
    lui v0, 0x500
L0014F9F8:
    sw s2, 0x4(s1)
    ori v1, v0, 0x2
    addiu v0, zero, 0x1
    sw v1, 0x0(s1)
    b L0014FE4C
    sw v0, 0x0(s0)
L0014FA10:
    jal func_00122880
    daddu a1, s1, zero
    daddu s2, v0, zero
    addiu v0, zero, -0x1
    bnel s2, v0, L0014FA34
    lw v1, 0x0(s1)
    sw s6, 0x0(s0)
    b L0014FE4C
    addiu v0, zero, 0x1
L0014FA34:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014FA70
    lui v0, 0x500
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014FA6C
    sw v0, 0x4(v1)
    lw a0, 0x4(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014FA6C:
    lui v0, 0x500
L0014FA70:
    sw s2, 0x4(s1)
    ori v1, v0, 0x2
    addiu v0, zero, 0x1
    sw v1, 0x0(s1)
    b L0014FE4C
    sw v0, 0x0(s0)
L0014FA88:
    lw v0, 0x4(s4)
L0014FA8C:
    lw v0, 0x18(v0)
    beql v0, zero, L0014FE4C
    daddu v0, zero, zero
    lui v0, 0x100
    daddu a0, s5, zero
    ori v0, v0, 0x1
    daddu a1, s4, zero
    sw v0, 0x98(sp)
    jal SQVM_Push
    sw zero, 0x9C(sp)
    daddu a0, s5, zero
    jal SQVM_Push
    daddu a1, s1, zero
    lw a1, 0x4(s4)
    daddu a0, s5, zero
    addiu a2, zero, 0x9
    addiu a3, zero, 0x2
    jal func_001572A0
    addiu t0, sp, 0x98
    beql v0, zero, L0014FCDC
    lui a1, 0x7B
    lwc1 $f1, 0x4(s3)
    lw a0, 0x0(s3)
    lwc1 $f0, 0x9C(sp)
    lui v0, 0x800
    swc1 $f1, 0xA4(sp)
    swc1 $f0, 0x4(s3)
    lw v1, 0x98(sp)
    and v0, v1, v0
    beqz v0, L0014FB18
    sw v1, 0x0(s3)
    lw v1, 0x4(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014FB18:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014FB50
    lwc1 $f1, 0x4(s1)
    lw a0, 0xA4(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014FB4C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014FB4C:
    lwc1 $f1, 0x4(s1)
L0014FB50:
    lw a0, 0x0(s1)
    lwc1 $f0, 0x4(s3)
    lui v0, 0x800
    swc1 $f1, 0xAC(sp)
    swc1 $f0, 0x4(s1)
    lw v1, 0x0(s3)
    and v0, v1, v0
    beqz v0, L0014FB84
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014FB84:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014FBBC
    lw v1, 0x98(sp)
    lw a0, 0xAC(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014FBB8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014FBB8:
    lw v1, 0x98(sp)
L0014FBBC:
    lui v0, 0x100
    ori v0, v0, 0x1
    bnel v1, v0, L0014FC18
    daddu a1, s4, zero
    sw s6, 0x0(s0)
    lui v0, 0x800
    lw v1, 0x98(sp)
    and v0, v1, v0
    beql v0, zero, L0014FE4C
    addiu v0, zero, 0x1
    lw v1, 0x9C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014FC0C
    sw v0, 0x4(v1)
    lw a0, 0x9C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014FC0C:
    addiu v0, zero, 0x1
    b L0014FE4C
    nop
L0014FC18:
    daddu a3, s2, zero
    daddu a0, s5, zero
    addiu a2, sp, 0x98
    daddu t0, zero, zero
    jal func_00155790
    daddu t1, zero, zero
    bnel v0, zero, L0014FC90
    addiu v1, zero, 0x1
    lui a1, 0x7B
    daddu a0, s5, zero
    jal func_00135B70
    addiu a1, a1, -0x3DE0
    lw v1, 0x98(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014FE4C
    daddu v0, zero, zero
    lw v1, 0x9C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014FC84
    sw v0, 0x4(v1)
    lw a0, 0x9C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014FC84:
    daddu v0, zero, zero
    b L0014FE4C
    nop
L0014FC90:
    lui v0, 0x800
    sw v1, 0x0(s0)
    lw v1, 0x98(sp)
    and v0, v1, v0
    beql v0, zero, L0014FE4C
    addiu v0, zero, 0x1
    lw v1, 0x9C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014FCD0
    sw v0, 0x4(v1)
    lw a0, 0x9C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014FCD0:
    addiu v0, zero, 0x1
    b L0014FE4C
    nop
L0014FCDC:
    daddu a0, s5, zero
    jal func_00135B70
    addiu a1, a1, -0x3DC0
    lw v1, 0x98(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014FE4C
    daddu v0, zero, zero
    lw v1, 0x9C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014FD24
    sw v0, 0x4(v1)
    lw a0, 0x9C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014FD24:
    daddu v0, zero, zero
    b L0014FE4C
    nop
L0014FD30:
    lw v1, 0x4(s4)
    addiu v0, zero, 0x2
    lw v1, 0x78(v1)
    bnel v1, v0, L0014FD50
    addiu v0, zero, 0x1
    sw s6, 0x0(s0)
    b L0014FE4C
    addiu v0, zero, 0x1
L0014FD50:
    bne v1, v0, L0014FE28
    nop
    lw v1, 0x0(s1)
    lui v0, 0x500
    ori v0, v0, 0x2
    bne v1, v0, L0014FD74
    daddu s2, zero, zero
    lw v0, 0x4(s1)
    addiu s2, v0, 0x1
L0014FD74:
    lw v1, 0x0(s3)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014FDB4
    lui v0, 0x500
    lw v1, 0x4(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014FDB0
    sw v0, 0x4(v1)
    lw a0, 0x4(s3)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014FDB0:
    lui v0, 0x500
L0014FDB4:
    sw s2, 0x4(s3)
    ori v1, v0, 0x2
    sw v1, 0x0(s3)
    lui v0, 0x800
    lw v1, 0x0(s1)
    and v0, v1, v0
    beql v0, zero, L0014FE00
    lui v0, 0x500
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014FDFC
    sw v0, 0x4(v1)
    lw a0, 0x4(s1)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014FDFC:
    lui v0, 0x500
L0014FE00:
    sw s2, 0x4(s1)
    ori v0, v0, 0x2
    addiu a2, s7, 0x1
    sw v0, 0x0(s1)
    lw a0, 0x4(s4)
    jal func_0013F4D0
    daddu a1, s5, zero
    sw zero, 0x0(s0)
    b L0014FE4C
    addiu v0, zero, 0x1
L0014FE28:
    lw a0, 0x0(s4)
L0014FE2C:
    jal func_0014DF20
    nop
    lui a1, 0x7B
    daddu a0, s5, zero
    daddu a2, v0, zero
    jal func_00135B70
    addiu a1, a1, -0x3DB0
    daddu v0, zero, zero
L0014FE4C:
    ld ra, 0x80(sp)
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
/* SQVM_FOREACH was func_0014F6F0 (address 0x0014F6F0); evidence: analysis/naming/names.csv */
