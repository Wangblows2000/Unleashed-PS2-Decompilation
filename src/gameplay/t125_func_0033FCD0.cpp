/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void Heap_Alloc(void);
extern "C" void func_000D6700(void);
extern "C" void func_000FDB80(void);
extern "C" void func_000FE040(void);
extern "C" void func_00504520(void);
extern "C" void CTextureSwap_Construct(void);
extern "C" void func_00509280(void);
extern "C" void func_0051ED40(void);
extern "C" void func_0051ED60(void);
extern "C" void func_00539F80(void);
extern "C" void func_00681230(void);
extern char D_005091C0[];
extern char D_007D57D0[];
extern char D_007D57D8[];
extern char D_00886A50[];
extern "C" asm void func_0033FCD0(void) {
    addiu sp, sp, -0x160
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
    sw a0, 0x140(sp)
    sw a1, 0x150(sp)
    addiu v0, zero, 0x1
    sb v0, 0x13F(sp)
    lw v0, 0x140(sp)
    lw a0, 0x58(v0)
    jal func_0051ED40
    nop
    daddu a0, v0, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    daddu a3, zero, zero
    jal Heap_Alloc
    nop
    lw v1, 0x140(sp)
    sw v0, 0x5C(v1)
    lw v1, 0x140(sp)
    lw v0, 0x140(sp)
    lw a1, 0x58(v0)
    lw v0, 0x140(sp)
    addiu a0, v1, 0x60
    lw a2, 0x5C(v0)
    jal func_0051ED60
    nop
    daddu s0, zero, zero
    b L_0033FE64
    nop
L_0033FD68:
    lw v0, 0x140(sp)
    addiu s2, v0, 0x48
    sll v1, s0, 3
    lw v0, 0x0(s2)
    addu v0, v0, v1
    sw v0, 0x12C(sp)
    lw s5, 0x12C(sp)
    lw v0, 0x0(s5)
    sw v0, 0x128(sp)
    lw v0, 0x128(sp)
    sw v0, 0x124(sp)
    lw v0, 0x124(sp)
    sw v0, 0x138(sp)
    addiu a0, sp, 0xA0
    la a1, D_007D57D0
    lw a2, 0x138(sp)
    la a3, D_007D57D8
    jal func_00681230
    nop
    lw a0, 0x150(sp)
    addiu a1, sp, 0xA0
    jal func_000FE040
    nop
    daddu s1, v0, zero
    addiu v0, zero, -0x1
    bne s1, v0, L_0033FDE8
    nop
    sb zero, 0x13F(sp)
    b L_0033FE60
    nop
L_0033FDE8:
    lw a0, 0x150(sp)
    daddu a1, s1, zero
    jal func_000FDB80
    nop
    daddu s3, v0, zero
    lw v0, 0x18(s3)
    sw v0, 0x120(sp)
    lw fp, 0x120(sp)
    lw a0, 0x150(sp)
    daddu a1, s1, zero
    jal func_000FDB80
    nop
    daddu s4, v0, zero
    lw s7, 0x14(s4)
    daddu s6, s7, zero
    lw v0, 0x140(sp)
    lw a0, 0x60(v0)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 4
    lw v0, 0x4(a0)
    addu a1, v0, v1
    daddu a0, s6, zero
    daddu a2, zero, zero
    daddu a3, fp, zero
    addiu t0, zero, 0x1
    addiu t1, zero, 0x1
    daddu t2, zero, zero
    jal func_00504520
    nop
L_0033FE60:
    addiu s0, s0, 0x1
L_0033FE64:
    lw v0, 0x140(sp)
    lw v0, 0x58(v0)
    sltu v0, s0, v0
    bnez v0, L_0033FD68
    nop
    lw v0, -0x4368(gp)
    bnez v0, L_0033FEDC
    nop
    lb v0, -0x5310(gp)
    bnez v0, L_0033FEC8
    nop
    lui a0, 0x87
    addiu a0, a0, 0x7240
    jal CTextureSwap_Construct
    nop
    lui a0, 0x87
    addiu a0, a0, 0x7240
    la a1, D_005091C0
    la a2, D_00886A50
    jal func_00539F80
    nop
    addiu v0, zero, 0x1
    sb v0, -0x5310(gp)
L_0033FEC8:
    lui v0, 0x87
    addiu v0, v0, 0x7240
    sw v0, 0x130(sp)
    lw v0, 0x130(sp)
    sw v0, -0x4368(gp)
L_0033FEDC:
    lw v0, -0x4368(gp)
    sw v0, 0x134(sp)
    lw v0, 0x140(sp)
    lw a0, 0x134(sp)
    lw a1, 0x60(v0)
    addiu a2, zero, 0x1
    jal func_00509280
    nop
    lw v1, 0x140(sp)
    sw v0, 0x64(v1)
    lw v1, 0x140(sp)
    lw a0, 0x64(v1)
    lui v1, 0x81
    lw v1, 0x5CA0(v1)
    beq a0, v1, L_0033FF4C
    nop
    lw v1, 0x140(sp)
    lw v1, 0x5C(v1)
    beqz v1, L_0033FF44
    nop
    lw v0, 0x140(sp)
    lw a0, 0x5C(v0)
    jal func_000D6700
    nop
    lw v1, 0x140(sp)
    sw zero, 0x5C(v1)
L_0033FF44:
    lw v1, 0x140(sp)
    sw zero, 0x60(v1)
L_0033FF4C:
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
    addiu sp, sp, 0x160
    jr ra
    nop
}
