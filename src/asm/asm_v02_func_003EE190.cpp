/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000ED300(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001ECFA0(void);
extern "C" void func_001F2790(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FE690(void);
extern "C" void Bitset128_ConstructWithBit(void);
extern "C" void func_001FEE70(void);
extern "C" void func_001FF1D0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E80(void);
extern "C" void func_003EE480(void);
extern "C" void func_003EE4A0(void);
#pragma schedule off
extern "C" asm void func_003EE190(void) {
    addiu sp, sp, -0x170
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu a0, s3, zero
    jal func_00212E80
    sq s0, 0x0(sp)
    lw v0, 0x4(v0)
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    beql v0, zero, L003EE454
    daddu v0, zero, zero
    jal func_00212E80
    daddu a0, s3, zero
    lw s5, 0x4(v0)
    b L003EE444
    daddu s2, zero, zero
L003EE1F4:
    jal func_00212E80
    daddu a0, s3, zero
    sll v1, s2, 1
    lw v0, 0x0(v0)
    addu v1, v1, s2
    sll s0, v1, 4
    addu v0, v0, s0
    lw v0, 0x28(v0)
    beql v0, zero, L003EE444
    addiu s2, s2, 0x1
    jal func_00212E80
    daddu a0, s3, zero
    lw v0, 0x0(v0)
    addu v0, v0, s0
    lw v0, 0x28(v0)
    lw s1, 0x1C(v0)
    jal func_001FE690
    addiu a0, sp, 0xD0
    daddu s6, v0, zero
    addiu a0, sp, 0xC0
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x1B
    daddu a0, s6, zero
    jal func_001FEE70
    daddu a1, v0, zero
    daddu a1, s1, zero
    jal func_001FF1D0
    daddu a0, v0, zero
    andi v0, v0, 0xFF
    beqz v0, L003EE440
    nop
    jal func_00212E80
    daddu a0, s3, zero
    lw v0, 0x0(v0)
    lwc1 $f0, -0x7EFC(gp)
    addu v0, v0, s0
    lwc1 $f1, 0x14(v0)
    c.le.s $f1, $f0
    bc1t L003EE440
    nop
    jal func_003EE4A0
    addiu a0, sp, 0x110
    jal func_003EE480
    addiu a0, sp, 0x140
    jal func_00212E80
    daddu a0, s3, zero
    lw v0, 0x0(v0)
    mtc1 zero, $f12
    addiu a1, sp, 0x110
    addu v0, v0, s0
    lw v0, 0x28(v0)
    lw a0, 0x0(v0)
    lw t9, 0x0(a0)
    lw t9, 0x24(t9)
    jalr ra, t9
    addiu a2, sp, 0x150
    lwc1 $f1, 0x164(sp)
    lui v0, 0x85
    lwc1 $f0, 0x154(sp)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x100
    sub.s $f0, $f1, $f0
    swc1 $f0, 0x4(s4)
    jal func_001F94C0
    sw v0, 0x10C(sp)
    daddu a1, s3, zero
    jal func_00212E20
    addiu a0, sp, 0xF0
    lui v0, 0x85
    sw zero, 0xB0(sp)
    addiu v0, v0, -0x5D40
    sw zero, 0xB8(sp)
    sw v0, 0xBC(sp)
    addiu a0, sp, 0xA0
    lui v0, 0xBF80
    addiu a1, sp, 0xB0
    sw v0, 0xB4(sp)
    lwc1 $f0, 0x4(s4)
    lui v0, 0x4060
    mtc1 v0, $f1
    jal func_0016F6D0
    mul.s $f12, $f1, $f0
    addiu a0, sp, 0xE0
    addiu a1, sp, 0xF0
    jal func_000ED300
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    jal func_001FE690
    sw v0, 0xBC(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x80
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0xB
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    lw a0, -0x5028(gp)
    jal func_001ECFA0
    daddu s0, v0, zero
    addiu a2, sp, 0xE0
    daddu t1, s0, zero
    daddu a0, v0, zero
    addiu a1, sp, 0x100
    addiu a3, sp, 0xF0
    jal func_001F2790
    daddu t0, a2, zero
    beql v0, zero, L003EE414
    lwc1 $f0, 0x4(s4)
    lwc1 $f0, 0x4(s4)
    lui v0, 0x3FC0
    lwc1 $f3, 0xF4(sp)
    lwc1 $f2, 0x104(sp)
    mtc1 v0, $f1
    nop
    mul.s $f0, $f1, $f0
    sub.s $f2, $f3, $f2
    c.le.s $f2, $f0
    bc1tl L003EE3FC
    lui v1, 0x85
    lui v1, 0x85
    addiu v0, zero, 0x1
    swc1 $f2, 0x8(s4)
    addiu v1, v1, -0x5D40
    sw v1, 0xEC(sp)
    sw v1, 0xFC(sp)
    b L003EE454
    sw v1, 0x10C(sp)
L003EE3FC:
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0xEC(sp)
    sw v1, 0xFC(sp)
    b L003EE454
    sw v1, 0x10C(sp)
L003EE414:
    lui v0, 0x4060
    mtc1 v0, $f1
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    addiu v0, zero, 0x1
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x8(s4)
    sw v1, 0xEC(sp)
    sw v1, 0xFC(sp)
    b L003EE454
    sw v1, 0x10C(sp)
L003EE440:
    addiu s2, s2, 0x1
L003EE444:
    slt v0, s2, s5
    bnez v0, L003EE1F4
    nop
    daddu v0, zero, zero
L003EE454:
    ld ra, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x170
}
#pragma schedule on

