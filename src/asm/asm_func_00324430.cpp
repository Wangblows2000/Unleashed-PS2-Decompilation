/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_00164070(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94F0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_0027F460(void);
extern "C" void func_00303660(void);
extern "C" void func_00517E30(void);
#pragma schedule off
extern "C" asm void func_00324430(void) {
    addiu sp, sp, -0x270
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    lw a0, -0x5028(gp)
    daddu s0, v0, zero
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    daddu s1, v0, zero
    addiu a0, sp, 0x260
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x26C(sp)
    lui v0, 0x85
    sw zero, 0x240(sp)
    addiu v0, v0, 0x2918
    sw v0, 0x24C(sp)
    addiu v0, sp, 0x260
    beqz s1, L003244AC
    sw v0, 0x250(sp)
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    lw t9, 0xB4(t9)
    jalr ra, t9
    addiu a1, sp, 0x240
L003244AC:
    lw a2, 0x250(sp)
    addiu a0, sp, 0x170
    jal func_000DB420
    addiu a1, sp, 0x260
    lw v0, -0x5028(gp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x200
    sw v1, 0x17C(sp)
    jal func_001FA490
    addiu a1, v0, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x60
    jal func_00517E30
    sw v0, 0x1FC(sp)
    lwc1 $f1, 0x70(s2)
    lui v0, 0x85
    lwc1 $f0, 0x264(sp)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1E0
    sw v0, 0x1EC(sp)
    add.s $f0, $f0, $f1
    jal func_001F94C0
    swc1 $f0, 0x1F4(sp)
    lw v0, 0x5C(s2)
    bnel v0, zero, L003245C8
    lui a1, 0x7C
    lw v0, 0x7C(s2)
    bnel v0, zero, L0032457C
    lui v0, 0x85
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x80
    jal func_00517E30
    sw v0, 0x16C(sp)
    addiu a0, sp, 0x150
    addiu a1, sp, 0x260
    jal func_000ED300
    addiu a2, sp, 0x160
    addiu a0, sp, 0x140
    addiu a1, sp, 0x1E0
    jal func_000DB420
    addiu a2, sp, 0x150
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
    b L003246B0
    sw v0, 0x16C(sp)
L0032457C:
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x80
    jal func_00517E30
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x120
    addiu a1, sp, 0x200
    jal func_001FA590
    addiu a2, sp, 0x130
    addiu a0, sp, 0x110
    addiu a1, sp, 0x1E0
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    b L003246B0
    sw v0, 0x13C(sp)
L003245C8:
    addiu a0, sp, 0x1A0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x78(s2)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x1A0
    addiu a0, sp, 0x1F0
    jal func_001F94F0
    addiu a1, sp, 0x260
    mov.s $f20, $f0
    lui v1, 0x85
    lwc1 $f0, 0x84(s2)
    addiu v1, v1, -0x5D40
    lui v0, 0x3F80
    addiu a0, sp, 0x190
    addiu a1, sp, 0x1A0
    addiu a2, sp, 0x100
    sw v1, 0x10C(sp)
    swc1 $f0, 0x104(sp)
    sw v0, 0x108(sp)
    jal func_001FA590
    sw zero, 0x100(sp)
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x190
    jal func_001F93C0
    sw v0, 0x10C(sp)
    mov.s $f12, $f20
    addiu a0, sp, 0xE0
    jal func_0016F6D0
    addiu a1, sp, 0xF0
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x190
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1F0
    sw v0, 0xDC(sp)
    addiu a2, sp, 0x190
    sw v0, 0xEC(sp)
    jal func_000ED300
    sw v0, 0xFC(sp)
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x1E0
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    sw v0, 0x19C(sp)
L003246B0:
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x184(sp)
    sw v1, 0x18C(sp)
    addiu a0, sp, 0xA0
    sw v1, 0xAC(sp)
    addiu a1, sp, 0x1F0
    sw zero, 0x180(sp)
    jal func_001F9760
    sw zero, 0x188(sp)
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x180
    jal func_001F9760
    sw v0, 0x9C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1E0
    jal func_001F9760
    sw v0, 0x8C(sp)
    jal func_000F6AF0
    daddu a0, s2, zero
    mov.s $f12, $f0
    daddu a0, s0, zero
    addiu a1, sp, 0xA0
    addiu a2, sp, 0x90
    jal func_0027F460
    addiu a3, sp, 0x80
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1F0
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    jal func_001F9760
    sw v0, 0x7C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x180
    jal func_001F9760
    sw v0, 0x6C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1E0
    jal func_001F9760
    sw v0, 0x5C(sp)
    jal func_000F6AF0
    daddu a0, s2, zero
    daddu a0, s0, zero
    addiu a1, sp, 0x70
    mov.s $f12, $f0
    addiu a2, sp, 0x60
    jal func_00303660
    addiu a3, sp, 0x50
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5D40
    addiu v1, v1, -0x59D0
    sw v1, 0x24C(sp)
    sw a0, 0x5C(sp)
    sw a0, 0x6C(sp)
    sw a0, 0x7C(sp)
    sw a0, 0x18C(sp)
    sw a0, 0x1EC(sp)
    sw a0, 0x1FC(sp)
    sw a0, 0x26C(sp)
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x270
}
#pragma schedule on

