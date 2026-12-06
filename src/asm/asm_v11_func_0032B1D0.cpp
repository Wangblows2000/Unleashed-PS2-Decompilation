/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000F28E0(void);
extern "C" void func_00164070(void);
extern "C" void func_00164080(void);
extern "C" void func_001640A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F92E0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F9510(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_001FA620(void);
extern "C" void func_0020F470(void);
extern "C" void func_002119A0(void);
extern "C" void func_00212DD0(void);
extern "C" void func_00212E20(void);
extern "C" void func_00212E30(void);
extern "C" void func_00517E30(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_0032B1D0(void) {
    addiu sp, sp, -0x2E0
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    jal func_001640A0
    daddu a0, s2, zero
    lw a0, -0x5028(gp)
    mov.s $f20, $f0
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    daddu s1, v0, zero
    addiu a0, sp, 0x290
    lw v0, -0x5028(gp)
    jal func_001FA490
    addiu a1, v0, 0x120
    lui v0, 0x85
    sw zero, 0x270(sp)
    addiu v0, v0, 0x2A58
    sw v0, 0x27C(sp)
    addiu v0, sp, 0x2DC
    beqz s1, L0032B25C
    sw v0, 0x280(sp)
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    lw t9, 0xC8(t9)
    jalr ra, t9
    addiu a1, sp, 0x270
L0032B25C:
    lw a2, 0x280(sp)
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x59D0
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x210
    lw a2, 0x0(a2)
    addiu a1, s2, 0x70
    sw a2, 0x2DC(sp)
    sw v1, 0x27C(sp)
    jal func_00517E30
    sw v0, 0x21C(sp)
    addiu a0, sp, 0x260
    addiu a1, sp, 0x290
    jal func_001FA620
    addiu a2, sp, 0x210
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x1F0
    lwc1 $f12, -0x6588(gp)
    sw v1, 0x21C(sp)
    sw v1, 0x20C(sp)
    addiu a1, sp, 0x200
    sw v0, 0x204(sp)
    addiu a2, sp, 0x260
    sw zero, 0x200(sp)
    jal func_001F9510
    sw zero, 0x208(sp)
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0x1F0
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    sw v0, 0x1EC(sp)
    sw v0, 0x1FC(sp)
    jal Vec3_Normalize
    sw v0, 0x20C(sp)
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x260
    jal func_000ED2F0
    addiu a2, s2, 0xA0
    lwc1 $f1, -0x6584(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L0032B32C
    mov.s $f0, $f1
L0032B32C:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L0032B340
    mov.s $f12, $f0
L0032B340:
    addiu a0, sp, 0x1C0
    jal func_0016F6D0
    addiu a1, sp, 0x1D0
    addiu a0, s2, 0xA0
    jal func_001F92E0
    addiu a1, sp, 0x1C0
    lui v0, 0x85
    addiu a0, s2, 0xA0
    addiu v0, v0, -0x5D40
    sw v0, 0x1CC(sp)
    jal Vec3_Normalize
    sw v0, 0x1DC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x7C
    sw v0, 0x26C(sp)
    jal func_00517E30
    sw v0, 0x1BC(sp)
    addiu a0, sp, 0x250
    addiu a1, sp, 0x290
    jal func_001FA590
    addiu a2, sp, 0x1B0
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x250
    sw v0, 0x1BC(sp)
    jal func_000ED2F0
    addiu a2, s2, 0xB0
    lwc1 $f1, -0x6580(gp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f20
    c.lt.s $f0, $f1
    bc1fl L0032B3D8
    mov.s $f0, $f1
L0032B3D8:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f0
    bc1tl L0032B3EC
    mov.s $f12, $f0
L0032B3EC:
    addiu a0, sp, 0x190
    jal func_0016F6D0
    addiu a1, sp, 0x1A0
    addiu a0, s2, 0xB0
    jal func_001F92E0
    addiu a1, sp, 0x190
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x64
    sw v0, 0x19C(sp)
    sw v0, 0x1AC(sp)
    sw v0, 0x25C(sp)
    jal func_00517E30
    sw v0, 0x18C(sp)
    addiu a0, sp, 0x240
    addiu a1, sp, 0x290
    jal func_001FA590
    addiu a2, sp, 0x180
    lwc1 $f0, -0x657C(gp)
    lui v0, 0x3F80
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    mul.s $f0, $f0, $f20
    mtc1 v0, $f4
    nop
    c.lt.s $f4, $f0
    bc1f L0032B468
    sw v1, 0x18C(sp)
    b L0032B470
    lwc1 $f1, 0x94(s2)
L0032B468:
    mov.s $f4, $f0
    lwc1 $f1, 0x94(s2)
L0032B470:
    lwc1 $f0, 0x244(sp)
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f4
    bc1t L0032B490
    sub.s $f3, $f0, $f1
    b L0032B498
    lwc1 $f1, 0x94(s2)
L0032B490:
    mov.s $f2, $f4
    lwc1 $f1, 0x94(s2)
L0032B498:
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x94(s2)
    lwc1 $f2, 0x244(sp)
    lwc1 $f1, -0x6578(gp)
    lwc1 $f0, 0x94(s2)
    sub.s $f1, $f2, $f1
    c.lt.s $f0, $f1
    bc1fl L0032B4D0
    lwc1 $f2, 0x244(sp)
    swc1 $f1, 0x94(s2)
    lwc1 $f2, 0x244(sp)
L0032B4D0:
    lwc1 $f1, -0x6578(gp)
    lwc1 $f0, 0x94(s2)
    add.s $f1, $f2, $f1
    c.lt.s $f1, $f0
    bc1fl L0032B4F0
    lw v0, 0x2DC(sp)
    swc1 $f1, 0x94(s2)
    lw v0, 0x2DC(sp)
L0032B4F0:
    bnel v0, zero, L0032B558
    lwc1 $f0, -0x656C(gp)
    lwc1 $f0, -0x656C(gp)
    lui v0, 0x3F80
    mtc1 v0, $f4
    mul.s $f0, $f0, $f20
    c.lt.s $f4, $f0
    bc1fl L0032B514
    mov.s $f4, $f0
L0032B514:
    lwc1 $f1, 0xC0(s2)
    lwc1 $f0, -0x6574(gp)
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f4
    bc1t L0032B538
    sub.s $f3, $f0, $f1
    b L0032B540
    lwc1 $f1, 0xC0(s2)
L0032B538:
    mov.s $f2, $f4
    lwc1 $f1, 0xC0(s2)
L0032B540:
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    b L0032B5B0
    swc1 $f0, 0xC0(s2)
L0032B558:
    lui v0, 0x3F80
    mtc1 v0, $f4
    mul.s $f0, $f0, $f20
    c.lt.s $f4, $f0
    bc1fl L0032B570
    mov.s $f4, $f0
L0032B570:
    lwc1 $f1, 0xC0(s2)
    lwc1 $f0, -0x6570(gp)
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f4
    bc1t L0032B594
    sub.s $f3, $f0, $f1
    b L0032B59C
    lwc1 $f1, 0xC0(s2)
L0032B594:
    mov.s $f2, $f4
    lwc1 $f1, 0xC0(s2)
L0032B59C:
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0xC0(s2)
L0032B5B0:
    addiu a0, sp, 0x230
    addiu a1, s2, 0xB0
    jal func_000ED2F0
    addiu a2, sp, 0x240
    lwc1 $f13, 0x238(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x230(sp)
    lwc1 $f2, -0x7E3C(gp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    mul.s $f22, $f2, $f0
    lwc1 $f0, 0xC0(s2)
    mul.s $f0, $f0, $f20
    c.lt.s $f1, $f0
    bc1f L0032B5FC
    lwc1 $f21, 0xC4(s2)
    b L0032B600
    nop
L0032B5FC:
    mov.s $f1, $f0
L0032B600:
    mtc1 zero, $f20
    nop
    c.le.s $f20, $f1
    bc1tl L0032B614
    mov.s $f20, $f1
L0032B614:
    jal func_000F28E0
    sub.s $f12, $f22, $f21
    mul.s $f0, $f0, $f20
    jal func_000F28E0
    add.s $f12, $f21, $f0
    mov.s $f20, $f0
    lwc1 $f0, -0x7ED8(gp)
    neg.s $f1, $f22
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001FA2C0
    addiu a0, sp, 0x140
    addiu a0, sp, 0x130
    addiu a1, sp, 0x140
    jal func_001FA590
    addiu a2, sp, 0x230
    addiu a0, sp, 0x120
    addiu a1, sp, 0x230
    jal func_000DB420
    addiu a2, sp, 0x130
    lwc1 $f0, -0x7ED8(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xE0
    sw v0, 0x12C(sp)
    mul.s $f0, $f0, $f20
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001FA2C0
    sw v0, 0x13C(sp)
    addiu a0, sp, 0xD0
    addiu a1, sp, 0xE0
    jal func_001FA590
    addiu a2, sp, 0x230
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x230
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xB0
    sw v0, 0xCC(sp)
    addiu a2, sp, 0x230
    sw v0, 0xDC(sp)
    jal func_000ED2F0
    swc1 $f20, 0xC4(s2)
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x240
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    lwc1 $f0, 0x248(sp)
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    swc1 $f0, 0x98(s2)
    lwc1 $f0, 0x240(sp)
    swc1 $f0, 0x90(s2)
    sw v0, 0x23C(sp)
    jal func_00164080
    sw v0, 0x24C(sp)
    mov.s $f20, $f0
    jal func_001640A0
    daddu a0, s2, zero
    c.le.s $f20, $f0
    bc1tl L0032B808
    ld ra, 0x40(sp)
    lui v0, 0x85
    addiu a1, s0, 0x14C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x220
    jal func_00517E30
    sw v0, 0x22C(sp)
    lw a0, 0x5C(s2)
    jal func_00212E30
    addiu a1, s2, 0xA0
    lw a0, 0x5C(s2)
    jal func_00212DD0
    addiu a1, sp, 0x220
    addiu a0, sp, 0x90
    addiu a1, s2, 0x90
    jal func_000ED2F0
    addiu a2, sp, 0x220
    lui v0, 0x4270
    addiu a0, sp, 0x80
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x90
    jal func_001640A0
    daddu a0, s2, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x70
    jal func_0016F6F0
    addiu a1, sp, 0x80
    lw a0, 0x5C(s2)
    jal func_002119A0
    addiu a1, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    lw s0, 0x5C(s2)
    jal func_001640A0
    daddu a0, s2, zero
    lwc1 $f1, -0x7F04(gp)
    daddu a0, s0, zero
    jal func_0020F470
    mul.s $f12, $f1, $f0
    lw a1, 0x5C(s2)
    jal func_00212E20
    addiu a0, sp, 0x60
    addiu a1, s2, 0x90
    addiu a0, sp, 0x50
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x5C(sp)
    sw v1, 0x6C(sp)
    sw v1, 0x22C(sp)
    ld ra, 0x40(sp)
L0032B808:
    lwc1 $f22, 0x8(sp)
    lq s2, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x2E0
}
#pragma schedule on

