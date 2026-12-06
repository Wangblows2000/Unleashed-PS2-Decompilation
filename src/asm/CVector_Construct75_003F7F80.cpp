/* ASM FALLBACK: large function (over 1500 bytes); no C attempt made in this session, asm used under the fallback policy */
#include "common.h"
extern "C" void DisplayerBase_Construct2(void);
extern "C" void func_000DB420(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F97A0(void);
extern "C" void CGameObject3D_Construct(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void CVector_Construct75(void) {
    addiu sp, sp, -0x250
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    lw v0, -0x5298(gp)
    bnez v0, L003F7FEC
    daddu s0, a1, zero
    lb v0, -0x5328(gp)
    bnez v0, L003F7FE0
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x15D8
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L003F7FE0:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
L003F7FEC:
    lw a0, -0x5298(gp)
    jal func_000E5540
    addiu a1, zero, 0xD
    daddu a1, v0, zero
    jal CGameObject3D_Construct
    daddu a0, s1, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x7860
    addiu v0, v0, 0x7890
    sw v1, 0x1C(s1)
    addiu a0, s1, 0x1D0
    jal DisplayerBase_Construct2
    sw v0, 0x48(s1)
    lui v0, 0x85
    addiu a0, s1, 0x200
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x20C(s1)
    lw v0, -0x5F98(gp)
    daddu a2, s0, zero
    addiu a0, sp, 0x140
    addiu a1, s1, 0x200
    sw v0, 0x0(s1)
    jal func_000DB420
    sw s1, -0x49B8(gp)
    lui v1, 0x85
    lui v0, 0x43AF
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x240
    mtc1 v0, $f0
    sw v1, 0x14C(sp)
    neg.s $f20, $f0
    sw v1, 0x13C(sp)
    addiu a1, sp, 0x130
    sw zero, 0x134(sp)
    sw zero, 0x138(sp)
    jal func_001F97A0
    swc1 $f20, 0x130(sp)
    lwc1 $f0, 0x240(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x230
    addiu a1, sp, 0x120
    swc1 $f0, 0x50(s1)
    lwc1 $f0, 0x244(sp)
    swc1 $f0, 0x54(s1)
    lwc1 $f0, 0x248(sp)
    swc1 $f0, 0x58(s1)
    sw v0, 0x13C(sp)
    swc1 $f20, 0x120(sp)
    sw v0, 0x12C(sp)
    swc1 $f20, 0x124(sp)
    jal func_001F97A0
    sw zero, 0x128(sp)
    lwc1 $f0, 0x230(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x220
    addiu a1, sp, 0x110
    swc1 $f0, 0x68(s1)
    lwc1 $f0, 0x234(sp)
    swc1 $f0, 0x6C(s1)
    lwc1 $f0, 0x238(sp)
    swc1 $f0, 0x70(s1)
    sw v0, 0x12C(sp)
    sw v0, 0x11C(sp)
    sw zero, 0x110(sp)
    sw zero, 0x114(sp)
    jal func_001F97A0
    sw zero, 0x118(sp)
    lwc1 $f0, 0x220(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x210
    addiu a1, sp, 0x100
    swc1 $f0, 0x80(s1)
    lwc1 $f0, 0x224(sp)
    swc1 $f0, 0x84(s1)
    lwc1 $f0, 0x228(sp)
    swc1 $f0, 0x88(s1)
    sw v0, 0x11C(sp)
    swc1 $f20, 0x104(sp)
    sw v0, 0x10C(sp)
    sw zero, 0x100(sp)
    jal func_001F97A0
    sw zero, 0x108(sp)
    lwc1 $f2, 0x210(sp)
    lui a2, 0x85
    lwc1 $f1, -0x7E14(gp)
    addiu a2, a2, -0x5D40
    lwc1 $f0, -0x7EE4(gp)
    addiu v1, zero, -0x1
    swc1 $f2, 0x98(s1)
    lui v0, 0x43AF
    lwc1 $f2, 0x214(sp)
    addiu a0, sp, 0x200
    addiu a1, sp, 0xF0
    swc1 $f2, 0x9C(s1)
    lwc1 $f2, 0x218(sp)
    swc1 $f2, 0xA0(s1)
    sw a2, 0x10C(sp)
    swc1 $f1, 0x60(s1)
    swc1 $f1, 0x64(s1)
    swc1 $f1, 0x78(s1)
    swc1 $f0, 0x7C(s1)
    swc1 $f0, 0x90(s1)
    swc1 $f1, 0x94(s1)
    swc1 $f0, 0xA8(s1)
    swc1 $f0, 0xAC(s1)
    sw v1, 0xA4(s1)
    sw v1, 0x8C(s1)
    sw v1, 0x74(s1)
    sw v1, 0x5C(s1)
    sw a2, 0xFC(sp)
    swc1 $f20, 0xF0(sp)
    sw v0, 0xF4(sp)
    jal func_001F97A0
    sw zero, 0xF8(sp)
    lwc1 $f0, 0x200(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0xE0
    swc1 $f0, 0xB0(s1)
    lwc1 $f0, 0x204(sp)
    swc1 $f0, 0xB4(s1)
    lwc1 $f0, 0x208(sp)
    swc1 $f0, 0xB8(s1)
    sw v0, 0xFC(sp)
    swc1 $f20, 0xE0(sp)
    sw v0, 0xEC(sp)
    sw zero, 0xE4(sp)
    jal func_001F97A0
    sw zero, 0xE8(sp)
    lwc1 $f0, 0x1F0(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lui v0, 0x43AF
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0xD0
    swc1 $f0, 0xC8(s1)
    lwc1 $f0, 0x1F4(sp)
    swc1 $f0, 0xCC(s1)
    lwc1 $f0, 0x1F8(sp)
    swc1 $f0, 0xD0(s1)
    sw v0, 0xD4(sp)
    sw v1, 0xEC(sp)
    sw v1, 0xDC(sp)
    sw zero, 0xD0(sp)
    jal func_001F97A0
    sw zero, 0xD8(sp)
    lwc1 $f0, 0x1E0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0xC0
    swc1 $f0, 0xE0(s1)
    lwc1 $f0, 0x1E4(sp)
    swc1 $f0, 0xE4(s1)
    lwc1 $f0, 0x1E8(sp)
    swc1 $f0, 0xE8(s1)
    sw v0, 0xDC(sp)
    sw v0, 0xCC(sp)
    sw zero, 0xC0(sp)
    sw zero, 0xC4(sp)
    jal func_001F97A0
    sw zero, 0xC8(sp)
    lwc1 $f2, 0x1D0(sp)
    lui a2, 0x85
    lwc1 $f1, -0x7E14(gp)
    addiu a2, a2, -0x5D40
    lwc1 $f0, -0x7EE4(gp)
    addiu v1, zero, -0x1
    swc1 $f2, 0xF8(s1)
    lui v0, 0x43AF
    lwc1 $f2, 0x1D4(sp)
    addiu a0, sp, 0x1C0
    addiu a1, sp, 0xB0
    swc1 $f2, 0xFC(s1)
    lwc1 $f2, 0x1D8(sp)
    swc1 $f2, 0x100(s1)
    sw a2, 0xCC(sp)
    swc1 $f1, 0xC0(s1)
    swc1 $f0, 0xC4(s1)
    swc1 $f1, 0xD8(s1)
    swc1 $f1, 0xDC(s1)
    swc1 $f0, 0xF0(s1)
    swc1 $f0, 0xF4(s1)
    swc1 $f0, 0x108(s1)
    swc1 $f1, 0x10C(s1)
    sw v1, 0x104(s1)
    sw v1, 0xEC(s1)
    sw v1, 0xD4(s1)
    sw v1, 0xBC(s1)
    sw a2, 0xBC(sp)
    sw v0, 0xB4(sp)
    sw zero, 0xB0(sp)
    jal func_001F97A0
    sw zero, 0xB8(sp)
    lwc1 $f0, 0x1C0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0xA0
    swc1 $f0, 0x110(s1)
    lwc1 $f0, 0x1C4(sp)
    swc1 $f0, 0x114(s1)
    lwc1 $f0, 0x1C8(sp)
    swc1 $f0, 0x118(s1)
    sw v0, 0xBC(sp)
    sw v0, 0xAC(sp)
    sw zero, 0xA0(sp)
    sw zero, 0xA4(sp)
    jal func_001F97A0
    sw zero, 0xA8(sp)
    lwc1 $f0, 0x1B0(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lui v0, 0x43AF
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x90
    swc1 $f0, 0x128(s1)
    lwc1 $f0, 0x1B4(sp)
    swc1 $f0, 0x12C(s1)
    lwc1 $f0, 0x1B8(sp)
    swc1 $f0, 0x130(s1)
    sw v1, 0xAC(sp)
    sw v1, 0x9C(sp)
    sw v0, 0x90(sp)
    sw v0, 0x94(sp)
    jal func_001F97A0
    sw zero, 0x98(sp)
    lwc1 $f0, 0x1A0(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lui v0, 0x43AF
    addiu a0, sp, 0x190
    addiu a1, sp, 0x80
    swc1 $f0, 0x140(s1)
    lwc1 $f0, 0x1A4(sp)
    swc1 $f0, 0x144(s1)
    lwc1 $f0, 0x1A8(sp)
    swc1 $f0, 0x148(s1)
    sw v0, 0x80(sp)
    sw v1, 0x9C(sp)
    sw v1, 0x8C(sp)
    sw zero, 0x84(sp)
    jal func_001F97A0
    sw zero, 0x88(sp)
    lwc1 $f2, 0x190(sp)
    lui v1, 0x85
    lwc1 $f1, -0x7EE4(gp)
    addiu v1, v1, -0x5D40
    lwc1 $f0, -0x7E14(gp)
    addiu v0, zero, -0x1
    swc1 $f2, 0x158(s1)
    addiu a0, sp, 0x180
    lwc1 $f2, 0x194(sp)
    addiu a1, sp, 0x70
    swc1 $f2, 0x15C(s1)
    lwc1 $f2, 0x198(sp)
    swc1 $f2, 0x160(s1)
    sw v1, 0x8C(sp)
    swc1 $f1, 0x120(s1)
    swc1 $f1, 0x124(s1)
    swc1 $f1, 0x138(s1)
    swc1 $f0, 0x13C(s1)
    swc1 $f0, 0x150(s1)
    swc1 $f1, 0x154(s1)
    swc1 $f0, 0x168(s1)
    swc1 $f0, 0x16C(s1)
    sw v0, 0x164(s1)
    sw v0, 0x14C(s1)
    sw v0, 0x134(s1)
    sw v0, 0x11C(s1)
    sw v1, 0x7C(sp)
    sw zero, 0x70(sp)
    sw zero, 0x74(sp)
    jal func_001F97A0
    sw zero, 0x78(sp)
    lwc1 $f0, 0x180(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x170
    addiu a1, sp, 0x60
    swc1 $f0, 0x170(s1)
    lwc1 $f0, 0x184(sp)
    swc1 $f0, 0x174(s1)
    lwc1 $f0, 0x188(sp)
    swc1 $f0, 0x178(s1)
    sw v0, 0x7C(sp)
    swc1 $f20, 0x64(sp)
    sw v0, 0x6C(sp)
    sw zero, 0x60(sp)
    jal func_001F97A0
    sw zero, 0x68(sp)
    lwc1 $f0, 0x170(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lui v0, 0x43AF
    addiu a0, sp, 0x160
    addiu a1, sp, 0x50
    swc1 $f0, 0x188(s1)
    lwc1 $f0, 0x174(sp)
    swc1 $f0, 0x18C(s1)
    lwc1 $f0, 0x178(sp)
    swc1 $f0, 0x190(s1)
    sw v0, 0x50(sp)
    sw v1, 0x6C(sp)
    sw v1, 0x5C(sp)
    sw zero, 0x54(sp)
    jal func_001F97A0
    sw zero, 0x58(sp)
    lwc1 $f0, 0x160(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lui v0, 0x43AF
    addiu a0, sp, 0x150
    addiu a1, sp, 0x40
    swc1 $f0, 0x1A0(s1)
    lwc1 $f0, 0x164(sp)
    swc1 $f0, 0x1A4(s1)
    lwc1 $f0, 0x168(sp)
    swc1 $f0, 0x1A8(s1)
    sw v0, 0x40(sp)
    swc1 $f20, 0x44(sp)
    sw v1, 0x5C(sp)
    sw v1, 0x4C(sp)
    jal func_001F97A0
    sw zero, 0x48(sp)
    lwc1 $f2, 0x150(sp)
    lui a0, 0x85
    lwc1 $f1, -0x7EE4(gp)
    addiu a0, a0, -0x5D40
    lwc1 $f0, -0x7E14(gp)
    addiu v1, zero, -0x1
    swc1 $f2, 0x1B8(s1)
    daddu v0, s1, zero
    lwc1 $f2, 0x154(sp)
    swc1 $f2, 0x1BC(s1)
    lwc1 $f2, 0x158(sp)
    swc1 $f2, 0x1C0(s1)
    sw a0, 0x4C(sp)
    swc1 $f1, 0x180(s1)
    swc1 $f0, 0x184(s1)
    swc1 $f1, 0x198(s1)
    swc1 $f1, 0x19C(s1)
    swc1 $f0, 0x1B0(s1)
    swc1 $f0, 0x1B4(s1)
    swc1 $f0, 0x1C8(s1)
    swc1 $f1, 0x1CC(s1)
    sw v1, 0x1C4(s1)
    sw v1, 0x1AC(s1)
    sw v1, 0x194(s1)
    sw v1, 0x17C(s1)
    ld ra, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x250
}
#pragma schedule on
/* CVector_Construct75 was func_003F7F80 (address 0x003F7F80); evidence: analysis/naming/names.csv */
