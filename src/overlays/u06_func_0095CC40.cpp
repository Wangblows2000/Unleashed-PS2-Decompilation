/* ASM FALLBACK: MW schedules the operator new size load later than the original in every C form tried */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_00265B20(void);
extern "C" void EnmReckLess_Construct_ENM_NIGH(void);
#pragma schedule off
extern "C" asm void func_0095CC40(void) {
    addiu sp, sp, -0x90
    daddu a3, a0, zero
    lui v0, 0x2000
    sd ra, 0x0(sp)
    addiu a0, sp, 0x10
    addiu a1, zero, 0x7C
    jal func_00265B20
    ori a2, v0, 0x1E
    lui v1, 0x3F80
    lui v0, 0x40A0
    lwc1 f0, -0x7998(gp)
    lui a0, 0x3F00
    lui a1, 0x4120
    sw a0, 0x70(sp)
    sw v1, 0x40(sp)
    addiu a0, zero, 0xDE0
    sw v0, 0x44(sp)
    swc1 f0, 0x6C(sp)
    sw v0, 0x48(sp)
    addiu v0, zero, 0x1
    sw v1, 0x4C(sp)
    sw v1, 0x50(sp)
    lui v1, 0x41A0
    sw v0, 0x54(sp)
    sw v1, 0x80(sp)
    sw a1, 0x64(sp)
    sw a1, 0x74(sp)
    sw zero, 0x3C(sp)
    sw zero, 0x58(sp)
    sw zero, 0x68(sp)
    sw zero, 0x78(sp)
    sw zero, 0x7C(sp)
    sw zero, 0x5C(sp)
    sw zero, 0x84(sp)
    jal func_000D6BD0
    sw zero, 0x88(sp)
    beql v0, zero, L0095CCE8
    ld ra, 0x0(sp)
    daddu a0, v0, zero
    jal EnmReckLess_Construct_ENM_NIGH
    addiu a1, sp, 0x10
    ld ra, 0x0(sp)
L0095CCE8:
    jr ra
    addiu sp, sp, 0x90
}
