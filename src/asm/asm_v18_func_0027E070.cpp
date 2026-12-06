/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D7590(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F01E0(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_00164070(void);
extern "C" void func_0016D9A0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001D1710(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9EC0(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001F9F90(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_001FA620(void);
extern "C" void CCharacterProxy_Construct(void);
extern "C" void func_00266320(void);
extern "C" void func_0027DD00(void);
extern "C" void func_0027E7D0(void);
extern "C" void func_0027E7F0(void);
extern "C" void func_0027E810(void);
extern "C" void func_00517E30(void);
extern "C" void func_005182E0(void);
extern "C" void func_00552A30(void);
extern "C" void hkpSphereShape_Construct(void);
extern "C" void func_0067AFC8(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_0027E070(void) {
    addiu sp, sp, -0x370
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x1B0
    daddu s1, v0, zero
    beql s1, zero, L0027E10C
    daddu a1, s1, zero
    lw a0, -0x5018(gp)
    addiu a1, zero, 0x20
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x20
    daddu a2, v0, zero
    beqz a2, L0027E0D8
    sh v1, 0x4(v0)
    lwc1 $f12, -0x6B80(gp)
    jal hkpSphereShape_Construct
    daddu a0, a2, zero
    daddu a2, v0, zero
L0027E0D8:
    beqz s0, L0027E0E4
    daddu a1, s0, zero
    addiu a1, s0, 0x20
L0027E0E4:
    lui a3, 0x7C
    lw t1, -0x4F9C(gp)
    addiu a3, a3, 0x2DD0
    lui t0, 0x7C
    daddu a0, s1, zero
    addiu t0, t0, 0x2DC0
    jal CCharacterProxy_Construct
    daddu t2, a3, zero
    daddu s1, v0, zero
    daddu a1, s1, zero
L0027E10C:
    jal func_0027E810
    addiu a0, sp, 0x360
    addiu a0, sp, 0x360
    jal func_001D1710
    addiu a1, s2, 0x5C
    addiu a0, sp, 0x360
    jal func_0016D9A0
    addiu a1, zero, -0x1
    jal func_0067AFC8
    lwc1 $f12, -0x7E68(gp)
    lw v0, 0x5C(s2)
    daddu a1, zero, zero
    swc1 $f0, 0x60(v0)
    lw a0, -0x5028(gp)
    jal func_001ED790
    daddu a2, zero, zero
    daddu s1, v0, zero
    addiu a0, sp, 0x350
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x35C(sp)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x200
    addiu a1, sp, 0x350
    jal func_000DB420
    addiu a2, v0, 0xD0
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x5D40
    addiu v0, v0, 0x1D80
    sw v1, 0x20C(sp)
    addiu a0, sp, 0x330
    sw v0, 0x32C(sp)
    sw v1, 0x33C(sp)
    jal func_001F94C0
    sw zero, 0x320(sp)
    beql s1, zero, L0027E1C0
    addiu a0, sp, 0x2D0
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    lw t9, 0xD0(t9)
    jalr ra, t9
    addiu a1, sp, 0x320
    addiu a0, sp, 0x2D0
L0027E1C0:
    jal func_00266320
    daddu a1, s0, zero
    lw v1, 0x2D4(sp)
    addiu v0, zero, 0x10
    bne v1, v0, L0027E238
    daddu a1, zero, zero
    lwc1 $f2, 0x2E0(sp)
    lwc1 $f1, 0x2E4(sp)
    lwc1 $f0, 0x2E8(sp)
    swc1 $f2, 0x64(s2)
    swc1 $f1, 0x68(s2)
    swc1 $f0, 0x6C(s2)
    lwc1 $f2, 0x2EC(sp)
    lwc1 $f1, 0x2F0(sp)
    lwc1 $f0, 0x2F4(sp)
    swc1 $f2, 0x70(s2)
    swc1 $f1, 0x74(s2)
    swc1 $f0, 0x78(s2)
    lwc1 $f0, 0x2F8(sp)
    swc1 $f0, 0x7C(s2)
    lwc1 $f0, 0x2FC(sp)
    swc1 $f0, 0x80(s2)
    lwc1 $f2, 0x300(sp)
    lwc1 $f1, 0x304(sp)
    lwc1 $f0, 0x308(sp)
    swc1 $f2, 0x84(s2)
    swc1 $f1, 0x88(s2)
    swc1 $f0, 0x8C(s2)
    b L0027E2B8
    lw a1, 0x2D0(sp)
L0027E238:
    lui v0, 0x41F0
    lui v1, 0x40A0
    sw v0, 0x1D0(sp)
    lui v0, 0x4120
    sw zero, 0x1D4(sp)
    sw zero, 0x1D8(sp)
    sw v1, 0x1DC(sp)
    sw v0, 0x1E0(sp)
    sw zero, 0x1E4(sp)
    sw zero, 0x1F0(sp)
    sw zero, 0x1F4(sp)
    sw zero, 0x1F8(sp)
    lwc1 $f2, 0x1D0(sp)
    lwc1 $f1, 0x1D4(sp)
    lwc1 $f0, 0x1D8(sp)
    swc1 $f2, 0x64(s2)
    swc1 $f1, 0x68(s2)
    swc1 $f0, 0x6C(s2)
    lwc1 $f2, 0x1DC(sp)
    lwc1 $f1, 0x1E0(sp)
    lwc1 $f0, 0x1E4(sp)
    swc1 $f2, 0x70(s2)
    swc1 $f1, 0x74(s2)
    swc1 $f0, 0x78(s2)
    sw v1, 0x7C(s2)
    lwc1 $f2, 0x1F0(sp)
    sw v0, 0x80(s2)
    lwc1 $f1, 0x1F4(sp)
    lwc1 $f0, 0x1F8(sp)
    swc1 $f2, 0x84(s2)
    swc1 $f1, 0x88(s2)
    swc1 $f0, 0x8C(s2)
L0027E2B8:
    jal func_000F01E0
    lw a0, -0x5288(gp)
    daddu a1, v0, zero
    jal func_005182E0
    addiu a0, sp, 0x290
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x290
    sw v0, 0x28C(sp)
    addiu a2, sp, 0x280
    lui v0, 0x3F80
    sw zero, 0x280(sp)
    sw v0, 0x288(sp)
    jal func_001FA620
    sw zero, 0x284(sp)
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x280
    jal func_000DB420
    addiu a2, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x36C
    sw v0, 0x1BC(sp)
    addiu a2, sp, 0x368
    jal func_000D7590
    sw v0, 0x1CC(sp)
    lwc1 $f0, 0x36C(sp)
    lui v0, 0x3BB4
    mtc1 v0, $f4
    lui v1, 0x85
    lwc1 $f1, 0x64(s2)
    addiu v1, v1, -0x5D40
    cvt.s.w $f2, $f0
    lui v0, 0x4000
    addiu a0, sp, 0x270
    addiu a1, sp, 0x350
    mtc1 zero, $f3
    nop
    adda.s $f3, $f1
    madd.s $f1, $f4, $f2
    swc1 $f1, 0x64(s2)
    lwc1 $f1, 0x68(s2)
    lwc1 $f2, 0x368(sp)
    mtc1 v0, $f0
    nop
    adda.s $f3, $f1
    cvt.s.w $f1, $f2
    madd.s $f1, $f4, $f1
    swc1 $f1, 0x68(s2)
    sw v1, 0x28C(sp)
    lwc1 $f2, 0x7C(s2)
    lwc1 $f1, 0x80(s2)
    add.s $f1, $f2, $f1
    sw v1, 0x27C(sp)
    div.s $f20, $f1, $f0
    nop
    nop
    jal func_001F9760
    nop
    lwc1 $f1, 0x274(sp)
    lui v0, 0x3F80
    mtc1 v0, $f0
    addiu a0, sp, 0x1A0
    lui v0, 0x85
    addiu a1, sp, 0x270
    add.s $f0, $f1, $f0
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
    jal func_001F9760
    swc1 $f0, 0x274(sp)
    lwc1 $f12, 0x64(s2)
    addiu a0, sp, 0x260
    lwc1 $f13, 0x68(s2)
    addiu a1, sp, 0x1A0
    jal func_0027DD00
    mov.s $f14, $f20
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x260
    sw v0, 0x1AC(sp)
    jal func_001F9760
    sw v0, 0x19C(sp)
    addiu a0, sp, 0x250
    addiu a1, sp, 0x270
    jal func_000ED2F0
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f12, 0x250(sp)
    lwc1 $f13, 0x258(sp)
    jal func_0067B4B8
    sw v0, 0x19C(sp)
    lui a1, 0x7C
    addiu a0, sp, 0x210
    mov.s $f20, $f0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x210
    jal func_001F9F90
    mov.s $f12, $f20
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x88(s2)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x210
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x84(s2)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9EC0
    addiu a0, sp, 0x210
    neg.s $f12, $f20
    jal func_001F9F90
    addiu a0, sp, 0x210
    addiu a0, sp, 0x180
    addiu a1, sp, 0x210
    jal func_001FA590
    addiu a2, sp, 0x250
    addiu a0, sp, 0x170
    addiu a1, sp, 0x250
    jal func_000DB420
    addiu a2, sp, 0x180
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x260
    sw v0, 0x17C(sp)
    sw v0, 0x18C(sp)
    jal func_001F9760
    sw v0, 0x16C(sp)
    addiu a0, sp, 0x150
    addiu a1, sp, 0x160
    jal func_000ED300
    addiu a2, sp, 0x250
    addiu a0, sp, 0x140
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0x150
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
    sw v0, 0x16C(sp)
    jal func_000F6AF0
    sw v0, 0x25C(sp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.eq.s $f1, $f0
    bc1fl L0027E650
    addiu a0, sp, 0xA0
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x14C
    jal func_00517E30
    sw v0, 0x13C(sp)
    jal func_000F6AF0
    daddu a0, s2, zero
    lui v0, 0x3F80
    addiu a0, sp, 0x120
    mtc1 v0, $f1
    addiu a1, sp, 0x130
    jal func_0016F6D0
    sub.s $f12, $f1, $f0
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x260
    jal func_001F9760
    sw v0, 0x11C(sp)
    jal func_000F6AF0
    daddu a0, s2, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x100
    jal func_0016F6D0
    addiu a1, sp, 0x110
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x120
    jal func_000ED300
    addiu a2, sp, 0x100
    daddu a0, s0, zero
    jal func_0027E7F0
    addiu a1, sp, 0xF0
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x164
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    jal func_00517E30
    sw v0, 0xEC(sp)
    jal func_000F6AF0
    daddu a0, s2, zero
    lui v0, 0x3F80
    addiu a0, sp, 0xD0
    mtc1 v0, $f1
    addiu a1, sp, 0xE0
    jal func_0016F6D0
    sub.s $f12, $f1, $f0
    jal func_000F6AF0
    daddu a0, s2, zero
    mov.s $f12, $f0
    addiu a0, sp, 0xC0
    jal func_0016F6D0
    addiu a1, sp, 0x270
    addiu a0, sp, 0xB0
    addiu a1, sp, 0xD0
    jal func_000ED300
    addiu a2, sp, 0xC0
    daddu a0, s0, zero
    jal func_0027E7D0
    addiu a1, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    addiu a0, sp, 0xA0
L0027E650:
    addiu a1, s2, 0x90
    jal func_000DB420
    addiu a2, sp, 0x260
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xA0
    sw v0, 0xAC(sp)
    jal func_000DB420
    addiu a2, s2, 0x90
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x70
    sw v1, 0x9C(sp)
    addiu a1, s2, 0xB0
    sw v1, 0x8C(sp)
    addiu a2, sp, 0x80
    sw v0, 0x84(sp)
    sw zero, 0x80(sp)
    jal func_000DB420
    sw zero, 0x88(sp)
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0xC0
    sw v0, 0x7C(sp)
    addiu a2, sp, 0x270
    jal func_000DB420
    sw v0, 0x8C(sp)
    lui v1, 0x85
    lui v0, 0xBF80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x50
    sw v1, 0x6C(sp)
    addiu a1, s2, 0xE0
    sw v1, 0x26C(sp)
    addiu a2, sp, 0x350
    sw v1, 0x27C(sp)
    jal func_000DB420
    sw v0, 0xD0(s2)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5D40
    addiu v1, v1, -0x59D0
    sw v1, 0x32C(sp)
    sw a0, 0x5C(sp)
    sw a0, 0x2FC(sp)
    sw a0, 0x33C(sp)
    sw a0, 0x35C(sp)
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x370
}
#pragma schedule on

