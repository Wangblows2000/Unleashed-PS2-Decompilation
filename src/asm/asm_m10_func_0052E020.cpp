/* ASM FALLBACK: library code with pipeline/alignment nops not emitted by mwccps2 3.0.1 -O4,s; C not attempted */
#include "common.h"
extern "C" void func_00529DB0(void);
extern "C" void func_005371A0(void);
extern "C" void func_005371B0(void);
extern "C" void func_005371F0(void);
extern "C" void func_00537240(void);
extern "C" void func_00537260(void);
#pragma schedule off
extern "C" asm void func_0052E020(void) {
    addiu sp, sp, -0x1C0
    daddu t2, zero, zero
    sd ra, 0x90(sp)
    daddu t1, zero, zero
    sq fp, 0x80(sp)
    daddu t0, zero, zero
    sq s7, 0x70(sp)
    daddu a3, zero, zero
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    daddu s6, zero, zero
    sq s4, 0x40(sp)
    daddu s5, a1, zero
    sq s3, 0x30(sp)
    daddu s4, zero, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a1, 0x0(a0)
    sw zero, 0x190(sp)
    sw zero, 0x180(sp)
    andi v1, a1, 0x400
    sw zero, 0x170(sp)
    sw zero, 0x160(sp)
    sw zero, 0x150(sp)
    beqz v1, L0052E098
    sb zero, 0x14F(sp)
    addiu v1, zero, 0x3
    b L0052E0A0
    sw v1, 0x120(sp)
L0052E098:
    addiu v1, zero, 0x4
    sw v1, 0x120(sp)
L0052E0A0:
    lw v1, 0x20(a0)
    andi v1, v1, 0x40
    bnel v1, zero, L0052E0C4
    lw v1, 0x120(sp)
    lw v1, 0x30(a0)
    andi v1, v1, 0x40
    beql v1, zero, L0052E0D0
    lw v1, 0xC(s5)
    lw v1, 0x120(sp)
L0052E0C4:
    addiu v1, v1, 0x1
    sw v1, 0x120(sp)
    lw v1, 0xC(s5)
L0052E0D0:
    daddu a2, zero, zero
    lw t3, 0x10(s5)
    daddu t4, zero, zero
    addiu t9, zero, 0x1
    daddiu t6, zero, 0x10
    sw v1, 0x1A0(sp)
    daddiu t8, zero, 0x8
    lw v1, 0x4(s5)
    sq v1, 0xF0(sp)
    b L0052E440
    addiu v1, zero, 0x3
L0052E0FC:
    sllv t7, t9, a2
    and t7, t5, t7
    sltu t7, zero, t7
    xori t7, t7, 0x1
    beqz t7, L0052E138
    nop
    nop
L0052E118:
    addiu a2, a2, 0x1
    sllv t7, t9, a2
    and t7, t5, t7
    sltu t7, zero, t7
    xori t7, t7, 0x1
    bnez t7, L0052E118
    nop
    nop
L0052E138:
    beq a2, v1, L0052E3C8
    nop
    addiu t5, zero, 0x2
    beq a2, t5, L0052E330
    nop
    beq a2, t9, L0052E290
    nop
    beqz a2, L0052E168
    nop
    b L0052E430
    nop
    nop
L0052E168:
    addiu t5, zero, 0x1003
    beq a1, t5, L0052E260
    nop
    addiu t5, zero, 0x403
    beq a1, t5, L0052E230
    nop
    beq a1, v1, L0052E208
    nop
    addiu t5, zero, 0x1001
    beq a1, t5, L0052E1E8
    nop
    addiu t5, zero, 0x401
    beq a1, t5, L0052E1C8
    nop
    beq a1, t9, L0052E1B0
    nop
    b L0052E430
    nop
L0052E1B0:
    lw t5, 0xC(a0)
    daddiu t2, zero, 0xC
    daddu s1, t3, zero
    b L0052E430
    sw t5, 0x190(sp)
    nop
L0052E1C8:
    lw t5, 0xC(a0)
    daddiu t2, zero, 0x18
    daddu s1, t3, zero
    sw t5, 0x190(sp)
    addiu t5, t5, 0xC
    b L0052E430
    sw t5, 0x160(sp)
    nop
L0052E1E8:
    lw t5, 0xC(a0)
    daddiu t2, zero, 0x2C
    daddu s1, t3, zero
    sw t5, 0x190(sp)
    addiu t5, t5, 0xC
    b L0052E430
    sw t5, 0x150(sp)
    nop
L0052E208:
    lw t5, 0xC(a0)
    daddiu t2, zero, 0x18
    daddu s1, t3, zero
    daddu t1, t2, zero
    daddu fp, t3, zero
    sw t5, 0x190(sp)
    addiu t5, t5, 0xC
    b L0052E430
    sw t5, 0x180(sp)
    nop
L0052E230:
    lw t5, 0xC(a0)
    daddiu t2, zero, 0x24
    daddu s1, t3, zero
    daddu t1, t2, zero
    daddu fp, t3, zero
    sw t5, 0x190(sp)
    addiu t5, t5, 0xC
    sw t5, 0x180(sp)
    lw t5, 0x190(sp)
    addiu t5, t5, 0x18
    b L0052E430
    sw t5, 0x160(sp)
L0052E260:
    lw t5, 0xC(a0)
    daddiu t2, zero, 0x38
    daddu s1, t3, zero
    daddu t1, t2, zero
    daddu fp, t3, zero
    sw t5, 0x190(sp)
    addiu t5, t5, 0xC
    sw t5, 0x180(sp)
    lw t5, 0x190(sp)
    addiu t5, t5, 0x18
    b L0052E430
    sw t5, 0x150(sp)
L0052E290:
    lw t5, 0x10(a0)
    addiu t7, zero, 0x60
    beq t5, t7, L0052E310
    nop
    addiu t7, zero, 0x20
    beq t5, t7, L0052E300
    nop
    addiu t7, zero, 0x8
    beq t5, t7, L0052E2E8
    nop
    addiu t7, zero, 0x2
    beq t5, t7, L0052E2D0
    nop
    b L0052E430
    nop
    nop
L0052E2D0:
    lw t5, 0x1C(a0)
    daddiu t1, zero, 0xC
    daddu fp, t3, zero
    b L0052E430
    sw t5, 0x180(sp)
    nop
L0052E2E8:
    lw t5, 0x1C(a0)
    sb t6, 0x14F(sp)
    sw t3, 0x130(sp)
    b L0052E430
    sw t5, 0x170(sp)
    nop
L0052E300:
    lw s6, 0x1C(a0)
    daddu t0, t8, zero
    b L0052E430
    daddu s7, t3, zero
L0052E310:
    lw s6, 0x1C(a0)
    daddu t0, t6, zero
    daddu a3, t6, zero
    daddu s7, t3, zero
    daddu s0, t3, zero
    b L0052E430
    addiu s4, s6, 0x8
    nop
L0052E330:
    lw t5, 0x20(a0)
    addiu t7, zero, 0x60
    beq t5, t7, L0052E3A8
    nop
    addiu t7, zero, 0x40
    beq t5, t7, L0052E398
    nop
    addiu t7, zero, 0x20
    beq t5, t7, L0052E388
    nop
    addiu t7, zero, 0x8
    beq t5, t7, L0052E370
    nop
    b L0052E430
    nop
    nop
L0052E370:
    lw t5, 0x2C(a0)
    sb t6, 0x14F(sp)
    sw t3, 0x130(sp)
    b L0052E430
    sw t5, 0x170(sp)
    nop
L0052E388:
    lw s6, 0x2C(a0)
    daddu t0, t8, zero
    b L0052E430
    daddu s7, t3, zero
L0052E398:
    lw s4, 0x2C(a0)
    daddu a3, t8, zero
    b L0052E430
    daddu s0, t3, zero
L0052E3A8:
    lw s6, 0x2C(a0)
    daddu t0, t6, zero
    daddu a3, t6, zero
    daddu s7, t3, zero
    daddu s0, t3, zero
    b L0052E430
    addiu s4, s6, 0x8
    nop
L0052E3C8:
    lw t5, 0x30(a0)
    addiu t7, zero, 0x60
    beq t5, t7, L0052E418
    nop
    addiu t7, zero, 0x40
    beq t5, t7, L0052E408
    nop
    addiu t7, zero, 0x20
    beq t5, t7, L0052E3F8
    nop
    b L0052E430
    nop
L0052E3F8:
    lw s6, 0x3C(a0)
    daddu t0, t8, zero
    b L0052E430
    daddu s7, t3, zero
L0052E408:
    lw s4, 0x3C(a0)
    daddu s0, t3, zero
    b L0052E430
    daddu a3, t8, zero
L0052E418:
    lw s6, 0x3C(a0)
    daddu t0, t6, zero
    daddu a3, t6, zero
    daddu s7, t3, zero
    daddu s0, t3, zero
    addiu s4, s6, 0x8
L0052E430:
    addiu a2, a2, 0x1
    addiu t3, t3, 0x2
    addiu t4, t4, 0x1
    nop
L0052E440:
    lq t5, 0xF0(sp)
    slt t5, t4, t5
    bnel t5, zero, L0052E0FC
    lw t5, 0x0(s5)
    lw v1, 0x8(s5)
    blez v1, L0052E910
    sw zero, 0x1B0(sp)
    andi v0, t2, 0xFF
    sq v0, 0xE0(sp)
    andi v0, t1, 0xFF
    sq v0, 0xD0(sp)
    lbu v0, 0x14F(sp)
    daddu v0, v0, zero
    sq v0, 0xC0(sp)
    andi v0, t0, 0xFF
    sq v0, 0xB0(sp)
    andi v0, a3, 0xFF
    sq v0, 0xA0(sp)
    lw v0, 0x1A0(sp)
L0052E48C:
    lhu v0, 0x0(v0)
    sw v0, 0x110(sp)
    lui v0, 0x8A
    lw v1, -0x377C(v0)
    addiu v0, zero, 0x2710
    mult v1, v1, v0
    lw v0, 0x1B0(sp)
    jal func_00529DB0
    addu a0, v0, v1
L0052E4B0:
    lw v0, 0x110(sp)
    slti at, v0, 0x1B
    bnez at, L0052E4D8
    nop
    addiu v0, zero, 0x1A
    sw v0, 0x100(sp)
    lw v0, 0x110(sp)
    addiu v0, v0, -0x18
    b L0052E4E0
    sw v0, 0x110(sp)
L0052E4D8:
    sw v0, 0x100(sp)
    sw zero, 0x110(sp)
L0052E4E0:
    jal func_005371F0
    nop
    jal func_005371A0
    addiu a0, zero, 0x1
    lw a1, 0x100(sp)
    daddu a0, v0, zero
    lw a2, 0x120(sp)
    jal func_00537240
    addiu a3, zero, 0x4
    lw v1, 0x100(sp)
    blez v1, L0052E898
    daddu a2, zero, zero
    lui a3, 0x4F00
    lui a0, 0x437F
    mtc1 a3, $f2
    lui v1, 0x8A
    mtc1 a0, $f3
    lui a3, 0x4300
    addiu v1, v1, -0x1380
    lui a1, 0x3F80
    lui a0, 0x8000
    mtc1 a3, $f1
L0052E538:
    lhu t0, 0x0(s1)
    lq a3, 0xE0(sp)
    mult t0, t0, a3
    lw a3, 0x190(sp)
    addu a3, a3, t0
    lwc1 $f0, 0x0(a3)
    swc1 $f0, 0x0(v0)
    lwc1 $f0, 0x4(a3)
    swc1 $f0, 0x4(v0)
    lwc1 $f0, 0x8(a3)
    lw a3, 0x160(sp)
    beqz a3, L0052E590
    swc1 $f0, 0x8(v0)
    lhu t0, 0x0(s1)
    lq a3, 0xE0(sp)
    mult t0, t0, a3
    lw a3, 0x160(sp)
    addu s3, a3, t0
    lwc1 $f0, 0x8(s3)
    b L0052E5C0
    swc1 $f0, 0xC(v0)
    nop
L0052E590:
    lhu t0, 0x0(s1)
    lq a3, 0xE0(sp)
    mult t0, t0, a3
    lw a3, 0x150(sp)
    addu s2, a3, t0
    lwc1 $f0, 0x4(s2)
    swc1 $f0, 0xC(v0)
    lwc1 $f0, 0xC(s2)
    swc1 $f0, 0x30(v0)
    lwc1 $f0, 0x14(s2)
    swc1 $f0, 0x34(v0)
    nop
L0052E5C0:
    lw a3, 0x4(s5)
    sll t1, a3, 1
    lw a3, 0x180(sp)
    beqz a3, L0052E608
    addu s1, s1, t1
    lhu t0, 0x0(fp)
    lq a3, 0xD0(sp)
    addu fp, fp, t1
    mult t0, t0, a3
    lw a3, 0x180(sp)
    addu t0, a3, t0
    lw a3, 0x0(t0)
    sw a3, 0x10(v0)
    lw a3, 0x4(t0)
    sw a3, 0x14(v0)
    lw a3, 0x8(t0)
    sw a3, 0x18(v0)
    sw a1, 0x1C(v0)
L0052E608:
    lw a3, 0x170(sp)
    beqz a3, L0052E758
    nop
    lw a3, 0x130(sp)
    lw t0, 0x4(s5)
    lhu t1, 0x0(a3)
    sll t0, t0, 1
    lq a3, 0xC0(sp)
    mult t1, t1, a3
    lw a3, 0x130(sp)
    addu a3, a3, t0
    sw a3, 0x130(sp)
    lw a3, 0x170(sp)
    addu t1, a3, t1
    lwc1 $f0, 0x0(t1)
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1tl L0052E664
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 t0, $f0
    b L0052E678
    lwc1 $f0, 0x4(t1)
L0052E664:
    cvt.w.s $f0, $f0
    mfc1 t0, $f0
    nop
    or t0, t0, a0
    lwc1 $f0, 0x4(t1)
L0052E678:
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1tl L0052E698
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 a3, $f0
    b L0052E6AC
    lwc1 $f0, 0x8(t1)
L0052E698:
    cvt.w.s $f0, $f0
    mfc1 a3, $f0
    nop
    or a3, a3, a0
    lwc1 $f0, 0x8(t1)
L0052E6AC:
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1tl L0052E6CC
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 t3, $f0
    b L0052E6E0
    lwc1 $f0, 0xC(t1)
L0052E6CC:
    cvt.w.s $f0, $f0
    mfc1 t3, $f0
    nop
    or t3, t3, a0
    lwc1 $f0, 0xC(t1)
L0052E6E0:
    mul.s $f0, $f1, $f0
    c.le.s $f2, $f0
    bc1tl L0052E700
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 t2, $f0
    b L0052E710
    nop
L0052E700:
    cvt.w.s $f0, $f0
    mfc1 t2, $f0
    nop
    or t2, t2, a0
L0052E710:
    beqz s6, L0052E748
    nop
    addiu t0, t0, 0x1
    addiu a3, a3, 0x1
    srl t1, t0, 1
    srl t0, a3, 1
    sw t1, 0x10(v0)
    addiu a3, t3, 0x1
    sw t0, 0x14(v0)
    srl a3, a3, 1
    sw a3, 0x18(v0)
    b L0052E758
    sw t2, 0x1C(v0)
    nop
L0052E748:
    sw t0, 0x10(v0)
    sw a3, 0x14(v0)
    sw t3, 0x18(v0)
    sw t2, 0x1C(v0)
L0052E758:
    beqz s6, L0052E790
    nop
    lhu t1, 0x0(s7)
    lq a3, 0xB0(sp)
    lw t0, 0x4(s5)
    mult t1, t1, a3
    sll a3, t0, 1
    addu s7, s7, a3
    addu a3, s6, t1
    lwc1 $f0, 0x0(a3)
    swc1 $f0, 0x20(v0)
    lwc1 $f0, 0x4(a3)
    swc1 $f0, 0x24(v0)
    nop
L0052E790:
    lw a3, 0x160(sp)
    beqz a3, L0052E800
    nop
    lw a3, 0x0(s3)
    addu a3, v1, a3
    lb a3, 0x0(a3)
    sw a3, 0x28(v0)
    lw a3, 0x4(s3)
    addu a3, v1, a3
    lb a3, 0x0(a3)
    beqz s4, L0052E7F8
    sw a3, 0x2C(v0)
    lhu t1, 0x0(s0)
    lq a3, 0xA0(sp)
    lw t0, 0x4(s5)
    mult t1, t1, a3
    sll a3, t0, 1
    addu s0, s0, a3
    addu a3, s4, t1
    lwc1 $f0, 0x0(a3)
    swc1 $f0, 0x30(v0)
    lwc1 $f0, 0x4(a3)
    swc1 $f0, 0x34(v0)
    b L0052E880
    addiu v0, v0, 0x40
    nop
L0052E7F8:
    b L0052E880
    addiu v0, v0, 0x30
L0052E800:
    lw a3, 0x0(s2)
    addu a3, v1, a3
    lb a3, 0x0(a3)
    sw a3, 0x28(v0)
    lw a3, 0x8(s2)
    addu a3, v1, a3
    lb a3, 0x0(a3)
    sw a3, 0x2C(v0)
    lw a3, 0x10(s2)
    addu a3, v1, a3
    lb a3, 0x0(a3)
    sw a3, 0x38(v0)
    lw a3, 0x18(s2)
    addu a3, v1, a3
    lb a3, 0x0(a3)
    beqz s4, L0052E878
    sw a3, 0x3C(v0)
    lhu t1, 0x0(s0)
    lq a3, 0xA0(sp)
    lw t0, 0x4(s5)
    mult t1, t1, a3
    sll a3, t0, 1
    addu s0, s0, a3
    addu a3, s4, t1
    lwc1 $f0, 0x0(a3)
    swc1 $f0, 0x40(v0)
    lwc1 $f0, 0x4(a3)
    swc1 $f0, 0x44(v0)
    b L0052E880
    addiu v0, v0, 0x50
L0052E878:
    addiu v0, v0, 0x40
    nop
L0052E880:
    lw a3, 0x100(sp)
    addiu a2, a2, 0x1
    slt a3, a2, a3
    bnez a3, L0052E538
    nop
    nop
L0052E898:
    jal func_00537260
    daddu a0, v0, zero
    jal func_005371B0
    daddu a0, v0, zero
    lw v1, 0x110(sp)
    blez v1, L0052E8D8
    nop
    lw v1, 0x4(s5)
    sll a0, v1, 2
    lw v1, 0x130(sp)
    subu s1, s1, a0
    subu fp, fp, a0
    subu s7, s7, a0
    subu s0, s0, a0
    subu v1, v1, a0
    sw v1, 0x130(sp)
L0052E8D8:
    lw v1, 0x110(sp)
    bgtz v1, L0052E4B0
    nop
    lw v1, 0x1A0(sp)
    lw a0, 0x8(s5)
    addiu v1, v1, 0x2
    sw v1, 0x1A0(sp)
    lw v1, 0x1B0(sp)
    addiu v1, v1, 0x1
    sw v1, 0x1B0(sp)
    slt v1, v1, a0
    bnel v1, zero, L0052E48C
    lw v0, 0x1A0(sp)
    nop
L0052E910:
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
    addiu sp, sp, 0x1C0
}
#pragma schedule on

