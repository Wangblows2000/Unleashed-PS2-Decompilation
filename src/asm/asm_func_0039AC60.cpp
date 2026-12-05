/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_0039B510(void);
extern "C" void func_0039B6B0(void);
extern "C" void func_0039B730(void);
extern "C" void func_0039B850(void);
extern "C" void func_0039B970(void);
extern "C" void func_0039B9B0(void);
extern "C" void func_0039B9F0(void);
extern "C" void func_0039BA60(void);
#pragma schedule off
extern "C" asm void func_0039AC60(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, zero, zero
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lh v1, 0x4(a1)
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    swc1 $f0, 0x8(a0)
    lw v1, 0xC(a1)
    lw s7, 0xC(a0)
    lw s4, 0x10(a0)
    lw s3, 0x14(a0)
    lw s2, 0x18(a0)
    lw s1, 0x1C(a0)
    lw s0, 0x20(a0)
    slt at, zero, v1
    lw s6, 0x24(a0)
    beqz at, L0039AD60
    daddu s5, a1, zero
    sw zero, 0xA0(sp)
L0039ACD4:
    lw a0, 0x2C(s5)
    lw v1, 0xA0(sp)
    addu v1, a0, v1
    lw a1, 0x0(v1)
    beqz a1, L0039AD40
    nop
    lui v0, 0xC71C
    addiu a0, s7, 0x1C
    ori v0, v0, 0x4000
    sw v0, 0x4(s7)
    sw a1, 0x2C(s7)
    lhu v0, 0x0(a1)
    sh v0, 0x2(s7)
    lh v0, 0x0(a1)
    andi v0, v0, 0x7FF
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    jal func_0039B6B0
    swc1 $f0, 0x8(s7)
    sw v0, 0x30(s7)
    daddu a0, s7, zero
    lh v0, 0x4(s5)
    mtc1 v0, $f0
    jal func_0039B510
    cvt.s.w $f12, $f0
    nop
L0039AD40:
    lw v1, 0xA0(sp)
    addiu fp, fp, 0x1
    addiu v1, v1, 0x4
    sw v1, 0xA0(sp)
    lw v1, 0xC(s5)
    slt v1, fp, v1
    bnez v1, L0039ACD4
    addiu s7, s7, 0x40
L0039AD60:
    lw v1, 0xC(s5)
    slt at, zero, v1
    beqz at, L0039AE20
    daddu s7, zero, zero
    daddu fp, zero, zero
L0039AD74:
    lw v1, 0x30(s5)
    addu v1, v1, fp
    lw a3, 0x0(v1)
    beqz a3, L0039AE08
    nop
    lui v1, 0xC71C
    addiu v0, zero, 0x4000
    ori v1, v1, 0x4000
    sw v1, 0x4(s4)
    sw a3, 0x14(s4)
    lhu v1, 0x0(a3)
    sh v1, 0x2(s4)
    lh v1, 0x0(a3)
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    swc1 $f0, 0x8(s4)
    lhu v1, 0x2(s4)
    andi v1, v1, 0xC000
    bne v1, v0, L0039ADE0
    nop
    addiu a0, s4, 0x10
    addiu a1, s4, 0x1C
    jal func_0039B9F0
    addiu a2, s4, 0x20
    b L0039ADF0
    sw v0, 0x18(s4)
L0039ADE0:
    daddu a1, a3, zero
    jal func_0039B970
    addiu a0, s4, 0x10
    sw v0, 0x18(s4)
L0039ADF0:
    lh v0, 0x4(s5)
    daddu a0, s4, zero
    mtc1 v0, $f0
    jal func_0039B730
    cvt.s.w $f12, $f0
    nop
L0039AE08:
    lw v1, 0xC(s5)
    addiu s7, s7, 0x1
    addiu s4, s4, 0x28
    slt v1, s7, v1
    bnez v1, L0039AD74
    addiu fp, fp, 0x4
L0039AE20:
    lw v1, 0xC(s5)
    slt at, zero, v1
    beqz at, L0039AEE0
    daddu s4, zero, zero
    daddu s7, zero, zero
L0039AE34:
    lw v1, 0x34(s5)
    addu v1, v1, s7
    lw a3, 0x0(v1)
    beqz a3, L0039AEC8
    nop
    lui v1, 0xC71C
    addiu v0, zero, 0x4000
    ori v1, v1, 0x4000
    sw v1, 0x4(s3)
    sw a3, 0x14(s3)
    lhu v1, 0x0(a3)
    sh v1, 0x2(s3)
    lh v1, 0x0(a3)
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    swc1 $f0, 0x8(s3)
    lhu v1, 0x2(s3)
    andi v1, v1, 0xC000
    bne v1, v0, L0039AEA0
    nop
    addiu a0, s3, 0x10
    addiu a1, s3, 0x1C
    jal func_0039B9F0
    addiu a2, s3, 0x20
    b L0039AEB0
    sw v0, 0x18(s3)
L0039AEA0:
    daddu a1, a3, zero
    jal func_0039B970
    addiu a0, s3, 0x10
    sw v0, 0x18(s3)
L0039AEB0:
    lh v0, 0x4(s5)
    daddu a0, s3, zero
    mtc1 v0, $f0
    jal func_0039B730
    cvt.s.w $f12, $f0
    nop
L0039AEC8:
    lw v1, 0xC(s5)
    addiu s4, s4, 0x1
    addiu s3, s3, 0x28
    slt v1, s4, v1
    bnez v1, L0039AE34
    addiu s7, s7, 0x4
L0039AEE0:
    lw v1, 0xC(s5)
    slt at, zero, v1
    beqz at, L0039AFA0
    daddu s3, zero, zero
    daddu s4, zero, zero
L0039AEF4:
    lw v1, 0x38(s5)
    addu v1, v1, s4
    lw a3, 0x0(v1)
    beqz a3, L0039AF88
    nop
    lui v1, 0xC71C
    addiu v0, zero, 0x4000
    ori v1, v1, 0x4000
    sw v1, 0x4(s2)
    sw a3, 0x14(s2)
    lhu v1, 0x0(a3)
    sh v1, 0x2(s2)
    lh v1, 0x0(a3)
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    swc1 $f0, 0x8(s2)
    lhu v1, 0x2(s2)
    andi v1, v1, 0xC000
    bne v1, v0, L0039AF60
    nop
    addiu a0, s2, 0x10
    addiu a1, s2, 0x1C
    jal func_0039B9F0
    addiu a2, s2, 0x20
    b L0039AF70
    sw v0, 0x18(s2)
L0039AF60:
    daddu a1, a3, zero
    jal func_0039B970
    addiu a0, s2, 0x10
    sw v0, 0x18(s2)
L0039AF70:
    lh v0, 0x4(s5)
    daddu a0, s2, zero
    mtc1 v0, $f0
    jal func_0039B730
    cvt.s.w $f12, $f0
    nop
L0039AF88:
    lw v1, 0xC(s5)
    addiu s3, s3, 0x1
    addiu s2, s2, 0x28
    slt v1, s3, v1
    bnez v1, L0039AEF4
    addiu s4, s4, 0x4
L0039AFA0:
    lw v1, 0xC(s5)
    slt at, zero, v1
    beqz at, L0039B060
    daddu s2, zero, zero
    daddu s3, zero, zero
L0039AFB4:
    lw v1, 0x3C(s5)
    addu v1, v1, s3
    lw a3, 0x0(v1)
    beqz a3, L0039B048
    nop
    lui v1, 0xC71C
    addiu v0, zero, 0x4000
    ori v1, v1, 0x4000
    sw v1, 0x4(s1)
    sw a3, 0x14(s1)
    lhu v1, 0x0(a3)
    sh v1, 0x2(s1)
    lh v1, 0x0(a3)
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    swc1 $f0, 0x8(s1)
    lhu v1, 0x2(s1)
    andi v1, v1, 0xC000
    bne v1, v0, L0039B020
    nop
    addiu a0, s1, 0x10
    addiu a1, s1, 0x1C
    jal func_0039BA60
    addiu a2, s1, 0x20
    b L0039B030
    sw v0, 0x18(s1)
L0039B020:
    daddu a1, a3, zero
    jal func_0039B9B0
    addiu a0, s1, 0x10
    sw v0, 0x18(s1)
L0039B030:
    lh v0, 0x4(s5)
    daddu a0, s1, zero
    mtc1 v0, $f0
    jal func_0039B850
    cvt.s.w $f12, $f0
    nop
L0039B048:
    lw v1, 0xC(s5)
    addiu s2, s2, 0x1
    addiu s1, s1, 0x28
    slt v1, s2, v1
    bnez v1, L0039AFB4
    addiu s3, s3, 0x4
L0039B060:
    lw v1, 0xC(s5)
    slt at, zero, v1
    beqz at, L0039B120
    daddu s1, zero, zero
    daddu s2, zero, zero
L0039B074:
    lw v1, 0x40(s5)
    addu v1, v1, s2
    lw a3, 0x0(v1)
    beqz a3, L0039B108
    nop
    lui v1, 0xC71C
    addiu v0, zero, 0x4000
    ori v1, v1, 0x4000
    sw v1, 0x4(s0)
    sw a3, 0x14(s0)
    lhu v1, 0x0(a3)
    sh v1, 0x2(s0)
    lh v1, 0x0(a3)
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    swc1 $f0, 0x8(s0)
    lhu v1, 0x2(s0)
    andi v1, v1, 0xC000
    bne v1, v0, L0039B0E0
    nop
    addiu a0, s0, 0x10
    addiu a1, s0, 0x1C
    jal func_0039BA60
    addiu a2, s0, 0x20
    b L0039B0F0
    sw v0, 0x18(s0)
L0039B0E0:
    daddu a1, a3, zero
    jal func_0039B9B0
    addiu a0, s0, 0x10
    sw v0, 0x18(s0)
L0039B0F0:
    lh v0, 0x4(s5)
    daddu a0, s0, zero
    mtc1 v0, $f0
    jal func_0039B850
    cvt.s.w $f12, $f0
    nop
L0039B108:
    lw v1, 0xC(s5)
    addiu s1, s1, 0x1
    addiu s0, s0, 0x28
    slt v1, s1, v1
    bnez v1, L0039B074
    addiu s2, s2, 0x4
L0039B120:
    lw v1, 0xC(s5)
    slt at, zero, v1
    beqz at, L0039B1E0
    daddu s0, zero, zero
    daddu s1, zero, zero
L0039B134:
    lw v1, 0x44(s5)
    addu v1, v1, s1
    lw a3, 0x0(v1)
    beqz a3, L0039B1C8
    nop
    lui v1, 0xC71C
    addiu v0, zero, 0x4000
    ori v1, v1, 0x4000
    sw v1, 0x4(s6)
    sw a3, 0x14(s6)
    lhu v1, 0x0(a3)
    sh v1, 0x2(s6)
    lh v1, 0x0(a3)
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    swc1 $f0, 0x8(s6)
    lhu v1, 0x2(s6)
    andi v1, v1, 0xC000
    bne v1, v0, L0039B1A0
    nop
    addiu a0, s6, 0x10
    addiu a1, s6, 0x1C
    jal func_0039BA60
    addiu a2, s6, 0x20
    b L0039B1B0
    sw v0, 0x18(s6)
L0039B1A0:
    daddu a1, a3, zero
    jal func_0039B9B0
    addiu a0, s6, 0x10
    sw v0, 0x18(s6)
L0039B1B0:
    lh v0, 0x4(s5)
    daddu a0, s6, zero
    mtc1 v0, $f0
    jal func_0039B850
    cvt.s.w $f12, $f0
    nop
L0039B1C8:
    lw v1, 0xC(s5)
    addiu s0, s0, 0x1
    addiu s6, s6, 0x28
    slt v1, s0, v1
    bnez v1, L0039B134
    addiu s1, s1, 0x4
L0039B1E0:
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
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

