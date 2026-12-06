/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00168CE0(void);
extern "C" void func_00168CF0(void);
extern "C" void func_0016DE50(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016EF40(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_0017F480(void);
extern "C" void func_00182E50(void);
extern "C" void func_00182E80(void);
extern "C" void func_001834F0(void);
extern "C" void func_001835F0(void);
extern "C" void func_00183720(void);
extern "C" void func_001856C0(void);
extern "C" void func_00187340(void);
extern "C" void func_00187350(void);
extern "C" void func_00188090(void);
extern "C" void func_00189010(void);
extern "C" void func_0018A560(void);
extern "C" void func_0018BAB0(void);
extern "C" void func_0018BC10(void);
extern "C" void func_0018BE60(void);
extern "C" void func_0018BE70(void);
extern "C" void func_0018F820(void);
extern "C" void func_0018FD90(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
#pragma schedule off
extern "C" asm void CPlayerSpeedPosturePluginOnWater_vfunc02(void) {
    addiu sp, sp, -0x320
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    jal func_00168CE0
    swc1 $f20, 0x0(sp)
    daddu s2, v0, zero
    jal func_0018FD90
    daddu a0, s2, zero
    bnel v0, zero, L002E0E14
    addiu a0, sp, 0x200
    b L002E1618
    daddu v0, zero, zero
L002E0E14:
    jal func_00189010
    daddu a1, s2, zero
    addiu a0, sp, 0x2F0
    jal func_0016FF70
    addiu a1, sp, 0x200
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    jal func_0016DE60
    sw v0, 0x20C(sp)
    addiu a0, sp, 0x1E0
    jal func_00183720
    daddu a1, s2, zero
    jal func_0017F480
    daddu a0, s2, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x1D0
    jal func_0016F6D0
    addiu a1, sp, 0x1E0
    addiu a0, sp, 0x2E0
    addiu a1, sp, 0x1F0
    jal func_000ED300
    addiu a2, sp, 0x1D0
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2F0
    sw v0, 0x1DC(sp)
    sw v0, 0x1EC(sp)
    jal func_001835F0
    sw v0, 0x1FC(sp)
    jal func_0018BE70
    daddu a0, s2, zero
    lui v0, 0x85
    addiu a0, sp, 0x2D0
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    jal func_001F94C0
    sw v0, 0x2DC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2CC(sp)
    daddu a0, s2, zero
    addiu a1, sp, 0x31C
    addiu a2, sp, 0x2D0
    addiu a3, sp, 0x2C0
    jal func_0018F820
    addiu t0, sp, 0x2E0
    bnel v0, zero, L002E0F14
    lwc1 $f1, 0x31C(sp)
    daddu a0, s2, zero
    jal func_0018BAB0
    daddu a1, zero, zero
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x2CC(sp)
    sw v1, 0x2DC(sp)
    sw v1, 0x2EC(sp)
    b L002E1618
    sw v1, 0x2FC(sp)
L002E0F14:
    lui v0, 0xBF00
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1f L002E0F58
    nop
    daddu a0, s2, zero
    jal func_0018BAB0
    daddu a1, zero, zero
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x2CC(sp)
    sw v1, 0x2DC(sp)
    sw v1, 0x2EC(sp)
    b L002E1618
    sw v1, 0x2FC(sp)
L002E0F58:
    c.le.s $f1, $f20
    bc1tl L002E0FC8
    daddu a0, s2, zero
    lui a1, 0x7D
    addiu a0, sp, 0x310
    jal func_000DCC90
    addiu a1, a1, -0x98
    lw t9, 0x0(s2)
    daddu a0, s2, zero
    lw t9, 0x94(t9)
    jalr ra, t9
    addiu a1, sp, 0x310
    addiu a0, sp, 0x310
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_0018A560
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_0018BAB0
    daddu a1, zero, zero
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x2CC(sp)
    sw v1, 0x2DC(sp)
    sw v1, 0x2EC(sp)
    b L002E1618
    sw v1, 0x2FC(sp)
L002E0FC8:
    jal func_00188090
    nop
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.lt.s $f1, $f0
    bc1fl L002E0FE8
    mov.s $f1, $f0
L002E0FE8:
    mtc1 zero, $f12
    nop
    c.le.s $f12, $f1
    bc1tl L002E0FFC
    mov.s $f12, $f1
L002E0FFC:
    jal func_0018BE60
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, sp, 0x2D0
    jal func_0018BC10
    addiu a2, sp, 0x2C0
    lui v0, 0x4120
    addiu a0, sp, 0x2B0
    mtc1 v0, $f20
    addiu a1, sp, 0x2D0
    lui v0, 0x85
    daddu s1, zero, zero
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x2BC(sp)
    addiu a0, sp, 0x1C0
    jal func_00189010
    daddu a1, s2, zero
    lui v0, 0x4120
    addiu a0, sp, 0x1B0
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x1C0
    addiu a0, sp, 0x2A0
    addiu a1, sp, 0x2B0
    jal func_000ED300
    addiu a2, sp, 0x1B0
    lui v0, 0x85
    addiu a0, sp, 0x270
    addiu v0, v0, -0x5D40
    sw v0, 0x1BC(sp)
    sw v0, 0x1CC(sp)
    jal func_001F94C0
    sw v0, 0x27C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x28C(sp)
    lw t0, -0x4FC4(gp)
    daddu a0, s2, zero
    addiu a1, sp, 0x270
    addiu a2, sp, 0x2B0
    jal func_00182E80
    addiu a3, sp, 0x2A0
    beqz v0, L002E10E4
    nop
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x2D0
    addiu a2, sp, 0x280
    jal func_000ED2F0
    daddiu s1, zero, 0x1
    jal func_001F93A0
    addiu a0, sp, 0x1A0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    sw v0, 0x1AC(sp)
L002E10E4:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x28C(sp)
    sw v0, 0x27C(sp)
    sw v0, 0x2AC(sp)
    bnez s1, L002E1188
    sw v0, 0x2BC(sp)
    jal func_00187340
    daddu a0, s2, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x260
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x26C(sp)
    addiu a0, sp, 0x190
    jal func_00189010
    daddu a1, s2, zero
    addiu a0, sp, 0x180
    jal func_00189010
    daddu a1, s2, zero
    addiu a0, sp, 0x180
    jal func_001F9300
    addiu a1, sp, 0x260
    mov.s $f12, $f0
    addiu a0, sp, 0x170
    jal func_0016F6D0
    addiu a1, sp, 0x190
    addiu a0, sp, 0x160
    jal func_0016FF70
    addiu a1, sp, 0x170
    daddu a0, s2, zero
    jal func_00187350
    addiu a1, sp, 0x160
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x16C(sp)
    sw v0, 0x17C(sp)
    sw v0, 0x18C(sp)
    sw v0, 0x19C(sp)
    sw v0, 0x26C(sp)
L002E1188:
    addiu a0, sp, 0x250
    jal func_0016DE60
    daddu a1, s2, zero
    addiu a0, sp, 0x150
    jal func_00189010
    daddu a1, s2, zero
    addiu a0, sp, 0x140
    jal func_00189010
    daddu a1, s2, zero
    addiu a0, sp, 0x140
    jal func_001F9300
    addiu a1, sp, 0x250
    mov.s $f12, $f0
    addiu a0, sp, 0x130
    jal func_0016F6D0
    addiu a1, sp, 0x150
    addiu a0, sp, 0x250
    jal func_001F92F0
    addiu a1, sp, 0x130
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
    jal func_00189010
    sw v0, 0x15C(sp)
    addiu a0, sp, 0x110
    jal func_00189010
    daddu a1, s2, zero
    addiu a0, sp, 0x110
    jal func_001F9300
    addiu a1, sp, 0x2D0
    mov.s $f12, $f0
    addiu a0, sp, 0x100
    jal func_0016F6D0
    addiu a1, sp, 0x120
    addiu a0, sp, 0x250
    jal func_001F92E0
    addiu a1, sp, 0x100
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f21, -0x7EFC(gp)
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    beqz s1, L002E124C
    sw v0, 0x12C(sp)
    lwc1 $f0, -0x7D3C(gp)
    sub.s $f21, $f20, $f0
L002E124C:
    addiu a0, sp, 0x240
    mtc1 zero, $f20
    jal func_00183720
    daddu a1, s2, zero
    jal func_001F93A0
    addiu a0, sp, 0x240
    beqz s1, L002E12E4
    daddu s0, zero, zero
    lwc1 $f3, -0x6764(gp)
    c.le.s $f0, $f3
    bc1tl L002E1284
    lwc1 $f2, -0x6768(gp)
    b L002E12FC
    addiu a0, sp, 0xF0
L002E1284:
    c.le.s $f0, $f2
    bc1tl L002E12F8
    mov.s $f20, $f21
    sub.s $f1, $f0, $f2
    lui v0, 0x3F80
    sub.s $f0, $f3, $f2
    div.s $f1, $f1, $f0
    nop
    mtc1 v0, $f0
    nop
    c.lt.s $f0, $f1
    bc1fl L002E12B8
    mov.s $f0, $f1
L002E12B8:
    mtc1 zero, $f2
    nop
    c.le.s $f2, $f0
    bc1tl L002E12CC
    mov.s $f2, $f0
L002E12CC:
    mtc1 zero, $f1
    nop
    sub.s $f0, $f21, $f1
    adda.s $f1, $f1
    b L002E12F8
    madd.s $f20, $f2, $f0
L002E12E4:
    lwc1 $f1, -0x6768(gp)
    c.le.s $f0, $f1
    bc1f L002E12F8
    nop
    daddiu s0, zero, 0x1
L002E12F8:
    addiu a0, sp, 0xF0
L002E12FC:
    jal func_00189010
    daddu a1, s2, zero
    mov.s $f12, $f20
    addiu a0, sp, 0xE0
    jal func_0016F6D0
    addiu a1, sp, 0xF0
    addiu a0, sp, 0x250
    jal func_001F92E0
    addiu a1, sp, 0xE0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    beqz s0, L002E13A0
    sw v0, 0xFC(sp)
    lui a1, 0x7D
    addiu a0, sp, 0x300
    jal func_000DCC90
    addiu a1, a1, -0x98
    lw t9, 0x0(s2)
    daddu a0, s2, zero
    lw t9, 0x94(t9)
    jalr ra, t9
    addiu a1, sp, 0x300
    addiu a0, sp, 0x300
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_0018A560
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_0018BAB0
    daddu a1, zero, zero
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x24C(sp)
    sw v1, 0x25C(sp)
    sw v1, 0x2CC(sp)
    sw v1, 0x2DC(sp)
    sw v1, 0x2EC(sp)
    b L002E1618
    sw v1, 0x2FC(sp)
L002E13A0:
    sw v0, 0x24C(sp)
    addiu a0, sp, 0xD0
    jal func_00183720
    daddu a1, s2, zero
    jal func_001F93A0
    addiu a0, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    mov.s $f21, $f0
    jal func_0016DE60
    sw v0, 0xDC(sp)
    addiu a0, sp, 0x220
    addiu a1, sp, 0x250
    jal func_000ED2F0
    addiu a2, sp, 0x230
    jal func_001F93A0
    addiu a0, sp, 0x220
    lwc1 $f3, -0x6768(gp)
    lui v0, 0x3F80
    lwc1 $f1, -0x6764(gp)
    mov.s $f20, $f0
    sub.s $f2, $f21, $f3
    sub.s $f1, $f1, $f3
    div.s $f1, $f2, $f1
    mtc1 v0, $f0
    nop
    nop
    c.lt.s $f0, $f1
    bc1fl L002E1420
    mov.s $f0, $f1
L002E1420:
    mtc1 zero, $f3
    nop
    c.le.s $f3, $f0
    bc1tl L002E1434
    mov.s $f3, $f0
L002E1434:
    lwc1 $f2, -0x6760(gp)
    daddu a0, s2, zero
    lwc1 $f1, -0x675C(gp)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f2
    sub.s $f0, $f1, $f2
    jal func_0016EF40
    madd.s $f21, $f3, $f0
    lwc1 $f0, 0x0(v0)
    mul.s $f21, $f21, $f0
    c.lt.s $f20, $f21
    bc1fl L002E14A8
    addiu a0, sp, 0xA0
    addiu a0, sp, 0xC0
    jal func_001F93C0
    addiu a1, sp, 0x220
    mov.s $f12, $f20
    addiu a0, sp, 0xB0
    jal func_0016F6D0
    addiu a1, sp, 0xC0
    addiu a0, sp, 0x230
    jal func_001F92E0
    addiu a1, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    b L002E14DC
    sw v0, 0xCC(sp)
L002E14A8:
    jal func_001F93C0
    addiu a1, sp, 0x220
    mov.s $f12, $f21
    addiu a0, sp, 0x90
    jal func_0016F6D0
    addiu a1, sp, 0xA0
    addiu a0, sp, 0x230
    jal func_001F92E0
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
L002E14DC:
    daddu a0, s2, zero
    jal func_0016DE50
    addiu a1, sp, 0x230
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x22C(sp)
    sw v0, 0x23C(sp)
    jal func_00182E50
    sw v0, 0x25C(sp)
    beqz v0, L002E15FC
    nop
    bnel s1, zero, L002E152C
    daddu a0, s3, zero
    daddu a0, s2, zero
    jal func_001856C0
    addiu a1, zero, 0x14
    beql v0, zero, L002E153C
    daddu a0, s3, zero
    daddu a0, s3, zero
L002E152C:
    jal func_00168CF0
    nop
    b L002E15FC
    swc1 $f0, 0x14(s3)
L002E153C:
    jal func_00168CF0
    nop
    mov.s $f20, $f0
    addiu a0, sp, 0x80
    jal func_00183720
    daddu a1, s2, zero
    addiu a0, sp, 0x210
    jal func_001F93C0
    addiu a1, sp, 0x80
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v1, 0x8C(sp)
    lwc1 $f0, -0x6754(gp)
    lwc1 $f1, 0x14(s3)
    mtc1 v0, $f3
    sub.s $f1, $f20, $f1
    div.s $f0, $f1, $f0
    nop
    nop
    c.lt.s $f3, $f0
    bc1fl L002E1598
    mov.s $f3, $f0
L002E1598:
    lwc1 $f2, -0x4CC8(gp)
    addiu a0, sp, 0x70
    lwc1 $f1, -0x6758(gp)
    addiu a1, sp, 0x210
    mtc1 zero, $f0
    nop
    adda.s $f0, $f2
    sub.s $f0, $f1, $f2
    jal func_0016FF70
    madd.s $f20, $f3, $f0
    mov.s $f12, $f20
    addiu a0, sp, 0x60
    jal func_0016F6D0
    addiu a1, sp, 0x70
    jal func_0017F480
    daddu a0, s2, zero
    daddu a0, s2, zero
    addiu a1, sp, 0x60
    jal func_001834F0
    mov.s $f12, $f0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    sw v0, 0x21C(sp)
L002E15FC:
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x2CC(sp)
    sw v1, 0x2DC(sp)
    sw v1, 0x2EC(sp)
    sw v1, 0x2FC(sp)
L002E1618:
    ld ra, 0x50(sp)
    lwc1 $f21, 0x4(sp)
    lq s3, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x320
}
#pragma schedule on
/* CPlayerSpeedPosturePluginOnWater_vfunc02 was func_002E0DD0 (address 0x002E0DD0); evidence: analysis/naming/names.csv */
