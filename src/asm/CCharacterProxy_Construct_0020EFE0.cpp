/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001ECFB0(void);
extern "C" void func_001F1180(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void CAabbAndCastUnit_Construct(void);
extern "C" void func_002115A0(void);
extern "C" void func_00211700(void);
extern "C" void func_00213020(void);
extern "C" void func_0054B5E0(void);
extern "C" void func_005F4090(void);
extern "C" void func_005F4430(void);
extern "C" void func_0067AFC8(void);
#pragma schedule off
extern "C" asm void CCharacterProxy_Construct(void) {
    addiu sp, sp, -0x90
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, t2, zero
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    sq s0, 0x0(sp)
    daddu s1, t0, zero
    daddu s0, t1, zero
    jal CAabbAndCastUnit_Construct
    daddu a3, s0, zero
    lui v0, 0x85
    lui a1, 0x4120
    addiu v0, v0, 0x1C0
    lui v1, 0x4000
    sw v0, 0x0(s4)
    lwc1 $f1, -0x7EA4(gp)
    addiu v0, zero, 0x4
    sw a1, 0x3C(s4)
    sw v0, 0x40(s4)
    lwc1 $f0, -0x7EF8(gp)
    swc1 $f1, 0x44(s4)
    lui v0, 0x7C
    mtc1 v1, $f1
    lui a0, 0x3F80
    swc1 $f0, 0x48(s4)
    lwc1 $f0, 0x3380(v0)
    sw zero, 0x4C(s4)
    sw a0, 0x50(s4)
    sw zero, 0x54(s4)
    div.s $f12, $f0, $f1
    sw zero, 0x58(s4)
    nop
    nop
    jal func_0067AFC8
    sw a1, 0x5C(s4)
    swc1 $f0, 0x60(s4)
    lui v0, 0x3F80
    sw zero, 0x70(s4)
    lui v1, 0x4120
    sw v0, 0x74(s4)
    lwc1 $f0, -0x7F0C(gp)
    sw zero, 0x78(s4)
    addiu v0, zero, 0xA
    sw zero, 0x7C(s4)
    daddu a1, s5, zero
    sw v1, 0x80(s4)
    addiu a0, sp, 0x70
    sw v0, 0x84(s4)
    swc1 $f0, 0x88(s4)
    sw zero, 0x8C(s4)
    jal func_001F1180
    sw zero, 0x94(s4)
    lwc1 $f0, 0x70(sp)
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, s4, 0xC0
    addiu a1, a1, 0x2DD0
    swc1 $f0, 0xA0(s4)
    lwc1 $f0, 0x74(sp)
    swc1 $f0, 0xA4(s4)
    lwc1 $f0, 0x78(sp)
    swc1 $f0, 0xA8(s4)
    lwc1 $f0, 0x7C(sp)
    swc1 $f0, 0xAC(s4)
    sw zero, 0xB0(s4)
    sw zero, 0xB4(s4)
    sw zero, 0xB8(s4)
    sw zero, 0xBC(s4)
    jal func_001F9760
    sw v0, 0xCC(s4)
    sw zero, 0xD0(s4)
    lui v0, 0x85
    lui v1, 0x8000
    sw zero, 0xD4(s4)
    addiu v0, v0, -0x5D40
    sw v1, 0xD8(s4)
    addiu a0, s4, 0xE0
    jal func_001F94C0
    sw v0, 0xEC(s4)
    lui v1, 0x82
    lui v0, 0x85
    addiu v1, v1, -0x6760
    lui a1, 0x7C
    lwc1 $f3, 0x0(v1)
    addiu v0, v0, -0x5D40
    lwc1 $f2, 0x4(v1)
    addiu a0, s4, 0x120
    lwc1 $f1, 0x8(v1)
    addiu a1, a1, 0x2DD0
    swc1 $f3, 0xF0(s4)
    swc1 $f2, 0xF4(s4)
    lwc1 $f0, 0xC(v1)
    swc1 $f1, 0xF8(s4)
    swc1 $f0, 0xFC(s4)
    swc1 $f3, 0x100(s4)
    swc1 $f2, 0x104(s4)
    swc1 $f1, 0x108(s4)
    swc1 $f0, 0x10C(s4)
    swc1 $f3, 0x110(s4)
    swc1 $f2, 0x114(s4)
    swc1 $f1, 0x118(s4)
    swc1 $f0, 0x11C(s4)
    jal func_001F9760
    sw v0, 0x12C(s4)
    jal func_0054B5E0
    nop
    lwc1 $f0, 0x0(v0)
    lui a3, 0x7C
    lui a2, 0x7C
    lui a0, 0x7C
    lui v1, 0x7C
    swc1 $f0, 0x130(s4)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x134(s4)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x138(s4)
    lwc1 $f0, 0xC(v0)
    swc1 $f0, 0x13C(s4)
    lwc1 $f0, 0x10(v0)
    swc1 $f0, 0x140(s4)
    lwc1 $f0, 0x14(v0)
    swc1 $f0, 0x144(s4)
    lwc1 $f0, 0x18(v0)
    swc1 $f0, 0x148(s4)
    lwc1 $f0, 0x1C(v0)
    swc1 $f0, 0x14C(s4)
    lwc1 $f0, 0x20(v0)
    swc1 $f0, 0x150(s4)
    lwc1 $f0, 0x24(v0)
    swc1 $f0, 0x154(s4)
    lwc1 $f0, 0x28(v0)
    swc1 $f0, 0x158(s4)
    lwc1 $f0, 0x2C(v0)
    swc1 $f0, 0x15C(s4)
    lwc1 $f0, 0x2DC0(a3)
    swc1 $f0, 0x190(s4)
    lwc1 $f0, 0x2DC4(a2)
    swc1 $f0, 0x194(s4)
    lwc1 $f0, 0x2DC8(a0)
    swc1 $f0, 0x198(s4)
    lwc1 $f0, 0x2DCC(v1)
    swc1 $f0, 0x19C(s4)
    sw s3, 0x20(s4)
    sw s0, 0x90(s4)
    lw a0, -0x5028(gp)
    jal func_001ECFB0
    daddu a1, s4, zero
    daddu a1, s2, zero
    jal func_002115A0
    daddu a0, s4, zero
    daddu a1, s1, zero
    jal func_00211700
    daddu a0, s4, zero
    jal func_00213020
    daddu a0, s4, zero
    daddu s0, v0, zero
    jal func_005F4430
    daddu a0, s0, zero
    lw a1, 0x78(s0)
    daddu a2, zero, zero
    b L0020F2A0
    addiu v1, zero, 0x1300
L0020F284:
    sll a0, a2, 4
    addu v0, v0, a0
    lw v0, 0x0(v0)
    bnel v0, v1, L0020F2A0
    addiu a2, a2, 0x1
    b L0020F2B0
    addiu v0, zero, 0x1
L0020F2A0:
    slt v0, a2, a1
    bnel v0, zero, L0020F284
    lw v0, 0x74(s0)
    daddu v0, zero, zero
L0020F2B0:
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L0020F2E8
    daddu v0, s4, zero
    dsll32 v0, s4, 0
    daddu a0, s4, zero
    dsrl32 v0, v0, 0
    jal func_00213020
    sd v0, 0x80(sp)
    ld a2, 0x80(sp)
    daddu a0, v0, zero
    jal func_005F4090
    addiu a1, zero, 0x1300
    daddu v0, s4, zero
L0020F2E8:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on
/* CCharacterProxy_Construct was func_0020EFE0 (address 0x0020EFE0); evidence: analysis/naming/names.csv */
