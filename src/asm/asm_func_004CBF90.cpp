/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_001F8BE0(void);
extern "C" void func_001F9290(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F94E0(void);
extern "C" void func_001F94F0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_00298CE0(void);
extern "C" void func_004751D0(void);
extern "C" void func_004CB980(void);
#pragma schedule off
extern "C" asm void func_004CBF90(void) {
    addiu sp, sp, -0x390
    lui v0, 0x85
    sd ra, 0x30(sp)
    addiu v0, v0, -0x5D40
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    addiu a0, sp, 0x380
    jal func_001F94C0
    sw v0, 0x38C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x370
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x37C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x360
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x36C(sp)
    lw a0, 0x0(s1)
    lw a1, 0x90(s1)
    addiu v0, a1, 0x1
    sltiu at, v0, 0xB
    beqz at, L004CC4F8
    lw s0, 0x694(a0)
    lui v1, 0x80
    sll v0, v0, 2
    addiu v1, v1, 0x4330
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    addiu a0, sp, 0x2A0
    addiu a1, sp, 0x370
    jal func_000DB420
    addiu a2, s1, 0x30
    lui v0, 0x85
    addiu a0, sp, 0x290
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x380
    sw v0, 0x2AC(sp)
    jal func_000DB420
    addiu a2, s1, 0x40
    lw v0, -0x4634(gp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    beqz v0, L004CC4F8
    sw v1, 0x29C(sp)
    lw v0, 0xB0(s1)
    bnel v0, zero, L004CC4FC
    daddu a0, s1, zero
    b L004CC4F8
    sw zero, -0x4634(gp)
    sll v0, a1, 6
    addiu a0, sp, 0x280
    addu a2, s0, v0
    jal func_000DB420
    addiu a1, sp, 0x370
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x380
    sw v0, 0x28C(sp)
    lw v0, 0x90(s1)
    sll v0, v0, 6
    addu v0, s0, v0
    jal func_000DB420
    addiu a2, v0, 0x10
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L004CC4F8
    sw v0, 0x27C(sp)
    sll v0, a1, 6
    addiu a0, sp, 0x260
    addu a2, s0, v0
    jal func_000DB420
    addiu a1, sp, 0x370
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x380
    sw v0, 0x26C(sp)
    lw v0, 0x90(s1)
    sll v0, v0, 6
    addu v0, s0, v0
    jal func_000DB420
    addiu a2, v0, 0x10
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L004CC4F8
    sw v0, 0x25C(sp)
    sll v0, a1, 6
    addiu a0, sp, 0x240
    addu a2, s0, v0
    jal func_000DB420
    addiu a1, sp, 0x370
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x380
    sw v0, 0x24C(sp)
    lw v0, 0x90(s1)
    sll v0, v0, 6
    addu v0, s0, v0
    jal func_000DB420
    addiu a2, v0, 0x10
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L004CC4F8
    sw v0, 0x23C(sp)
    sll v0, a1, 6
    addiu a0, sp, 0x220
    addu a2, s0, v0
    jal func_000DB420
    addiu a1, sp, 0x370
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x380
    sw v0, 0x22C(sp)
    lw v0, 0x90(s1)
    sll v0, v0, 6
    addu v0, s0, v0
    jal func_000DB420
    addiu a2, v0, 0x10
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L004CC4F8
    sw v0, 0x21C(sp)
    sll v0, a1, 6
    addiu a0, sp, 0x200
    addu a2, s0, v0
    jal func_000DB420
    addiu a1, sp, 0x370
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x380
    sw v0, 0x20C(sp)
    lw v0, 0x90(s1)
    sll v0, v0, 6
    addu v0, s0, v0
    jal func_000DB420
    addiu a2, v0, 0x10
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L004CC4F8
    sw v0, 0x1FC(sp)
    lw v0, 0xB0(s1)
    beql v0, zero, L004CC4B0
    slti at, a1, 0x8
    sll v0, a1, 6
    addiu a0, sp, 0x1E0
    addu a2, s0, v0
    jal func_000DB420
    addiu a1, sp, 0x370
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x380
    sw v0, 0x1EC(sp)
    lw v0, 0x90(s1)
    sll v0, v0, 6
    addu v0, s0, v0
    jal func_000DB420
    addiu a2, v0, 0x10
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x1DC(sp)
    mtc1 zero, $f0
    lwc1 $f12, 0xA8(s1)
    c.eq.s $f0, $f12
    bc1fl L004CC41C
    lui a1, 0x7C
    lw v0, 0x90(s1)
    addiu a0, sp, 0x350
    sll v0, v0, 6
    sw v1, 0x35C(sp)
    addu v0, s0, v0
    jal func_001F9760
    addiu a1, v0, 0x10
    lw v1, 0x90(s1)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x340
    sw v0, 0x34C(sp)
    sll v0, v1, 6
    addu v0, s0, v0
    jal func_001F9760
    addiu a1, v0, 0x20
    addiu a0, sp, 0x350
    jal func_001F94F0
    addiu a1, sp, 0x370
    mov.s $f20, $f0
    addiu a0, sp, 0x340
    jal func_001F94F0
    addiu a1, sp, 0x370
    add.s $f1, $f20, $f0
    lui v0, 0x3F00
    addiu a0, sp, 0x330
    addiu a1, sp, 0x350
    addiu a2, sp, 0x370
    mtc1 v0, $f0
    jal func_000ED2F0
    mul.s $f20, $f0, $f1
    addiu a0, sp, 0x320
    addiu a1, sp, 0x340
    jal func_000ED2F0
    addiu a2, sp, 0x370
    addiu a0, sp, 0x1C0
    jal func_001F93C0
    addiu a1, sp, 0x330
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x330
    jal func_000DB420
    addiu a2, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x320
    sw v0, 0x1BC(sp)
    jal func_001F93C0
    sw v0, 0x1CC(sp)
    addiu a0, sp, 0x190
    addiu a1, sp, 0x320
    jal func_000DB420
    addiu a2, sp, 0x1A0
    lui v0, 0x85
    addiu a0, sp, 0x330
    addiu v0, v0, -0x5D40
    sw v0, 0x19C(sp)
    mov.s $f12, $f20
    jal func_001F94D0
    sw v0, 0x1AC(sp)
    mov.s $f12, $f20
    jal func_001F94D0
    addiu a0, sp, 0x320
    addiu a0, sp, 0x180
    addiu a1, sp, 0x330
    jal func_001F8BE0
    addiu a2, sp, 0x320
    lwc1 $f0, 0x180(sp)
    addiu a0, sp, 0x170
    addiu a1, s1, 0x20
    addiu a2, sp, 0x330
    swc1 $f0, 0x10(s1)
    lwc1 $f0, 0x184(sp)
    swc1 $f0, 0x14(s1)
    lwc1 $f0, 0x188(sp)
    swc1 $f0, 0x18(s1)
    lwc1 $f0, 0x18C(sp)
    jal func_000DB420
    swc1 $f0, 0x1C(s1)
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x60
    sw v0, 0x17C(sp)
    jal func_000DB420
    addiu a2, sp, 0x380
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x50
    sw v0, 0x16C(sp)
    jal func_000DB420
    addiu a2, sp, 0x370
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x80
    sw v0, 0x15C(sp)
    jal func_000DB420
    addiu a2, s1, 0x60
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x70
    sw v0, 0x14C(sp)
    jal func_000DB420
    addiu a2, s1, 0x50
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    sw v0, 0x32C(sp)
    sw v0, 0x33C(sp)
    sw v0, 0x34C(sp)
    b L004CC4F8
    sw v0, 0x35C(sp)
L004CC41C:
    addiu a0, sp, 0x310
    addiu a1, a1, 0x2DC0
    jal func_001F9290
    addiu a2, s1, 0x10
    lui v0, 0x85
    addiu a0, sp, 0x300
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x20
    jal func_001F9760
    sw v0, 0x30C(sp)
    addiu a0, sp, 0x2C0
    jal func_001FA1B0
    addiu a1, sp, 0x310
    addiu a0, sp, 0x300
    jal func_001F94E0
    addiu a1, sp, 0x2C0
    addiu a0, sp, 0x120
    addiu a1, sp, 0x370
    jal func_000ED300
    addiu a2, sp, 0x300
    addiu a0, sp, 0x110
    addiu a1, sp, 0x380
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x60
    sw v0, 0x11C(sp)
    addiu a2, sp, 0x380
    jal func_000DB420
    sw v0, 0x12C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    b L004CC4F8
    sw v0, 0x30C(sp)
L004CC4B0:
    beql at, zero, L004CC4C4
    addiu a0, sp, 0xF0
    jal func_004751D0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xF0
L004CC4C4:
    addiu a1, sp, 0x380
    jal func_000DB420
    addiu a2, s1, 0x60
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x370
    sw v0, 0xFC(sp)
    jal func_000DB420
    addiu a2, s1, 0x50
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
L004CC4F8:
    daddu a0, s1, zero
L004CC4FC:
    addiu a1, sp, 0x370
    jal func_004CB980
    addiu a2, sp, 0x380
    lw v0, 0xB0(s1)
    beql v0, zero, L004CC64C
    addiu a0, sp, 0x50
    lwc1 $f1, 0xA8(s1)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L004CC640
    sw zero, 0xB0(s1)
    lw v0, -0x4634(gp)
    bnel v0, zero, L004CC630
    lwc1 $f1, 0xAC(s1)
    lui v0, 0x85
    addiu a0, sp, 0x2B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2BC(sp)
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x380
    jal func_000ED2F0
    addiu a2, s1, 0x80
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x2B0
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    lwc1 $f12, 0xA8(s1)
    jal func_001F94D0
    addiu a0, sp, 0x2B0
    addiu a0, sp, 0xB0
    addiu a1, s1, 0x80
    jal func_000ED300
    addiu a2, sp, 0x2B0
    addiu a0, sp, 0xA0
    addiu a1, s1, 0x60
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x370
    sw v0, 0xAC(sp)
    addiu a2, s1, 0x70
    jal func_000ED2F0
    sw v0, 0xBC(sp)
    addiu a0, sp, 0x80
    addiu a1, sp, 0x2B0
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    lwc1 $f12, 0xA8(s1)
    jal func_001F94D0
    addiu a0, sp, 0x2B0
    addiu a0, sp, 0x70
    addiu a1, s1, 0x70
    jal func_000ED300
    addiu a2, sp, 0x2B0
    addiu a0, sp, 0x60
    addiu a1, s1, 0x50
    jal func_000DB420
    addiu a2, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    sw v0, 0x2BC(sp)
    lwc1 $f1, 0xAC(s1)
L004CC630:
    lwc1 $f0, 0xA8(s1)
    add.s $f0, $f0, $f1
    b L004CC680
    swc1 $f0, 0xA8(s1)
L004CC640:
    sw zero, 0xA8(s1)
    b L004CC680
    sw zero, 0xAC(s1)
L004CC64C:
    addiu a1, s1, 0x60
    jal func_000DB420
    addiu a2, sp, 0x380
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x50
    sw v0, 0x5C(sp)
    jal func_000DB420
    addiu a2, sp, 0x370
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4C(sp)
L004CC680:
    lui v0, 0x85
    lui a3, 0x80
    addiu v0, v0, -0x5D40
    addiu a2, s1, 0x60
    sw v0, 0x36C(sp)
    lwc1 $f12, -0x7A64(gp)
    sw v0, 0x37C(sp)
    addiu a3, a3, 0x4310
    sw v0, 0x38C(sp)
    lw a0, 0x4(s1)
    lw a1, 0x94(s1)
    jal func_00298CE0
    addiu t0, s1, 0x50
    ld ra, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x390
}
#pragma schedule on

