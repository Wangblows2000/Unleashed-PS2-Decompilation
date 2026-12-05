/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_001FA590(void);
extern "C" void func_001FA620(void);
extern "C" void func_002993D0(void);
extern "C" void func_002993F0(void);
extern "C" void func_00299410(void);
extern "C" void func_00299430(void);
extern "C" void func_00299450(void);
extern "C" void func_00299470(void);
extern "C" void func_00351970(void);
extern "C" void func_003881D0(void);
#pragma schedule off
extern "C" asm void func_00298F70(void) {
    addiu sp, sp, -0x150
    sd ra, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lbu v1, 0x22C(a0)
    beqz v1, L002993B8
    daddu s0, a0, zero
    lui a0, 0x4000
    lui v1, 0x3F80
    mtc1 a0, $f0
    nop
    div.s $f1, $f12, $f0
    nop
    mtc1 v1, $f0
    nop
    c.lt.s $f0, $f1
    bc1fl L00298FB8
    mov.s $f0, $f1
L00298FB8:
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f0
    bc1t L00298FD4
    lwc1 $f3, 0x354(s0)
    b L00298FDC
    lwc1 $f0, 0x350(s0)
L00298FD4:
    mov.s $f2, $f0
    lwc1 $f0, 0x350(s0)
L00298FDC:
    mtc1 zero, $f1
    nop
    adda.s $f1, $f0
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x350(s0)
    lbu v1, 0x3B4(s0)
    bnel v1, zero, L002991B0
    lbu a0, 0x3C0(s0)
    lbu a0, 0x230(s0)
    addiu v1, zero, 0x1
    bnel a0, v1, L00299358
    lw a0, 0x2C(s0)
    beqz a0, L0029901C
    nop
    lw v0, 0x27C(s0)
    lwc1 $f1, 0x4(v0)
L0029901C:
    lwc1 $f0, 0x350(s0)
    c.lt.s $f0, $f1
    bc1fl L0029904C
    lbu v1, 0x230(s0)
    beqz a0, L00299040
    nop
    lw v0, 0x27C(s0)
    b L00299044
    lwc1 $f0, 0x4(v0)
L00299040:
    mtc1 zero, $f0
L00299044:
    swc1 $f0, 0x350(s0)
    lbu v1, 0x230(s0)
L0029904C:
    beqz v1, L00299060
    nop
    lw v0, 0x27C(s0)
    b L00299064
    lwc1 $f1, 0x8(v0)
L00299060:
    mtc1 zero, $f1
L00299064:
    lwc1 $f0, 0x350(s0)
    c.lt.s $f1, $f0
    bc1fl L00299094
    lwc1 $f12, 0x350(s0)
    beqz v1, L00299088
    nop
    lw v0, 0x27C(s0)
    b L0029908C
    lwc1 $f0, 0x8(v0)
L00299088:
    mtc1 zero, $f0
L0029908C:
    swc1 $f0, 0x350(s0)
    lwc1 $f12, 0x350(s0)
L00299094:
    jal func_00351970
    addiu a0, s0, 0x230
    addiu a0, sp, 0x140
    jal func_00299470
    addiu a1, s0, 0x230
    addiu a0, sp, 0x130
    jal func_00299450
    addiu a1, s0, 0x230
    addiu a0, sp, 0x120
    jal func_00299430
    addiu a1, s0, 0x230
    lwc1 $f20, 0x270(s0)
    addiu a0, sp, 0xE0
    addiu a1, s0, 0x310
    jal func_001FA590
    addiu a2, sp, 0x140
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x140
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x310
    sw v0, 0xDC(sp)
    addiu a2, sp, 0x130
    jal func_001FA620
    sw v0, 0xEC(sp)
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x130
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x310
    sw v0, 0xBC(sp)
    addiu a2, sp, 0x120
    jal func_001FA590
    sw v0, 0xCC(sp)
    addiu a0, sp, 0x90
    addiu a1, sp, 0x120
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lwc1 $f0, 0x140(sp)
    sw v1, 0x9C(sp)
    sw v1, 0xAC(sp)
    swc1 $f0, 0x370(s0)
    lwc1 $f0, 0x144(sp)
    swc1 $f0, 0x374(s0)
    lwc1 $f0, 0x148(sp)
    swc1 $f0, 0x378(s0)
    lwc1 $f0, 0x130(sp)
    swc1 $f0, 0x37C(s0)
    lwc1 $f0, 0x134(sp)
    swc1 $f0, 0x380(s0)
    lwc1 $f0, 0x138(sp)
    swc1 $f0, 0x384(s0)
    lwc1 $f0, 0x120(sp)
    swc1 $f0, 0x388(s0)
    lwc1 $f0, 0x124(sp)
    swc1 $f0, 0x38C(s0)
    lwc1 $f0, 0x128(sp)
    swc1 $f0, 0x390(s0)
    swc1 $f20, 0x394(s0)
    sw v1, 0x12C(sp)
    sw v1, 0x13C(sp)
    b L00299354
    sw v1, 0x14C(sp)
L002991B0:
    addiu v1, zero, 0x1
    bne a0, v1, L00299354
    nop
    lwc1 $f0, 0x350(s0)
    c.lt.s $f0, $f1
    bc1fl L002991D4
    lbu a1, 0x3C0(s0)
    swc1 $f1, 0x350(s0)
    lbu a1, 0x3C0(s0)
L002991D4:
    beqz a1, L002991FC
    nop
    lw v1, 0x408(s0)
    lw a0, 0x404(s0)
    sll v0, v1, 3
    addu v0, v0, v1
    sll v0, v0, 4
    addu v0, v0, a0
    b L00299200
    lwc1 $f1, -0x88(v0)
L002991FC:
    mtc1 zero, $f1
L00299200:
    lwc1 $f0, 0x350(s0)
    c.lt.s $f1, $f0
    bc1fl L00299244
    lwc1 $f12, 0x350(s0)
    beqz a1, L00299238
    nop
    lw v1, 0x408(s0)
    lw a0, 0x404(s0)
    sll v0, v1, 3
    addu v0, v0, v1
    sll v0, v0, 4
    addu v0, v0, a0
    b L0029923C
    lwc1 $f0, -0x88(v0)
L00299238:
    mtc1 zero, $f0
L0029923C:
    swc1 $f0, 0x350(s0)
    lwc1 $f12, 0x350(s0)
L00299244:
    jal func_003881D0
    addiu a0, s0, 0x3C0
    addiu a0, sp, 0x110
    jal func_00299410
    addiu a1, s0, 0x3C0
    addiu a0, sp, 0x100
    jal func_002993F0
    addiu a1, s0, 0x3C0
    addiu a0, sp, 0xF0
    jal func_002993D0
    addiu a1, s0, 0x3C0
    addiu a0, sp, 0x80
    addiu a1, s0, 0x310
    jal func_001FA590
    addiu a2, sp, 0x110
    addiu a0, sp, 0x70
    addiu a1, sp, 0x110
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x310
    sw v0, 0x7C(sp)
    addiu a2, sp, 0x100
    jal func_001FA620
    sw v0, 0x8C(sp)
    addiu a0, sp, 0x50
    addiu a1, sp, 0x100
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x310
    sw v0, 0x5C(sp)
    addiu a2, sp, 0xF0
    jal func_001FA590
    sw v0, 0x6C(sp)
    addiu a0, sp, 0x30
    addiu a1, sp, 0xF0
    jal func_000DB420
    addiu a2, sp, 0x40
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lwc1 $f0, 0x110(sp)
    sw v1, 0x3C(sp)
    sw v1, 0x4C(sp)
    swc1 $f0, 0x370(s0)
    lwc1 $f0, 0x114(sp)
    swc1 $f0, 0x374(s0)
    lwc1 $f0, 0x118(sp)
    swc1 $f0, 0x378(s0)
    lwc1 $f0, 0x100(sp)
    swc1 $f0, 0x37C(s0)
    lwc1 $f0, 0x104(sp)
    swc1 $f0, 0x380(s0)
    lwc1 $f0, 0x108(sp)
    swc1 $f0, 0x384(s0)
    lwc1 $f0, 0xF0(sp)
    swc1 $f0, 0x388(s0)
    lwc1 $f0, 0xF4(sp)
    swc1 $f0, 0x38C(s0)
    lwc1 $f0, 0xF8(sp)
    swc1 $f0, 0x390(s0)
    sw v1, 0xFC(sp)
    sw v1, 0x10C(sp)
    sw v1, 0x11C(sp)
L00299354:
    lw a0, 0x2C(s0)
L00299358:
    addiu v1, zero, 0x5
    bnel a0, v1, L002993BC
    ld ra, 0x20(sp)
    lw a2, 0x3B0(s0)
    addiu a3, s0, 0x370
    lw t0, 0x20(s0)
    addiu a1, zero, 0x8
    lw v1, 0x360(s0)
    sll a0, a2, 2
    addu a0, a0, a2
    sll a0, a0, 4
    addu a0, a0, t0
    sw v1, 0x200(a0)
    addiu a2, a0, 0x210
    lw v1, 0x364(s0)
    sw v1, 0x204(a0)
L00299398:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L00299398
    addiu a2, a2, 0x8
L002993B8:
    ld ra, 0x20(sp)
L002993BC:
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on

