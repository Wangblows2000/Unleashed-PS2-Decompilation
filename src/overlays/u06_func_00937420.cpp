/* ASM FALLBACK: PMF table init copies (per-element 16-byte .data objects after zero loop) not reproduced in C */
#include "common.h"
extern "C" void func_00109540(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9E20(void);
extern "C" void func_0053A030(void);
extern "C" void func_008D0240(void);
extern "C" void func_008D0250(void);
extern "C" void func_00936E20(void);
extern "C" void func_009379F0(void);
#pragma schedule off
extern "C" asm void func_00937420(void) {
    addiu sp, sp, -0xB0
    daddu a1, zero, zero
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_00109540
    daddu s0, a0, zero
    lw t9, 0x0(v0)
    lw a1, -0x4FB4(gp)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a0, v0, zero
    daddu a0, s0, zero
    jal func_009379F0
    addiu a1, zero, 0x1
    daddu a0, s0, zero
    addiu a1, s0, 0x238
    jal func_00936E20
    addiu a2, s0, 0x1450
    beql v0, zero, L00937544
    daddu a1, zero, zero
    lui v0, 0x86
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x6548
    jal func_001F94C0
    sw v0, 0xAC(sp)
    addiu a0, sp, 0x60
    jal func_001F9E20
    addiu a1, s0, 0xC0
    addiu a0, sp, 0x50
    addiu a1, sp, 0x60
    jal func_008D0240
    addiu a2, s0, 0x1450
    addiu a0, sp, 0x40
    addiu a1, sp, 0xA0
    jal func_008D0250
    addiu a2, sp, 0x50
    lui v1, 0x86
    sw zero, 0xA4(sp)
    addiu v1, v1, 0x6548
    sw v1, 0x4C(sp)
    lwc1 f0, -0x7998(gp)
    sw v1, 0x5C(sp)
    lwc1 f1, 0x238(s0)
    c.lt.s f1, f0
    bc1f L00937524
    nop
    jal func_001F93A0
    addiu a0, sp, 0xA0
    lwc1 f1, -0x7B08(gp)
    c.lt.s f0, f1
    bc1f L00937524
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
    jal func_009379F0
    addiu a1, zero, 0x2
    b L00937534
    lui v1, 0x86
L00937524:
    lui v1, 0x86
    addiu v1, v1, 0x6548
    b L00937540
    sw v1, 0xAC(sp)
L00937534:
    addiu v1, v1, 0x6548
    b L0093762C
    sw v1, 0xAC(sp)
L00937540:
    daddu a1, zero, zero
L00937544:
    mtc1 zero, f0
    b L00937624
    slti v1, a1, 0x20
L00937550:
    addu v1, v1, a1
    sll v1, v1, 4
    addu v1, s0, v1
    addiu a0, v1, 0x250
    lbu v1, 0x250(v1)
    sltu v1, zero, v1
    bnel v1, zero, L00937620
    addiu a1, a1, 0x1
    lwc1 f3, 0x238(s0)
    c.le.s f3, f0
    bc1t L0093761C
    nop
    lw a2, 0x1A0(s0)
    addiu v1, sp, 0x20
    beqz v1, L009375AC
    addiu v0, zero, 0x18
L00937590:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L00937590
    nop
L009375AC:
    lui v0, 0x97
    lui v1, 0x97
    lwc1 f0, 0x2138(v0)
    ld a1, 0x2130(v1)
    lui v0, 0x97
    sd a1, 0x20(sp)
    lwc1 f2, 0x2140(v0)
    lui v1, 0x97
    swc1 f0, 0x28(sp)
    addiu a1, s0, 0xC0
    lwc1 f1, 0x2144(v1)
    lui v0, 0x97
    lwc1 f0, 0x2148(v0)
    swc1 f2, 0x2C(sp)
    addiu v1, zero, 0x1
    swc1 f1, 0x30(sp)
    sll v0, a2, 1
    swc1 f0, 0x34(sp)
    addu v0, v0, a2
    sb a2, 0x1(a0)
    sll v0, v0, 2
    swc1 f3, 0x8(a0)
    addu v0, v0, sp
    sb v1, 0x0(a0)
    jal func_0053A030
    addiu t9, v0, 0x20
    b L00937630
    lwc1 f1, 0x238(s0)
L0093761C:
    addiu a1, a1, 0x1
L00937620:
    slti v1, a1, 0x20
L00937624:
    bnel v1, zero, L00937550
    sll v1, a1, 3
L0093762C:
    lwc1 f1, 0x238(s0)
L00937630:
    lui a0, 0x3F80
    lw v1, 0x22C(s0)
    mtc1 a0, f0
    nop
    sub.s f0, f1, f0
    sw zero, 0x30(v1)
    sw zero, 0x34(v1)
    swc1 f0, 0x38(v1)
    sw zero, 0x3C(v1)
    lwc1 f0, 0x10(v1)
    swc1 f0, 0x3C(v1)
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
