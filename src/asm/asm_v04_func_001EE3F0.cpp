/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0010CEE0(void);
extern "C" void func_0010D340(void);
extern "C" void func_00364F90(void);
extern "C" void func_00369F60(void);
extern "C" void func_0036CAC0(void);
extern "C" void func_0041FB80(void);
extern "C" void func_00420340(void);
extern "C" void func_00420540(void);
extern "C" void func_00420550(void);
#pragma schedule off
extern "C" asm void func_001EE3F0(void) {
    addiu sp, sp, -0x90
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x34(a0)
    beqz v1, L001EE6D0
    daddu s0, a0, zero
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beqz v0, L001EE43C
    nop
    lw v1, 0x38(s0)
    xori v1, v1, 0x1
    sltiu v1, v1, 0x1
    beql v1, zero, L001EE6D4
    ld ra, 0x40(sp)
L001EE43C:
    jal func_00420340
    nop
    jal func_00420540
    daddu a0, v0, zero
    addiu a3, s0, 0x2A8
    addiu a1, zero, 0x30
    daddu a2, v0, zero
L001EE458:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L001EE458
    addiu a2, a2, 0x8
    addiu a3, s0, 0x428
    addiu a2, v0, 0x180
    addiu a1, zero, 0x12
L001EE484:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L001EE484
    addiu a2, a2, 0x8
    addiu a3, s0, 0x4B8
    addiu a2, v0, 0x210
    addiu a1, zero, 0x18
L001EE4B0:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L001EE4B0
    addiu a2, a2, 0x8
    addiu a1, v0, 0x2D0
    addiu a2, s0, 0x578
    addiu a0, zero, 0x12
L001EE4DC:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    addiu a2, a2, 0x8
    sw v0, 0x4(a1)
    bgtz a0, L001EE4DC
    addiu a1, a1, 0x8
    jal func_00420340
    nop
    jal func_00420550
    daddu a0, v0, zero
    lbu t1, 0x608(s0)
    addiu a2, s0, 0x610
    lbu t0, 0x609(s0)
    addiu a1, v0, 0x8
    lbu a3, 0x60A(s0)
    addiu a0, zero, 0xA
    lbu v1, 0x60B(s0)
    sb t1, 0x0(v0)
    sb t0, 0x1(v0)
    sb a3, 0x2(v0)
    sb v1, 0x3(v0)
    lbu t1, 0x60C(s0)
    lbu t0, 0x60D(s0)
    lbu a3, 0x60E(s0)
    lbu v1, 0x60F(s0)
    sb t1, 0x4(v0)
    sb t0, 0x5(v0)
    sb a3, 0x6(v0)
    sb v1, 0x7(v0)
L001EE558:
    lb v1, 0x0(a2)
    addiu a0, a0, -0x1
    lb v0, 0x1(a2)
    sb v1, 0x0(a1)
    addiu a2, a2, 0x2
    sb v0, 0x1(a1)
    bgtz a0, L001EE558
    addiu a1, a1, 0x2
    jal func_00420340
    nop
    jal func_00420540
    daddu a0, v0, zero
    lui a2, 0x76
    addiu a1, sp, 0x50
    addiu a2, a2, -0x3060
    addiu a0, zero, 0xF
L001EE598:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    sw v1, 0x0(a1)
    addiu a2, a2, 0x4
    addiu a1, a1, 0x4
    bgtz a0, L001EE598
    nop
    jal func_0041FB80
    daddu a0, v0, zero
    andi s1, v0, 0xFFFF
    daddu s2, zero, zero
    sll v1, s2, 1
L001EE5C8:
    addu v1, v1, s2
    sll v1, v1, 2
    addu v1, v1, sp
    addiu s0, v1, 0x50
    lw v1, 0x0(s0)
    sltu v1, s1, v1
    bnel v1, zero, L001EE6C4
    addiu s2, s2, 0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x4
    bne a0, v1, L001EE6C0
    nop
    jal func_0010CEE0
    lw a0, 0x8(s0)
    jal func_00364F90
    daddu s3, v0, zero
    andi a1, s3, 0xFFFF
    jal func_0036CAC0
    daddu a0, v0, zero
    bnez v0, L001EE6C0
    nop
    jal func_00364F90
    nop
    andi a1, s3, 0xFFFF
    jal func_00369F60
    daddu a0, v0, zero
    lw a3, -0x5028(gp)
    lw t0, 0x4(s0)
    lhu a2, 0x274(a3)
    slti at, a2, 0x20
    beqz at, L001EE6C0
    lw t1, 0x8(s0)
    daddu t2, zero, zero
    b L001EE67C
    andi a1, a2, 0xFFFF
L001EE654:
    addu a0, a3, v1
    lhu v1, 0x1F4(a0)
    bnel v1, t0, L001EE67C
    addiu t2, t2, 0x1
    lhu v1, 0x1F6(a0)
    bne v1, t1, L001EE678
    nop
    b L001EE68C
    addiu v1, zero, 0x1
L001EE678:
    addiu t2, t2, 0x1
L001EE67C:
    slt v1, t2, a1
    bnel v1, zero, L001EE654
    sll v1, t2, 2
    daddu v1, zero, zero
L001EE68C:
    bnez v1, L001EE6C0
    nop
    andi v1, a2, 0xFFFF
    sll v1, v1, 2
    addu v1, a3, v1
    sh t0, 0x1F4(v1)
    lhu v1, 0x274(a3)
    sll v1, v1, 2
    addu v1, a3, v1
    sh t1, 0x1F6(v1)
    lhu v1, 0x274(a3)
    addiu v1, v1, 0x1
    sh v1, 0x274(a3)
L001EE6C0:
    addiu s2, s2, 0x1
L001EE6C4:
    sltiu v1, s2, 0x5
    bnel v1, zero, L001EE5C8
    sll v1, s2, 1
L001EE6D0:
    ld ra, 0x40(sp)
L001EE6D4:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

