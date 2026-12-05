/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_00168CE0(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016FF70(void);
extern "C" void func_0017F480(void);
extern "C" void func_001835D0(void);
extern "C" void func_001841B0(void);
extern "C" void func_00184230(void);
extern "C" void func_00184270(void);
extern "C" void func_001856C0(void);
extern "C" void func_001859B0(void);
extern "C" void func_001D8930(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F8BE0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F97F0(void);
extern "C" void func_001F9920(void);
extern "C" void func_001F9A20(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_005395E0(void);
extern "C" void func_0067B4B8(void);
extern "C" void func_00688688(void);
#pragma schedule off
extern "C" asm void func_00242230(void) {
    addiu sp, sp, -0x290
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal func_00168CE0
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x260
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x26C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x25C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x24C(sp)
    lw t9, 0x0(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    lw t9, 0x0(s1)
    srl a1, v0, 1
    daddu a0, s1, zero
    addiu a2, sp, 0x260
    addiu a3, sp, 0x250
    lw t9, 0x38(t9)
    jalr ra, t9
    addiu t0, sp, 0x240
    jal func_00168CE0
    daddu a0, s2, zero
    jal func_001D8930
    daddu a0, v0, zero
    beql v0, zero, L00242320
    daddu a0, s0, zero
    lbu v0, 0x61(s2)
    beqz v0, L0024231C
    nop
    addiu a0, sp, 0x60
    jal func_0016FF70
    addiu a1, sp, 0x250
    addiu a0, sp, 0x50
    addiu a1, sp, 0x250
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    sw v0, 0x6C(sp)
L0024231C:
    daddu a0, s0, zero
L00242320:
    jal func_001856C0
    addiu a1, zero, 0xC
    bnez v0, L00242720
    nop
    addiu a0, sp, 0x230
    jal func_00184270
    daddu a1, s0, zero
    jal func_00184230
    daddu a0, s0, zero
    lw a0, 0x114(s0)
    mov.s $f22, $f0
    addiu a1, sp, 0x284
    addiu a2, sp, 0x280
    jal func_00167510
    addiu a3, zero, 0xA3
    beql v0, zero, L00242374
    lwc1 $f21, -0x4EB8(gp)
    jal func_00167660
    lw a0, 0x284(sp)
    lwc1 $f1, 0x280(sp)
    mul.s $f21, $f1, $f0
L00242374:
    lw a0, 0x114(s0)
    addiu a1, sp, 0x27C
    addiu a2, sp, 0x278
    jal func_00167510
    addiu a3, zero, 0xA4
    beql v0, zero, L002423A0
    lwc1 $f20, -0x4EB8(gp)
    jal func_00167660
    lw a0, 0x27C(sp)
    lwc1 $f1, 0x278(sp)
    mul.s $f20, $f1, $f0
L002423A0:
    lw a0, 0x114(s0)
    addiu a1, sp, 0x274
    addiu a2, sp, 0x270
    jal func_00167510
    addiu a3, zero, 0xA3
    beql v0, zero, L002423CC
    lwc1 $f0, -0x4EB8(gp)
    jal func_00167660
    lw a0, 0x274(sp)
    lwc1 $f1, 0x270(sp)
    mul.s $f0, $f1, $f0
L002423CC:
    sub.s $f1, $f22, $f21
    lui v0, 0x3F80
    sub.s $f0, $f20, $f0
    div.s $f1, $f1, $f0
    nop
    mtc1 v0, $f0
    nop
    c.lt.s $f0, $f1
    bc1fl L002423F4
    mov.s $f0, $f1
L002423F4:
    mtc1 zero, $f20
    nop
    c.le.s $f20, $f0
    bc1tl L00242408
    mov.s $f20, $f0
L00242408:
    addiu a0, sp, 0x180
    jal func_001F93C0
    addiu a1, sp, 0x250
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x180
    sw v0, 0x17C(sp)
    addiu a2, sp, 0x170
    lui v0, 0x3F80
    sw zero, 0x170(sp)
    sw v0, 0x174(sp)
    jal func_001F8BE0
    sw zero, 0x178(sp)
    addiu a0, sp, 0x1F0
    jal func_001F8A30
    addiu a1, sp, 0x190
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1F0
    sw v0, 0x17C(sp)
    addiu a2, sp, 0x240
    jal func_001FA590
    sw v0, 0x18C(sp)
    addiu a0, sp, 0x160
    jal func_0016E680
    daddu a1, s0, zero
    addiu a0, sp, 0x1D0
    jal func_001F93C0
    addiu a1, sp, 0x160
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    jal func_001835D0
    sw v0, 0x16C(sp)
    addiu a0, sp, 0x1C0
    jal func_001F93C0
    addiu a1, sp, 0x150
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x100
    sw v1, 0x15C(sp)
    addiu a1, sp, 0x1C0
    sw v1, 0xFC(sp)
    addiu a2, sp, 0xF0
    sw v0, 0xF4(sp)
    sw zero, 0xF0(sp)
    jal func_001F8BE0
    sw zero, 0xF8(sp)
    addiu a0, sp, 0x110
    jal func_001F8A30
    addiu a1, sp, 0x100
    addiu a0, sp, 0x1F0
    jal func_001FA490
    addiu a1, sp, 0x110
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1F0
    sw v0, 0xFC(sp)
    jal func_001FA590
    addiu a2, sp, 0x1D0
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x1D0
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1E0
    sw v0, 0xDC(sp)
    jal func_001F93C0
    sw v0, 0xEC(sp)
    addiu a0, sp, 0xB0
    jal func_001F93C0
    addiu a1, sp, 0x1D0
    addiu a0, sp, 0xC0
    jal func_001F9300
    addiu a1, sp, 0xB0
    mtc1 zero, $f1
    lui v0, 0x85
    c.lt.s $f0, $f1
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    bc1f L0024257C
    sw v0, 0xCC(sp)
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, sp, 0x1E0
L0024257C:
    lwc1 $f13, 0x1E8(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x1E0(sp)
    lwc1 $f12, 0x1D0(sp)
    lwc1 $f13, 0x1D8(sp)
    jal func_0067B4B8
    swc1 $f0, 0x28C(sp)
    swc1 $f0, 0x288(sp)
    addiu a0, sp, 0x28C
    jal func_001F9A20
    mov.s $f12, $f0
    jal func_0017F480
    daddu a0, s0, zero
    lwc1 $f12, 0x288(sp)
    addiu a0, s2, 0x14
    lwc1 $f14, -0x7E40(gp)
    lwc1 $f13, 0x28C(sp)
    lwc1 $f15, -0x7D38(gp)
    lwc1 $f16, -0x7D34(gp)
    jal func_001F9920
    mov.s $f17, $f0
    lwc1 $f0, 0x14(s2)
    daddu a0, s0, zero
    mul.s $f0, $f0, $f20
    jal func_0017F480
    abs.s $f20, $f0
    lwc1 $f12, 0x28C(sp)
    addiu a0, sp, 0x288
    mov.s $f13, $f20
    jal func_001F97F0
    mov.s $f14, $f0
    jal func_001D8930
    daddu a0, s0, zero
    beql v0, zero, L002426C4
    lui v0, 0x85
    addiu a0, sp, 0xA0
    jal func_001F93C0
    addiu a1, sp, 0x250
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x90
    sw v0, 0x9C(sp)
    lui v0, 0x3F80
    sw zero, 0x90(sp)
    sw v0, 0x94(sp)
    jal func_001F9300
    sw zero, 0x98(sp)
    jal func_00688688
    mov.s $f12, $f0
    ld a1, -0x7FC8(gp)
    jal func_005395E0
    daddu a0, v0, zero
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    beqz v1, L0024267C
    sw v0, 0xAC(sp)
    daddu a0, s0, zero
    jal func_001859B0
    addiu a1, sp, 0x240
    b L00242708
    nop
L0024267C:
    sw v0, 0x8C(sp)
    lwc1 $f12, 0x288(sp)
    lui v0, 0x3F80
    addiu a0, sp, 0x1B0
    sw v0, 0x84(sp)
    addiu a1, sp, 0x80
    sw zero, 0x80(sp)
    jal func_001F8B20
    sw zero, 0x88(sp)
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1B0
    sw v0, 0x8C(sp)
    jal func_001841B0
    addiu a2, zero, 0x1
    b L00242708
    nop
L002426C4:
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x70
    sw v0, 0x7C(sp)
    lwc1 $f12, 0x288(sp)
    lui v0, 0x3F80
    sw zero, 0x70(sp)
    sw v0, 0x74(sp)
    jal func_001F8B20
    sw zero, 0x78(sp)
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1A0
    sw v0, 0x7C(sp)
    jal func_001841B0
    addiu a2, zero, 0x1
L00242708:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x1CC(sp)
    sw v1, 0x1DC(sp)
    sw v1, 0x1EC(sp)
    sw v1, 0x23C(sp)
L00242720:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x24C(sp)
    sw v1, 0x25C(sp)
    sw v1, 0x26C(sp)
    ld ra, 0x40(sp)
    lwc1 $f22, 0x8(sp)
    lq s2, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x290
}
#pragma schedule on

