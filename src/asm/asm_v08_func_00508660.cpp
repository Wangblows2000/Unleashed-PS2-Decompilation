/* ASM FALLBACK: large function (over 1500 bytes); no C attempt made in this session, asm used under the fallback policy */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED300(void);
extern "C" void func_001F94C0(void);
extern "C" void func_00201EA0(void);
extern "C" void func_00507070(void);
extern "C" void func_00507230(void);
extern "C" void func_00508C60(void);
extern "C" void func_00517E30(void);
extern "C" void func_005180C0(void);
extern "C" void func_005182E0(void);
extern "C" void func_00518310(void);
extern "C" void Matrix4_Multiply(void);
extern "C" void func_00521110(void);
extern "C" void func_00522DD0(void);
extern "C" void func_00527C90(void);
extern "C" void func_00527CC0(void);
extern "C" void func_0052CA90(void);
extern "C" void func_005371C0(void);
extern "C" void func_005380D0(void);
#pragma schedule off
extern "C" asm void func_00508660(void) {
    addiu sp, sp, -0x230
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x210(a0)
    blez v1, L00508C38
    daddu s2, a0, zero
    jal func_00527CC0
    nop
    daddu s6, v0, zero
    jal func_00527C90
    daddu a0, zero, zero
    lw v1, 0x560(s2)
    addiu v0, zero, 0x1
    bnel v1, v0, L005086F4
    lui a0, 0x8A
    lui a0, 0x8A
    lui a2, 0x77
    addiu a0, a0, -0x3FB0
    addiu a1, s2, 0x570
    jal func_005180C0
    addiu a2, a2, -0x7540
    lui v0, 0x8A
    lwc1 $f1, -0x3FA8(v0)
    lwc1 $f0, -0x7F20(gp)
    c.le.s $f1, $f0
    bc1t L00508704
    nop
    jal func_00508C60
    daddu a0, s2, zero
    b L00508C3C
    ld ra, 0x70(sp)
L005086F4:
    lui a1, 0x77
    addiu a0, a0, -0x3FB0
    jal func_00517E30
    addiu a1, a1, -0x7540
L00508704:
    lui a0, 0x51
    jal func_00522DD0
    addiu a0, a0, -0x7240
    lui v0, 0x77
    lui v1, 0x77
    lw a1, -0x7530(v0)
    lui a0, 0x77
    lw t0, -0x7524(a0)
    lui a2, 0x77
    lw t1, -0x7520(a2)
    addiu a3, s2, 0xE0
    lui v0, 0x77
    lw v1, -0x752C(v1)
    lw v0, -0x7528(v0)
    daddu a0, s2, zero
    sw a1, 0x220(sp)
    addiu a2, s2, 0x150
    sw v1, 0x224(sp)
    lui a1, 0x77
    sw v0, 0x228(sp)
    lui v1, 0x77
    lui v0, 0x77
    lw a1, -0x751C(a1)
    lw v1, -0x7518(v1)
    lw v0, -0x7514(v0)
    sw t0, 0x22C(sp)
    sw t1, 0x210(sp)
    sw a1, 0x214(sp)
    sw v1, 0x218(sp)
    sw v0, 0x21C(sp)
    lw a1, 0x1A0(s2)
    jal func_00507070
    daddu t0, zero, zero
    addiu v1, zero, 0x2A
    lui v0, 0x8A
    sd v1, 0x43A0(v0)
    lui a0, 0x8A
    lui v0, 0x77
    lui v1, 0x3
    ld a2, -0x4580(v0)
    ori a1, v1, 0x1011
    lui v1, 0x77
    sd a1, 0x4440(a0)
    ld v1, -0x4540(v1)
    daddu a0, zero, zero
    lui v0, 0x8A
    sd a2, 0x43A8(v0)
    lui v0, 0x8A
    jal func_005380D0
    sd v1, 0x4448(v0)
    daddu a0, s2, zero
    addiu a1, s2, 0xA0
    addiu a2, sp, 0x220
    jal func_00507230
    addiu a3, sp, 0x210
    b L00508ABC
    daddu s1, zero, zero
L005087E8:
    addiu v0, zero, -0x1
    addu s4, s2, v1
    lw s3, 0x214(s4)
    beql s3, v0, L00508ABC
    addiu s1, s1, 0x1
    sll v1, s3, 3
    sll v0, s1, 1
    subu v1, v1, s3
    addu v0, v0, s1
    sll v1, v1, 2
    sll v0, v0, 2
    addu a0, s2, v1
    addu v1, s2, v0
    lwc1 $f12, 0x394(v1)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.eq.s $f1, $f12
    bc1f L00508860
    lw s5, 0x1C0(a0)
    lwc1 $f0, 0x398(v1)
    c.eq.s $f1, $f0
    bc1fl L00508864
    lwc1 $f13, 0x398(v1)
    lwc1 $f0, 0x39C(v1)
    c.eq.s $f1, $f0
    bc1f L00508860
    nop
    b L005088B0
    lw s0, 0x294(s4)
L00508860:
    lwc1 $f13, 0x398(v1)
L00508864:
    lwc1 $f14, 0x39C(v1)
    jal func_00521110
    addiu a0, sp, 0x1D0
    b L00508898
    daddu s0, zero, zero
L00508878:
    sll v1, s0, 6
    addiu v0, v0, -0x4BB0
    addiu a2, sp, 0x1D0
    addu a0, v0, v1
    lw v0, 0x294(s4)
    jal Matrix4_Multiply
    addu a1, v0, v1
    addiu s0, s0, 0x1
L00508898:
    lw v0, 0x34(s5)
    slt v0, s0, v0
    bnel v0, zero, L00508878
    lui v0, 0x8A
    lui s0, 0x8A
    addiu s0, s0, -0x4BB0
L005088B0:
    bnel s3, zero, L005088C4
    lui v0, 0x85
    lui v0, 0x4120
    b L00508A84
    sw v0, -0x5704(gp)
L005088C4:
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1BC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1AC(sp)
    lw v1, 0x560(s2)
    addiu v0, zero, 0x1
    bnel v1, v0, L00508938
    addiu s3, s2, 0x520
    addiu a0, sp, 0x120
    addiu a1, s2, 0x570
    jal func_00518310
    addiu s3, sp, 0x160
    daddu a0, s3, zero
    jal func_005182E0
    daddu a1, s0, zero
    daddu a0, s3, zero
    addiu a1, sp, 0x120
    jal Matrix4_Multiply
    daddu a2, a0, zero
L00508938:
    lw v0, 0x514(s2)
    beql v0, zero, L00508A6C
    lui v0, 0x40C0
    lwc1 $f0, 0x30(s3)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lui v0, 0xC1A0
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x1C0
    swc1 $f0, 0x1C0(sp)
    addiu a2, sp, 0xC0
    lwc1 $f0, 0x34(s3)
    swc1 $f0, 0x1C4(sp)
    lwc1 $f0, 0x38(s3)
    swc1 $f0, 0x1C8(sp)
    sw v1, 0xCC(sp)
    sw v0, 0xC4(sp)
    sw zero, 0xC0(sp)
    jal func_000ED300
    sw zero, 0xC8(sp)
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x1B0
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    jal func_001F94C0
    sw v0, 0xFC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x10C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1C0
    sw v0, 0x9C(sp)
    addiu a2, sp, 0x90
    lui v0, 0x3F00
    sw zero, 0x90(sp)
    sw v0, 0x94(sp)
    jal func_000ED300
    sw zero, 0x98(sp)
    lw a0, 0x514(s2)
    addiu a1, sp, 0xF0
    lw t0, -0x4FC4(gp)
    addiu a2, sp, 0x80
    jal func_00201EA0
    addiu a3, sp, 0x1B0
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    beqz v1, L00508A3C
    sw v0, 0x9C(sp)
    lwc1 $f1, 0x1C4(sp)
    lwc1 $f0, 0x104(sp)
    sub.s $f0, $f1, $f0
    b L00508A44
    swc1 $f0, -0x5704(gp)
L00508A3C:
    lui v0, 0x4120
    sw v0, -0x5704(gp)
L00508A44:
    lwc1 $f1, -0x5704(gp)
    lui v0, 0x3FC0
    mtc1 v0, $f0
    lui v0, 0x85
    add.s $f0, $f1, $f0
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    sw v0, 0xFC(sp)
    b L00508A70
    swc1 $f0, -0x5704(gp)
L00508A6C:
    sw v0, -0x5704(gp)
L00508A70:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
    sw v0, 0x1BC(sp)
    sw v0, 0x1CC(sp)
L00508A84:
    lw a2, 0x314(s4)
    daddu a0, s5, zero
    daddu a1, s0, zero
    lui a3, 0x8000
    addiu t0, zero, 0x40
    jal func_0052CA90
    addiu s3, s4, 0x314
    lw a2, 0x0(s3)
    daddu a0, s5, zero
    daddu a1, s0, zero
    lui a3, 0x8000
    jal func_0052CA90
    addiu t0, zero, 0x60
    addiu s1, s1, 0x1
L00508ABC:
    lw v0, 0x210(s2)
    slt v0, s1, v0
    bnel v0, zero, L005087E8
    sll v1, s1, 2
    jal func_00508C60
    daddu a0, s2, zero
    jal func_00522DD0
    daddu a0, zero, zero
    addiu a0, zero, 0x46
    jal func_005371C0
    addiu a1, zero, 0x1
    lui v0, 0x77
    lui v1, 0x77
    lw t0, -0x7504(v0)
    lui a1, 0x77
    lw a3, -0x7500(v1)
    lui a0, 0x77
    lw a1, -0x74F8(a1)
    lui v0, 0x77
    lw a0, -0x74F4(a0)
    lw a2, -0x74FC(v0)
    lui v1, 0x77
    ld v1, -0x7510(v1)
    sw t0, 0xEC(sp)
    lui v0, 0x77
    sw a3, 0xD0(sp)
    lwc1 $f1, -0x7508(v0)
    sd v1, 0xE0(sp)
    sw a2, 0xD4(sp)
    sw a1, 0xD8(sp)
    sw a0, 0xDC(sp)
    swc1 $f1, 0xE8(sp)
    lwc1 $f1, 0x1B8(s2)
    lui v0, 0x437F
    mtc1 v0, $f2
    lui v0, 0x4F00
    mul.s $f1, $f2, $f1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L00508B74
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L00508B8C
    andi v1, v1, 0xFF
L00508B74:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    andi v1, v1, 0xFF
L00508B8C:
    andi v0, v1, 0xFF
    addiu a2, s2, 0xE0
    sw v0, 0xE8(sp)
    daddu a0, s2, zero
    sw v0, 0xE4(sp)
    daddu a3, a2, zero
    sw v0, 0xE0(sp)
    lw a1, 0x1A8(s2)
    jal func_00507070
    addiu t0, sp, 0xD0
    lw a1, 0x1A4(s2)
    daddu a0, s2, zero
    addiu a2, s2, 0xE0
    addiu a3, s2, 0x150
    jal func_00507070
    daddu t0, zero, zero
    addiu v1, zero, 0x80
    addiu v0, zero, 0xA1
    dsll32 a0, v1, 0
    or a0, v0, a0
    lui v1, 0x8A
    lui v0, 0x77
    sd a0, 0x43A0(v1)
    ld a1, -0x4580(v0)
    lui a0, 0x8A
    lui v0, 0x3
    sd a1, 0x43A8(a0)
    ori v1, v0, 0xD011
    daddu a0, zero, zero
    lui v0, 0x8A
    sd v1, 0x4440(v0)
    lui v1, 0x77
    lui v0, 0x8A
    ld v1, -0x4540(v1)
    jal func_005380D0
    sd v1, 0x4448(v0)
    daddu a0, s2, zero
    addiu a1, s2, 0xA0
    addiu a2, sp, 0xE0
    jal func_00507230
    daddu a3, zero, zero
    jal func_00527C90
    daddu a0, s6, zero
L00508C38:
    ld ra, 0x70(sp)
L00508C3C:
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x230
}
#pragma schedule on

