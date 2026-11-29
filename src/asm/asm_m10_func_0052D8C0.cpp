/* ASM FALLBACK: library code with pipeline/alignment nops not emitted by mwccps2 3.0.1 -O4,s; C not attempted */
#include "common.h"
extern "C" void func_005371A0(void);
extern "C" void func_005371B0(void);
extern "C" void func_00537240(void);
extern "C" void func_00537260(void);
#pragma schedule off
extern "C" asm void func_0052D8C0(void) {
    addiu sp, sp, -0x160
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, a0, zero
    sq s6, 0x60(sp)
    addiu a0, zero, 0x1
    sq s5, 0x50(sp)
    daddu s7, zero, zero
    sq s4, 0x40(sp)
    daddu s5, a1, zero
    sq s3, 0x30(sp)
    daddu s4, zero, zero
    sq s2, 0x20(sp)
    daddu s6, zero, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw zero, 0x130(sp)
    sw zero, 0x120(sp)
    sb zero, 0x11F(sp)
    sb zero, 0x11E(sp)
    sb zero, 0x11D(sp)
    sb zero, 0x11C(sp)
    jal func_005371A0
    sb zero, 0x11B(sp)
    lw v1, 0xC(s5)
    daddu a0, zero, zero
    lw a1, 0x10(s5)
    daddu a2, zero, zero
    addiu t6, zero, 0x1
    addiu t2, zero, 0x20
    sw v1, 0x140(sp)
    addiu t3, zero, 0x60
    lw v1, 0x4(s5)
    addiu t8, zero, 0x2
    addiu t5, zero, 0x3
    daddiu t1, zero, 0x10
    daddiu t0, zero, 0x8
    daddiu t9, zero, 0xC
    b L0052DC58
    daddiu t4, zero, 0x18
L0052D964:
    sllv t7, t6, a0
    and t7, a3, t7
    sltu t7, zero, t7
    xori t7, t7, 0x1
    beqz t7, L0052D9A0
    nop
    nop
L0052D980:
    addiu a0, a0, 0x1
    sllv t7, t6, a0
    and t7, a3, t7
    sltu t7, zero, t7
    xori t7, t7, 0x1
    bnez t7, L0052D980
    nop
    nop
L0052D9A0:
    beq a0, t5, L0052DBE8
    nop
    beq a0, t8, L0052DB60
    nop
    beq a0, t6, L0052DAD8
    nop
    beqz a0, L0052D9C8
    nop
    b L0052DC48
    nop
L0052D9C8:
    lw a3, 0x0(fp)
    addiu t7, zero, 0x1003
    beq a3, t7, L0052DAB0
    nop
    addiu t7, zero, 0x403
    beq a3, t7, L0052DA88
    nop
    beq a3, t5, L0052DA60
    nop
    addiu t7, zero, 0x1001
    beq a3, t7, L0052DA48
    nop
    addiu t7, zero, 0x401
    beq a3, t7, L0052DA30
    nop
    beq a3, t6, L0052DA18
    nop
    b L0052DC48
    nop
    nop
L0052DA18:
    lw a3, 0xC(fp)
    sb t9, 0x11F(sp)
    sw a1, 0x100(sp)
    b L0052DC48
    sw a3, 0x130(sp)
    nop
L0052DA30:
    lw a3, 0xC(fp)
    sb t4, 0x11F(sp)
    sw a1, 0x100(sp)
    b L0052DC48
    sw a3, 0x130(sp)
    nop
L0052DA48:
    daddiu a3, zero, 0x2C
    sb a3, 0x11F(sp)
    lw a3, 0xC(fp)
    sw a1, 0x100(sp)
    b L0052DC48
    sw a3, 0x130(sp)
L0052DA60:
    lw a3, 0xC(fp)
    sb t4, 0x11F(sp)
    daddu s3, a1, zero
    sb t4, 0x11E(sp)
    sw a3, 0x130(sp)
    addiu a3, a3, 0xC
    sw a1, 0x100(sp)
    b L0052DC48
    sw a3, 0x120(sp)
    nop
L0052DA88:
    daddiu a3, zero, 0x24
    sb a3, 0x11F(sp)
    daddu s3, a1, zero
    sb a3, 0x11E(sp)
    lw a3, 0xC(fp)
    sw a1, 0x100(sp)
    sw a3, 0x130(sp)
    addiu a3, a3, 0xC
    b L0052DC48
    sw a3, 0x120(sp)
L0052DAB0:
    daddiu a3, zero, 0x38
    sb a3, 0x11F(sp)
    daddu s3, a1, zero
    sb a3, 0x11E(sp)
    lw a3, 0xC(fp)
    sw a1, 0x100(sp)
    sw a3, 0x130(sp)
    addiu a3, a3, 0xC
    b L0052DC48
    sw a3, 0x120(sp)
L0052DAD8:
    lw t7, 0x10(fp)
    beq t7, t3, L0052DB40
    nop
    beq t7, t2, L0052DB30
    nop
    addiu a3, zero, 0x8
    beq t7, a3, L0052DB20
    nop
    beq t7, t8, L0052DB08
    nop
    b L0052DC48
    nop
L0052DB08:
    lw a3, 0x1C(fp)
    sb t9, 0x11E(sp)
    daddu s3, a1, zero
    b L0052DC48
    sw a3, 0x120(sp)
    nop
L0052DB20:
    lw s7, 0x1C(fp)
    sb t1, 0x11D(sp)
    b L0052DC48
    daddu s2, a1, zero
L0052DB30:
    lw s4, 0x1C(fp)
    sb t0, 0x11C(sp)
    b L0052DC48
    daddu s1, a1, zero
L0052DB40:
    lw s4, 0x1C(fp)
    sb t1, 0x11C(sp)
    daddu s1, a1, zero
    sb t1, 0x11B(sp)
    daddu s0, a1, zero
    b L0052DC48
    addiu s6, s4, 0x8
    nop
L0052DB60:
    lw a3, 0x20(fp)
    beq a3, t3, L0052DBC8
    nop
    addiu t7, zero, 0x40
    beq a3, t7, L0052DBB8
    nop
    beq a3, t2, L0052DBA8
    nop
    addiu t7, zero, 0x8
    beq a3, t7, L0052DB98
    nop
    b L0052DC48
    nop
    nop
L0052DB98:
    lw s7, 0x2C(fp)
    sb t1, 0x11D(sp)
    b L0052DC48
    daddu s2, a1, zero
L0052DBA8:
    lw s4, 0x2C(fp)
    sb t0, 0x11C(sp)
    b L0052DC48
    daddu s1, a1, zero
L0052DBB8:
    lw s6, 0x2C(fp)
    sb t0, 0x11B(sp)
    b L0052DC48
    daddu s0, a1, zero
L0052DBC8:
    lw s4, 0x2C(fp)
    sb t1, 0x11C(sp)
    daddu s1, a1, zero
    sb t1, 0x11B(sp)
    daddu s0, a1, zero
    b L0052DC48
    addiu s6, s4, 0x8
    nop
L0052DBE8:
    lw t7, 0x30(fp)
    beq t7, t3, L0052DC30
    nop
    addiu a3, zero, 0x40
    beq t7, a3, L0052DC20
    nop
    beq t7, t2, L0052DC10
    nop
    b L0052DC48
    nop
L0052DC10:
    lw s4, 0x3C(fp)
    sb t0, 0x11C(sp)
    b L0052DC48
    daddu s1, a1, zero
L0052DC20:
    lw s6, 0x3C(fp)
    daddu s0, a1, zero
    b L0052DC48
    sb t0, 0x11B(sp)
L0052DC30:
    lw s4, 0x3C(fp)
    sb t1, 0x11C(sp)
    daddu s1, a1, zero
    sb t1, 0x11B(sp)
    daddu s0, a1, zero
    addiu s6, s4, 0x8
L0052DC48:
    addiu a0, a0, 0x1
    addiu a1, a1, 0x2
    addiu a2, a2, 0x1
    nop
L0052DC58:
    slt a3, a2, v1
    bnel a3, zero, L0052D964
    lw a3, 0x0(s5)
    lw v1, 0x8(s5)
    blez v1, L0052DFE0
    sw zero, 0x150(sp)
    lbu v1, 0x11F(sp)
    daddu v1, v1, zero
    sq v1, 0xE0(sp)
    lbu v1, 0x11E(sp)
    daddu v1, v1, zero
    sq v1, 0xD0(sp)
    lbu v1, 0x11D(sp)
    daddu v1, v1, zero
    sq v1, 0xC0(sp)
    lbu v1, 0x11C(sp)
    daddu v1, v1, zero
    sq v1, 0xB0(sp)
    lbu v1, 0x11B(sp)
    daddu v1, v1, zero
    sq v1, 0xA0(sp)
    lw v1, 0x140(sp)
L0052DCB0:
    lhu v1, 0x0(v1)
    sw v1, 0xF0(sp)
L0052DCB8:
    lw v1, 0xF0(sp)
    slti at, v1, 0x1B
    bnez at, L0052DCD8
    nop
    addiu v1, v1, -0x18
    addiu fp, zero, 0x1A
    b L0052DCE0
    sw v1, 0xF0(sp)
L0052DCD8:
    daddu fp, v1, zero
    sw zero, 0xF0(sp)
L0052DCE0:
    daddu a0, v0, zero
    daddu a1, fp, zero
    addiu a2, zero, 0x3
    jal func_00537240
    addiu a3, zero, 0x4
    blez fp, L0052DF70
    daddu a1, zero, zero
    lui a0, 0x4F00
    lui v1, 0x437F
    mtc1 a0, $f2
    lui a0, 0x4300
    mtc1 v1, $f3
    mtc1 a0, $f1
    lui v1, 0x8000
    lui a0, 0x3F80
    nop
L0052DD20:
    lw a2, 0x100(sp)
    lw a3, 0x4(s5)
    lhu t0, 0x0(a2)
    sll a3, a3, 1
    lq a2, 0xE0(sp)
    mult t0, t0, a2
    lw a2, 0x100(sp)
    addu a2, a2, a3
    sw a2, 0x100(sp)
    lw a2, 0x130(sp)
    addu a2, a2, t0
    lwc1 $f0, 0x0(a2)
    swc1 $f0, 0x0(v0)
    lwc1 $f0, 0x4(a2)
    swc1 $f0, 0x4(v0)
    lwc1 $f0, 0x8(a2)
    lw a2, 0x120(sp)
    swc1 $f0, 0x8(v0)
    beqz a2, L0052DDB0
    sw a0, 0xC(v0)
    lhu t0, 0x0(s3)
    lq a2, 0xD0(sp)
    lw a3, 0x4(s5)
    mult t0, t0, a2
    sll a2, a3, 1
    addu s3, s3, a2
    lw a2, 0x120(sp)
    addu a3, a2, t0
    lw a2, 0x0(a3)
    sw a2, 0x10(v0)
    lw a2, 0x4(a3)
    sw a2, 0x14(v0)
    lw a2, 0x8(a3)
    sw a2, 0x18(v0)
    sw a0, 0x1C(v0)
    nop
L0052DDB0:
    beqz s7, L0052DEE8
    nop
    lhu t0, 0x0(s2)
    lq a2, 0xC0(sp)
    lw a3, 0x4(s5)
    mult t0, t0, a2
    addu t0, s7, t0
    sll a2, a3, 1
    lwc1 $f0, 0x0(t0)
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1t L0052DDF4
    addu s2, s2, a2
    cvt.w.s $f0, $f0
    mfc1 a3, $f0
    b L0052DE0C
    lwc1 $f0, 0x4(t0)
L0052DDF4:
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 a3, $f0
    nop
    or a3, a3, v1
    lwc1 $f0, 0x4(t0)
L0052DE0C:
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1tl L0052DE2C
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    b L0052DE40
    lwc1 $f0, 0x8(t0)
L0052DE2C:
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, v1
    lwc1 $f0, 0x8(t0)
L0052DE40:
    mul.s $f0, $f3, $f0
    c.le.s $f2, $f0
    bc1tl L0052DE60
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 t2, $f0
    b L0052DE74
    lwc1 $f0, 0xC(t0)
L0052DE60:
    cvt.w.s $f0, $f0
    mfc1 t2, $f0
    nop
    or t2, t2, v1
    lwc1 $f0, 0xC(t0)
L0052DE74:
    mul.s $f0, $f1, $f0
    c.le.s $f2, $f0
    bc1tl L0052DE94
    sub.s $f0, $f0, $f2
    cvt.w.s $f0, $f0
    mfc1 t1, $f0
    b L0052DEA4
    nop
L0052DE94:
    cvt.w.s $f0, $f0
    mfc1 t1, $f0
    nop
    or t1, t1, v1
L0052DEA4:
    beqz s4, L0052DED8
    nop
    addiu a3, a3, 0x1
    addiu a2, a2, 0x1
    srl t0, a3, 1
    srl a3, a2, 1
    sw t0, 0x10(v0)
    addiu a2, t2, 0x1
    sw a3, 0x14(v0)
    srl a2, a2, 1
    sw a2, 0x18(v0)
    b L0052DEE8
    sw t1, 0x1C(v0)
L0052DED8:
    sw a3, 0x10(v0)
    sw a2, 0x14(v0)
    sw t2, 0x18(v0)
    sw t1, 0x1C(v0)
L0052DEE8:
    beqz s4, L0052DF20
    nop
    lhu t0, 0x0(s1)
    lq a2, 0xB0(sp)
    lw a3, 0x4(s5)
    mult t0, t0, a2
    sll a2, a3, 1
    addu s1, s1, a2
    addu a2, s4, t0
    lwc1 $f0, 0x0(a2)
    swc1 $f0, 0x20(v0)
    lwc1 $f0, 0x4(a2)
    swc1 $f0, 0x24(v0)
    nop
L0052DF20:
    beqz s6, L0052DF58
    nop
    lhu t0, 0x0(s0)
    lq a2, 0xA0(sp)
    lw a3, 0x4(s5)
    mult t0, t0, a2
    sll a2, a3, 1
    addu s0, s0, a2
    addu a2, s6, t0
    lwc1 $f0, 0x0(a2)
    swc1 $f0, 0x28(v0)
    lwc1 $f0, 0x4(a2)
    b L0052DF60
    swc1 $f0, 0x2C(v0)
L0052DF58:
    sw a0, 0x28(v0)
    sw zero, 0x2C(v0)
L0052DF60:
    addiu a1, a1, 0x1
    slt a2, a1, fp
    bnez a2, L0052DD20
    addiu v0, v0, 0x30
L0052DF70:
    jal func_00537260
    daddu a0, v0, zero
    lw v1, 0xF0(sp)
    blez v1, L0052DFA8
    nop
    lw v1, 0x4(s5)
    sll a0, v1, 2
    lw v1, 0x100(sp)
    subu s3, s3, a0
    subu s2, s2, a0
    subu s1, s1, a0
    subu s0, s0, a0
    subu v1, v1, a0
    sw v1, 0x100(sp)
L0052DFA8:
    lw v1, 0xF0(sp)
    bgtz v1, L0052DCB8
    nop
    lw v1, 0x140(sp)
    lw a0, 0x8(s5)
    addiu v1, v1, 0x2
    sw v1, 0x140(sp)
    lw v1, 0x150(sp)
    addiu v1, v1, 0x1
    sw v1, 0x150(sp)
    slt v1, v1, a0
    bnel v1, zero, L0052DCB0
    lw v1, 0x140(sp)
    nop
L0052DFE0:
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
    addiu sp, sp, 0x160
}
#pragma schedule on

