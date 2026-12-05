/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_00164070(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94F0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9EC0(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_0025BDC0(void);
extern "C" void func_0027F460(void);
extern "C" void func_00303660(void);
extern "C" void func_00517E30(void);
#pragma schedule off
extern "C" asm void func_00322CB0(void) {
    addiu sp, sp, -0x250
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    lw a0, -0x5028(gp)
    daddu s0, v0, zero
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    daddu s1, v0, zero
    addiu a0, sp, 0x240
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x24C(sp)
    lui v0, 0x85
    sw zero, 0x220(sp)
    addiu v0, v0, 0x2918
    sw v0, 0x22C(sp)
    addiu v0, sp, 0x240
    beqz s1, L00322D28
    sw v0, 0x230(sp)
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    lw t9, 0xB4(t9)
    jalr ra, t9
    addiu a1, sp, 0x220
L00322D28:
    lw a2, 0x230(sp)
    addiu a0, sp, 0x150
    jal func_000DB420
    addiu a1, sp, 0x240
    lw v0, -0x5028(gp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x1E0
    sw v1, 0x15C(sp)
    jal func_001FA490
    addiu a1, v0, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1DC(sp)
    lw v0, 0x7C(s2)
    bnel v0, zero, L00322D94
    addiu a0, sp, 0x130
    addiu a0, sp, 0x140
    addiu a1, sp, 0x1D0
    jal func_0025BDC0
    addiu a2, s2, 0x64
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00322DAC
    sw v0, 0x14C(sp)
L00322D94:
    addiu a1, sp, 0x1D0
    jal func_0025BDC0
    addiu a2, s0, 0x14C
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
L00322DAC:
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1CC(sp)
    lw v0, 0x60(s2)
    bnel v0, zero, L00322E74
    lui a1, 0x7C
    lw v0, 0x80(s2)
    bnel v0, zero, L00322E28
    lui v0, 0x85
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x84
    jal func_00517E30
    sw v0, 0x12C(sp)
    addiu a0, sp, 0x110
    addiu a1, sp, 0x240
    jal func_000ED300
    addiu a2, sp, 0x120
    addiu a0, sp, 0x100
    addiu a1, sp, 0x1C0
    jal func_000DB420
    addiu a2, sp, 0x110
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    b L00322F2C
    sw v0, 0x12C(sp)
L00322E28:
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x84
    jal func_00517E30
    sw v0, 0xFC(sp)
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x1E0
    jal func_001FA590
    addiu a2, sp, 0xF0
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x1C0
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    b L00322F2C
    sw v0, 0xFC(sp)
L00322E74:
    addiu a0, sp, 0x180
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x74(s2)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x180
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x70(s2)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9EC0
    addiu a0, sp, 0x180
    addiu a0, sp, 0x1D0
    jal func_001F94F0
    addiu a1, sp, 0x240
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x180
    swc1 $f0, 0xC8(sp)
    sw v0, 0xCC(sp)
    addiu a2, sp, 0xC0
    sw zero, 0xC0(sp)
    jal func_001FA590
    sw zero, 0xC4(sp)
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1D0
    sw v0, 0xCC(sp)
    jal func_000ED300
    addiu a2, sp, 0x170
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x1C0
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    sw v0, 0x17C(sp)
L00322F2C:
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x164(sp)
    sw v1, 0x16C(sp)
    addiu a0, sp, 0x90
    sw v1, 0x9C(sp)
    addiu a1, sp, 0x1D0
    sw zero, 0x160(sp)
    jal func_001F9760
    sw zero, 0x168(sp)
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x160
    jal func_001F9760
    sw v0, 0x8C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1C0
    jal func_001F9760
    sw v0, 0x7C(sp)
    jal func_000F6AF0
    daddu a0, s2, zero
    mov.s $f12, $f0
    daddu a0, s0, zero
    addiu a1, sp, 0x90
    addiu a2, sp, 0x80
    jal func_0027F460
    addiu a3, sp, 0x70
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1D0
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    jal func_001F9760
    sw v0, 0x6C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x160
    jal func_001F9760
    sw v0, 0x5C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1C0
    jal func_001F9760
    sw v0, 0x4C(sp)
    jal func_000F6AF0
    daddu a0, s2, zero
    daddu a0, s0, zero
    addiu a1, sp, 0x60
    mov.s $f12, $f0
    addiu a2, sp, 0x50
    jal func_00303660
    addiu a3, sp, 0x40
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5D40
    addiu v1, v1, -0x59D0
    sw v1, 0x22C(sp)
    sw a0, 0x4C(sp)
    sw a0, 0x5C(sp)
    sw a0, 0x6C(sp)
    sw a0, 0x16C(sp)
    sw a0, 0x1CC(sp)
    sw a0, 0x1DC(sp)
    sw a0, 0x24C(sp)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x250
}
#pragma schedule on

