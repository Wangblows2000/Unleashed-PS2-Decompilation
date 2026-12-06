/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00119B70(void);
extern "C" void sq_pushobject(void);
extern "C" void func_00166F20(void);
extern "C" void func_001670B0(void);
extern "C" void func_0017FAB0(void);
extern "C" void func_00182C50(void);
extern "C" void func_00193180(void);
extern "C" void func_001932B0(void);
extern "C" void SqTable_ReadIntToAnyMap(void);
extern "C" void SqTable_ReadBoolToAnyMap(void);
extern "C" void func_001938E0(void);
extern "C" void func_00194AE0(void);
extern "C" void func_001D7290(void);
extern "C" void SqTable_ReadUIntToAnyMap(void);
extern "C" void SqTable_ReadUCharToAnyMap(void);
extern "C" void func_001F4520(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void func_001F5340(void);
extern "C" void func_002DDEC0(void);
extern "C" void func_002E1810(void);
extern "C" void func_00307EC0(void);
extern "C" void func_00307F60(void);
extern "C" void func_00307FF0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_001D1B40(void) {
    addiu sp, sp, -0x1370
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    jal func_0017FAB0
    swc1 $f20, 0x0(sp)
    lw v0, -0x4C5C(gp)
    bnel v0, zero, L001D1BB4
    lw s0, -0x4C5C(gp)
    lb v0, -0x5200(gp)
    bnel v0, zero, L001D1BAC
    addiu v0, gp, -0x51FC
    jal func_00307EC0
    addiu a0, gp, -0x51FC
    lui a1, 0x30
    lui a2, 0x88
    addiu a0, gp, -0x51FC
    addiu a1, a1, 0x7F00
    jal func_00539F80
    addiu a2, a2, 0x280
    addiu v0, zero, 0x1
    sb v0, -0x5200(gp)
    addiu v0, gp, -0x51FC
L001D1BAC:
    sw v0, -0x4C5C(gp)
    lw s0, -0x4C5C(gp)
L001D1BB4:
    jal func_00307FF0
    daddu a0, s0, zero
    daddu a2, s1, zero
    addiu a0, sp, 0x1230
    jal func_00307F60
    daddu a1, s0, zero
    lui a1, 0x7C
    lw s1, 0x114(s2)
    addiu a0, sp, 0x1210
    jal func_000DCC90
    addiu a1, a1, -0x35D0
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB4
    addiu a3, sp, 0x1210
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0x1210
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1200
    jal func_000DCC90
    addiu a1, a1, -0x35B0
    lwc1 $f12, -0x7D6C(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xBC
    addiu a3, sp, 0x1200
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1F
    addiu a0, sp, 0x1200
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x11F0
    jal func_000DCC90
    addiu a1, a1, -0x3590
    lwc1 $f12, -0x7E44(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xC1
    addiu a3, sp, 0x11F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1F
    addiu a0, sp, 0x11F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x11E0
    jal func_000DCC90
    addiu a1, a1, -0x3570
    lui v0, 0x3FC0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xBD
    addiu a3, sp, 0x11E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1F
    addiu a0, sp, 0x11E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x11D0
    jal func_000DCC90
    addiu a1, a1, -0x3550
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xBF
    addiu a3, sp, 0x11D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1F
    addiu a0, sp, 0x11D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x11C0
    jal func_000DCC90
    addiu a1, a1, -0x3530
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x19
    addiu a3, zero, 0xAC
    addiu t0, sp, 0x11C0
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x3
    addiu a0, sp, 0x11C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x11B0
    jal func_000DCC90
    addiu a1, a1, -0x3510
    lui v0, 0x4020
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB1
    addiu a3, sp, 0x11B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0x11B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x11A0
    jal func_000DCC90
    addiu a1, a1, -0x34F0
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB2
    addiu a3, sp, 0x11A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0x11A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1190
    jal func_000DCC90
    addiu a1, a1, -0x34D0
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB3
    addiu a3, sp, 0x1190
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0x1190
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1180
    jal func_000DCC90
    addiu a1, a1, -0x34B0
    lui v0, 0x4311
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB5
    addiu a3, sp, 0x1180
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0x1180
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1170
    jal func_000DCC90
    addiu a1, a1, -0x3490
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB7
    addiu a3, sp, 0x1170
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0x1170
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1160
    jal func_000DCC90
    addiu a1, a1, -0x3470
    lui v0, 0x4000
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB8
    addiu a3, sp, 0x1160
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0x1160
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1150
    jal func_000DCC90
    addiu a1, a1, -0x3450
    lui v0, 0x4040
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB9
    addiu a3, sp, 0x1150
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0x1150
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1140
    jal func_000DCC90
    addiu a1, a1, -0x3430
    lui v0, 0xBF80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xBA
    addiu a3, sp, 0x1140
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x3
    addiu a0, sp, 0x1140
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1130
    jal func_000DCC90
    addiu a1, a1, -0x3410
    lui v0, 0x41A0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xBE
    addiu a3, sp, 0x1130
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1F
    addiu a0, sp, 0x1130
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1120
    jal func_000DCC90
    addiu a1, a1, -0x33F0
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xC2
    addiu a3, sp, 0x1120
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1F
    addiu a0, sp, 0x1120
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1110
    jal func_000DCC90
    addiu a1, a1, -0x33D0
    lui v0, 0x3FC0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xCA
    addiu a3, sp, 0x1110
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1F
    addiu a0, sp, 0x1110
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1100
    jal func_000DCC90
    addiu a1, a1, -0x33B0
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xCB
    addiu a3, sp, 0x1100
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1F
    addiu a0, sp, 0x1100
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x10F0
    jal func_000DCC90
    addiu a1, a1, -0x3390
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xCC
    addiu a3, sp, 0x10F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1F
    addiu a0, sp, 0x10F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x10E0
    jal func_000DCC90
    addiu a1, a1, -0x3370
    lwc1 $f12, -0x7DA4(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xCD
    addiu a3, sp, 0x10E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1F
    addiu a0, sp, 0x10E0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0xC0
    daddu a0, s1, zero
    lwc1 $f20, -0x6E44(gp)
    sw v0, 0x136C(sp)
    sw v0, 0x12DC(sp)
    jal func_00193180
    addiu a1, sp, 0x12DC
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D210C
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D210C:
    beqz a0, L001D2124
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D2124:
    addiu a0, s1, 0x10
    jal func_00194AE0
    addiu a1, sp, 0x136C
    sw zero, 0x4(v0)
    daddu a0, s1, zero
    addiu v0, zero, 0xB6
    addiu a1, sp, 0x1368
    lwc1 $f20, -0x6E40(gp)
    jal func_00193180
    sw v0, 0x1368(sp)
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D2180
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D2180:
    beqz a0, L001D2198
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D2198:
    addiu v0, zero, 0xC9
    daddu a0, s1, zero
    lwc1 $f20, -0x6E3C(gp)
    sw v0, 0x1364(sp)
    sw v0, 0x12D4(sp)
    jal func_00193180
    addiu a1, sp, 0x12D4
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D21E8
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D21E8:
    beqz a0, L001D2200
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D2200:
    addiu a0, s1, 0x10
    jal func_00194AE0
    addiu a1, sp, 0x1364
    lui a1, 0x7C
    sw zero, 0x4(v0)
    addiu a0, sp, 0x10D0
    jal func_000DCC90
    addiu a1, a1, -0x3350
    lui v0, 0x4120
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xE4
    addiu a3, sp, 0x10D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1E
    addiu a0, sp, 0x10D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x10C0
    jal func_000DCC90
    addiu a1, a1, -0x3330
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x1
    addiu a3, zero, 0xCE
    addiu t0, sp, 0x10C0
    addiu t1, s2, 0xD68
    jal SqTable_ReadBoolToAnyMap
    addiu t2, zero, 0x1E
    addiu a0, sp, 0x10C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x10B0
    jal func_000DCC90
    addiu a1, a1, -0x3318
    addiu v0, zero, 0x1388
    addiu a0, sp, 0x1230
    mtc1 v0, $f0
    daddu a1, s1, zero
    cvt.s.w $f12, $f0
    addiu a2, zero, 0x10B
    addiu a3, sp, 0x10B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x16
    addiu a0, sp, 0x10B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x10A0
    jal func_000DCC90
    addiu a1, a1, -0x3300
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x11A
    addiu a3, sp, 0x10A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1F
    addiu a0, sp, 0x10A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1090
    jal func_000DCC90
    addiu a1, a1, -0x32E0
    lwc1 $f12, -0x7EFC(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x11B
    addiu a3, sp, 0x1090
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1F
    addiu a0, sp, 0x1090
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1080
    jal func_000DCC90
    addiu a1, a1, -0x32C0
    lui v0, 0x4040
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x11C
    addiu a3, sp, 0x1080
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1F
    addiu a0, sp, 0x1080
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1070
    jal func_000DCC90
    addiu a1, a1, -0x32A8
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, zero, 0x7B
    addiu t0, sp, 0x1070
    addiu t1, s2, 0xD68
    jal SqTable_ReadIntToAnyMap
    daddu t2, zero, zero
    addiu a0, sp, 0x1070
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1060
    jal func_000DCC90
    addiu a1, a1, -0x3298
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, zero, 0x7C
    addiu t0, sp, 0x1060
    addiu t1, s2, 0xD68
    jal SqTable_ReadIntToAnyMap
    daddu t2, zero, zero
    addiu a0, sp, 0x1060
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1050
    jal func_000DCC90
    addiu a1, a1, -0x3288
    lui v0, 0x4080
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x7D
    addiu a3, sp, 0x1050
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x1050
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1040
    jal func_000DCC90
    addiu a1, a1, -0x3278
    lui v0, 0x4000
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x7E
    addiu a3, sp, 0x1040
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x1040
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1030
    jal func_000DCC90
    addiu a1, a1, -0x3268
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x7F
    addiu a3, sp, 0x1030
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x1030
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1020
    jal func_000DCC90
    addiu a1, a1, -0x3258
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x133
    addiu a3, sp, 0x1020
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0x1020
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1010
    jal func_000DCC90
    addiu a1, a1, -0x3240
    lui v0, 0x41A0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x134
    addiu a3, sp, 0x1010
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x21
    addiu a0, sp, 0x1010
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1000
    jal func_000DCC90
    addiu a1, a1, -0x3220
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x3
    addiu a3, zero, 0x135
    addiu t0, sp, 0x1000
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x21
    addiu a0, sp, 0x1000
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xFF0
    jal func_000DCC90
    addiu a1, a1, -0x3200
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x6
    addiu a3, zero, 0x136
    addiu t0, sp, 0xFF0
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x21
    addiu a0, sp, 0xFF0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xFE0
    jal func_000DCC90
    addiu a1, a1, -0x31E0
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x32
    addiu a3, zero, 0x137
    addiu t0, sp, 0xFE0
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x21
    addiu a0, sp, 0xFE0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xFD0
    jal func_000DCC90
    addiu a1, a1, -0x31C0
    lui v0, 0x4000
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xAB
    addiu a3, sp, 0xFD0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x21
    addiu a0, sp, 0xFD0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xFC0
    jal func_000DCC90
    addiu a1, a1, -0x31A0
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xAD
    addiu a3, sp, 0xFC0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x21
    addiu a0, sp, 0xFC0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xFB0
    jal func_000DCC90
    addiu a1, a1, -0x3180
    lui v0, 0x4120
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xAE
    addiu a3, sp, 0xFB0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x21
    addiu a0, sp, 0xFB0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xFA0
    jal func_000DCC90
    addiu a1, a1, -0x3150
    lui v0, 0x40A0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xAF
    addiu a3, sp, 0xFA0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x21
    addiu a0, sp, 0xFA0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xF90
    jal func_000DCC90
    addiu a1, a1, -0x3130
    lui v0, 0x40A0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB0
    addiu a3, sp, 0xF90
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x21
    addiu a0, sp, 0xF90
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xF80
    jal func_000DCC90
    addiu a1, a1, -0x3110
    lui v0, 0x40E0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    mtc1 zero, $f13
    addiu a2, zero, 0x9B
    addiu a3, sp, 0xF80
    addiu t0, s2, 0xD68
    jal func_001938E0
    daddu t1, zero, zero
    addiu a0, sp, 0xF80
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xF70
    jal func_000DCC90
    addiu a1, a1, -0x30F0
    lui v0, 0x4120
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x9C
    addiu a3, sp, 0xF70
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xD
    addiu a0, sp, 0xF70
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xF60
    jal func_000DCC90
    addiu a1, a1, -0x30D0
    lui v0, 0x447A
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x9D
    addiu a3, sp, 0xF60
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xD
    addiu a0, sp, 0xF60
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xF50
    jal func_000DCC90
    addiu a1, a1, -0x30B0
    lwc1 $f12, -0x7D68(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x9F
    addiu a3, sp, 0xF50
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0xF50
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xF40
    jal func_000DCC90
    addiu a1, a1, -0x3098
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xA0
    addiu a3, sp, 0xF40
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0xF40
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0xA1
    daddu a0, s1, zero
    lwc1 $f20, -0x6E38(gp)
    sw v0, 0x1360(sp)
    jal func_00193180
    addiu a1, sp, 0x1360
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D28C0
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D28C0:
    beqz a0, L001D28D8
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D28D8:
    lui a1, 0x7C
    addiu a0, sp, 0xF30
    jal func_000DCC90
    addiu a1, a1, -0x3080
    lui v0, 0x4170
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x9E
    addiu a3, sp, 0xF30
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0xF30
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0x105
    daddu a0, s1, zero
    lwc1 $f20, -0x6E34(gp)
    sw v0, 0x135C(sp)
    jal func_00193180
    addiu a1, sp, 0x135C
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D2964
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D2964:
    beqz a0, L001D297C
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D297C:
    addiu v0, zero, 0xA2
    daddu a0, s1, zero
    lwc1 $f20, -0x6E30(gp)
    sw v0, 0x1358(sp)
    jal func_00193180
    addiu a1, sp, 0x1358
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D29C8
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D29C8:
    beqz a0, L001D29E0
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D29E0:
    addiu v0, zero, 0xA3
    daddu a0, s1, zero
    lwc1 $f20, -0x6E2C(gp)
    sw v0, 0x1354(sp)
    jal func_00193180
    addiu a1, sp, 0x1354
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D2A2C
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D2A2C:
    beqz a0, L001D2A44
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D2A44:
    addiu v0, zero, 0xA4
    daddu a0, s1, zero
    lwc1 $f20, -0x6E28(gp)
    sw v0, 0x1350(sp)
    jal func_00193180
    addiu a1, sp, 0x1350
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D2A90
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D2A90:
    beqz a0, L001D2AA8
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D2AA8:
    addiu v0, zero, 0xA5
    daddu a0, s1, zero
    lwc1 $f20, -0x6E24(gp)
    sw v0, 0x134C(sp)
    jal func_00193180
    addiu a1, sp, 0x134C
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D2AF4
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D2AF4:
    beqz a0, L001D2B0C
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D2B0C:
    addiu v0, zero, 0xA6
    daddu a0, s1, zero
    lwc1 $f20, -0x6E20(gp)
    sw v0, 0x1348(sp)
    jal func_00193180
    addiu a1, sp, 0x1348
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D2B58
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D2B58:
    beqz a0, L001D2B70
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D2B70:
    addiu v0, zero, 0xA7
    daddu a0, s1, zero
    lwc1 $f20, -0x6E1C(gp)
    sw v0, 0x1344(sp)
    jal func_00193180
    addiu a1, sp, 0x1344
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D2BBC
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D2BBC:
    beqz a0, L001D2BD4
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D2BD4:
    addiu v0, zero, 0xA8
    daddu a0, s1, zero
    lwc1 $f20, -0x6E18(gp)
    sw v0, 0x1340(sp)
    jal func_00193180
    addiu a1, sp, 0x1340
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D2C20
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D2C20:
    beqz a0, L001D2C38
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D2C38:
    addiu v0, zero, 0xA9
    daddu a0, s1, zero
    lwc1 $f20, -0x6E14(gp)
    sw v0, 0x133C(sp)
    jal func_00193180
    addiu a1, sp, 0x133C
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D2C84
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D2C84:
    beqz a0, L001D2C9C
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D2C9C:
    addiu v0, zero, 0xAA
    daddu a0, s1, zero
    lwc1 $f20, -0x6E10(gp)
    sw v0, 0x1338(sp)
    jal func_00193180
    addiu a1, sp, 0x1338
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D2CE8
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D2CE8:
    beqz a0, L001D2D00
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D2D00:
    lui a1, 0x7C
    addiu a0, sp, 0xF20
    jal func_000DCC90
    addiu a1, a1, -0x3068
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xD1
    addiu a3, sp, 0xF20
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x27
    addiu a0, sp, 0xF20
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xF10
    jal func_000DCC90
    addiu a1, a1, -0x3058
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xD2
    addiu a3, sp, 0xF10
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x27
    addiu a0, sp, 0xF10
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xF00
    jal func_000DCC90
    addiu a1, a1, -0x3040
    lui v0, 0x4170
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xD3
    addiu a3, sp, 0xF00
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x27
    addiu a0, sp, 0xF00
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xEF0
    jal func_000DCC90
    addiu a1, a1, -0x3020
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x106
    addiu a3, sp, 0xEF0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x27
    addiu a0, sp, 0xEF0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xEE0
    jal func_000DCC90
    addiu a1, a1, -0x3010
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x107
    addiu a3, sp, 0xEE0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x27
    addiu a0, sp, 0xEE0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xED0
    jal func_000DCC90
    addiu a1, a1, -0x2FF0
    lui v0, 0x4040
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x108
    addiu a3, sp, 0xED0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x27
    addiu a0, sp, 0xED0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xEC0
    jal func_000DCC90
    addiu a1, a1, -0x2FD0
    lui v0, 0x4120
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x109
    addiu a3, sp, 0xEC0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x27
    addiu a0, sp, 0xEC0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xEB0
    jal func_000DCC90
    addiu a1, a1, -0x2FB8
    lui v0, 0x4220
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xD4
    addiu a3, sp, 0xEB0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x22
    addiu a0, sp, 0xEB0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xEA0
    jal func_000DCC90
    addiu a1, a1, -0x2FA0
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xD5
    addiu a3, sp, 0xEA0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x22
    addiu a0, sp, 0xEA0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xE90
    jal func_000DCC90
    addiu a1, a1, -0x2F80
    lwc1 $f12, -0x7D90(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xD6
    addiu a3, sp, 0xE90
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x22
    addiu a0, sp, 0xE90
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xE80
    jal func_000DCC90
    addiu a1, a1, -0x2F60
    lui v0, 0x4120
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xD7
    addiu a3, sp, 0xE80
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x22
    addiu a0, sp, 0xE80
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xE70
    jal func_000DCC90
    addiu a1, a1, -0x2F40
    lwc1 $f12, -0x7DB8(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xD8
    addiu a3, sp, 0xE70
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x22
    addiu a0, sp, 0xE70
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xE60
    jal func_000DCC90
    addiu a1, a1, -0x2F20
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, zero, 0xE5
    addiu t0, sp, 0xE60
    addiu t1, s2, 0xD68
    jal SqTable_ReadBoolToAnyMap
    addiu t2, zero, 0x22
    addiu a0, sp, 0xE60
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xE50
    jal func_000DCC90
    addiu a1, a1, -0x2F00
    lui v0, 0x4270
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xE7
    addiu a3, sp, 0xE50
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x22
    addiu a0, sp, 0xE50
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xE40
    jal func_000DCC90
    addiu a1, a1, -0x2EE0
    lui v0, 0x4020
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xE6
    addiu a3, sp, 0xE40
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x22
    addiu a0, sp, 0xE40
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xE30
    jal func_000DCC90
    addiu a1, a1, -0x2EC0
    lwc1 $f12, -0x7F20(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xE8
    addiu a3, sp, 0xE30
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x22
    addiu a0, sp, 0xE30
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xE20
    jal func_000DCC90
    addiu a1, a1, -0x2EA0
    lui v0, 0x41C8
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xE9
    addiu a3, sp, 0xE20
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x22
    addiu a0, sp, 0xE20
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xE10
    jal func_000DCC90
    addiu a1, a1, -0x2E80
    lui v0, 0x41A0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xEA
    addiu a3, sp, 0xE10
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x22
    addiu a0, sp, 0xE10
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xE00
    jal func_000DCC90
    addiu a1, a1, -0x2E60
    lwc1 $f12, -0x7D64(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xEB
    addiu a3, sp, 0xE00
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x22
    addiu a0, sp, 0xE00
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xDF0
    jal func_000DCC90
    addiu a1, a1, -0x2E40
    lwc1 $f12, -0x7E94(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xEC
    addiu a3, sp, 0xDF0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x22
    addiu a0, sp, 0xDF0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xDE0
    jal func_000DCC90
    addiu a1, a1, -0x2E20
    lui v0, 0x41A0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xED
    addiu a3, sp, 0xDE0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x22
    addiu a0, sp, 0xDE0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xDD0
    jal func_000DCC90
    addiu a1, a1, -0x2DF0
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x1
    addiu a3, zero, 0x104
    addiu t0, sp, 0xDD0
    addiu t1, s2, 0xD68
    jal SqTable_ReadBoolToAnyMap
    addiu t2, zero, 0x23
    addiu a0, sp, 0xDD0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0xEF
    daddu a0, s1, zero
    lwc1 $f20, -0x6E0C(gp)
    sw v0, 0x1334(sp)
    jal func_00193180
    addiu a1, sp, 0x1334
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D32A8
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D32A8:
    beqz a0, L001D32C0
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D32C0:
    addiu v0, zero, 0xEE
    daddu a0, s1, zero
    lwc1 $f20, -0x6E08(gp)
    sw v0, 0x1330(sp)
    jal func_00193180
    addiu a1, sp, 0x1330
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D330C
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D330C:
    beqz a0, L001D3324
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D3324:
    addiu v1, zero, 0xF0
    lui v0, 0x4000
    sw v1, 0x132C(sp)
    mtc1 v0, $f20
    daddu a0, s1, zero
    jal func_00193180
    addiu a1, sp, 0x132C
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D3374
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D3374:
    beqz a0, L001D338C
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D338C:
    addiu v1, zero, 0xF1
    lui v0, 0x40B0
    sw v1, 0x1328(sp)
    mtc1 v0, $f20
    daddu a0, s1, zero
    jal func_00193180
    addiu a1, sp, 0x1328
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D33DC
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D33DC:
    beqz a0, L001D33F4
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D33F4:
    addiu v0, zero, 0xF2
    daddu a0, s1, zero
    lwc1 $f20, -0x6E04(gp)
    sw v0, 0x1324(sp)
    jal func_00193180
    addiu a1, sp, 0x1324
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D3440
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D3440:
    beqz a0, L001D3458
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D3458:
    lwc1 $f0, -0x7D6C(gp)
    addiu v0, zero, 0xF3
    daddu a0, s1, zero
    sw v0, 0x1320(sp)
    addiu a1, sp, 0x1320
    jal func_00193180
    neg.s $f20, $f0
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D34A8
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D34A8:
    beqz a0, L001D34C0
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D34C0:
    addiu v0, zero, 0xF4
    daddu a0, s1, zero
    lwc1 $f20, -0x6E00(gp)
    sw v0, 0x131C(sp)
    jal func_00193180
    addiu a1, sp, 0x131C
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D350C
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D350C:
    beqz a0, L001D3524
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D3524:
    lui a1, 0x7C
    addiu a0, sp, 0xDC0
    jal func_000DCC90
    addiu a1, a1, -0x2DD0
    lui v0, 0x41F0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xF5
    addiu a3, sp, 0xDC0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x23
    addiu a0, sp, 0xDC0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xDB0
    jal func_000DCC90
    addiu a1, a1, -0x2DB0
    lui v0, 0x4270
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xF6
    addiu a3, sp, 0xDB0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x23
    addiu a0, sp, 0xDB0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xDA0
    jal func_000DCC90
    addiu a1, a1, -0x2D90
    lui v0, 0x4248
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xF7
    addiu a3, sp, 0xDA0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x23
    addiu a0, sp, 0xDA0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xD90
    jal func_000DCC90
    addiu a1, a1, -0x2D70
    lwc1 $f12, -0x7D90(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xF8
    addiu a3, sp, 0xD90
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x23
    addiu a0, sp, 0xD90
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xD80
    jal func_000DCC90
    addiu a1, a1, -0x2D50
    lui v0, 0x42A0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xFA
    addiu a3, sp, 0xD80
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x24
    addiu a0, sp, 0xD80
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xD70
    jal func_000DCC90
    addiu a1, a1, -0x2D30
    lui v0, 0x4000
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xF9
    addiu a3, sp, 0xD70
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x24
    addiu a0, sp, 0xD70
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xD60
    jal func_000DCC90
    addiu a1, a1, -0x2D10
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xFB
    addiu a3, sp, 0xD60
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x24
    addiu a0, sp, 0xD60
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xD50
    jal func_000DCC90
    addiu a1, a1, -0x2CF0
    lui v0, 0x4100
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xFC
    addiu a3, sp, 0xD50
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x24
    addiu a0, sp, 0xD50
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xD40
    jal func_000DCC90
    addiu a1, a1, -0x2CD0
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xFD
    addiu a3, sp, 0xD40
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x24
    addiu a0, sp, 0xD40
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xD30
    jal func_000DCC90
    addiu a1, a1, -0x2CB0
    lui v0, 0xC040
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xFE
    addiu a3, sp, 0xD30
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x24
    addiu a0, sp, 0xD30
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xD20
    jal func_000DCC90
    addiu a1, a1, -0x2C90
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xFF
    addiu a3, sp, 0xD20
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x24
    addiu a0, sp, 0xD20
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xD10
    jal func_000DCC90
    addiu a1, a1, -0x2C70
    lui v0, 0x41A0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x100
    addiu a3, sp, 0xD10
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x24
    addiu a0, sp, 0xD10
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xD00
    jal func_000DCC90
    addiu a1, a1, -0x2C50
    lui v0, 0x4220
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x101
    addiu a3, sp, 0xD00
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x24
    addiu a0, sp, 0xD00
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xCF0
    jal func_000DCC90
    addiu a1, a1, -0x2C30
    lui v0, 0x4040
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x102
    addiu a3, sp, 0xCF0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x24
    addiu a0, sp, 0xCF0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xCE0
    jal func_000DCC90
    addiu a1, a1, -0x2C10
    lui v0, 0x40C0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x103
    addiu a3, sp, 0xCE0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x24
    addiu a0, sp, 0xCE0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xCD0
    jal func_000DCC90
    addiu a1, a1, -0x2BF0
    lui v0, 0x418C
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xDE
    addiu a3, sp, 0xCD0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, zero, zero
    addiu a0, sp, 0xCD0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xCC0
    jal func_000DCC90
    addiu a1, a1, -0x2BD0
    lui v0, 0x41A0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xDF
    addiu a3, sp, 0xCC0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x28
    addiu a0, sp, 0xCC0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0xE0
    daddu a0, s1, zero
    lwc1 $f20, -0x6DFC(gp)
    sw v0, 0x1318(sp)
    jal func_00193180
    addiu a1, sp, 0x1318
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D39A8
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D39A8:
    beqz a0, L001D39C0
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D39C0:
    addiu v0, zero, 0xE1
    daddu a0, s1, zero
    lwc1 $f20, -0x6DF8(gp)
    sw v0, 0x1314(sp)
    jal func_00193180
    addiu a1, sp, 0x1314
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D3A0C
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D3A0C:
    beqz a0, L001D3A24
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D3A24:
    lui a1, 0x7C
    addiu a0, sp, 0xCB0
    jal func_000DCC90
    addiu a1, a1, -0x2BB0
    lwc1 $f12, -0x7D90(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xE2
    addiu a3, sp, 0xCB0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x28
    addiu a0, sp, 0xCB0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xCA0
    jal func_000DCC90
    addiu a1, a1, -0x2B90
    lui v0, 0x447A
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x10A
    addiu a3, sp, 0xCA0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x16
    addiu a0, sp, 0xCA0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xC90
    jal func_000DCC90
    addiu a1, a1, -0x2B70
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x1
    addiu a3, zero, 0x131
    addiu t0, sp, 0xC90
    addiu t1, s2, 0xD68
    jal SqTable_ReadBoolToAnyMap
    addiu t2, zero, 0x2C
    addiu a0, sp, 0xC90
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xC80
    jal func_000DCC90
    addiu a1, a1, -0x2B50
    lui v0, 0x4040
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x132
    addiu a3, sp, 0xC80
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2C
    addiu a0, sp, 0xC80
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0xDB
    daddu a0, s1, zero
    lwc1 $f20, -0x6DF4(gp)
    sw v0, 0x1310(sp)
    sw v0, 0x1280(sp)
    jal func_00193180
    addiu a1, sp, 0x1280
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D3B6C
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D3B6C:
    beqz a0, L001D3B84
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D3B84:
    addiu a0, s1, 0x10
    jal func_00194AE0
    addiu a1, sp, 0x1310
    sw zero, 0x4(v0)
    daddu a0, s1, zero
    addiu v0, zero, 0xDC
    addiu a1, sp, 0x127C
    lwc1 $f20, -0x6DF0(gp)
    sw v0, 0x130C(sp)
    jal func_00193180
    sw v0, 0x127C(sp)
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D3BE4
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D3BE4:
    beqz a0, L001D3BFC
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D3BFC:
    addiu a0, s1, 0x10
    jal func_00194AE0
    addiu a1, sp, 0x130C
    sw zero, 0x4(v0)
    daddu a0, s1, zero
    addiu v0, zero, 0xDD
    addiu a1, sp, 0x1308
    lwc1 $f20, -0x6DEC(gp)
    jal func_00193180
    sw v0, 0x1308(sp)
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D3C58
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D3C58:
    beqz a0, L001D3C70
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D3C70:
    addiu v0, zero, 0x9A
    daddu a0, s1, zero
    lwc1 $f20, -0x6DE8(gp)
    sw v0, 0x1304(sp)
    jal func_00193180
    addiu a1, sp, 0x1304
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D3CBC
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D3CBC:
    beqz a0, L001D3CD4
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D3CD4:
    addiu v0, zero, 0xCF
    daddu a0, s1, zero
    lwc1 $f20, -0x6DE4(gp)
    sw v0, 0x1300(sp)
    jal func_00193180
    addiu a1, sp, 0x1300
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D3D20
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D3D20:
    beqz a0, L001D3D38
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D3D38:
    addiu v0, zero, 0xD0
    daddu a0, s1, zero
    lwc1 $f20, -0x6DE0(gp)
    sw v0, 0x12FC(sp)
    jal func_00193180
    addiu a1, sp, 0x12FC
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D3D84
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D3D84:
    beqz a0, L001D3D9C
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D3D9C:
    addiu v0, zero, 0xD9
    daddu a0, s1, zero
    lwc1 $f20, -0x6DDC(gp)
    sw v0, 0x12F8(sp)
    jal func_00193180
    addiu a1, sp, 0x12F8
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D3DE8
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D3DE8:
    beqz a0, L001D3E00
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D3E00:
    addiu v0, zero, 0xDA
    daddu a0, s1, zero
    lwc1 $f20, -0x6DD8(gp)
    sw v0, 0x12F4(sp)
    jal func_00193180
    addiu a1, sp, 0x12F4
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D3E4C
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D3E4C:
    beqz a0, L001D3E64
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D3E64:
    lui a1, 0x7C
    addiu a0, sp, 0xC70
    jal func_000DCC90
    addiu a1, a1, -0x2B38
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x1
    addiu a3, zero, 0xE3
    addiu t0, sp, 0xC70
    addiu t1, s2, 0xD68
    jal SqTable_ReadBoolToAnyMap
    daddu t2, zero, zero
    addiu a0, sp, 0xC70
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xC60
    jal func_000DCC90
    addiu a1, a1, -0x2B20
    lui v0, 0x4170
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x10C
    addiu a3, sp, 0xC60
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x25
    addiu a0, sp, 0xC60
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xC50
    jal func_000DCC90
    addiu a1, a1, -0x2B00
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x10D
    addiu a3, sp, 0xC50
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x25
    addiu a0, sp, 0xC50
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xC40
    jal func_000DCC90
    addiu a1, a1, -0x2AD0
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x10E
    addiu a3, sp, 0xC40
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x25
    addiu a0, sp, 0xC40
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xC30
    jal func_000DCC90
    addiu a1, a1, -0x2AB0
    lui v0, 0x4100
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x10F
    addiu a3, sp, 0xC30
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x29
    addiu a0, sp, 0xC30
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xC20
    jal func_000DCC90
    addiu a1, a1, -0x2A90
    lui v0, 0x4060
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x110
    addiu a3, sp, 0xC20
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x29
    addiu a0, sp, 0xC20
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xC10
    jal func_000DCC90
    addiu a1, a1, -0x2A70
    lwc1 $f12, -0x7E44(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x111
    addiu a3, sp, 0xC10
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x29
    addiu a0, sp, 0xC10
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xC00
    jal func_000DCC90
    addiu a1, a1, -0x2A50
    lwc1 $f12, -0x7E44(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x112
    addiu a3, sp, 0xC00
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x29
    addiu a0, sp, 0xC00
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xBF0
    jal func_000DCC90
    addiu a1, a1, -0x2A30
    lwc1 $f12, -0x7EFC(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x113
    addiu a3, sp, 0xBF0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x29
    addiu a0, sp, 0xBF0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xBE0
    jal func_000DCC90
    addiu a1, a1, -0x2A10
    lwc1 $f12, -0x7E44(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x114
    addiu a3, sp, 0xBE0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x29
    addiu a0, sp, 0xBE0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xBD0
    jal func_000DCC90
    addiu a1, a1, -0x29F0
    lwc1 $f12, -0x7E44(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x115
    addiu a3, sp, 0xBD0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x29
    addiu a0, sp, 0xBD0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xBC0
    jal func_000DCC90
    addiu a1, a1, -0x29D0
    lui v0, 0x4220
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x116
    addiu a3, sp, 0xBC0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x29
    addiu a0, sp, 0xBC0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xBB0
    jal func_000DCC90
    addiu a1, a1, -0x29B0
    lui v0, 0x40A0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x117
    addiu a3, sp, 0xBB0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x29
    addiu a0, sp, 0xBB0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0x118
    daddu a0, s1, zero
    lwc1 $f20, -0x6DD4(gp)
    sw v0, 0x12F0(sp)
    jal func_00193180
    addiu a1, sp, 0x12F0
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D41D8
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D41D8:
    beqz a0, L001D41F0
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D41F0:
    addiu v0, zero, 0x119
    daddu a0, s1, zero
    lwc1 $f20, -0x6DD0(gp)
    sw v0, 0x12EC(sp)
    jal func_00193180
    addiu a1, sp, 0x12EC
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D423C
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D423C:
    beqz a0, L001D4254
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D4254:
    lui a1, 0x7C
    addiu a0, sp, 0xBA0
    jal func_000DCC90
    addiu a1, a1, -0x2998
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x11D
    addiu a3, sp, 0xBA0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xBA0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xB90
    jal func_000DCC90
    addiu a1, a1, -0x2988
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x11E
    addiu a3, sp, 0xB90
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xB90
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xB80
    jal func_000DCC90
    addiu a1, a1, -0x2978
    lwc1 $f12, -0x7EC0(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x11F
    addiu a3, sp, 0xB80
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xB80
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xB70
    jal func_000DCC90
    addiu a1, a1, -0x2960
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x120
    addiu a3, sp, 0xB70
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xB70
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xB60
    jal func_000DCC90
    addiu a1, a1, -0x2940
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x121
    addiu a3, sp, 0xB60
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xB60
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xB50
    jal func_000DCC90
    addiu a1, a1, -0x2920
    lwc1 $f12, -0x7EC0(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x122
    addiu a3, sp, 0xB50
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xB50
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xB40
    jal func_000DCC90
    addiu a1, a1, -0x2908
    lwc1 $f12, -0x7DE0(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x123
    addiu a3, sp, 0xB40
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xB40
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xB30
    jal func_000DCC90
    addiu a1, a1, -0x28F8
    lui v0, 0x4000
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x124
    addiu a3, sp, 0xB30
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xB30
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xB20
    jal func_000DCC90
    addiu a1, a1, -0x28E8
    lwc1 $f12, -0x7DE0(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x125
    addiu a3, sp, 0xB20
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xB20
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xB10
    jal func_000DCC90
    addiu a1, a1, -0x28D8
    lwc1 $f12, -0x7DE0(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x126
    addiu a3, sp, 0xB10
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xB10
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xB00
    jal func_000DCC90
    addiu a1, a1, -0x28C8
    lui v0, 0x40C0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x127
    addiu a3, sp, 0xB00
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xB00
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xAF0
    jal func_000DCC90
    addiu a1, a1, -0x28B8
    lwc1 $f12, -0x7DE0(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x128
    addiu a3, sp, 0xAF0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xAF0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xAE0
    jal func_000DCC90
    addiu a1, a1, -0x28A8
    lui v0, 0x40C0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x129
    addiu a3, sp, 0xAE0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xAE0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xAD0
    jal func_000DCC90
    addiu a1, a1, -0x2890
    lui v0, 0x4040
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x12A
    addiu a3, sp, 0xAD0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xAD0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xAC0
    jal func_000DCC90
    addiu a1, a1, -0x2870
    lui v0, 0x428C
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x12B
    addiu a3, sp, 0xAC0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xAC0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xAB0
    jal func_000DCC90
    addiu a1, a1, -0x2850
    lui v0, 0x4040
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x12C
    addiu a3, sp, 0xAB0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xAB0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xAA0
    jal func_000DCC90
    addiu a1, a1, -0x2830
    lui v0, 0x428C
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x12D
    addiu a3, sp, 0xAA0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2A
    addiu a0, sp, 0xAA0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xA90
    jal func_000DCC90
    addiu a1, a1, -0x2810
    lui v0, 0x4120
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x12E
    addiu a3, sp, 0xA90
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2B
    addiu a0, sp, 0xA90
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xA80
    jal func_000DCC90
    addiu a1, a1, -0x27F0
    lui v0, 0x4120
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x12F
    addiu a3, sp, 0xA80
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2B
    addiu a0, sp, 0xA80
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xA70
    jal func_000DCC90
    addiu a1, a1, -0x27D0
    lui v0, 0x3F80
    daddu a1, s1, zero
    mtc1 v0, $f12
    addiu a0, sp, 0x1230
    addiu a2, zero, 0x130
    addiu a3, sp, 0xA70
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2B
    addiu a0, sp, 0xA70
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D4754
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x48C
    daddu a1, v0, zero
L001D4754:
    jal func_001D7290
    addiu a0, sp, 0xD8
    addiu a0, sp, 0xD8
    jal func_00182C50
    addiu a1, s2, 0x4B4
    addiu a0, sp, 0xD8
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x4B4(s2)
    addiu a0, sp, 0xA60
    jal func_000DCC90
    addiu a1, a1, -0x27B0
    lui v0, 0x41C8
    addiu a2, zero, 0x4
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    mtc1 v0, $f12
    addiu a3, sp, 0xA60
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, a2, zero
    addiu a0, sp, 0xA60
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xA50
    jal func_000DCC90
    addiu a1, a1, -0x2790
    lui v0, 0x4170
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5
    addiu a3, sp, 0xA50
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x4
    addiu a0, sp, 0xA50
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xA40
    jal func_000DCC90
    addiu a1, a1, -0x2770
    lwc1 $f12, -0x7F20(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x6
    addiu a3, sp, 0xA40
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x4
    addiu a0, sp, 0xA40
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xA30
    jal func_000DCC90
    addiu a1, a1, -0x2750
    lwc1 $f12, -0x7DE0(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x7
    addiu a3, sp, 0xA30
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x4
    addiu a0, sp, 0xA30
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xA20
    jal func_000DCC90
    addiu a1, a1, -0x2730
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x6B
    addiu a3, sp, 0xA20
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x4
    addiu a0, sp, 0xA20
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xA10
    jal func_000DCC90
    addiu a1, a1, -0x2710
    daddu a1, s1, zero
    addiu a0, sp, 0x1230
    mtc1 zero, $f12
    addiu a2, zero, 0x6C
    addiu a3, sp, 0xA10
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x4
    addiu a0, sp, 0xA10
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D4908
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x48C
    daddu a1, v0, zero
L001D4908:
    jal func_001D7290
    addiu a0, sp, 0xD0
    addiu a0, sp, 0xD0
    jal func_00182C50
    addiu a1, s2, 0x4BC
    addiu a0, sp, 0xD0
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x4BC(s2)
    addiu a0, sp, 0xA00
    jal func_000DCC90
    addiu a1, a1, -0x27B0
    lui v0, 0x41C8
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, sp, 0xA00
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x5
    addiu a0, sp, 0xA00
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x9F0
    jal func_000DCC90
    addiu a1, a1, -0x2790
    lui v0, 0x4170
    addiu a2, zero, 0x5
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    mtc1 v0, $f12
    addiu a3, sp, 0x9F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, a2, zero
    addiu a0, sp, 0x9F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x9E0
    jal func_000DCC90
    addiu a1, a1, -0x2770
    lwc1 $f12, -0x7F20(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x6
    addiu a3, sp, 0x9E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x5
    addiu a0, sp, 0x9E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x9D0
    jal func_000DCC90
    addiu a1, a1, -0x2750
    lwc1 $f12, -0x7DE0(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x7
    addiu a3, sp, 0x9D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x5
    addiu a0, sp, 0x9D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x9C0
    jal func_000DCC90
    addiu a1, a1, -0x2730
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x6B
    addiu a3, sp, 0x9C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x5
    addiu a0, sp, 0x9C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x9B0
    jal func_000DCC90
    addiu a1, a1, -0x2710
    daddu a1, s1, zero
    addiu a0, sp, 0x1230
    mtc1 zero, $f12
    addiu a2, zero, 0x6C
    addiu a3, sp, 0x9B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x5
    addiu a0, sp, 0x9B0
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D4ABC
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x48C
    daddu a1, v0, zero
L001D4ABC:
    jal func_001D7290
    addiu a0, sp, 0xC8
    addiu a0, sp, 0xC8
    jal func_00182C50
    addiu a1, s2, 0x4C4
    addiu a0, sp, 0xC8
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x4C4(s2)
    addiu a0, sp, 0x9A0
    jal func_000DCC90
    addiu a1, a1, -0x27B0
    lui v0, 0x41C8
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, sp, 0x9A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x6
    addiu a0, sp, 0x9A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x990
    jal func_000DCC90
    addiu a1, a1, -0x2790
    lui v0, 0x4170
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5
    addiu a3, sp, 0x990
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x6
    addiu a0, sp, 0x990
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x980
    jal func_000DCC90
    addiu a1, a1, -0x2770
    lwc1 $f12, -0x7F20(gp)
    addiu a2, zero, 0x6
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a3, sp, 0x980
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, a2, zero
    addiu a0, sp, 0x980
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x970
    jal func_000DCC90
    addiu a1, a1, -0x2750
    lwc1 $f12, -0x7DE0(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x7
    addiu a3, sp, 0x970
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x6
    addiu a0, sp, 0x970
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x960
    jal func_000DCC90
    addiu a1, a1, -0x2730
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x6B
    addiu a3, sp, 0x960
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x6
    addiu a0, sp, 0x960
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x950
    jal func_000DCC90
    addiu a1, a1, -0x2710
    daddu a1, s1, zero
    addiu a0, sp, 0x1230
    mtc1 zero, $f12
    addiu a2, zero, 0x6C
    addiu a3, sp, 0x950
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x6
    addiu a0, sp, 0x950
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D4C70
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x48C
    daddu a1, v0, zero
L001D4C70:
    jal func_001D7290
    addiu a0, sp, 0xC0
    addiu a0, sp, 0xC0
    jal func_00182C50
    addiu a1, s2, 0x4CC
    addiu a0, sp, 0xC0
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x4CC(s2)
    addiu a0, sp, 0x940
    jal func_000DCC90
    addiu a1, a1, -0x27B0
    lui v0, 0x41C8
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, sp, 0x940
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x7
    addiu a0, sp, 0x940
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x930
    jal func_000DCC90
    addiu a1, a1, -0x2790
    lui v0, 0x4170
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5
    addiu a3, sp, 0x930
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x7
    addiu a0, sp, 0x930
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x920
    jal func_000DCC90
    addiu a1, a1, -0x2770
    lwc1 $f12, -0x7F20(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x6
    addiu a3, sp, 0x920
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x7
    addiu a0, sp, 0x920
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x910
    jal func_000DCC90
    addiu a1, a1, -0x2750
    lwc1 $f12, -0x7DE0(gp)
    addiu a2, zero, 0x7
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a3, sp, 0x910
    addiu t0, s2, 0xD68
    jal func_001932B0
    daddu t1, a2, zero
    addiu a0, sp, 0x910
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x900
    jal func_000DCC90
    addiu a1, a1, -0x2730
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x6B
    addiu a3, sp, 0x900
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x7
    addiu a0, sp, 0x900
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x8F0
    jal func_000DCC90
    addiu a1, a1, -0x2710
    daddu a1, s1, zero
    addiu a0, sp, 0x1230
    mtc1 zero, $f12
    addiu a2, zero, 0x6C
    addiu a3, sp, 0x8F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x7
    addiu a0, sp, 0x8F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lw s1, 0x494(s2)
    addiu v0, zero, 0xB4
    lwc1 $f20, -0x6DCC(gp)
    addiu a1, sp, 0x12E8
    sw v0, 0x12E8(sp)
    jal func_00193180
    daddu a0, s1, zero
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D4E54
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D4E54:
    beqz a0, L001D4E6C
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D4E6C:
    addiu a0, s2, 0xD68
    jal func_002E1810
    addiu a1, zero, 0x8
    daddu s3, v0, zero
    lw v0, 0x0(v0)
    andi v0, v0, 0x1
    beql v0, zero, L001D4E90
    addiu a1, s3, 0x1
    lw a1, 0x8(s3)
L001D4E90:
    jal func_002DDEC0
    addiu a0, sp, 0x1230
    beqz v0, L001D4F98
    nop
    lw v0, 0x0(s3)
    andi v0, v0, 0x1
    beql v0, zero, L001D4EB4
    addiu a2, s3, 0x1
    lw a2, 0x8(s3)
L001D4EB4:
    addiu a0, sp, 0x1220
    jal func_001F5340
    addiu a1, sp, 0x1230
    lui a1, 0x7C
    addiu a0, sp, 0x1220
    jal func_002DDEC0
    addiu a1, a1, -0x35D0
    beql v0, zero, L001D4F90
    addiu a0, sp, 0x1220
    lui a2, 0x7C
    addiu a0, sp, 0x8E0
    addiu a1, sp, 0x1220
    jal func_001F5340
    addiu a2, a2, -0x35D0
    ldr a1, 0x8E4(sp)
    ldl a1, 0x8EB(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal func_001F4520
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    mov.s $f20, $f0
    addiu v0, zero, 0xB4
    daddu a0, s1, zero
    sw v0, 0x12E4(sp)
    jal func_00193180
    addiu a1, sp, 0x12E4
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D4F68
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D4F68:
    beqz a0, L001D4F80
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D4F80:
    addiu a0, sp, 0x8E0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1220
L001D4F90:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L001D4F98:
    lui a1, 0x7C
    addiu a0, sp, 0x8D0
    jal func_000DCC90
    addiu a1, a1, -0x35B0
    lwc1 $f12, -0x7D6C(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xBC
    addiu a3, sp, 0x8D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x20
    addiu a0, sp, 0x8D0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0xB6
    daddu a0, s1, zero
    lwc1 $f20, -0x6DC8(gp)
    sw v0, 0x12E0(sp)
    jal func_00193180
    addiu a1, sp, 0x12E0
    addiu s3, v0, 0x4
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001D5020
    lw a0, 0x0(s3)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    swc1 $f20, 0x4(v0)
    lw a0, 0x0(s3)
L001D5020:
    beqz a0, L001D5038
    sw v0, 0x0(s3)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001D5038:
    lui a1, 0x7C
    addiu a0, sp, 0x8C0
    jal func_000DCC90
    addiu a1, a1, -0x3590
    lwc1 $f12, -0x7E44(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xC1
    addiu a3, sp, 0x8C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x20
    addiu a0, sp, 0x8C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x8B0
    jal func_000DCC90
    addiu a1, a1, -0x3570
    lwc1 $f12, -0x7D60(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xBD
    addiu a3, sp, 0x8B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x20
    addiu a0, sp, 0x8B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x8A0
    jal func_000DCC90
    addiu a1, a1, -0x3530
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x19
    addiu a3, zero, 0xAC
    addiu t0, sp, 0x8A0
    addiu t1, s2, 0xD68
    jal SqTable_ReadUIntToAnyMap
    addiu t2, zero, 0x8
    addiu a0, sp, 0x8A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x890
    jal func_000DCC90
    addiu a1, a1, -0x3510
    lui v0, 0x4020
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB1
    addiu a3, sp, 0x890
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x8
    addiu a0, sp, 0x890
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x880
    jal func_000DCC90
    addiu a1, a1, -0x34F0
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB2
    addiu a3, sp, 0x880
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x8
    addiu a0, sp, 0x880
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x870
    jal func_000DCC90
    addiu a1, a1, -0x34D0
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB3
    addiu a3, sp, 0x870
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x8
    addiu a0, sp, 0x870
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x860
    jal func_000DCC90
    addiu a1, a1, -0x34B0
    lui v0, 0x4311
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB5
    addiu a3, sp, 0x860
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x8
    addiu a0, sp, 0x860
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x850
    jal func_000DCC90
    addiu a1, a1, -0x3490
    lui v0, 0xBF80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB7
    addiu a3, sp, 0x850
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x8
    addiu a0, sp, 0x850
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x840
    jal func_000DCC90
    addiu a1, a1, -0x3470
    lui v0, 0xBF80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB8
    addiu a3, sp, 0x840
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x8
    addiu a0, sp, 0x840
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x830
    jal func_000DCC90
    addiu a1, a1, -0x3450
    lui v0, 0xBF80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB9
    addiu a3, sp, 0x830
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x8
    addiu a0, sp, 0x830
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x820
    jal func_000DCC90
    addiu a1, a1, -0x3430
    lui v0, 0xBF80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xBA
    addiu a3, sp, 0x820
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x8
    addiu a0, sp, 0x820
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x810
    jal func_000DCC90
    addiu a1, a1, -0x3410
    lui v0, 0x41A0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xBE
    addiu a3, sp, 0x810
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x20
    addiu a0, sp, 0x810
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x800
    jal func_000DCC90
    addiu a1, a1, -0x33F0
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xC2
    addiu a3, sp, 0x800
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x20
    addiu a0, sp, 0x800
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x7F0
    jal func_000DCC90
    addiu a1, a1, -0x33D0
    lui v0, 0x3FC0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xCA
    addiu a3, sp, 0x7F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x20
    addiu a0, sp, 0x7F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x7E0
    jal func_000DCC90
    addiu a1, a1, -0x33B0
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xCB
    addiu a3, sp, 0x7E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x20
    addiu a0, sp, 0x7E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x7D0
    jal func_000DCC90
    addiu a1, a1, -0x3390
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xCC
    addiu a3, sp, 0x7D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x20
    addiu a0, sp, 0x7D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x7C0
    jal func_000DCC90
    addiu a1, a1, -0x3370
    lwc1 $f12, -0x7DA4(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xCD
    addiu a3, sp, 0x7C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x20
    addiu a0, sp, 0x7C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x7B0
    jal func_000DCC90
    addiu a1, a1, -0x3300
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x11A
    addiu a3, sp, 0x7B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x20
    addiu a0, sp, 0x7B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x7A0
    jal func_000DCC90
    addiu a1, a1, -0x32E0
    lwc1 $f12, -0x7EFC(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x11B
    addiu a3, sp, 0x7A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x20
    addiu a0, sp, 0x7A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x790
    jal func_000DCC90
    addiu a1, a1, -0x32C0
    lui v0, 0x4040
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x11C
    addiu a3, sp, 0x790
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x20
    addiu a0, sp, 0x790
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x780
    jal func_000DCC90
    addiu a1, a1, -0x30F0
    lui v0, 0x4120
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x9C
    addiu a3, sp, 0x780
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x780
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x770
    jal func_000DCC90
    addiu a1, a1, -0x30D0
    lui v0, 0x41A0
    daddu a1, s1, zero
    mtc1 v0, $f12
    addiu a0, sp, 0x1230
    addiu a2, zero, 0x9D
    addiu a3, sp, 0x770
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xE
    addiu a0, sp, 0x770
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D55C4
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x494
    daddu a1, v0, zero
L001D55C4:
    jal func_001D7290
    addiu a0, sp, 0xB8
    addiu a0, sp, 0xB8
    jal func_00182C50
    addiu a1, s2, 0x4D4
    addiu a0, sp, 0xB8
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x4D4(s2)
    addiu a0, sp, 0x760
    jal func_000DCC90
    addiu a1, a1, -0x27B0
    lui v0, 0x40E0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, sp, 0x760
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x9
    addiu a0, sp, 0x760
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x750
    jal func_000DCC90
    addiu a1, a1, -0x2790
    lui v0, 0x4148
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5
    addiu a3, sp, 0x750
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x9
    addiu a0, sp, 0x750
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x740
    jal func_000DCC90
    addiu a1, a1, -0x2730
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x6B
    addiu a3, sp, 0x740
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x9
    addiu a0, sp, 0x740
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x730
    jal func_000DCC90
    addiu a1, a1, -0x2710
    daddu a1, s1, zero
    addiu a0, sp, 0x1230
    mtc1 zero, $f12
    addiu a2, zero, 0x6C
    addiu a3, sp, 0x730
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x9
    addiu a0, sp, 0x730
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D5700
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x494
    daddu a1, v0, zero
L001D5700:
    jal func_001D7290
    addiu a0, sp, 0xB0
    addiu a0, sp, 0xB0
    jal func_00182C50
    addiu a1, s2, 0x4DC
    addiu a0, sp, 0xB0
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x4DC(s2)
    addiu a0, sp, 0x720
    jal func_000DCC90
    addiu a1, a1, -0x27B0
    lui v0, 0x40E0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, sp, 0x720
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xA
    addiu a0, sp, 0x720
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x710
    jal func_000DCC90
    addiu a1, a1, -0x2790
    lui v0, 0x4148
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5
    addiu a3, sp, 0x710
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xA
    addiu a0, sp, 0x710
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x700
    jal func_000DCC90
    addiu a1, a1, -0x2730
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x6B
    addiu a3, sp, 0x700
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xA
    addiu a0, sp, 0x700
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x6F0
    jal func_000DCC90
    addiu a1, a1, -0x2710
    daddu a1, s1, zero
    addiu a0, sp, 0x1230
    mtc1 zero, $f12
    addiu a2, zero, 0x6C
    addiu a3, sp, 0x6F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xA
    addiu a0, sp, 0x6F0
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D583C
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x494
    daddu a1, v0, zero
L001D583C:
    jal func_001D7290
    addiu a0, sp, 0xA8
    addiu a0, sp, 0xA8
    jal func_00182C50
    addiu a1, s2, 0x4E4
    addiu a0, sp, 0xA8
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x4E4(s2)
    addiu a0, sp, 0x6E0
    jal func_000DCC90
    addiu a1, a1, -0x27B0
    lui v0, 0x40E0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, sp, 0x6E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xB
    addiu a0, sp, 0x6E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x6D0
    jal func_000DCC90
    addiu a1, a1, -0x2790
    lui v0, 0x4148
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5
    addiu a3, sp, 0x6D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xB
    addiu a0, sp, 0x6D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x6C0
    jal func_000DCC90
    addiu a1, a1, -0x2730
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x6B
    addiu a3, sp, 0x6C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xB
    addiu a0, sp, 0x6C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x6B0
    jal func_000DCC90
    addiu a1, a1, -0x2710
    daddu a1, s1, zero
    addiu a0, sp, 0x1230
    mtc1 zero, $f12
    addiu a2, zero, 0x6C
    addiu a3, sp, 0x6B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xB
    addiu a0, sp, 0x6B0
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D5978
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x494
    daddu a1, v0, zero
L001D5978:
    jal func_001D7290
    addiu a0, sp, 0xA0
    addiu a0, sp, 0xA0
    jal func_00182C50
    addiu a1, s2, 0x4EC
    addiu a0, sp, 0xA0
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x4EC(s2)
    addiu a0, sp, 0x6A0
    jal func_000DCC90
    addiu a1, a1, -0x27B0
    lui v0, 0x40E0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, sp, 0x6A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xC
    addiu a0, sp, 0x6A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x690
    jal func_000DCC90
    addiu a1, a1, -0x2790
    lui v0, 0x4148
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5
    addiu a3, sp, 0x690
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xC
    addiu a0, sp, 0x690
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x680
    jal func_000DCC90
    addiu a1, a1, -0x2730
    mtc1 zero, $f12
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x6B
    addiu a3, sp, 0x680
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xC
    addiu a0, sp, 0x680
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x670
    jal func_000DCC90
    addiu a1, a1, -0x2710
    daddu a1, s1, zero
    addiu a0, sp, 0x1230
    mtc1 zero, $f12
    addiu a2, zero, 0x6C
    addiu a3, sp, 0x670
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0xC
    addiu a0, sp, 0x670
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D5AB4
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x4B4
    daddu a1, v0, zero
L001D5AB4:
    jal func_001D7290
    addiu a0, sp, 0x98
    addiu a0, sp, 0x98
    jal func_00182C50
    addiu a1, s2, 0xE9C
    addiu a0, sp, 0x98
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0xE9C(s2)
    addiu a0, sp, 0x660
    jal func_000DCC90
    addiu a1, a1, -0x26F0
    lui v0, 0x41F0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    mtc1 zero, $f13
    addiu a2, zero, 0x20
    addiu a3, sp, 0x660
    addiu t0, s2, 0xD68
    jal func_001938E0
    addiu t1, zero, 0x26
    addiu a0, sp, 0x660
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x650
    jal func_000DCC90
    addiu a1, a1, -0x26D0
    lui v0, 0x4296
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x48
    addiu a3, sp, 0x650
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x26
    addiu a0, sp, 0x650
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x640
    jal func_000DCC90
    addiu a1, a1, -0x26B0
    lui v0, 0x42A0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x47
    addiu a3, sp, 0x640
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x26
    addiu a0, sp, 0x640
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x630
    jal func_000DCC90
    addiu a1, a1, -0x2690
    lui v0, 0x420C
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x41
    addiu a3, sp, 0x630
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x26
    addiu a0, sp, 0x630
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x620
    jal func_000DCC90
    addiu a1, a1, -0x2670
    lui v0, 0x420C
    daddu a1, s1, zero
    mtc1 v0, $f12
    addiu a0, sp, 0x1230
    addiu a2, zero, 0x43
    addiu a3, sp, 0x620
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x26
    addiu a0, sp, 0x620
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D5C3C
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0xE9C
    daddu a1, v0, zero
L001D5C3C:
    jal func_001D7290
    addiu a0, sp, 0x90
    addiu a0, sp, 0x90
    jal func_00182C50
    addiu a1, s2, 0xEA8
    addiu a0, sp, 0x90
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x49C(s2)
    addiu a0, sp, 0x610
    jal func_000DCC90
    addiu a1, a1, -0x3590
    lwc1 $f12, -0x7E44(gp)
    daddu a1, s1, zero
    addiu a0, sp, 0x1230
    addiu a2, zero, 0xC1
    addiu a3, sp, 0x610
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x17
    addiu a0, sp, 0x610
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x4A4(s2)
    addiu a0, sp, 0x600
    jal func_000DCC90
    addiu a1, a1, -0x3590
    lwc1 $f12, -0x7E44(gp)
    daddu a1, s1, zero
    addiu a0, sp, 0x1230
    addiu a2, zero, 0xC1
    addiu a3, sp, 0x600
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x18
    addiu a0, sp, 0x600
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D5CFC
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x4EC
    daddu a1, v0, zero
L001D5CFC:
    jal func_001D7290
    addiu a0, sp, 0x88
    addiu a0, sp, 0x88
    jal func_00182C50
    addiu a1, s2, 0xEB0
    addiu a0, sp, 0x88
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0xEB0(s2)
    addiu a0, sp, 0x5F0
    jal func_000DCC90
    addiu a1, a1, -0x2650
    lwc1 $f12, -0x7D5C(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x69
    addiu a3, sp, 0x5F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1B
    addiu a0, sp, 0x5F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x5E0
    jal func_000DCC90
    addiu a1, a1, -0x2630
    lui v0, 0x3F00
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, sp, 0x5E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1B
    addiu a0, sp, 0x5E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x5D0
    jal func_000DCC90
    addiu a1, a1, -0x27B0
    lui v0, 0x4148
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, sp, 0x5D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1B
    addiu a0, sp, 0x5D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x5C0
    jal func_000DCC90
    addiu a1, a1, -0x2790
    lui v0, 0x40F0
    daddu a1, s1, zero
    mtc1 v0, $f12
    addiu a0, sp, 0x1230
    addiu a2, zero, 0x5
    addiu a3, sp, 0x5C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x1B
    addiu a0, sp, 0x5C0
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D5E3C
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x114
    daddu a1, v0, zero
L001D5E3C:
    jal func_001D7290
    addiu a0, sp, 0x80
    addiu a0, sp, 0x80
    jal func_00182C50
    addiu a1, s2, 0x1020
    addiu a0, sp, 0x80
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x1020(s2)
    addiu a0, sp, 0x5B0
    jal func_000DCC90
    addiu a1, a1, -0x35D0
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB4
    addiu a3, sp, 0x5B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x5B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x5A0
    jal func_000DCC90
    addiu a1, a1, -0x35B0
    lwc1 $f12, -0x7D6C(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xBC
    addiu a3, sp, 0x5A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x5A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x590
    jal func_000DCC90
    addiu a1, a1, -0x34B0
    lui v0, 0x4311
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB5
    addiu a3, sp, 0x590
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x590
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x580
    jal func_000DCC90
    addiu a1, a1, -0x3590
    lwc1 $f12, -0x7E44(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xC1
    addiu a3, sp, 0x580
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x580
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x570
    jal func_000DCC90
    addiu a1, a1, -0x3570
    lui v0, 0x3FC0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xBD
    addiu a3, sp, 0x570
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x570
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x560
    jal func_000DCC90
    addiu a1, a1, -0x27B0
    lui v0, 0x4148
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, sp, 0x560
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x560
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x550
    jal func_000DCC90
    addiu a1, a1, -0x2790
    lui v0, 0x40F0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5
    addiu a3, sp, 0x550
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x550
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x540
    jal func_000DCC90
    addiu a1, a1, -0x2618
    lui v0, 0x4190
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x8
    addiu a3, sp, 0x540
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x540
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x530
    jal func_000DCC90
    addiu a1, a1, -0x2600
    lui v0, 0x3FC0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x71
    addiu a3, sp, 0x530
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x530
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x520
    jal func_000DCC90
    addiu a1, a1, -0x25D0
    lui v0, 0x4248
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x72
    addiu a3, sp, 0x520
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x520
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x510
    jal func_000DCC90
    addiu a1, a1, -0x25B0
    lui v0, 0x4270
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x73
    addiu a3, sp, 0x510
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x510
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x500
    jal func_000DCC90
    addiu a1, a1, -0x2590
    lui v0, 0x4100
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x74
    addiu a3, sp, 0x500
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x500
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x4F0
    jal func_000DCC90
    addiu a1, a1, -0x2570
    lui v0, 0x4080
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x75
    addiu a3, sp, 0x4F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x4F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x4E0
    jal func_000DCC90
    addiu a1, a1, -0x2550
    lui v0, 0x4220
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x76
    addiu a3, sp, 0x4E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x4E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x4D0
    jal func_000DCC90
    addiu a1, a1, -0x2530
    lui v0, 0x42A0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x77
    addiu a3, sp, 0x4D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x4D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x4C0
    jal func_000DCC90
    addiu a1, a1, -0x2510
    lwc1 $f12, -0x7EA8(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x78
    addiu a3, sp, 0x4C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x4C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x4B0
    jal func_000DCC90
    addiu a1, a1, -0x24F0
    lwc1 $f12, -0x7E20(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x79
    addiu a3, sp, 0x4B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x4B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x4A0
    jal func_000DCC90
    addiu a1, a1, -0x24D0
    lwc1 $f12, -0x7D58(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x7A
    addiu a3, sp, 0x4A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x4A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x490
    jal func_000DCC90
    addiu a1, a1, -0x24B0
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xC3
    addiu a3, sp, 0x490
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x490
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x480
    jal func_000DCC90
    addiu a1, a1, -0x2490
    lui v0, 0x3FC0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xC4
    addiu a3, sp, 0x480
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x480
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x470
    jal func_000DCC90
    addiu a1, a1, -0x2470
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xC5
    addiu a3, sp, 0x470
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x470
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x460
    jal func_000DCC90
    addiu a1, a1, -0x2450
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xC6
    addiu a3, sp, 0x460
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x460
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x450
    jal func_000DCC90
    addiu a1, a1, -0x2430
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xC7
    addiu a3, sp, 0x450
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x450
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x440
    jal func_000DCC90
    addiu a1, a1, -0x2410
    lui v0, 0x3F80
    daddu a1, s1, zero
    mtc1 v0, $f12
    addiu a0, sp, 0x1230
    addiu a2, zero, 0xC8
    addiu a3, sp, 0x440
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2D
    addiu a0, sp, 0x440
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D646C
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x114
    daddu a1, v0, zero
L001D646C:
    jal func_001D7290
    addiu a0, sp, 0x78
    addiu a0, sp, 0x78
    jal func_00182C50
    addiu a1, s2, 0x1028
    addiu a0, sp, 0x78
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x1028(s2)
    addiu a0, sp, 0x430
    jal func_000DCC90
    addiu a1, a1, -0x35D0
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB4
    addiu a3, sp, 0x430
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x430
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x420
    jal func_000DCC90
    addiu a1, a1, -0x35B0
    lwc1 $f12, -0x7D6C(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xBC
    addiu a3, sp, 0x420
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x420
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x410
    jal func_000DCC90
    addiu a1, a1, -0x34B0
    lui v0, 0x4311
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB5
    addiu a3, sp, 0x410
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x410
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x400
    jal func_000DCC90
    addiu a1, a1, -0x3590
    lwc1 $f12, -0x7E44(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xC1
    addiu a3, sp, 0x400
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x400
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x3F0
    jal func_000DCC90
    addiu a1, a1, -0x3570
    lui v0, 0x3FC0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xBD
    addiu a3, sp, 0x3F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x3F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x3E0
    jal func_000DCC90
    addiu a1, a1, -0x27B0
    lui v0, 0x4148
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, sp, 0x3E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x3E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x3D0
    jal func_000DCC90
    addiu a1, a1, -0x2790
    lui v0, 0x40F0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5
    addiu a3, sp, 0x3D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x3D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x3C0
    jal func_000DCC90
    addiu a1, a1, -0x2618
    lui v0, 0x4190
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x8
    addiu a3, sp, 0x3C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x3C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x3B0
    jal func_000DCC90
    addiu a1, a1, -0x2600
    lui v0, 0x3FC0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x71
    addiu a3, sp, 0x3B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x3B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x3A0
    jal func_000DCC90
    addiu a1, a1, -0x25D0
    lui v0, 0x4248
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x72
    addiu a3, sp, 0x3A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x3A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x390
    jal func_000DCC90
    addiu a1, a1, -0x25B0
    lui v0, 0x4270
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x73
    addiu a3, sp, 0x390
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x390
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x380
    jal func_000DCC90
    addiu a1, a1, -0x2590
    lui v0, 0x4100
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x74
    addiu a3, sp, 0x380
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x380
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x370
    jal func_000DCC90
    addiu a1, a1, -0x2570
    lui v0, 0x4080
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x75
    addiu a3, sp, 0x370
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x370
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x360
    jal func_000DCC90
    addiu a1, a1, -0x2550
    lui v0, 0x4220
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x76
    addiu a3, sp, 0x360
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x360
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x350
    jal func_000DCC90
    addiu a1, a1, -0x2530
    lui v0, 0x42A0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x77
    addiu a3, sp, 0x350
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x350
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x340
    jal func_000DCC90
    addiu a1, a1, -0x2510
    lwc1 $f12, -0x7EA8(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x78
    addiu a3, sp, 0x340
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x340
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x330
    jal func_000DCC90
    addiu a1, a1, -0x24F0
    lwc1 $f12, -0x7E20(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x79
    addiu a3, sp, 0x330
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x330
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x320
    jal func_000DCC90
    addiu a1, a1, -0x24D0
    lwc1 $f12, -0x7D58(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x7A
    addiu a3, sp, 0x320
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x320
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x310
    jal func_000DCC90
    addiu a1, a1, -0x24B0
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xC3
    addiu a3, sp, 0x310
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x310
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x300
    jal func_000DCC90
    addiu a1, a1, -0x2490
    lui v0, 0x3FC0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xC4
    addiu a3, sp, 0x300
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x300
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x2F0
    jal func_000DCC90
    addiu a1, a1, -0x2470
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xC5
    addiu a3, sp, 0x2F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x2F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x2E0
    jal func_000DCC90
    addiu a1, a1, -0x2450
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xC6
    addiu a3, sp, 0x2E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x2E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x2D0
    jal func_000DCC90
    addiu a1, a1, -0x2430
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xC7
    addiu a3, sp, 0x2D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x2D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x2C0
    jal func_000DCC90
    addiu a1, a1, -0x2410
    lui v0, 0x3F80
    daddu a1, s1, zero
    mtc1 v0, $f12
    addiu a0, sp, 0x1230
    addiu a2, zero, 0xC8
    addiu a3, sp, 0x2C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2E
    addiu a0, sp, 0x2C0
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D6A9C
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x114
    daddu a1, v0, zero
L001D6A9C:
    jal func_001D7290
    addiu a0, sp, 0x70
    addiu a0, sp, 0x70
    jal func_00182C50
    addiu a1, s2, 0x1010
    addiu a0, sp, 0x70
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x1010(s2)
    addiu a0, sp, 0x2B0
    jal func_000DCC90
    addiu a1, a1, -0x35D0
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB4
    addiu a3, sp, 0x2B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2F
    addiu a0, sp, 0x2B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x2A0
    jal func_000DCC90
    addiu a1, a1, -0x35B0
    lwc1 $f12, -0x7D6C(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xBC
    addiu a3, sp, 0x2A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2F
    addiu a0, sp, 0x2A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x290
    jal func_000DCC90
    addiu a1, a1, -0x34B0
    lui v0, 0x4311
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB5
    addiu a3, sp, 0x290
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2F
    addiu a0, sp, 0x290
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x280
    jal func_000DCC90
    addiu a1, a1, -0x3590
    lwc1 $f12, -0x7E44(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xC1
    addiu a3, sp, 0x280
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2F
    addiu a0, sp, 0x280
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x270
    jal func_000DCC90
    addiu a1, a1, -0x3570
    lui v0, 0x3FC0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xBD
    addiu a3, sp, 0x270
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2F
    addiu a0, sp, 0x270
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x260
    jal func_000DCC90
    addiu a1, a1, -0x27B0
    lui v0, 0x4148
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, sp, 0x260
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2F
    addiu a0, sp, 0x260
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x250
    jal func_000DCC90
    addiu a1, a1, -0x2790
    lui v0, 0x40F0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5
    addiu a3, sp, 0x250
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2F
    addiu a0, sp, 0x250
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x240
    jal func_000DCC90
    addiu a1, a1, -0x2618
    lui v0, 0x4198
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x8
    addiu a3, sp, 0x240
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2F
    addiu a0, sp, 0x240
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x230
    jal func_000DCC90
    addiu a1, a1, -0x25D0
    lui v0, 0x4220
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x72
    addiu a3, sp, 0x230
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2F
    addiu a0, sp, 0x230
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x220
    jal func_000DCC90
    addiu a1, a1, -0x25B0
    lui v0, 0x41F0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x73
    addiu a3, sp, 0x220
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2F
    addiu a0, sp, 0x220
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x210
    jal func_000DCC90
    addiu a1, a1, -0x2590
    lui v0, 0x40C0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x74
    addiu a3, sp, 0x210
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2F
    addiu a0, sp, 0x210
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x200
    jal func_000DCC90
    addiu a1, a1, -0x2570
    lwc1 $f12, -0x7D54(gp)
    daddu a1, s1, zero
    addiu a0, sp, 0x1230
    addiu a2, zero, 0x75
    addiu a3, sp, 0x200
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x2F
    addiu a0, sp, 0x200
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0x28
    beql v0, zero, L001D6DD4
    daddu a1, v0, zero
    daddu a0, v0, zero
    jal func_001670B0
    addiu a1, s2, 0x114
    daddu a1, v0, zero
L001D6DD4:
    jal func_001D7290
    addiu a0, sp, 0x68
    addiu a0, sp, 0x68
    jal func_00182C50
    addiu a1, s2, 0x1018
    addiu a0, sp, 0x68
    jal func_00166F20
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x1018(s2)
    addiu a0, sp, 0x1F0
    jal func_000DCC90
    addiu a1, a1, -0x35D0
    lui v0, 0x3F80
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB4
    addiu a3, sp, 0x1F0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x30
    addiu a0, sp, 0x1F0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1E0
    jal func_000DCC90
    addiu a1, a1, -0x35B0
    lwc1 $f12, -0x7D6C(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xBC
    addiu a3, sp, 0x1E0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x30
    addiu a0, sp, 0x1E0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1D0
    jal func_000DCC90
    addiu a1, a1, -0x34B0
    lui v0, 0x4311
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xB5
    addiu a3, sp, 0x1D0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x30
    addiu a0, sp, 0x1D0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1C0
    jal func_000DCC90
    addiu a1, a1, -0x3590
    lwc1 $f12, -0x7E44(gp)
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0xC1
    addiu a3, sp, 0x1C0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x30
    addiu a0, sp, 0x1C0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1B0
    jal func_000DCC90
    addiu a1, a1, -0x3570
    lui v0, 0x3FC0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0xBD
    addiu a3, sp, 0x1B0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x30
    addiu a0, sp, 0x1B0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x1A0
    jal func_000DCC90
    addiu a1, a1, -0x27B0
    lui v0, 0x4148
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x4
    addiu a3, sp, 0x1A0
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x30
    addiu a0, sp, 0x1A0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x190
    jal func_000DCC90
    addiu a1, a1, -0x2790
    lui v0, 0x40F0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x5
    addiu a3, sp, 0x190
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x30
    addiu a0, sp, 0x190
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x180
    jal func_000DCC90
    addiu a1, a1, -0x2618
    lui v0, 0x4198
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x8
    addiu a3, sp, 0x180
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x30
    addiu a0, sp, 0x180
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x170
    jal func_000DCC90
    addiu a1, a1, -0x25D0
    lui v0, 0x4220
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x72
    addiu a3, sp, 0x170
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x30
    addiu a0, sp, 0x170
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x160
    jal func_000DCC90
    addiu a1, a1, -0x25B0
    lui v0, 0x41F0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x73
    addiu a3, sp, 0x160
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x30
    addiu a0, sp, 0x160
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x150
    jal func_000DCC90
    addiu a1, a1, -0x2590
    lui v0, 0x40C0
    addiu a0, sp, 0x1230
    mtc1 v0, $f12
    daddu a1, s1, zero
    addiu a2, zero, 0x74
    addiu a3, sp, 0x150
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x30
    addiu a0, sp, 0x150
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x140
    jal func_000DCC90
    addiu a1, a1, -0x2570
    lwc1 $f12, -0x7D54(gp)
    daddu a1, s1, zero
    addiu a0, sp, 0x1230
    addiu a2, zero, 0x75
    addiu a3, sp, 0x140
    addiu t0, s2, 0xD68
    jal func_001932B0
    addiu t1, zero, 0x30
    addiu a0, sp, 0x140
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    lw s1, 0x114(s2)
    addiu a0, sp, 0x130
    jal func_000DCC90
    addiu a1, a1, -0x23F0
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    addiu a2, zero, 0x1
    addiu a3, zero, 0x138
    addiu t0, sp, 0x130
    addiu t1, s2, 0xD68
    jal SqTable_ReadBoolToAnyMap
    addiu t2, zero, 0x31
    addiu a0, sp, 0x130
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x120
    jal func_000DCC90
    addiu a1, a1, -0x23D0
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x139
    addiu t0, sp, 0x120
    addiu t1, s2, 0xD68
    jal SqTable_ReadUCharToAnyMap
    addiu t2, zero, 0x31
    addiu a0, sp, 0x120
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x110
    jal func_000DCC90
    addiu a1, a1, -0x23B0
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x13A
    addiu t0, sp, 0x110
    addiu t1, s2, 0xD68
    jal SqTable_ReadUCharToAnyMap
    addiu t2, zero, 0x31
    addiu a0, sp, 0x110
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0x100
    jal func_000DCC90
    addiu a1, a1, -0x2390
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x13B
    addiu t0, sp, 0x100
    addiu t1, s2, 0xD68
    jal SqTable_ReadUCharToAnyMap
    addiu t2, zero, 0x31
    addiu a0, sp, 0x100
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xF0
    jal func_000DCC90
    addiu a1, a1, -0x2370
    addiu a0, sp, 0x1230
    daddu a1, s1, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x13C
    addiu t0, sp, 0xF0
    addiu t1, s2, 0xD68
    jal SqTable_ReadUCharToAnyMap
    addiu t2, zero, 0x31
    addiu a0, sp, 0xF0
    jal func_000D2760
    addiu a1, zero, -0x1
    lui a1, 0x7C
    addiu a0, sp, 0xE0
    jal func_000DCC90
    addiu a1, a1, -0x2350
    daddu a1, s1, zero
    addiu t1, s2, 0xD68
    addiu a0, sp, 0x1230
    daddu a2, zero, zero
    addiu a3, zero, 0x13D
    addiu t0, sp, 0xE0
    jal SqTable_ReadUCharToAnyMap
    addiu t2, zero, 0x31
    addiu a0, sp, 0xE0
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_00307FF0
    daddu a0, s0, zero
    addiu a0, sp, 0x1230
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1370
}
#pragma schedule on

