/* ASM FALLBACK: library code with pipeline nops not emitted by mwccps2 3.0.1 -O4,s game settings */
#include "common.h"
extern "C" void func_00522E50(void);
#pragma schedule off
extern "C" asm void func_0052F290(void) {
    addiu sp, sp, -0xC0
    lui a3, 0x8A
    sd ra, 0x40(sp)
    daddu t0, zero, zero
    sq s3, 0x30(sp)
    addiu a3, a3, -0x1380
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    addiu v1, zero, -0x1
L0052F2B8:
    sb v1, 0x0(a3)
    addiu t0, t0, 0x8
    sb v1, 0x1(a3)
    slti v0, t0, 0x80
    sb v1, 0x2(a3)
    sb v1, 0x3(a3)
    sb v1, 0x4(a3)
    sb v1, 0x5(a3)
    sb v1, 0x6(a3)
    sb v1, 0x7(a3)
    bnez v0, L0052F2B8
    addiu a3, a3, 0x8
    lw v0, 0x8(a2)
    lw s0, 0xC(a2)
    lw t9, 0x10(a2)
    blez v0, L0052F4E8
    daddu t5, zero, zero
    lui v0, 0x8A
    addiu t2, zero, 0x1
    addiu v0, v0, -0x1380
    addiu v1, zero, 0x401
    addiu a3, zero, 0x403
    addiu t0, zero, 0x1001
    addiu t1, zero, 0x1003
L0052F318:
    lhu t3, 0x0(s0)
    blez t3, L0052F4D0
    daddu s2, zero, zero
    nop
L0052F328:
    lw t4, 0x4(a2)
    daddu t8, zero, zero
    daddu t7, zero, zero
    daddu t6, zero, zero
    b L0052F458
    daddu s1, zero, zero
L0052F340:
    lw t3, 0x0(a2)
    sllv s3, t2, t6
    and s3, t3, s3
    sltu s3, zero, s3
    xori s3, s3, 0x1
    beqz s3, L0052F380
    nop
    nop
L0052F360:
    addiu t6, t6, 0x1
    sllv s3, t2, t6
    and s3, t3, s3
    sltu s3, zero, s3
    xori s3, s3, 0x1
    bnez s3, L0052F360
    nop
    nop
L0052F380:
    beqz t6, L0052F390
    nop
    b L0052F448
    nop
L0052F390:
    lw t3, 0x0(a1)
    beq t3, t1, L0052F428
    nop
    beq t3, t0, L0052F400
    nop
    beq t3, a3, L0052F3E0
    nop
    beq t3, v1, L0052F3C0
    nop
    b L0052F448
    nop
    nop
L0052F3C0:
    lhu t8, 0x0(t9)
    lw t3, 0xC(a1)
    sll s3, t8, 1
    addu s3, s3, t8
    sll s3, s3, 3
    addu t3, t3, s3
    b L0052F448
    addiu t8, t3, 0xC
L0052F3E0:
    lhu t8, 0x0(t9)
    lw t3, 0xC(a1)
    sll s3, t8, 3
    addu s3, s3, t8
    sll s3, s3, 2
    addu t3, t3, s3
    b L0052F448
    addiu t8, t3, 0x18
L0052F400:
    lhu s3, 0x0(t9)
    lw t3, 0xC(a1)
    sll t7, s3, 2
    addu t7, t7, s3
    sll t7, t7, 1
    addu t7, t7, s3
    sll t7, t7, 2
    addu t3, t3, t7
    b L0052F448
    addiu t7, t3, 0xC
L0052F428:
    lhu s3, 0x0(t9)
    lw t3, 0xC(a1)
    sll t7, s3, 3
    subu t7, t7, s3
    sll t7, t7, 3
    addu t3, t3, t7
    addiu t7, t3, 0x18
    nop
L0052F448:
    addiu t6, t6, 0x1
    addiu t9, t9, 0x2
    addiu s1, s1, 0x1
    nop
L0052F458:
    slt t3, s1, t4
    bnez t3, L0052F340
    nop
    beqz t8, L0052F488
    nop
    lw t3, 0x0(t8)
    addu t3, v0, t3
    sb t2, 0x0(t3)
    lw t3, 0x4(t8)
    addu t3, v0, t3
    b L0052F4B8
    sb t2, 0x0(t3)
L0052F488:
    lw t3, 0x0(t7)
    addu t3, v0, t3
    sb t2, 0x0(t3)
    lw t3, 0x8(t7)
    addu t3, v0, t3
    sb t2, 0x0(t3)
    lw t3, 0x10(t7)
    addu t3, v0, t3
    sb t2, 0x0(t3)
    lw t3, 0x18(t7)
    addu t3, v0, t3
    sb t2, 0x0(t3)
L0052F4B8:
    lhu t3, 0x0(s0)
    addiu s2, s2, 0x1
    slt t3, s2, t3
    bnez t3, L0052F328
    nop
    nop
L0052F4D0:
    lw t3, 0x8(a2)
    addiu t5, t5, 0x1
    slt t3, t5, t3
    bnez t3, L0052F318
    addiu s0, s0, 0x2
    nop
L0052F4E8:
    lui t0, 0x8A
    daddu t1, zero, zero
    daddu a1, zero, zero
    addiu t0, t0, -0x1380
    daddu a3, zero, zero
    addiu a2, sp, 0x50
    addiu v1, zero, 0x1
L0052F504:
    lb v0, 0x0(t0)
    bne v0, v1, L0052F530
    nop
    addiu v0, t1, 0x1
    sb a3, 0x0(t0)
    dsll32 t1, v0, 24
    sw a1, 0x0(a2)
    dsra32 t1, t1, 24
    addiu a3, a3, 0x4
    addiu a2, a2, 0x4
    nop
L0052F530:
    addiu a1, a1, 0x1
    slti v0, a1, 0x80
    bnez v0, L0052F504
    addiu t0, t0, 0x1
    dsll32 a2, t1, 24
    addiu a1, sp, 0x50
    jal func_00522E50
    dsra32 a2, a2, 24
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

