/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void CPlayerSpeedContext_Construct(void);
extern "C" void func_001D0230(void);
extern "C" void CVector_Construct9(void);
extern "C" void func_001EA0C0(void);
extern "C" void func_001EA4C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_0067ECC8(void);
#pragma schedule off
extern "C" asm void CSonicContext_Construct(void) {
    addiu sp, sp, -0x40
    addiu a2, zero, 0x13
    sd ra, 0x20(sp)
    addiu a3, zero, 0x5E
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal CPlayerSpeedContext_Construct
    sq s0, 0x0(sp)
    lui v1, 0x85
    addiu v0, s1, 0xEC0
    addiu v1, v1, -0x1280
    addiu a0, v0, 0x10
    sw v1, 0x0(s1)
    lui v0, 0x85
    sw zero, 0xD88(s1)
    addiu v0, v0, -0x5D40
    sw zero, 0xD8C(s1)
    sw zero, 0xD90(s1)
    sw zero, 0xD94(s1)
    sw zero, 0xD98(s1)
    sw zero, 0xD9C(s1)
    sw zero, 0xDA0(s1)
    sw zero, 0xDA4(s1)
    sw zero, 0xDA8(s1)
    sw zero, 0xDAC(s1)
    sw zero, 0xDB0(s1)
    sw zero, 0xDB4(s1)
    sw zero, 0xDB8(s1)
    sw zero, 0xDBC(s1)
    sw zero, 0xDC0(s1)
    sw zero, 0xDC4(s1)
    sw zero, 0xDC8(s1)
    sw zero, 0xDCC(s1)
    sw zero, 0xDD4(s1)
    sw zero, 0xDD8(s1)
    sw zero, 0xDDC(s1)
    sw zero, 0xDE0(s1)
    sw zero, 0xDE4(s1)
    sw zero, 0xDE8(s1)
    sw zero, 0xDEC(s1)
    sw zero, 0xDF0(s1)
    sw zero, 0xDF4(s1)
    sw zero, 0xDF8(s1)
    sw zero, 0xDFC(s1)
    sw zero, 0xE00(s1)
    sw zero, 0xE04(s1)
    sw zero, 0xE08(s1)
    sw zero, 0xE18(s1)
    sw zero, 0xE1C(s1)
    sw zero, 0xE20(s1)
    sw zero, 0xE24(s1)
    sw zero, 0xE28(s1)
    sw zero, 0xE2C(s1)
    lw v1, -0x6C60(gp)
    sw v1, 0xE30(s1)
    sb zero, 0xE80(s1)
    sw zero, 0xE84(s1)
    sb zero, 0xE88(s1)
    sw zero, 0xE8C(s1)
    sb zero, 0xE90(s1)
    sw zero, 0xE94(s1)
    sw zero, 0xE9C(s1)
    sw zero, 0xEA0(s1)
    sw zero, 0xEA4(s1)
    sw zero, 0xEA8(s1)
    sw zero, 0xEAC(s1)
    sw zero, 0xEB0(s1)
    sw zero, 0xEB4(s1)
    sd zero, 0xEB8(s1)
    jal func_001F94C0
    sw v0, 0xEDC(s1)
    lui v0, 0x85
    addiu v1, s1, 0xEE0
    addiu v0, v0, -0x5D40
    addiu a0, v1, 0x10
    jal func_001F94C0
    sw v0, 0xEFC(s1)
    addiu a0, s1, 0xF80
    addiu a1, sp, 0x3C
    jal func_001EA4C0
    addiu a2, sp, 0x38
    lui v0, 0x85
    lui a1, 0x7C
    sw zero, 0xF90(s1)
    addiu v0, v0, -0x5D40
    sw v0, 0xFAC(s1)
    addiu a0, s1, 0xFA0
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    sw zero, 0xFB0(s1)
    addiu a0, s1, 0x1000
    jal func_001EA0C0
    sw zero, 0xFB4(s1)
    sw zero, 0x100C(s1)
    lui v0, 0x85
    sw zero, 0x1010(s1)
    addiu v0, v0, -0x5D40
    sw zero, 0x1014(s1)
    addiu a0, s1, 0x1090
    sw zero, 0x1018(s1)
    sw zero, 0x101C(s1)
    sw zero, 0x1020(s1)
    sw zero, 0x1024(s1)
    sw zero, 0x1028(s1)
    sw zero, 0x102C(s1)
    sw zero, 0x1070(s1)
    sw zero, 0x1074(s1)
    sw zero, 0x107C(s1)
    sw zero, 0x1080(s1)
    jal func_001F94C0
    sw v0, 0x109C(s1)
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x10A0
    sw v0, 0x10AC(s1)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    sb zero, 0x10B9(s1)
    addiu a0, s1, 0x10C0
    sw zero, 0x10BC(s1)
    mtc1 zero, $f0
    addiu v1, s1, 0x10E8
L001CFE1C:
    sw zero, 0x0(a0)
    sw zero, 0x4(a0)
    addiu a0, a0, 0x8
    sltu v0, a0, v1
    nop
    bnez v0, L001CFE1C
    nop
    swc1 $f0, 0x10E8(s1)
    addiu a0, s1, 0x10F4
    swc1 $f0, 0x10EC(s1)
    daddu a1, zero, zero
    sw zero, 0x10F0(s1)
    addiu a2, zero, 0x28
    jal func_0067ECC8
    sw zero, 0x111C(s1)
    addiu s0, s1, 0x1130
    sw zero, 0x1120(s1)
    daddu a0, s0, zero
    jal CVector_Construct9
    sw zero, 0x1124(s1)
    jal func_001D0230
    addiu a0, s0, 0x80
    lui v0, 0x85
    sw zero, 0x11F0(s1)
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x1200
    jal func_001F94C0
    sw v0, 0x120C(s1)
    lui v0, 0x85
    addiu a0, s1, 0x1210
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x121C(s1)
    lui v0, 0x85
    addiu a0, s1, 0x1220
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x122C(s1)
    sw zero, 0x1230(s1)
    lui v0, 0x85
    sw zero, 0x1234(s1)
    addiu s0, s1, 0x1230
    sw zero, 0x1238(s1)
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    sw zero, 0x123C(s1)
    addiu a0, s0, 0x10
    addiu a1, a1, 0x2DD0
    jal func_001F9760
    sw v0, 0x124C(s1)
    lwc1 $f1, -0x7D90(gp)
    addiu v0, zero, 0x1
    sb v0, 0x20(s0)
    lwc1 $f0, -0x7E1C(gp)
    lui v0, 0x85
    addiu v1, zero, 0x7
    swc1 $f1, 0x24(s0)
    addiu v0, v0, -0x5D40
    swc1 $f1, 0x28(s0)
    addiu a0, s1, 0x1270
    swc1 $f0, 0x2C(s0)
    sw zero, 0x30(s0)
    sw v1, 0x34(s0)
    jal func_001F94C0
    sw v0, 0x127C(s1)
    lui v0, 0x85
    addiu a0, s1, 0x1280
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x128C(s1)
    lui v0, 0x85
    addiu a0, s1, 0x1290
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x129C(s1)
    sw zero, 0x12A8(s1)
    daddu v0, s1, zero
    sw zero, 0x12AC(s1)
    sw zero, 0x12B0(s1)
    sb zero, 0x12B4(s1)
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on
/* CSonicContext_Construct was func_001CFC30 (address 0x001CFC30); evidence: analysis/naming/names.csv */
