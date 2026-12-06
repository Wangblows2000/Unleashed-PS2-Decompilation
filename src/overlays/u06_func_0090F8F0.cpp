/* ASM FALLBACK: MW store scheduling for the parameter block differs from every field order tried */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_00265B20(void);
extern "C" void EnmTitan_Construct_ENM_NIGH(void);
#pragma schedule off
extern "C" asm void func_0090F8F0(void) {
    addiu sp, sp, -0x90
    daddu a3, a0, zero
    lui v0, 0x2000
    sd ra, 0x0(sp)
    addiu a0, sp, 0x10
    addiu a1, zero, 0x78
    jal func_00265B20
    ori a2, v0, 0x19
    addiu v0, zero, 0x1
    lui a1, 0x3F80
    sw v0, 0x54(sp)
    lui v1, 0x40A0
    lwc1 f0, -0x77E8(gp)
    addiu v0, zero, 0x7
    sw v0, 0x68(sp)
    addiu a0, zero, 0x11A0
    lui v0, 0x41A0
    sw v1, 0x44(sp)
    sw v1, 0x48(sp)
    swc1 f0, 0x6C(sp)
    lui v1, 0x4100
    sw a1, 0x40(sp)
    sw v1, 0x64(sp)
    swc1 f0, 0x70(sp)
    sw v0, 0x60(sp)
    sw a1, 0x4C(sp)
    sw a1, 0x50(sp)
    sw zero, 0x3C(sp)
    sw zero, 0x58(sp)
    sw zero, 0x5C(sp)
    sw zero, 0x78(sp)
    sw zero, 0x7C(sp)
    sw zero, 0x80(sp)
    jal func_000D6BD0
    sw zero, 0x84(sp)
    beql v0, zero, L0090F994
    ld ra, 0x0(sp)
    daddu a0, v0, zero
    jal EnmTitan_Construct_ENM_NIGH
    addiu a1, sp, 0x10
    ld ra, 0x0(sp)
L0090F994:
    jr ra
    addiu sp, sp, 0x90
}
