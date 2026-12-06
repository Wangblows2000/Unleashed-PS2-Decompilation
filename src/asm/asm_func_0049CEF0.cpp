/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_001932B0(void);
extern "C" void func_001D1B40(void);
extern "C" void SqTable_ReadUIntToAnyMap(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void func_00307EC0(void);
extern "C" void func_00307F60(void);
extern "C" void func_00307FF0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0049CEF0(void) {
    addiu sp, sp, -0x2F0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    daddu s1, a1, zero
    jal func_001D1B40
    sq s0, 0x0(sp)
    lw v0, -0x4C5C(gp)
    bnel v0, zero, L0049CF5C
    lw s0, -0x4C5C(gp)
    lb v0, -0x5200(gp)
    bnel v0, zero, L0049CF54
    addiu v0, gp, -0x51FC
    jal func_00307EC0
    addiu a0, gp, -0x51FC
    lui a1, 0x30
    lui a2, 0x8A
    addiu a0, gp, -0x51FC
    addiu a1, a1, 0x7F00
    jal func_00539F80
    addiu a2, a2, -0x7D90
    addiu v0, zero, 0x1
    sb v0, -0x5200(gp)
    addiu v0, gp, -0x51FC
L0049CF54:
    sw v0, -0x4C5C(gp)
    lw s0, -0x4C5C(gp)
L0049CF5C:
    jal func_00307FF0
    daddu a0, s0, zero
    daddu a2, s1, zero
    addiu a0, sp, 0x2E0
    jal func_00307F60
    daddu a1, s0, zero
    lui a1, 0x80
    lw s1, 0x14D8(s2)
    addiu a0, sp, 0x2D0
    jal func_000DCC90
    addiu a1, a1, 0x1740
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    addiu a2, zero, 0x64
    addiu a3, zero, 0x13E
    addiu t0, sp, 0x2D0
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x32
    addiu a0, sp, 0x2D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x2C0
    jal func_000DCC90
    addiu a1, a1, 0x1750
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x13F
    addiu a3, sp, 0x2C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x2C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x2B0
    jal func_000DCC90
    addiu a1, a1, 0x1760
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    addiu a2, zero, 0xA
    addiu a3, zero, 0x140
    addiu t0, sp, 0x2B0
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x32
    addiu a0, sp, 0x2B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x2A0
    jal func_000DCC90
    addiu a1, a1, 0x1780
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    addiu a2, zero, 0xA
    addiu a3, zero, 0x141
    addiu t0, sp, 0x2A0
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x32
    addiu a0, sp, 0x2A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x290
    jal func_000DCC90
    addiu a1, a1, 0x17A0
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    addiu a2, zero, 0xA
    addiu a3, zero, 0x142
    addiu t0, sp, 0x290
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x32
    addiu a0, sp, 0x290
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x280
    jal func_000DCC90
    addiu a1, a1, 0x17B8
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    addiu a2, zero, 0xA
    addiu a3, zero, 0x143
    addiu t0, sp, 0x280
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x32
    addiu a0, sp, 0x280
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x270
    jal func_000DCC90
    addiu a1, a1, 0x17C8
    lui v0, 0x40A0
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x144
    addiu a3, sp, 0x270
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x270
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x260
    jal func_000DCC90
    addiu a1, a1, 0x17D8
    lwc1 $f12, -0x7C9C(gp)
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    addiu a2, zero, 0x145
    addiu a3, sp, 0x260
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x260
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x250
    jal func_000DCC90
    addiu a1, a1, 0x17E8
    lwc1 $f12, -0x7E1C(gp)
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    addiu a2, zero, 0x146
    addiu a3, sp, 0x250
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x250
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x240
    jal func_000DCC90
    addiu a1, a1, 0x17F8
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x147
    addiu a3, sp, 0x240
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x240
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x230
    jal func_000DCC90
    addiu a1, a1, 0x1800
    lui v0, 0xC000
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x148
    addiu a3, sp, 0x230
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x230
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x220
    jal func_000DCC90
    addiu a1, a1, 0x1810
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x149
    addiu a3, sp, 0x220
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x220
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x210
    jal func_000DCC90
    addiu a1, a1, 0x1820
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x14A
    addiu a3, sp, 0x210
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x210
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x200
    jal func_000DCC90
    addiu a1, a1, 0x1830
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x14B
    addiu a3, sp, 0x200
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x200
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1F0
    jal func_000DCC90
    addiu a1, a1, 0x1840
    lui v0, 0x41F0
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x14C
    addiu a3, sp, 0x1F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x1F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1E0
    jal func_000DCC90
    addiu a1, a1, 0x1850
    lui v0, 0x4248
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x14D
    addiu a3, sp, 0x1E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x1E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1D0
    jal func_000DCC90
    addiu a1, a1, 0x1860
    lwc1 $f12, -0x7C9C(gp)
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    addiu a2, zero, 0x14E
    addiu a3, sp, 0x1D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x1D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1C0
    jal func_000DCC90
    addiu a1, a1, 0x1880
    lwc1 $f12, -0x7B04(gp)
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    addiu a2, zero, 0x14F
    addiu a3, sp, 0x1C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x1C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1B0
    jal func_000DCC90
    addiu a1, a1, 0x1898
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    addiu a2, zero, 0x14
    addiu a3, zero, 0x150
    addiu t0, sp, 0x1B0
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x32
    addiu a0, sp, 0x1B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x1A0
    jal func_000DCC90
    addiu a1, a1, 0x18B0
    lui v0, 0x4170
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x151
    addiu a3, sp, 0x1A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x1A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x190
    jal func_000DCC90
    addiu a1, a1, 0x18D0
    lui v0, 0x4170
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x152
    addiu a3, sp, 0x190
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x190
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x180
    jal func_000DCC90
    addiu a1, a1, 0x18F0
    mtc1 zero, $f12
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    addiu a2, zero, 0x153
    addiu a3, sp, 0x180
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x180
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x170
    jal func_000DCC90
    addiu a1, a1, 0x1910
    mtc1 zero, $f12
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    addiu a2, zero, 0x154
    addiu a3, sp, 0x170
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x170
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x160
    jal func_000DCC90
    addiu a1, a1, 0x1930
    mtc1 zero, $f12
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    addiu a2, zero, 0x155
    addiu a3, sp, 0x160
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x160
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x150
    jal func_000DCC90
    addiu a1, a1, 0x1948
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x156
    addiu a3, sp, 0x150
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x150
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x140
    jal func_000DCC90
    addiu a1, a1, 0x1960
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x157
    addiu a3, sp, 0x140
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x140
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x130
    jal func_000DCC90
    addiu a1, a1, 0x1980
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x158
    addiu a3, sp, 0x130
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x130
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x120
    jal func_000DCC90
    addiu a1, a1, 0x1998
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x15A
    addiu a3, sp, 0x120
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x120
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x110
    jal func_000DCC90
    addiu a1, a1, 0x19B0
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x159
    addiu a3, sp, 0x110
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x110
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x100
    jal func_000DCC90
    addiu a1, a1, 0x19C0
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x15B
    addiu a3, sp, 0x100
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0x100
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0xF0
    jal func_000DCC90
    addiu a1, a1, 0x19E0
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x15C
    addiu a3, sp, 0xF0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0xF0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0xE0
    jal func_000DCC90
    addiu a1, a1, 0x19F0
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x15D
    addiu a3, sp, 0xE0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0xE0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0xD0
    jal func_000DCC90
    addiu a1, a1, 0x1A00
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x15E
    addiu a3, sp, 0xD0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0xD0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0xC0
    jal func_000DCC90
    addiu a1, a1, 0x1A10
    lui v0, 0x3F80
    addiu a0, sp, 0x2E0
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x15F
    addiu a3, sp, 0xC0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x32
    addiu a0, sp, 0xC0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0xB0
    jal func_000DCC90
    addiu a1, a1, 0x1A20
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x160
    addiu t0, sp, 0xB0
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x32
    addiu a0, sp, 0xB0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0xA0
    jal func_000DCC90
    addiu a1, a1, 0x1A30
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x161
    addiu t0, sp, 0xA0
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x32
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x90
    jal func_000DCC90
    addiu a1, a1, 0x1A40
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x162
    addiu t0, sp, 0x90
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x32
    addiu a0, sp, 0x90
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x80
    jal func_000DCC90
    addiu a1, a1, 0x1A50
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x163
    addiu t0, sp, 0x80
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x32
    addiu a0, sp, 0x80
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x70
    jal func_000DCC90
    addiu a1, a1, 0x1A60
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x164
    addiu t0, sp, 0x70
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x32
    addiu a0, sp, 0x70
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x60
    jal func_000DCC90
    addiu a1, a1, 0x1A70
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x165
    addiu t0, sp, 0x60
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x32
    addiu a0, sp, 0x60
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x50
    jal func_000DCC90
    addiu a1, a1, 0x1A80
    addiu a0, sp, 0x2E0
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x166
    addiu t0, sp, 0x50
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x32
    addiu a0, sp, 0x50
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x80
    addiu a0, sp, 0x40
    jal func_000DCC90
    addiu a1, a1, 0x1A90
    daddu a1, s1, zero
    addiu t1, s2, 0xD68
    addiu a0, sp, 0x2E0
    daddu a2, zero, zero
    addiu a3, zero, 0x167
    addiu t0, sp, 0x40
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x32
    addiu a0, sp, 0x40
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_00307FF0
    daddu a0, s0, zero
    addiu a0, sp, 0x2E0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x2F0
}
#pragma schedule on

