/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000F01E0(void);
extern "C" void func_00164070(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FA590(void);
extern "C" void func_0025BDC0(void);
extern "C" void func_00266320(void);
extern "C" void func_0035BC80(void);
extern "C" void func_00517E30(void);
extern "C" void func_005182E0(void);
#pragma schedule off
extern "C" asm void func_0035B210(void) {
    addiu sp, sp, -0x1D0
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_00164070
    daddu s0, a0, zero
    daddu a1, v0, zero
    jal func_00266320
    addiu a0, sp, 0x180
    lw v1, 0x184(sp)
    addiu v0, zero, 0x13
    bne v1, v0, L0035B2A8
    daddu a1, zero, zero
    lw v0, 0x190(sp)
    sw v0, 0x5C(s0)
    lw v0, 0x194(sp)
    sw v0, 0x60(s0)
    lw v0, 0x198(sp)
    sw v0, 0x64(s0)
    lwc1 $f2, 0x19C(sp)
    lwc1 $f1, 0x1A0(sp)
    lwc1 $f0, 0x1A4(sp)
    swc1 $f2, 0x68(s0)
    swc1 $f1, 0x6C(s0)
    swc1 $f0, 0x70(s0)
    lwc1 $f2, 0x1A8(sp)
    lwc1 $f1, 0x1AC(sp)
    lwc1 $f0, 0x1B0(sp)
    swc1 $f2, 0x74(s0)
    swc1 $f1, 0x78(s0)
    swc1 $f0, 0x7C(s0)
    lwc1 $f2, 0x1B4(sp)
    lwc1 $f1, 0x1B8(sp)
    lwc1 $f0, 0x1BC(sp)
    swc1 $f2, 0x80(s0)
    swc1 $f1, 0x84(s0)
    swc1 $f0, 0x88(s0)
    b L0035B320
    lw a1, 0x180(sp)
L0035B2A8:
    sw zero, 0xEC(sp)
    sw zero, 0x5C(s0)
    sw zero, 0x60(s0)
    sw zero, 0xF0(sp)
    sw zero, 0xF4(sp)
    sw zero, 0xF8(sp)
    sw zero, 0xFC(sp)
    sw zero, 0x100(sp)
    sw zero, 0x104(sp)
    sw zero, 0x108(sp)
    sw zero, 0x10C(sp)
    lwc1 $f2, 0xEC(sp)
    sw zero, 0x64(s0)
    lwc1 $f1, 0xF0(sp)
    lwc1 $f0, 0xF4(sp)
    swc1 $f2, 0x68(s0)
    swc1 $f1, 0x6C(s0)
    swc1 $f0, 0x70(s0)
    lwc1 $f2, 0xF8(sp)
    lwc1 $f1, 0xFC(sp)
    lwc1 $f0, 0x100(sp)
    swc1 $f2, 0x74(s0)
    swc1 $f1, 0x78(s0)
    swc1 $f0, 0x7C(s0)
    lwc1 $f2, 0x104(sp)
    lwc1 $f1, 0x108(sp)
    lwc1 $f0, 0x10C(sp)
    swc1 $f2, 0x80(s0)
    swc1 $f1, 0x84(s0)
    swc1 $f0, 0x88(s0)
L0035B320:
    jal func_000F01E0
    lw a0, -0x5288(gp)
    daddu a1, v0, zero
    jal func_005182E0
    addiu a0, sp, 0x140
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x68
    jal func_00517E30
    sw v0, 0x13C(sp)
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x140
    jal func_001FA590
    addiu a2, sp, 0x130
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x130
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x74
    lwc1 $f0, 0x130(sp)
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    swc1 $f0, 0x68(s0)
    lwc1 $f0, 0x134(sp)
    swc1 $f0, 0x6C(s0)
    lwc1 $f0, 0x138(sp)
    swc1 $f0, 0x70(s0)
    jal func_00517E30
    sw v0, 0x12C(sp)
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x140
    jal func_001FA590
    addiu a2, sp, 0x120
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x120
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x90
    lwc1 $f0, 0x120(sp)
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    addiu a2, s0, 0x68
    swc1 $f0, 0x74(s0)
    lwc1 $f0, 0x124(sp)
    swc1 $f0, 0x78(s0)
    lwc1 $f0, 0x128(sp)
    swc1 $f0, 0x7C(s0)
    sw v0, 0x12C(sp)
    jal func_0025BDC0
    sw v0, 0x13C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0xA0
    sw v0, 0x9C(sp)
    jal func_0025BDC0
    addiu a2, s0, 0x74
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    lw a2, 0x60(s0)
    jal func_0035BC80
    daddu a1, s0, zero
    addiu a0, sp, 0x60
    addiu a1, s0, 0xB0
    jal func_000DB420
    addiu a2, sp, 0x70
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    lw a2, 0x64(s0)
    jal func_0035BC80
    daddu a1, s0, zero
    addiu a0, sp, 0x40
    addiu a1, s0, 0xC0
    jal func_000DB420
    addiu a2, sp, 0x50
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    sw v0, 0x4C(sp)
    sw v0, 0x5C(sp)
    jal func_001F94C0
    sw v0, 0x11C(sp)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x30
    addiu a1, sp, 0x110
    jal func_000DB420
    addiu a2, v0, 0xD0
    lui v0, 0x85
    addiu a1, s0, 0xD0
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x20
    sw v0, 0x3C(sp)
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x2C(sp)
    sw v1, 0x11C(sp)
    sw v1, 0x1AC(sp)
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1D0
}
#pragma schedule on

