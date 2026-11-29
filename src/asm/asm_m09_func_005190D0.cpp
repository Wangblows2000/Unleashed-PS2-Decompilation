/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00518230(void);
extern "C" void func_00518590(void);
extern "C" void func_00518910(void);
extern "C" void func_00518AB0(void);
extern "C" void func_00518EE0(void);
extern "C" void func_00519600(void);
extern "C" void func_00519A10(void);
extern "C" void func_00519BD0(void);
extern "C" void func_00519D90(void);
extern "C" void func_00519F50(void);
extern "C" void func_0051A0B0(void);
extern "C" void func_0051A130(void);
extern "C" void func_0051A290(void);
extern "C" void func_0051A310(void);
extern "C" void func_0051A470(void);
extern "C" void func_00533170(void);
#pragma schedule off
extern "C" asm void func_005190D0(void) {
    addiu sp, sp, -0x160
    lui v0, 0x1
    sd ra, 0xA0(sp)
    ori v0, v0, 0xC000
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    daddu fp, a0, zero
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    daddu s6, a1, zero
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, t0, zero
    sq s2, 0x30(sp)
    daddu s3, t1, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    sw a2, 0xE0(sp)
    lw a0, 0x0(a3)
    lwc1 $f0, 0xC(a3)
    sw t2, 0xD8(sp)
    mov.s $f20, $f12
    sw a3, 0xDC(sp)
    swc1 $f0, 0x150(sp)
    and v1, a0, v0
    lwc1 $f0, 0x10(a3)
    andi v0, a0, 0xF00
    sw v0, 0xB0(sp)
    swc1 $f0, 0x154(sp)
    lwc1 $f0, 0x14(a3)
    swc1 $f0, 0x158(sp)
    lwc1 $f0, 0x24(a3)
    swc1 $f0, 0x130(sp)
    lwc1 $f0, 0x28(a3)
    swc1 $f0, 0x134(sp)
    lwc1 $f0, 0x2C(a3)
    beqz v1, L0051917C
    swc1 $f0, 0x138(sp)
    sw zero, 0x148(sp)
    sw zero, 0x144(sp)
    b L005191A0
    sw zero, 0x140(sp)
L0051917C:
    daddu v0, a3, zero
    lw v0, 0x18(v0)
    sw v0, 0x140(sp)
    daddu v0, a3, zero
    lw v0, 0x1C(v0)
    sw v0, 0x144(sp)
    daddu v0, a3, zero
    lw v0, 0x20(v0)
    sw v0, 0x148(sp)
L005191A0:
    andi v0, a0, 0x2
    andi v1, a0, 0x1
    sltu v0, zero, v0
    sltu v1, zero, v1
    xori s7, v0, 0x1
    xori s5, v1, 0x1
    andi v0, a0, 0x4
    sltu v0, zero, v0
    xori v0, v0, 0x1
    beqz s6, L005191D0
    sw v0, 0xC0(sp)
    sw zero, 0x0(s6)
L005191D0:
    lw s2, 0xD8(sp)
    lw v1, 0xC(s3)
    daddu v0, s2, zero
    slt at, v0, v1
    beqz at, L005193D8
    nop
    sll v1, v0, 2
    addu v0, v1, v0
    sll s0, v0, 3
L005191F4:
    lw v0, 0x10(s3)
    addu s1, v0, s0
    lw v0, 0x8(s1)
    slt at, s4, v0
    beqz at, L00519214
    nop
    b L005193D8
    sw s2, 0xD8(sp)
L00519214:
    bne s4, v0, L005193C0
    nop
    lw v0, 0x0(s1)
    beqz v0, L005193C0
    nop
    lwc1 $f0, 0xC(s1)
    c.le.s $f0, $f20
    bc1f L005193C0
    nop
    lwc1 $f0, 0x10(s1)
    c.le.s $f20, $f0
    bc1f L005193C0
    nop
    lw v0, 0x0(s3)
    lui v1, 0x2
    and v0, v0, v1
    beqz v0, L00519270
    lw a1, 0x4(s1)
    c.eq.s $f20, $f0
    bc1f L00519270
    nop
    daddu a1, v1, zero
    nop
L00519270:
    addiu a0, sp, 0x15C
    lwc1 $f12, 0x14(s1)
    lwc1 $f13, 0x18(s1)
    jal func_00518EE0
    mov.s $f14, $f20
    beqz v0, L005193C0
    nop
    lw v1, 0x0(s1)
    andi v0, v1, 0x7800
    beqz v0, L005192C0
    nop
    lwc1 $f12, 0x15C(sp)
    lw a3, 0xB0(sp)
    daddu a0, s1, zero
    addiu a1, sp, 0x140
    jal func_00519600
    addiu a2, sp, 0x120
    b L005193C0
    or s7, s7, v0
    nop
L005192C0:
    andi v0, v1, 0x700
    beqz v0, L005192E8
    nop
    lwc1 $f12, 0x15C(sp)
    daddu a0, s1, zero
    jal func_00519F50
    addiu a1, sp, 0x150
    b L005193C0
    or s5, s5, v0
    nop
L005192E8:
    lui v0, 0x3
    ori v0, v0, 0x8000
    and v0, v1, v0
    beqz v0, L00519320
    nop
    lwc1 $f12, 0x15C(sp)
    daddu a0, s1, zero
    jal func_0051A130
    addiu a1, sp, 0x130
    lw v1, 0xC0(sp)
    or v1, v1, v0
    b L005193C0
    sw v1, 0xC0(sp)
    nop
L00519320:
    lui v0, 0xC
    and v0, v1, v0
    beqz v0, L00519398
    nop
    lwc1 $f12, 0x15C(sp)
    daddu a1, s1, zero
    jal func_0051A310
    addiu a0, sp, 0x100
    beqz v0, L005193C0
    nop
    lwc1 $f0, -0x4324(gp)
    lw v0, -0x4328(gp)
    sw s4, 0x100(sp)
    addiu a0, sp, 0x100
    sw s2, 0x110(sp)
    swc1 $f0, 0x104(sp)
    sw v0, 0x10C(sp)
    lw a1, 0x10(v0)
    lw v1, -0x432C(gp)
    addu a2, a1, s0
    lw v0, -0x40D8(gp)
    lw a1, 0x0(a2)
    sw a1, 0x114(sp)
    lw a1, 0x4(a2)
    sw a1, 0x118(sp)
    jalr ra, v0
    sw v1, 0x11C(sp)
    b L005193C0
    nop
    nop
L00519398:
    lui v0, 0x10
    and v0, v1, v0
    beqz v0, L005193C0
    nop
    beqz s6, L005193C0
    nop
    lwc1 $f12, 0x15C(sp)
    jal func_00533170
    daddu a0, s1, zero
    sw v0, 0x0(s6)
L005193C0:
    lw v0, 0xC(s3)
    addiu s2, s2, 0x1
    slt v0, s2, v0
    bnez v0, L005191F4
    addiu s0, s0, 0x28
    nop
L005193D8:
    addiu v0, zero, 0x1
    bnel s5, v0, L00519450
    lw v0, 0xDC(sp)
    lw v0, 0xDC(sp)
    lw v0, 0x0(v0)
    andi v0, v0, 0x2000
    beql v0, zero, L0051943C
    lwc1 $f12, 0x150(sp)
    lwc1 $f0, 0x150(sp)
    lui v0, 0x3F80
    lwc1 $f1, 0x154(sp)
    addiu a0, sp, 0xF0
    lw a1, 0xE0(sp)
    daddu a2, a0, zero
    swc1 $f0, 0xF0(sp)
    sw v0, 0xFC(sp)
    lwc1 $f0, 0x158(sp)
    swc1 $f1, 0xF4(sp)
    jal func_00518230
    swc1 $f0, 0xF8(sp)
    daddu a0, fp, zero
    jal func_00518910
    addiu a1, sp, 0xF0
    b L0051944C
    nop
L0051943C:
    lwc1 $f13, 0x154(sp)
    lwc1 $f14, 0x158(sp)
    jal func_0051A0B0
    daddu a0, fp, zero
L0051944C:
    lw v0, 0xDC(sp)
L00519450:
    lw v1, 0x0(v0)
    lui v0, 0x1C
    ori v0, v0, 0x1000
    and v0, v1, v0
    beql v0, zero, L005194F0
    addiu v0, zero, 0x1
    andi v0, v1, 0x1000
    beql v0, zero, L00519484
    lw v0, 0xDC(sp)
    lw a1, 0xE0(sp)
    jal func_00518AB0
    daddu a0, fp, zero
    lw v0, 0xDC(sp)
L00519484:
    lw v1, 0x0(v0)
    lui v0, 0x4
    and v0, v1, v0
    beql v0, zero, L005194A8
    lw v0, 0xDC(sp)
    daddu a0, fp, zero
    jal func_0051A470
    daddu a1, zero, zero
    lw v0, 0xDC(sp)
L005194A8:
    lw v1, 0x0(v0)
    lui v0, 0x8
    and v0, v1, v0
    beql v0, zero, L005194CC
    lw v0, 0xDC(sp)
    daddu a0, fp, zero
    jal func_0051A470
    addiu a1, zero, 0x1
    lw v0, 0xDC(sp)
L005194CC:
    lw v1, 0x0(v0)
    lui v0, 0x10
    and v0, v1, v0
    beqz v0, L005194EC
    nop
    daddu a0, fp, zero
    jal func_0051A470
    addiu a1, zero, 0x2
L005194EC:
    addiu v0, zero, 0x1
L005194F0:
    bnel s7, v0, L00519584
    andi v0, s7, 0x2
    lw v0, 0xB0(sp)
    addiu v1, zero, 0x400
    beql v0, v1, L00519554
    lw a1, 0x140(sp)
    addiu v1, zero, 0x100
    beql v0, v1, L0051953C
    lw a1, 0x140(sp)
    beql v0, zero, L00519524
    lw a1, 0x140(sp)
    b L0051956C
    lw a1, 0x140(sp)
L00519524:
    lw a2, 0x144(sp)
    lw a3, 0x148(sp)
    jal func_00519A10
    daddu a0, fp, zero
    b L005195A0
    lw v0, 0xC0(sp)
L0051953C:
    lw a2, 0x144(sp)
    lw a3, 0x148(sp)
    jal func_00519BD0
    daddu a0, fp, zero
    b L0051959C
    nop
L00519554:
    lw a2, 0x144(sp)
    lw a3, 0x148(sp)
    jal func_00519D90
    daddu a0, fp, zero
    b L0051959C
    nop
L0051956C:
    lw a2, 0x144(sp)
    lw a3, 0x148(sp)
    jal func_00519A10
    daddu a0, fp, zero
    b L0051959C
    nop
L00519584:
    beqz v0, L0051959C
    nop
    daddu a0, fp, zero
    daddu a1, fp, zero
    jal func_00518590
    addiu a2, sp, 0x120
L0051959C:
    lw v0, 0xC0(sp)
L005195A0:
    addiu v1, zero, 0x1
    bnel v0, v1, L005195C4
    lw v0, 0xD8(sp)
    lwc1 $f12, 0x130(sp)
    lwc1 $f13, 0x134(sp)
    lwc1 $f14, 0x138(sp)
    jal func_0051A290
    daddu a0, fp, zero
    lw v0, 0xD8(sp)
L005195C4:
    lwc1 $f20, 0x0(sp)
    ld ra, 0xA0(sp)
    lq fp, 0x90(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x160
}
#pragma schedule on

