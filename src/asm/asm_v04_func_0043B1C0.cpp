/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void Heap_Alloc(void);
extern "C" void func_000D6700(void);
extern "C" void func_000FD9C0(void);
extern "C" void func_00504520(void);
extern "C" void CTextureSwap_Construct(void);
extern "C" void func_00509280(void);
extern "C" void func_0051ED40(void);
extern "C" void func_0051ED60(void);
extern "C" void func_00539F80(void);
extern "C" void func_00682150(void);
#pragma schedule off
extern "C" asm void func_0043B1C0(void) {
    addiu sp, sp, -0x120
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
    lui a2, 0x76
    addiu a2, a2, 0x50F0
    addiu a1, sp, 0xC0
    addiu a0, zero, 0x4
L0043B204:
    lw v1, 0x0(a2)
    lw v0, 0x4(a2)
    addiu a2, a2, 0x8
    addiu a0, a0, -0x1
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a1, a1, 0x8
    bgtz a0, L0043B204
    nop
    daddu s2, zero, zero
    b L0043B2BC
    nop
L0043B234:
    daddu s1, zero, zero
    b L0043B29C
    nop
L0043B240:
    lw a0, 0x110(sp)
    daddu a1, s1, zero
    jal func_000FD9C0
    nop
    daddu s5, v0, zero
    lw v0, 0x8(s5)
    sw v0, 0xF4(sp)
    lw v0, 0xF4(sp)
    sw v0, 0xF0(sp)
    sll v0, s2, 2
    addu v0, v0, sp
    lw a0, 0xF0(sp)
    lw a1, 0xC0(v0)
    jal func_00682150
    nop
    beqz v0, L0043B298
    nop
    sll v0, s2, 2
    addu v0, v0, sp
    sw s1, 0xA0(v0)
    b L0043B2B8
    nop
L0043B298:
    addiu s1, s1, 0x1
L0043B29C:
    lw v0, 0x110(sp)
    lw v0, 0x1C(v0)
    sw v0, 0xEC(sp)
    lw v0, 0xEC(sp)
    slt v0, s1, v0
    bnez v0, L0043B240
    nop
L0043B2B8:
    addiu s2, s2, 0x1
L0043B2BC:
    slti v0, s2, 0x8
    bnez v0, L0043B234
    nop
    addiu a0, zero, 0x8
    jal func_0051ED40
    nop
    daddu a0, v0, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    daddu a3, zero, zero
    jal Heap_Alloc
    nop
    lw v1, 0x100(sp)
    sw v0, 0x4(v1)
    lw v0, 0x100(sp)
    lw a0, 0x100(sp)
    addiu a1, zero, 0x8
    lw a2, 0x4(v0)
    jal func_0051ED60
    nop
    daddu s0, zero, zero
    b L0043B3A4
    nop
L0043B318:
    sll v0, s0, 2
    addu v0, v0, sp
    lw a0, 0x110(sp)
    lw a1, 0xA0(v0)
    jal func_000FD9C0
    nop
    daddu s3, v0, zero
    lw v0, 0x18(s3)
    sw v0, 0xE8(sp)
    lw fp, 0xE8(sp)
    sll v0, s0, 2
    addu v0, v0, sp
    lw a0, 0x110(sp)
    lw a1, 0xA0(v0)
    jal func_000FD9C0
    nop
    daddu s4, v0, zero
    lw s7, 0x14(s4)
    daddu s6, s7, zero
    lw v0, 0x100(sp)
    lw a0, 0x0(v0)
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
    addiu s0, s0, 0x1
L0043B3A4:
    slti v0, s0, 0x8
    bnez v0, L0043B318
    nop
    lw v0, -0x4368(gp)
    bnez v0, L0043B414
    nop
    lb v0, -0x5310(gp)
    bnez v0, L0043B400
    nop
    lui a0, 0x87
    addiu a0, a0, 0x7240
    jal CTextureSwap_Construct
    nop
    lui a0, 0x87
    addiu a0, a0, 0x7240
    lui a1, 0x51
    addiu a1, a1, -0x6E40
    lui a2, 0x89
    addiu a2, a2, 0x79C0
    jal func_00539F80
    nop
    addiu v0, zero, 0x1
    sb v0, -0x5310(gp)
L0043B400:
    lui v0, 0x87
    addiu v0, v0, 0x7240
    sw v0, 0xF8(sp)
    lw v0, 0xF8(sp)
    sw v0, -0x4368(gp)
L0043B414:
    lw v0, -0x4368(gp)
    sw v0, 0xFC(sp)
    lw v0, 0x100(sp)
    lw a0, 0xFC(sp)
    lw a1, 0x0(v0)
    addiu a2, zero, 0x1
    jal func_00509280
    nop
    lw v1, 0x100(sp)
    sw v0, 0x8(v1)
    lw v1, 0x100(sp)
    lw a0, 0x8(v1)
    lui v1, 0x81
    lw v1, 0x5CA0(v1)
    beq a0, v1, L0043B484
    nop
    lw v1, 0x100(sp)
    lw v1, 0x4(v1)
    beqz v1, L0043B47C
    nop
    lw v0, 0x100(sp)
    lw a0, 0x4(v0)
    jal func_000D6700
    nop
    lw v1, 0x100(sp)
    sw zero, 0x4(v1)
L0043B47C:
    lw v1, 0x100(sp)
    sw zero, 0x0(v1)
L0043B484:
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
    addiu sp, sp, 0x120
    jr ra
    nop
}
#pragma schedule on

