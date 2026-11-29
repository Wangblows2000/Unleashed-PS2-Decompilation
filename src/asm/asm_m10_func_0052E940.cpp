/* ASM FALLBACK: library code with pipeline/alignment nops not emitted by mwccps2 3.0.1 -O4,s; C not attempted */
#include "common.h"
extern "C" void func_005371A0(void);
extern "C" void func_005371B0(void);
extern "C" void func_00537240(void);
extern "C" void func_00537260(void);
#pragma schedule off
extern "C" asm void func_0052E940(void) {
    addiu sp, sp, -0x1C0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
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
    lw v0, 0x0(a0)
    sw a0, 0x1BC(sp)
    sw zero, 0x180(sp)
    andi v0, v0, 0x400
    sw zero, 0x170(sp)
    sw zero, 0x160(sp)
    sw zero, 0x150(sp)
    sw zero, 0x140(sp)
    sb zero, 0x13F(sp)
    sb zero, 0x13E(sp)
    sb zero, 0x13D(sp)
    sb zero, 0x13C(sp)
    beqz v0, L0052E9BC
    sb zero, 0x13B(sp)
    addiu v0, zero, 0x3
    b L0052E9C4
    sw v0, 0x110(sp)
L0052E9BC:
    addiu v0, zero, 0x4
    sw v0, 0x110(sp)
L0052E9C4:
    lw v0, 0x1BC(sp)
    lw v0, 0x20(v0)
    andi v0, v0, 0x40
    bnel v0, zero, L0052E9F0
    lw v0, 0x110(sp)
    lw v0, 0x1BC(sp)
    lw v0, 0x30(v0)
    andi v0, v0, 0x40
    beql v0, zero, L0052E9FC
    addiu a0, zero, 0x1
    lw v0, 0x110(sp)
L0052E9F0:
    addiu v0, v0, 0x1
    sw v0, 0x110(sp)
    addiu a0, zero, 0x1
L0052E9FC:
    jal func_005371A0
    nop
    lw v1, 0xC(s5)
    daddu a0, zero, zero
    lw a1, 0x10(s5)
    daddu a2, zero, zero
    addiu t6, zero, 0x1
    addiu t2, zero, 0x20
    sw v1, 0x190(sp)
    addiu t3, zero, 0x60
    lw v1, 0x4(s5)
    addiu t8, zero, 0x2
    addiu t5, zero, 0x3
    daddiu t1, zero, 0x10
    daddiu t0, zero, 0x8
    daddiu t9, zero, 0xC
    b L0052EDB0
    daddiu t4, zero, 0x18
L0052EA44:
    sllv t7, t6, a0
    and t7, a3, t7
    sltu t7, zero, t7
    xori t7, t7, 0x1
    beqz t7, L0052EA80
    nop
    nop
L0052EA60:
    addiu a0, a0, 0x1
    sllv t7, t6, a0
    and t7, a3, t7
    sltu t7, zero, t7
    xori t7, t7, 0x1
    bnez t7, L0052EA60
    nop
    nop
L0052EA80:
    beq a0, t5, L0052ED28
    nop
    beq a0, t8, L0052EC88
    nop
    beq a0, t6, L0052EBF0
    nop
    beqz a0, L0052EAA8
    nop
    b L0052EDA0
    nop
L0052EAA8:
    lw a3, 0x1BC(sp)
    addiu t7, zero, 0x1003
    lw a3, 0x0(a3)
    beq a3, t7, L0052EBB8
    nop
    addiu t7, zero, 0x403
    beq a3, t7, L0052EB80
    nop
    beq a3, t5, L0052EB58
    nop
    addiu t7, zero, 0x1001
    beq a3, t7, L0052EB30
    nop
    addiu t7, zero, 0x401
    beq a3, t7, L0052EB10
    nop
    beq a3, t6, L0052EAF8
    nop
    b L0052EDA0
    nop
L0052EAF8:
    lw a3, 0x1BC(sp)
    sb t9, 0x13F(sp)
    daddu s1, a1, zero
    lw a3, 0xC(a3)
    b L0052EDA0
    sw a3, 0x180(sp)
L0052EB10:
    lw a3, 0x1BC(sp)
    sb t4, 0x13F(sp)
    daddu s1, a1, zero
    lw a3, 0xC(a3)
    sw a3, 0x180(sp)
    addiu a3, a3, 0xC
    b L0052EDA0
    sw a3, 0x150(sp)
L0052EB30:
    daddiu a3, zero, 0x2C
    sb a3, 0x13F(sp)
    daddu s1, a1, zero
    lw a3, 0x1BC(sp)
    lw a3, 0xC(a3)
    sw a3, 0x180(sp)
    addiu a3, a3, 0xC
    b L0052EDA0
    sw a3, 0x140(sp)
    nop
L0052EB58:
    lw a3, 0x1BC(sp)
    sb t4, 0x13F(sp)
    daddu s1, a1, zero
    sb t4, 0x13E(sp)
    daddu fp, a1, zero
    lw a3, 0xC(a3)
    sw a3, 0x180(sp)
    addiu a3, a3, 0xC
    b L0052EDA0
    sw a3, 0x170(sp)
L0052EB80:
    daddiu a3, zero, 0x24
    sb a3, 0x13F(sp)
    daddu s1, a1, zero
    sb a3, 0x13E(sp)
    daddu fp, a1, zero
    lw a3, 0x1BC(sp)
    lw a3, 0xC(a3)
    sw a3, 0x180(sp)
    addiu a3, a3, 0xC
    sw a3, 0x170(sp)
    lw a3, 0x180(sp)
    addiu a3, a3, 0x18
    b L0052EDA0
    sw a3, 0x150(sp)
L0052EBB8:
    daddiu a3, zero, 0x38
    sb a3, 0x13F(sp)
    daddu s1, a1, zero
    sb a3, 0x13E(sp)
    daddu fp, a1, zero
    lw a3, 0x1BC(sp)
    lw a3, 0xC(a3)
    sw a3, 0x180(sp)
    addiu a3, a3, 0xC
    sw a3, 0x170(sp)
    lw a3, 0x180(sp)
    addiu a3, a3, 0x18
    b L0052EDA0
    sw a3, 0x140(sp)
L0052EBF0:
    lw a3, 0x1BC(sp)
    lw t7, 0x10(a3)
    beq t7, t3, L0052EC68
    nop
    beq t7, t2, L0052EC58
    nop
    addiu a3, zero, 0x8
    beq t7, a3, L0052EC40
    nop
    beq t7, t8, L0052EC28
    nop
    b L0052EDA0
    nop
    nop
L0052EC28:
    lw a3, 0x1BC(sp)
    sb t9, 0x13E(sp)
    daddu fp, a1, zero
    lw a3, 0x1C(a3)
    b L0052EDA0
    sw a3, 0x170(sp)
L0052EC40:
    lw a3, 0x1BC(sp)
    sb t1, 0x13D(sp)
    sw a1, 0x120(sp)
    lw a3, 0x1C(a3)
    b L0052EDA0
    sw a3, 0x160(sp)
L0052EC58:
    lw s6, 0x1C(a3)
    sb t0, 0x13C(sp)
    b L0052EDA0
    daddu s7, a1, zero
L0052EC68:
    lw s6, 0x1C(a3)
    sb t1, 0x13C(sp)
    daddu s7, a1, zero
    sb t1, 0x13B(sp)
    daddu s0, a1, zero
    b L0052EDA0
    addiu s4, s6, 0x8
    nop
L0052EC88:
    lw a3, 0x1BC(sp)
    lw a3, 0x20(a3)
    beq a3, t3, L0052ED08
    nop
    addiu t7, zero, 0x40
    beq a3, t7, L0052ECF0
    nop
    beq a3, t2, L0052ECD8
    nop
    addiu t7, zero, 0x8
    beq a3, t7, L0052ECC0
    nop
    b L0052EDA0
    nop
L0052ECC0:
    lw a3, 0x1BC(sp)
    sb t1, 0x13D(sp)
    sw a1, 0x120(sp)
    lw a3, 0x2C(a3)
    b L0052EDA0
    sw a3, 0x160(sp)
L0052ECD8:
    lw a3, 0x1BC(sp)
    sb t0, 0x13C(sp)
    lw s6, 0x2C(a3)
    b L0052EDA0
    daddu s7, a1, zero
    nop
L0052ECF0:
    lw a3, 0x1BC(sp)
    sb t0, 0x13B(sp)
    lw s4, 0x2C(a3)
    b L0052EDA0
    daddu s0, a1, zero
    nop
L0052ED08:
    lw a3, 0x1BC(sp)
    sb t1, 0x13C(sp)
    daddu s7, a1, zero
    sb t1, 0x13B(sp)
    daddu s0, a1, zero
    lw s6, 0x2C(a3)
    b L0052EDA0
    addiu s4, s6, 0x8
L0052ED28:
    lw a3, 0x1BC(sp)
    lw t7, 0x30(a3)
    beq t7, t3, L0052ED88
    nop
    addiu a3, zero, 0x40
    beq t7, a3, L0052ED70
    nop
    beq t7, t2, L0052ED58
    nop
    b L0052EDA0
    nop
    nop
L0052ED58:
    lw a3, 0x1BC(sp)
    sb t0, 0x13C(sp)
    lw s6, 0x3C(a3)
    b L0052EDA0
    daddu s7, a1, zero
    nop
L0052ED70:
    lw a3, 0x1BC(sp)
    daddu s0, a1, zero
    lw s4, 0x3C(a3)
    b L0052EDA0
    sb t0, 0x13B(sp)
    nop
L0052ED88:
    lw s6, 0x3C(a3)
    sb t1, 0x13C(sp)
    daddu s7, a1, zero
    sb t1, 0x13B(sp)
    daddu s0, a1, zero
    addiu s4, s6, 0x8
L0052EDA0:
    addiu a0, a0, 0x1
    addiu a1, a1, 0x2
    addiu a2, a2, 0x1
    nop
L0052EDB0:
    slt a3, a2, v1
    bnel a3, zero, L0052EA44
    lw a3, 0x0(s5)
    lw v1, 0x8(s5)
    blez v1, L0052F258
    sw zero, 0x1A0(sp)
    lbu v1, 0x13F(sp)
    daddu v1, v1, zero
    sq v1, 0xE0(sp)
    lbu v1, 0x13E(sp)
    daddu v1, v1, zero
    sq v1, 0xD0(sp)
    lbu v1, 0x13D(sp)
    daddu v1, v1, zero
    sq v1, 0xC0(sp)
    lbu v1, 0x13C(sp)
    daddu v1, v1, zero
    sq v1, 0xB0(sp)
    lbu v1, 0x13B(sp)
    daddu v1, v1, zero
    sq v1, 0xA0(sp)
    lw v1, 0x190(sp)
L0052EE08:
    lhu v1, 0x0(v1)
    sw v1, 0x100(sp)
L0052EE10:
    lw v1, 0x100(sp)
    slti at, v1, 0x1B
    bnez at, L0052EE38
    nop
    addiu v1, zero, 0x1A
    sw v1, 0xF0(sp)
    lw v1, 0x100(sp)
    addiu v1, v1, -0x18
    b L0052EE40
    sw v1, 0x100(sp)
L0052EE38:
    sw v1, 0xF0(sp)
    sw zero, 0x100(sp)
L0052EE40:
    lw a1, 0xF0(sp)
    lw a2, 0x110(sp)
    daddu a0, v0, zero
    jal func_00537240
    addiu a3, zero, 0x4
    lw v1, 0xF0(sp)
    blez v1, L0052F1E8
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
L0052EE88:
    lhu t0, 0x0(s1)
    lq a3, 0xE0(sp)
    mult t0, t0, a3
    lw a3, 0x180(sp)
    addu a3, a3, t0
    lwc1 $f0, 0x0(a3)
    swc1 $f0, 0x0(v0)
    lwc1 $f0, 0x4(a3)
    swc1 $f0, 0x4(v0)
    lwc1 $f0, 0x8(a3)
    lw a3, 0x150(sp)
    beqz a3, L0052EEE0
    swc1 $f0, 0x8(v0)
    lhu t0, 0x0(s1)
    lq a3, 0xE0(sp)
    mult t0, t0, a3
    lw a3, 0x150(sp)
    addu s3, a3, t0
    lwc1 $f0, 0x8(s3)
    b L0052EF10
    swc1 $f0, 0xC(v0)
    nop
L0052EEE0:
    lhu t0, 0x0(s1)
    lq a3, 0xE0(sp)
    mult t0, t0, a3
    lw a3, 0x140(sp)
    addu s2, a3, t0
    lwc1 $f0, 0x4(s2)
    swc1 $f0, 0xC(v0)
    lwc1 $f0, 0xC(s2)
    swc1 $f0, 0x30(v0)
    lwc1 $f0, 0x14(s2)
    swc1 $f0, 0x34(v0)
    nop
L0052EF10:
    lw a3, 0x4(s5)
    sll t1, a3, 1
    lw a3, 0x170(sp)
    beqz a3, L0052EF58
    addu s1, s1, t1
    lhu t0, 0x0(fp)
    lq a3, 0xD0(sp)
    addu fp, fp, t1
    mult t0, t0, a3
    lw a3, 0x170(sp)
    addu t0, a3, t0
    lw a3, 0x0(t0)
    sw a3, 0x10(v0)
    lw a3, 0x4(t0)
    sw a3, 0x14(v0)
    lw a3, 0x8(t0)
    sw a3, 0x18(v0)
    sw a1, 0x1C(v0)
L0052EF58:
    lw a3, 0x160(sp)
    beqz a3, L0052F0A8
    nop
    lw a3, 0x120(sp)
    lw t0, 0x4(s5)
    lhu t1, 0x0(a3)
    sll t0, t0, 1
    lq a3, 0xC0(sp)
    mult t1, t1, a3
    lw a3, 0x120(sp)
    addu a3, a3, t0
    sw a3, 0x120(sp)
    lw a3, 0x160(sp)
    addu t1, a3, t1
    lwc1 $f0, 0x0(t1)
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1tl L0052EFB4
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 t0, $f0
    b L0052EFC8
    lwc1 $f0, 0x4(t1)
L0052EFB4:
    cvt.w.s $f0, $f0
    mfc1 t0, $f0
    nop
    or t0, t0, a0
    lwc1 $f0, 0x4(t1)
L0052EFC8:
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1tl L0052EFE8
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 a3, $f0
    b L0052EFFC
    lwc1 $f0, 0x8(t1)
L0052EFE8:
    cvt.w.s $f0, $f0
    mfc1 a3, $f0
    nop
    or a3, a3, a0
    lwc1 $f0, 0x8(t1)
L0052EFFC:
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1tl L0052F01C
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 t3, $f0
    b L0052F030
    lwc1 $f0, 0xC(t1)
L0052F01C:
    cvt.w.s $f0, $f0
    mfc1 t3, $f0
    nop
    or t3, t3, a0
    lwc1 $f0, 0xC(t1)
L0052F030:
    mul.s $f0, $f1, $f0
    c.le.s $f2, $f0
    bc1tl L0052F050
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 t2, $f0
    b L0052F060
    nop
L0052F050:
    cvt.w.s $f0, $f0
    mfc1 t2, $f0
    nop
    or t2, t2, a0
L0052F060:
    beqz s6, L0052F098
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
    b L0052F0A8
    sw t2, 0x1C(v0)
    nop
L0052F098:
    sw t0, 0x10(v0)
    sw a3, 0x14(v0)
    sw t3, 0x18(v0)
    sw t2, 0x1C(v0)
L0052F0A8:
    beqz s6, L0052F0E0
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
L0052F0E0:
    lw a3, 0x150(sp)
    beqz a3, L0052F150
    nop
    lw a3, 0x0(s3)
    addu a3, v1, a3
    lb a3, 0x0(a3)
    sw a3, 0x28(v0)
    lw a3, 0x4(s3)
    addu a3, v1, a3
    lb a3, 0x0(a3)
    beqz s4, L0052F148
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
    b L0052F1D0
    addiu v0, v0, 0x40
    nop
L0052F148:
    b L0052F1D0
    addiu v0, v0, 0x30
L0052F150:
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
    beqz s4, L0052F1C8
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
    b L0052F1D0
    addiu v0, v0, 0x50
L0052F1C8:
    addiu v0, v0, 0x40
    nop
L0052F1D0:
    lw a3, 0xF0(sp)
    addiu a2, a2, 0x1
    slt a3, a2, a3
    bnez a3, L0052EE88
    nop
    nop
L0052F1E8:
    jal func_00537260
    daddu a0, v0, zero
    lw v1, 0x100(sp)
    blez v1, L0052F220
    nop
    lw v1, 0x4(s5)
    sll a0, v1, 2
    lw v1, 0x120(sp)
    subu s1, s1, a0
    subu fp, fp, a0
    subu s7, s7, a0
    subu s0, s0, a0
    subu v1, v1, a0
    sw v1, 0x120(sp)
L0052F220:
    lw v1, 0x100(sp)
    bgtz v1, L0052EE10
    nop
    lw v1, 0x190(sp)
    lw a0, 0x8(s5)
    addiu v1, v1, 0x2
    sw v1, 0x190(sp)
    lw v1, 0x1A0(sp)
    addiu v1, v1, 0x1
    sw v1, 0x1A0(sp)
    slt v1, v1, a0
    bnel v1, zero, L0052EE08
    lw v1, 0x190(sp)
    nop
L0052F258:
    jal func_005371B0
    daddu a0, v0, zero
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

