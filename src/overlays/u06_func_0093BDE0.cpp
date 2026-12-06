/* ASM FALLBACK: MW schedules the operator new size load later than the original in every C form tried */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_00265B20(void);
extern "C" void EnmEggBlizzardNight_Construct_ENM_NIGH(void);
#pragma schedule off
extern "C" asm void func_0093BDE0(void) {
    addiu sp, sp, -0x90
    daddu a3, a0, zero
    lui v0, 0x2000
    sd ra, 0x0(sp)
    addiu a0, sp, 0x10
    addiu a1, zero, 0x80
    jal func_00265B20
    ori a2, v0, 0x23
    lui v0, 0x4000
    lui v1, 0x4270
    sw v0, 0x44(sp)
    lui a1, 0x4040
    addiu v0, zero, 0x1
    sw v1, 0x40(sp)
    sw v0, 0x54(sp)
    addiu a0, zero, 0xCD0
    lui v0, 0x3F80
    sw v1, 0x84(sp)
    sw v0, 0x80(sp)
    lui v1, 0x4170
    lui v0, 0x4220
    sw a1, 0x88(sp)
    sw v0, 0x50(sp)
    lui v0, 0x4120
    sw a1, 0x70(sp)
    sw v0, 0x60(sp)
    lui v0, 0x40A0
    sw v1, 0x5C(sp)
    sw v0, 0x6C(sp)
    sw v1, 0x64(sp)
    sw zero, 0x3C(sp)
    sw zero, 0x7C(sp)
    sw zero, 0x68(sp)
    sw zero, 0x78(sp)
    jal func_000D6BD0
    sw zero, 0x8C(sp)
    beql v0, zero, L0093BE88
    ld ra, 0x0(sp)
    daddu a0, v0, zero
    jal EnmEggBlizzardNight_Construct_ENM_NIGH
    addiu a1, sp, 0x10
    ld ra, 0x0(sp)
L0093BE88:
    jr ra
    addiu sp, sp, 0x90
}
