/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_00109540(void);
extern "C" void func_001DA790(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9E20(void);
extern "C" void func_00326D20(void);
extern "C" void func_0053A030(void);
#pragma schedule off
extern "C" asm void func_00327420(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    beqz a1, L00327478
    daddu s0, a0, zero
    jal func_00109540
    daddu a1, zero, zero
    lw t9, 0x0(v0)
    lw a1, 0x1628(s0)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, v0, zero
    daddu a0, s0, zero
    jal func_00109540
    addiu a1, zero, 0x1
    lw t9, 0x0(v0)
    lw a1, 0x162C(s0)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, v0, zero
    b L003274B8
    daddu a0, s0, zero
L00327478:
    jal func_00109540
    daddu a1, zero, zero
    lw t9, 0x0(v0)
    lw a1, -0x4FDC(gp)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, v0, zero
    daddu a0, s0, zero
    jal func_00109540
    addiu a1, zero, 0x1
    lw t9, 0x0(v0)
    lw a1, -0x4FDC(gp)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, v0, zero
    daddu a0, s0, zero
L003274B8:
    addiu a1, s0, 0x204
    jal func_00326D20
    addiu a2, s0, 0x1610
    beql v0, zero, L003275B4
    daddu a1, zero, zero
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xAC(sp)
    addiu a0, sp, 0x60
    jal func_001F9E20
    addiu a1, s0, 0xC0
    addiu a0, sp, 0x50
    addiu a1, sp, 0x60
    jal func_001DA790
    addiu a2, s0, 0x1610
    addiu a0, sp, 0x40
    addiu a1, sp, 0xA0
    jal func_000DB420
    addiu a2, sp, 0x50
    lui v1, 0x85
    sw zero, 0xA4(sp)
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    lwc1 $f0, -0x76C8(gp)
    sw v1, 0x5C(sp)
    lwc1 $f1, 0x204(s0)
    c.lt.s $f1, $f0
    bc1f L00327594
    nop
    jal func_001F93A0
    addiu a0, sp, 0xA0
    lwc1 $f1, -0x7744(gp)
    c.lt.s $f0, $f1
    bc1f L00327594
    nop
    daddu a0, s0, zero
    jal func_00109540
    daddu a1, zero, zero
    lw t9, 0x0(v0)
    lw a1, -0x4FDC(gp)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, v0, zero
    daddu a0, s0, zero
    jal func_00109540
    addiu a1, zero, 0x1
    lw t9, 0x0(v0)
    lw a1, -0x4FDC(gp)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, v0, zero
    b L003275A4
    lui v1, 0x85
L00327594:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L003275B0
    sw v1, 0xAC(sp)
L003275A4:
    addiu v1, v1, -0x5D40
    b L0032769C
    sw v1, 0xAC(sp)
L003275B0:
    daddu a1, zero, zero
L003275B4:
    mtc1 zero, $f0
    b L00327694
    slti v1, a1, 0x40
L003275C0:
    addu v1, v1, a1
    sll v1, v1, 4
    addu v1, s0, v1
    addiu a0, v1, 0x210
    lbu v1, 0x210(v1)
    sltu v1, zero, v1
    bnel v1, zero, L00327690
    addiu a1, a1, 0x1
    lwc1 $f3, 0x204(s0)
    c.le.s $f3, $f0
    bc1t L0032768C
    nop
    lw a2, 0x1A0(s0)
    addiu v1, sp, 0x20
    beqz v1, L0032761C
    addiu v0, zero, 0x18
L00327600:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L00327600
    nop
L0032761C:
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f0, -0x610(v0)
    ld a1, -0x618(v1)
    lui v0, 0x76
    sd a1, 0x20(sp)
    lwc1 $f2, -0x608(v0)
    lui v1, 0x76
    swc1 $f0, 0x28(sp)
    addiu a1, s0, 0xC0
    lwc1 $f1, -0x604(v1)
    lui v0, 0x76
    lwc1 $f0, -0x600(v0)
    swc1 $f2, 0x2C(sp)
    addiu v1, zero, 0x1
    swc1 $f1, 0x30(sp)
    sll v0, a2, 1
    swc1 $f0, 0x34(sp)
    addu v0, v0, a2
    sb a2, 0x1(a0)
    sll v0, v0, 2
    swc1 $f3, 0x4(a0)
    addu v0, v0, sp
    sb v1, 0x0(a0)
    jal func_0053A030
    addiu t9, v0, 0x20
    b L003276A0
    lwc1 $f0, 0x204(s0)
L0032768C:
    addiu a1, a1, 0x1
L00327690:
    slti v1, a1, 0x40
L00327694:
    bnel v1, zero, L003275C0
    sll v1, a1, 2
L0032769C:
    lwc1 $f0, 0x204(s0)
L003276A0:
    lw v1, 0x1F4(s0)
    sw zero, 0x30(v1)
    swc1 $f0, 0x34(v1)
    sw zero, 0x38(v1)
    sw zero, 0x3C(v1)
    lwc1 $f0, 0x10(v1)
    swc1 $f0, 0x3C(v1)
    lwc1 $f0, 0x204(s0)
    lw v1, 0x1F8(s0)
    sw zero, 0x30(v1)
    swc1 $f0, 0x34(v1)
    sw zero, 0x38(v1)
    sw zero, 0x3C(v1)
    lwc1 $f0, 0x10(v1)
    swc1 $f0, 0x3C(v1)
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

