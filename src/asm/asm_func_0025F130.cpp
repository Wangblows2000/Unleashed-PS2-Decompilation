/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BE0(void);
extern "C" void func_000FD090(void);
extern "C" void func_000FD0C0(void);
extern "C" void func_000FDA10(void);
extern "C" void func_000FE160(void);
extern "C" void func_000FE1A0(void);
extern "C" void func_001F0DB0(void);
extern "C" void func_0025F020(void);
extern "C" void func_0025F080(void);
extern "C" void func_0025F0E0(void);
extern "C" void func_0025F0F0(void);
extern "C" void func_0025F110(void);
extern "C" void func_0025F540(void);
extern "C" void func_0025F750(void);
extern "C" void func_00260140(void);
extern "C" void func_00539F80(void);
extern "C" void hkaAnimatedSkeleton_Construct(void);
extern "C" void func_00552420(void);
extern "C" void func_00552A30(void);
extern "C" void func_00553B80(void);
#pragma schedule off
extern "C" asm void func_0025F130(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    daddu s7, a3, zero
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    daddu a0, s3, zero
    daddu a1, zero, zero
    jal func_000FDA10
    sq s0, 0x0(sp)
    daddu a1, v0, zero
    jal func_000FE1A0
    addiu a0, sp, 0xC0
    lui a0, 0x82
    lw s1, 0xD8(sp)
    lw s0, 0xD4(sp)
    jal func_00553B80
    addiu a0, a0, -0x6CA0
    daddu a1, s0, zero
    daddu a2, s1, zero
    daddu a0, s4, zero
    daddu a3, zero, zero
    jal func_0025F750
    daddu t0, v0, zero
    lw v0, 0x0(v0)
    addiu a1, zero, 0x30
    lw v0, 0x0(v0)
    sw v0, 0x28(s4)
    lw a0, -0x5018(gp)
    jal func_00552A30
    addiu a2, zero, 0x3C
    addiu v1, zero, 0x30
    daddu a0, v0, zero
    beqz a0, L0025F1E4
    sh v1, 0x4(v0)
    jal hkaAnimatedSkeleton_Construct
    lw a1, 0x28(s4)
    daddu a0, v0, zero
L0025F1E4:
    sw a0, 0x2C(s4)
    lw a0, -0x5018(gp)
    lw s1, 0x44(a0)
    beqz s1, L0025F214
    addiu v1, a0, 0x44
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    sw v0, 0x4(v1)
    lw v0, 0x0(v1)
    lw v0, 0x0(v0)
    b L0025F218
    sw v0, 0x0(v1)
L0025F214:
    daddu s1, zero, zero
L0025F218:
    beql s1, zero, L0025F228
    addiu a1, zero, 0x4
    b L0025F234
    nop
L0025F228:
    jal func_00552420
    nop
    daddu s1, v0, zero
L0025F234:
    beql s1, zero, L0025F2A4
    sw s1, 0x30(s4)
    lw v0, 0x28(s4)
    addiu a0, s1, 0x4
    jal func_0025F110
    sw v0, 0x0(s1)
    jal func_0025F110
    addiu a0, s1, 0x10
    jal func_0025F0F0
    addiu a0, s1, 0x1C
    addiu a0, s1, 0x28
    jal func_0025F0E0
    daddu a1, zero, zero
    addiu a0, s1, 0x29
    jal func_0025F0E0
    daddu a1, zero, zero
    lw v0, 0x0(s1)
    addiu a0, s1, 0x10
    lw s0, 0x10(v0)
    jal func_0025F080
    daddu a1, s0, zero
    addiu a0, s1, 0x4
    jal func_0025F080
    daddu a1, s0, zero
    daddu a1, s0, zero
    jal func_0025F020
    addiu a0, s1, 0x1C
    sw s1, 0x30(s4)
L0025F2A4:
    lw v0, 0x1C(s3)
    lw s6, 0x1C(s2)
    addiu s5, v0, -0x1
    addu v0, s5, s6
    sw v0, 0x34(s4)
    addiu v0, v0, 0xA
    sh v0, 0x8C(s4)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    jal func_000D6BE0
    sll a0, v0, 2
    sw v0, 0x38(s4)
    lh v0, 0x8C(s4)
    jal func_000D6BE0
    sll a0, v0, 2
    sw v0, 0x3C(s4)
    lh v0, 0x8C(s4)
    jal func_000D6BE0
    sll a0, v0, 2
    sw v0, 0x40(s4)
    jal func_000FD090
    addiu a0, sp, 0x90
    daddu s1, zero, zero
    b L0025F344
    daddu s0, zero, zero
L0025F308:
    jal func_000FDA10
    daddu a0, s3, zero
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x90
    sll v0, s0, 2
    daddu a0, s4, zero
    addu v0, s7, v0
    daddu a1, s1, zero
    lw t0, 0x0(v0)
    addiu a2, sp, 0x90
    jal func_0025F540
    daddu a3, zero, zero
    addiu s0, s0, 0x1
    addiu s1, s1, 0x1
L0025F344:
    slt v0, s0, s5
    bnel v0, zero, L0025F308
    addiu a1, s0, 0x1
    b L0025F3B4
    daddu s0, zero, zero
L0025F358:
    jal func_000FDA10
    daddu a1, s0, zero
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x90
    lw v0, 0xA8(sp)
    slti at, v0, 0x80
    beql at, zero, L0025F398
    daddu a0, s4, zero
    daddu a0, s2, zero
    jal func_000FDA10
    daddu a1, zero, zero
    daddu a1, v0, zero
    jal func_000FE160
    addiu a0, sp, 0x90
    daddu a0, s4, zero
L0025F398:
    daddu a1, s1, zero
    addiu a2, sp, 0x90
    daddu a3, zero, zero
    jal func_0025F540
    addiu t0, zero, 0x1
    addiu s0, s0, 0x1
    addiu s1, s1, 0x1
L0025F3B4:
    slt v0, s0, s6
    bnel v0, zero, L0025F358
    daddu a0, s2, zero
    jal func_00260140
    daddu a0, s4, zero
    lw v0, -0x501C(gp)
    bnel v0, zero, L0025F414
    lw a0, -0x501C(gp)
    lb v0, -0x527C(gp)
    bnez v0, L0025F404
    nop
    lui a0, 0x88
    lui a1, 0xF
    lui a2, 0x88
    addiu a0, a0, -0x39C0
    addiu a1, a1, -0x2340
    jal func_00539F80
    addiu a2, a2, 0x1060
    addiu v0, zero, 0x1
    sb v0, -0x527C(gp)
L0025F404:
    lui v0, 0x88
    addiu v0, v0, -0x39C0
    sw v0, -0x501C(gp)
    lw a0, -0x501C(gp)
L0025F414:
    jal func_001F0DB0
    nop
    addiu a0, sp, 0x90
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xC0
    jal func_000FD0C0
    addiu a1, zero, -0x1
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
    addiu sp, sp, 0xF0
}
#pragma schedule on

