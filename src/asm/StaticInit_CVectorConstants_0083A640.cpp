/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void StaticInit_CVectorConstants(void) {
    addiu sp, sp, -0x10
    lui a0, 0x85
    sd ra, 0x0(sp)
    addiu a0, a0, -0x5D40
    lui v0, 0x88
    lui v1, 0x88
    sw a0, -0x74(v0)
    lui a1, 0xE
    lui v0, 0x88
    sw zero, -0x80(v1)
    sw zero, -0x7C(v0)
    lui a0, 0x88
    lui a2, 0x88
    lui v1, 0x4040
    lui v0, 0x88
    addiu a0, a0, -0x80
    sw v1, -0x78(v0)
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x220
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, -0x64(v0)
    lui a2, 0x88
    lui v0, 0x88
    lui a0, 0x3F80
    lui v1, 0x88
    sw zero, -0x6C(v0)
    sw a0, -0x70(v1)
    lui v0, 0x88
    lui v1, 0x4000
    lui a0, 0x88
    sw v1, -0x68(v0)
    addiu a0, a0, -0x70
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x210
    lui v1, 0x85
    lui a0, 0x88
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, -0x54(v0)
    lui a1, 0xE
    lui v0, 0x88
    lui a2, 0x88
    sw zero, -0x60(v0)
    lui v1, 0x4000
    lui v0, 0x88
    addiu a0, a0, -0x60
    sw zero, -0x5C(v0)
    addiu a1, a1, -0x4C30
    lui v0, 0x88
    addiu a2, a2, -0x200
    jal func_00539F80
    sw v1, -0x58(v0)
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, -0x44(v0)
    lui a2, 0x88
    lui v0, 0x88
    lui a0, 0xBF80
    lui v1, 0x88
    sw zero, -0x4C(v0)
    sw a0, -0x50(v1)
    lui v0, 0x88
    lui v1, 0x4000
    lui a0, 0x88
    sw v1, -0x48(v0)
    addiu a0, a0, -0x50
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x1F0
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, -0x34(v0)
    lui a2, 0x88
    lui v0, 0x88
    lui a0, 0x4000
    lui v1, 0x88
    sw zero, -0x3C(v0)
    sw a0, -0x40(v1)
    lui v0, 0x88
    lui v1, 0x3F80
    lui a0, 0x88
    sw v1, -0x38(v0)
    addiu a0, a0, -0x40
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x1E0
    lui v1, 0x85
    lui a0, 0x88
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, -0x24(v0)
    lui a1, 0xE
    lui v0, 0x88
    lui a2, 0x88
    sw zero, -0x30(v0)
    lui v1, 0x3F80
    lui v0, 0x88
    addiu a0, a0, -0x30
    sw zero, -0x2C(v0)
    addiu a1, a1, -0x4C30
    lui v0, 0x88
    addiu a2, a2, -0x1D0
    jal func_00539F80
    sw v1, -0x28(v0)
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, -0x14(v0)
    lui a2, 0x88
    lui v0, 0x88
    lui a0, 0xC000
    lui v1, 0x88
    sw zero, -0x1C(v0)
    sw a0, -0x20(v1)
    lui v0, 0x88
    lui v1, 0x3F80
    lui a0, 0x88
    sw v1, -0x18(v0)
    addiu a0, a0, -0x20
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x1C0
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, -0x4(v0)
    lui a2, 0x88
    lui a0, 0x4040
    lui v0, 0x88
    sw a0, -0x10(v0)
    lui v1, 0x88
    lui v0, 0x88
    lui a0, 0x88
    sw zero, -0xC(v1)
    addiu a0, a0, -0x10
    sw zero, -0x8(v0)
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x1B0
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0xC(v0)
    lui a2, 0x88
    lui a0, 0x4000
    lui v0, 0x88
    sw a0, 0x0(v0)
    lui v1, 0x88
    lui v0, 0x88
    lui a0, 0x88
    sw zero, 0x4(v1)
    addiu a0, a0, 0x0
    sw zero, 0x8(v0)
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x1A0
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0x1C(v0)
    lui a2, 0x88
    lui a0, 0x3F80
    lui v0, 0x88
    sw a0, 0x10(v0)
    lui v1, 0x88
    lui v0, 0x88
    lui a0, 0x88
    sw zero, 0x14(v1)
    addiu a0, a0, 0x10
    sw zero, 0x18(v0)
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x190
    lui v1, 0x85
    lui a0, 0x88
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0x2C(v0)
    lui a1, 0xE
    lui v0, 0x88
    lui a2, 0x88
    sw zero, 0x20(v0)
    addiu a0, a0, 0x20
    lui v0, 0x88
    addiu a1, a1, -0x4C30
    sw zero, 0x24(v0)
    addiu a2, a2, -0x180
    lui v0, 0x88
    jal func_00539F80
    sw zero, 0x28(v0)
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0x3C(v0)
    lui a2, 0x88
    lui a0, 0xBF80
    lui v0, 0x88
    sw a0, 0x30(v0)
    lui v1, 0x88
    lui v0, 0x88
    lui a0, 0x88
    sw zero, 0x34(v1)
    addiu a0, a0, 0x30
    sw zero, 0x38(v0)
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x170
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0x4C(v0)
    lui a2, 0x88
    lui a0, 0xC000
    lui v0, 0x88
    sw a0, 0x40(v0)
    lui v1, 0x88
    lui v0, 0x88
    lui a0, 0x88
    sw zero, 0x44(v1)
    addiu a0, a0, 0x40
    sw zero, 0x48(v0)
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x160
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0x5C(v0)
    lui a2, 0x88
    lui a0, 0xC040
    lui v0, 0x88
    sw a0, 0x50(v0)
    lui v1, 0x88
    lui v0, 0x88
    lui a0, 0x88
    sw zero, 0x54(v1)
    addiu a0, a0, 0x50
    sw zero, 0x58(v0)
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x150
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0x6C(v0)
    lui a2, 0x88
    lui v0, 0x88
    lui a0, 0x4000
    lui v1, 0x88
    sw zero, 0x64(v0)
    sw a0, 0x60(v1)
    lui v0, 0x88
    lui v1, 0xBF80
    lui a0, 0x88
    sw v1, 0x68(v0)
    addiu a0, a0, 0x60
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x140
    lui v1, 0x85
    lui a0, 0x88
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0x7C(v0)
    lui a1, 0xE
    lui v0, 0x88
    lui a2, 0x88
    sw zero, 0x70(v0)
    lui v1, 0xBF80
    lui v0, 0x88
    addiu a0, a0, 0x70
    sw zero, 0x74(v0)
    addiu a1, a1, -0x4C30
    lui v0, 0x88
    addiu a2, a2, -0x130
    jal func_00539F80
    sw v1, 0x78(v0)
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0x8C(v0)
    lui a2, 0x88
    lui v0, 0x88
    lui a0, 0xC000
    lui v1, 0x88
    sw zero, 0x84(v0)
    sw a0, 0x80(v1)
    lui v0, 0x88
    lui v1, 0xBF80
    lui a0, 0x88
    sw v1, 0x88(v0)
    addiu a0, a0, 0x80
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x120
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0x9C(v0)
    lui a2, 0x88
    lui v0, 0x88
    lui a0, 0x3F80
    lui v1, 0x88
    sw zero, 0x94(v0)
    sw a0, 0x90(v1)
    lui v0, 0x88
    lui v1, 0xC000
    lui a0, 0x88
    sw v1, 0x98(v0)
    addiu a0, a0, 0x90
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x110
    lui v1, 0x85
    lui a0, 0x88
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0xAC(v0)
    lui a1, 0xE
    lui v0, 0x88
    lui a2, 0x88
    sw zero, 0xA0(v0)
    lui v1, 0xC000
    lui v0, 0x88
    addiu a0, a0, 0xA0
    sw zero, 0xA4(v0)
    addiu a1, a1, -0x4C30
    lui v0, 0x88
    addiu a2, a2, -0x100
    jal func_00539F80
    sw v1, 0xA8(v0)
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0xBC(v0)
    lui a2, 0x88
    lui v0, 0x88
    lui a0, 0xBF80
    lui v1, 0x88
    sw zero, 0xB4(v0)
    sw a0, 0xB0(v1)
    lui v0, 0x88
    lui v1, 0xC000
    lui a0, 0x88
    sw v1, 0xB8(v0)
    addiu a0, a0, 0xB0
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0xF0
    lui v1, 0x85
    lui a0, 0x88
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0xCC(v0)
    lui a1, 0xE
    lui v0, 0x88
    lui a2, 0x88
    sw zero, 0xC0(v0)
    lui v1, 0xC040
    lui v0, 0x88
    addiu a0, a0, 0xC0
    sw zero, 0xC4(v0)
    addiu a1, a1, -0x4C30
    lui v0, 0x88
    addiu a2, a2, -0xE0
    jal func_00539F80
    sw v1, 0xC8(v0)
    lui v1, 0x85
    lui a0, 0x88
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0xDC(v0)
    lui a1, 0xE
    lui v0, 0x88
    lui a2, 0x88
    sw zero, 0xD0(v0)
    addiu a0, a0, 0xD0
    lui v0, 0x88
    addiu a1, a1, -0x4C30
    sw zero, 0xD4(v0)
    addiu a2, a2, -0xD0
    lui v0, 0x88
    jal func_00539F80
    sw zero, 0xD8(v0)
    lui v1, 0x85
    lui a0, 0x88
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0xEC(v0)
    lui a1, 0xE
    lui v0, 0x88
    lui a2, 0x88
    sw zero, 0xE0(v0)
    lui v1, 0x3F80
    lui v0, 0x88
    addiu a0, a0, 0xE0
    sw zero, 0xE4(v0)
    addiu a1, a1, -0x4C30
    lui v0, 0x88
    addiu a2, a2, -0xC0
    jal func_00539F80
    sw v1, 0xE8(v0)
    lui v1, 0x85
    lui a0, 0x88
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0xFC(v0)
    lui a1, 0xE
    lui v0, 0x88
    lui a2, 0x88
    sw zero, 0xF0(v0)
    lui v1, 0xBF80
    lui v0, 0x88
    addiu a0, a0, 0xF0
    sw zero, 0xF4(v0)
    addiu a1, a1, -0x4C30
    lui v0, 0x88
    addiu a2, a2, -0xB0
    jal func_00539F80
    sw v1, 0xF8(v0)
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0x10C(v0)
    lui a2, 0x88
    lui a0, 0x3F80
    lui v0, 0x88
    sw a0, 0x100(v0)
    lui v1, 0x88
    lui v0, 0x88
    lui a0, 0x88
    sw zero, 0x104(v1)
    addiu a0, a0, 0x100
    sw zero, 0x108(v0)
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0xA0
    lui v1, 0x85
    lui a1, 0xE
    addiu v1, v1, -0x5D40
    lui v0, 0x88
    sw v1, 0x11C(v0)
    lui a2, 0x88
    lui a0, 0xBF80
    lui v0, 0x88
    sw a0, 0x110(v0)
    lui v1, 0x88
    lui v0, 0x88
    lui a0, 0x88
    sw zero, 0x114(v1)
    addiu a0, a0, 0x110
    sw zero, 0x118(v0)
    addiu a1, a1, -0x4C30
    jal func_00539F80
    addiu a2, a2, -0x90
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
}
#pragma schedule on
/* StaticInit_CVectorConstants was func_0083A640 (address 0x0083A640); evidence: analysis/naming/names.csv */
