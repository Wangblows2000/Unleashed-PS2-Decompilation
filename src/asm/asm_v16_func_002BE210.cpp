/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_0016F6E0(void);
extern "C" void func_001DA790(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F96E0(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA620(void);
extern "C" void func_00214E20(void);
extern "C" void func_00214EA0(void);
extern "C" void func_00214F20(void);
extern "C" void func_005F4430(void);
#pragma schedule off
extern "C" asm void func_002BE210(void) {
    addiu sp, sp, -0x200
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    daddu s0, a2, zero
    jal func_00214F20
    daddu a0, s3, zero
    daddu s2, v0, zero
    jal func_005F4430
    daddu a0, s2, zero
    lw v0, 0x10(s2)
    beql v0, zero, L002BE27C
    addiu a0, sp, 0x180
    jal func_005F4430
    daddu a0, s2, zero
    lw a0, 0x10(s2)
    mtc1 zero, $f12
    addiu a1, s2, 0xE0
    lw t9, 0x0(a0)
    lw t9, 0x24(t9)
    jalr ra, t9
    addiu a2, sp, 0x1E0
    addiu a0, sp, 0x180
L002BE27C:
    jal func_00214E20
    daddu a1, s3, zero
    addiu a0, sp, 0x170
    addiu a1, s1, 0x130
    jal func_000DB420
    addiu a2, sp, 0x180
    lui v0, 0x85
    daddu a1, s3, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x160
    sw v0, 0x17C(sp)
    jal func_00214EA0
    sw v0, 0x18C(sp)
    lwc1 $f0, 0x160(sp)
    addiu a0, sp, 0x1A0
    addiu a1, s1, 0x140
    swc1 $f0, 0x140(s1)
    lwc1 $f0, 0x164(sp)
    swc1 $f0, 0x144(s1)
    lwc1 $f0, 0x168(sp)
    swc1 $f0, 0x148(s1)
    lwc1 $f0, 0x16C(sp)
    jal func_001FA1B0
    swc1 $f0, 0x14C(s1)
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1A0
    sw v0, 0x15C(sp)
    addiu a2, sp, 0x150
    lui v0, 0xBF80
    sw zero, 0x150(sp)
    sw v0, 0x158(sp)
    jal func_001FA620
    sw zero, 0x154(sp)
    addiu a0, sp, 0x130
    addiu a1, s1, 0x150
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x120(sp)
    sw v1, 0x13C(sp)
    addiu a0, sp, 0x110
    sw v1, 0x14C(sp)
    addiu a1, sp, 0x1A0
    sw v1, 0x15C(sp)
    addiu a2, sp, 0x120
    sw v1, 0x12C(sp)
    sw zero, 0x124(sp)
    jal func_001FA620
    sw zero, 0x128(sp)
    addiu a0, sp, 0x100
    addiu a1, s1, 0x160
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v0, 0x85
    daddu a1, s0, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xC0
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    jal func_001F8A30
    sw v0, 0x12C(sp)
    lui a2, 0x88
    addiu a0, sp, 0x190
    addiu a1, sp, 0xC0
    jal func_001DA790
    addiu a2, a2, 0xF30
    addiu a0, sp, 0x190
    jal func_001F96E0
    addiu a1, s1, 0x150
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1t L002BE3C4
    daddu a0, zero, zero
    lw v1, 0x1B8(s1)
    addiu v0, zero, 0x2
    bne v1, v0, L002BE3C8
    nop
L002BE3C4:
    addiu a0, zero, 0x1
L002BE3C8:
    beql a0, zero, L002BE3F8
    addiu v0, zero, 0x1
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, s1, 0x150
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, s1, 0x160
    b L002BE3FC
    sw zero, 0x1B4(s1)
L002BE3F8:
    sw v0, 0x1B4(s1)
L002BE3FC:
    lwc1 $f1, 0x1F0(sp)
    lui v0, 0x3F00
    lwc1 $f0, 0x1E0(sp)
    addiu a0, sp, 0xB0
    mtc1 v0, $f2
    addiu a1, s1, 0x180
    addiu a2, s1, 0x170
    add.s $f0, $f1, $f0
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x170(s1)
    lwc1 $f1, 0x1F4(sp)
    lwc1 $f0, 0x1E4(sp)
    add.s $f0, $f1, $f0
    mul.s $f0, $f2, $f0
    swc1 $f0, 0x174(s1)
    lwc1 $f1, 0x1F8(sp)
    lwc1 $f0, 0x1E8(sp)
    add.s $f0, $f1, $f0
    mul.s $f0, $f2, $f0
    jal func_000DB420
    swc1 $f0, 0x178(s1)
    lwc1 $f3, 0x1F0(sp)
    lui v0, 0x85
    lwc1 $f2, 0x1E0(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    lwc1 $f0, -0x7E44(gp)
    lui v0, 0x3F00
    sub.s $f2, $f3, $f2
    mtc1 v0, $f1
    nop
    mul.s $f1, $f1, $f2
    addiu v0, zero, 0x1
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x1BC(s1)
    lw v1, 0x1B8(s1)
    bnel v1, v0, L002BE4A0
    lwc1 $f12, 0x1BC(s1)
    lwc1 $f0, -0x7C58(gp)
    swc1 $f0, 0x1BC(s1)
    lwc1 $f12, 0x1BC(s1)
L002BE4A0:
    addiu a0, sp, 0xA0
    jal func_0016F6E0
    addiu a1, s1, 0x160
    addiu a0, sp, 0x90
    addiu a1, s1, 0x170
    jal func_000ED300
    addiu a2, sp, 0xA0
    addiu a0, sp, 0x80
    addiu a1, s1, 0x1A0
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    lwc1 $f12, 0x1BC(s1)
    jal func_0016F6E0
    addiu a1, s1, 0x160
    addiu a0, sp, 0x60
    addiu a1, s1, 0x170
    jal func_000ED2F0
    addiu a2, sp, 0x70
    addiu a1, s1, 0x190
    addiu a0, sp, 0x50
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x5C(sp)
    sw v1, 0x6C(sp)
    sw v1, 0x7C(sp)
    sw v1, 0x19C(sp)
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x200
}
#pragma schedule on

