/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0034C7C0(void);
extern "C" void func_0034C850(void);
extern "C" void func_0034C890(void);
extern "C" void func_0034C9A0(void);
extern "C" void func_0034CDA0(void);
#pragma schedule off
extern "C" asm void func_003400B0(void) {
    addiu sp, sp, -0x1A0
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    sw a0, 0x190(sp)
    lw v1, 0x190(sp)
    lbu v1, 0x96(v1)
    andi a0, v1, 0xFF
    beqz a0, L003407DC
    nop
    addiu v1, zero, -0x1
    daddu s2, v1, zero
    daddu s0, zero, zero
    b L003407C0
    nop
L0034010C:
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0x17C(sp)
    lw v1, 0x17C(sp)
    sll v0, s0, 2
    addu a0, v0, s0
    sll a0, a0, 4
    lw v1, 0x0(v1)
    addu v0, v1, a0
    sw v0, 0x178(sp)
    lw v0, 0x178(sp)
    lbu a0, 0x8(v0)
    andi v1, a0, 0xFF
    addiu v0, zero, 0x1
    bne v1, v0, L00340184
    nop
    lw v1, 0x190(sp)
    addiu v0, v1, 0xBC
    sw v0, 0x174(sp)
    lw fp, 0x174(sp)
    sll v0, s0, 2
    addu s7, v0, s0
    sll v1, s7, 4
    lw v0, 0x0(fp)
    addu v0, v0, v1
    sw v0, 0x170(sp)
    lw a0, 0x170(sp)
    lw a1, 0x190(sp)
    jal func_0034C9A0
    nop
L00340184:
    lw v1, 0x190(sp)
    lwc1 $f0, 0x98(v1)
    swc1 $f0, 0x184(sp)
    lw s6, 0x190(sp)
    addiu v1, s6, 0xBC
    sw v1, 0x16C(sp)
    lw a1, 0x16C(sp)
    sll a0, s0, 2
    addu v1, a0, s0
    sll s5, v1, 4
    lw v1, 0x0(a1)
    addu s4, v1, s5
    sw s4, 0x168(sp)
    lw v1, 0x168(sp)
    lwc1 $f1, 0x40(v1)
    lui v1, 0x3F80
    mtc1 v1, $f0
    nop
    c.eq.s $f0, $f1
    bc1t L0034021C
    nop
    lw a0, 0x190(sp)
    lwc1 $f0, 0x98(a0)
    swc1 $f0, 0x184(sp)
    lw v1, 0x190(sp)
    addiu s3, v1, 0xBC
    sw s3, 0x164(sp)
    lw a1, 0x164(sp)
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0x160(sp)
    lw v0, 0x160(sp)
    lwc1 $f0, 0x40(v0)
    lw v0, 0x190(sp)
    swc1 $f0, 0x98(v0)
L0034021C:
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0x15C(sp)
    lw a0, 0x15C(sp)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x158(sp)
    lw v0, 0x158(sp)
    lw v0, 0x48(v0)
    beq s2, v0, L003402F4
    nop
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0x154(sp)
    lw a0, 0x154(sp)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x150(sp)
    lw v0, 0x150(sp)
    lw s2, 0x48(v0)
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0x14C(sp)
    lw a0, 0x14C(sp)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x148(sp)
    lw v0, 0x148(sp)
    lwc1 $f0, 0x18(v0)
    swc1 $f0, 0x18C(sp)
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0x144(sp)
    lw a0, 0x144(sp)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x140(sp)
    lw v0, 0x140(sp)
    lwc1 $f0, 0x1C(v0)
    swc1 $f0, 0x188(sp)
    lw v0, 0x190(sp)
    sw s0, 0xA0(v0)
L003402F4:
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0x13C(sp)
    lw a0, 0x13C(sp)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x138(sp)
    lw a0, 0x138(sp)
    lw a1, 0x190(sp)
    lwc1 $f12, 0x18C(sp)
    lwc1 $f13, 0x188(sp)
    jal func_0034CDA0
    nop
    lw v1, 0x190(sp)
    addiu v1, v1, 0xBC
    sw v1, 0x134(sp)
    lw a1, 0x134(sp)
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0x130(sp)
    lw v1, 0x130(sp)
    lwc1 $f0, 0x18(v1)
    swc1 $f0, 0x18C(sp)
    lw v1, 0x190(sp)
    addiu v1, v1, 0xBC
    sw v1, 0x12C(sp)
    lw a1, 0x12C(sp)
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0x128(sp)
    lw v1, 0x128(sp)
    lbu v1, 0x4C(v1)
    andi a0, v1, 0xFF
    addiu v1, zero, 0x1
    bne a0, v1, L0034075C
    nop
    addiu s1, s0, 0x1
    lw v0, 0x190(sp)
    lw v0, 0xB8(v0)
    sw v0, 0x124(sp)
    lw v0, 0x124(sp)
    sltu at, s1, v0
    beqz at, L003406EC
    nop
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0x120(sp)
    lw a0, 0x120(sp)
    sll v0, s1, 2
    addu v0, v0, s1
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x11C(sp)
    lw a0, 0x11C(sp)
    jal func_0034C850
    nop
    beqz v0, L003407AC
    nop
    lw v1, 0x190(sp)
    addiu v1, v1, 0xBC
    sw v1, 0x118(sp)
    lw a1, 0x118(sp)
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 4
    lw v1, 0x0(a1)
    addu v1, v1, a0
    sw v1, 0x114(sp)
    lw v1, 0x114(sp)
    sw v1, 0x180(sp)
    lw v1, 0x180(sp)
    lw a0, 0x4(v1)
    addiu v1, zero, 0x2
    beq a0, v1, L00340634
    nop
    addiu v1, zero, 0x1
    beq a0, v1, L0034051C
    nop
    beqz a0, L00340464
    nop
    b L003407AC
    nop
L00340464:
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0x110(sp)
    lw a0, 0x110(sp)
    sll v0, s1, 2
    addu v0, v0, s1
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x10C(sp)
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0x108(sp)
    lw a0, 0x108(sp)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0x104(sp)
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0x100(sp)
    lw a0, 0x100(sp)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0xFC(sp)
    lw a0, 0x104(sp)
    jal func_0034C7C0
    nop
    mov.s $f20, $f0
    lw a0, 0x10C(sp)
    jal func_0034C890
    nop
    add.s $f1, $f20, $f0
    lw v1, 0xFC(sp)
    lwc1 $f0, 0x44(v1)
    add.s $f1, $f0, $f1
    lwc1 $f0, 0x188(sp)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x188(sp)
    b L003407AC
    nop
L0034051C:
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0xF8(sp)
    lw a0, 0xF8(sp)
    sll v0, s1, 2
    addu v0, v0, s1
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0xF4(sp)
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0xF0(sp)
    lw a0, 0xF0(sp)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0xEC(sp)
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0xE8(sp)
    lw a0, 0xE8(sp)
    sll v0, s1, 2
    addu v0, v0, s1
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0xE4(sp)
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0xE0(sp)
    lw a0, 0xE0(sp)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0xDC(sp)
    lw a0, 0xEC(sp)
    jal func_0034C7C0
    nop
    lui v0, 0x4000
    mtc1 v0, $f1
    nop
    div.s $f20, $f0, $f1
    nop
    nop
    lw a0, 0xF4(sp)
    jal func_0034C7C0
    nop
    lui v0, 0x4000
    mtc1 v0, $f1
    nop
    div.s $f0, $f0, $f1
    nop
    add.s $f20, $f20, $f0
    lw a0, 0xE4(sp)
    jal func_0034C890
    nop
    add.s $f1, $f0, $f20
    lw v1, 0xDC(sp)
    lwc1 $f0, 0x44(v1)
    add.s $f1, $f0, $f1
    lwc1 $f0, 0x188(sp)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x188(sp)
    b L003407AC
    nop
L00340634:
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0xD8(sp)
    lw a0, 0xD8(sp)
    sll v0, s1, 2
    addu v0, v0, s1
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0xD4(sp)
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0xD0(sp)
    lw a0, 0xD0(sp)
    sll v0, s1, 2
    addu v0, v0, s1
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0xCC(sp)
    lw v1, 0x190(sp)
    addiu v1, v1, 0xBC
    sw v1, 0xC8(sp)
    lw a0, 0xC8(sp)
    sll v1, s0, 2
    addu v0, v1, s0
    sll v0, v0, 4
    lw v1, 0x0(a0)
    addu v0, v1, v0
    sw v0, 0xC4(sp)
    lw a0, 0xCC(sp)
    jal func_0034C7C0
    nop
    mov.s $f20, $f0
    lw a0, 0xD4(sp)
    jal func_0034C890
    nop
    add.s $f1, $f20, $f0
    lw v1, 0xC4(sp)
    lwc1 $f0, 0x44(v1)
    add.s $f1, $f0, $f1
    lwc1 $f0, 0x188(sp)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x188(sp)
    b L003407AC
    nop
L003406EC:
    lw v0, 0x190(sp)
    addiu v0, v0, 0xBC
    sw v0, 0xC0(sp)
    lw a0, 0xC0(sp)
    sll v1, s0, 2
    addu v0, v1, s0
    sll v1, v0, 4
    lw v0, 0x0(a0)
    addu fp, v0, v1
    lw v0, 0x190(sp)
    addiu s7, v0, 0xBC
    sll v1, s0, 2
    addu v0, v1, s0
    sll v0, v0, 4
    lw a0, 0x0(s7)
    addu a1, a0, v0
    sw a1, 0xBC(sp)
    lw v0, 0xBC(sp)
    daddu a0, v0, zero
    jal func_0034C7C0
    nop
    lwc1 $f1, 0x44(fp)
    add.s $f1, $f0, $f1
    lwc1 $f0, 0x188(sp)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x188(sp)
    b L003407AC
    nop
L0034075C:
    lw v1, 0x190(sp)
    addiu s6, v1, 0xBC
    sll v1, s0, 2
    addu a1, v1, s0
    sll a0, a1, 4
    lw v1, 0x0(s6)
    addu s5, v1, a0
    lw v1, 0x190(sp)
    addiu s4, v1, 0xBC
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 4
    lw v1, 0x0(s4)
    addu s3, v1, a0
    lwc1 $f1, 0x2C(s3)
    lwc1 $f0, 0x44(s5)
    add.s $f1, $f1, $f0
    lwc1 $f0, 0x188(sp)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x188(sp)
L003407AC:
    lwc1 $f0, 0x184(sp)
    lw a1, 0x190(sp)
    swc1 $f0, 0x98(a1)
    addiu v1, s0, 0x1
    daddu s0, v1, zero
L003407C0:
    lw v1, 0x190(sp)
    lw a0, 0xB8(v1)
    sw a0, 0xB8(sp)
    lw v1, 0xB8(sp)
    sltu v1, s0, v1
    bnez v1, L0034010C
    nop
L003407DC:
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
    lwc1 $f20, 0x0(sp)
    addiu sp, sp, 0x1A0
    jr ra
    nop
}
#pragma schedule on

