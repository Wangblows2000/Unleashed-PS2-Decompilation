/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BE0(void);
extern "C" void func_000D6C10(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5230(void);
extern "C" void func_001F5340(void);
extern "C" void ScriptTable_GetFloat(void);
extern "C" void ScriptTable_GetFloatAtKeyKey(void);
extern "C" void func_002A37F0(void);
extern "C" void ScriptTable_GetBoolOrDefault(void);
extern "C" void ScriptTable_GetInt(void);
extern "C" void func_002A46F0(void);
extern "C" void func_002A5690(void);
extern "C" void func_002F61D0(void);
extern "C" void func_002F6A00(void);
extern "C" void func_00517F30(void);
extern "C" void func_00539830(void);
extern "C" void func_00681230(void);
extern "C" void func_006819D8(void);
extern "C" void func_00681AF0(void);
#pragma schedule off
extern "C" asm void CNutsStage_vfunc00(void) {
    addiu sp, sp, -0x220
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    daddu s3, a1, zero
    sq s2, 0x20(sp)
    lui a1, 0x7D
    sq s1, 0x10(sp)
    daddu a0, s3, zero
    addiu a1, a1, 0x1438
    jal func_001F5230
    sq s0, 0x0(sp)
    bnez v0, L002F3E9C
    nop
    lw v0, 0x0(s4)
    bnez v0, L002F3FA0
    nop
L002F3E9C:
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1438
    jal ScriptTable_GetBoolOrDefault
    daddu a3, zero, zero
    lui a2, 0x7D
    sw v0, 0xC(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1448
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7D
    sw v0, 0x10(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1458
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7D
    sw v0, 0x14(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1468
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7D
    sw v0, 0x18(s4)
    mtc1 zero, $f12
    daddu a0, s4, zero
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x1478
    lui a2, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x1C(s4)
    daddu a1, s3, zero
    mtc1 zero, $f12
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x1488
    lui a2, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x20(s4)
    daddu a1, s3, zero
    mtc1 zero, $f12
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x1490
    lui a2, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x24(s4)
    daddu a1, s3, zero
    mtc1 zero, $f12
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x14A0
    lui a2, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x28(s4)
    daddu a1, s3, zero
    addiu a2, a2, 0x14A8
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    sw v0, 0x2C(s4)
    jal func_002F6A00
    addiu a0, s4, 0x10
L002F3FA0:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x14B8
    bnel v0, zero, L002F3FC8
    lw v0, 0x30(s4)
    lw v0, 0x0(s4)
    bnez v0, L002F41D8
    nop
    lw v0, 0x30(s4)
L002F3FC8:
    beqz v0, L002F3FE4
    nop
    beql v0, zero, L002F3FE4
    sw zero, 0x30(s4)
    jal func_000D6C10
    addiu a0, v0, -0x10
    sw zero, 0x30(s4)
L002F3FE4:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x14B8
    beql v0, zero, L002F41D8
    sw zero, 0x38(s4)
    lui a2, 0x7D
    addiu a0, sp, 0x210
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x14B8
    jal SqObject_GetSize
    addiu a0, sp, 0x210
    sw v0, 0x38(s4)
    addiu a0, sp, 0x210
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw s0, 0x38(s4)
    blez s0, L002F41D8
    nop
    sll v0, s0, 5
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x2F
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, 0x69A0
    daddu a2, zero, zero
    jal func_00539830
    addiu a3, zero, 0x20
    sw v0, 0x30(s4)
    b L002F41C8
    daddu s1, zero, zero
L002F4068:
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x14B8
    daddu a3, s1, zero
    addiu t0, t0, 0x1448
    jal func_002A46F0
    sll s0, s1, 5
    lw v1, 0x30(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x14B8
    addu v1, v1, s0
    daddu a3, s1, zero
    sw v0, 0x0(v1)
    lw t1, 0x14(s4)
    jal func_002A46F0
    addiu t0, t0, 0x1458
    lw v1, 0x30(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x14B8
    addu v1, v1, s0
    daddu a3, s1, zero
    sw v0, 0x4(v1)
    lw t1, 0x18(s4)
    jal func_002A46F0
    addiu t0, t0, 0x1468
    lw v1, 0x30(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x14B8
    addu v1, v1, s0
    daddu a3, s1, zero
    sw v0, 0x8(v1)
    lwc1 $f12, 0x1C(s4)
    jal func_002A37F0
    addiu t0, t0, 0x1478
    lw v0, 0x30(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x14B8
    addu v0, v0, s0
    daddu a3, s1, zero
    swc1 $f0, 0xC(v0)
    lwc1 $f12, 0x20(s4)
    jal func_002A37F0
    addiu t0, t0, 0x1488
    lw v0, 0x30(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x14B8
    addu v0, v0, s0
    daddu a3, s1, zero
    swc1 $f0, 0x10(v0)
    lwc1 $f12, 0x24(s4)
    jal func_002A37F0
    addiu t0, t0, 0x1490
    lw v0, 0x30(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x14B8
    addu v0, v0, s0
    daddu a3, s1, zero
    swc1 $f0, 0x14(v0)
    lwc1 $f12, 0x28(s4)
    jal func_002A37F0
    addiu t0, t0, 0x14A0
    lw v0, 0x30(s4)
    addu v0, v0, s0
    swc1 $f0, 0x18(v0)
    lw v0, 0x30(s4)
    jal func_002F6A00
    addu a0, v0, s0
    addiu s1, s1, 0x1
L002F41C8:
    lw v0, 0x38(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F4068
    lw t1, 0x10(s4)
L002F41D8:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x14C8
    bnel v0, zero, L002F4200
    lw v0, 0x34(s4)
    lw v0, 0x0(s4)
    bnez v0, L002F4344
    nop
    lw v0, 0x34(s4)
L002F4200:
    beqz v0, L002F421C
    nop
    beql v0, zero, L002F421C
    sw zero, 0x34(s4)
    jal func_000D6C10
    addiu a0, v0, -0x10
    sw zero, 0x34(s4)
L002F421C:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x14C8
    beql v0, zero, L002F4344
    sw zero, 0x3C(s4)
    lui a2, 0x7D
    addiu a0, sp, 0x200
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x14C8
    jal SqObject_GetSize
    addiu a0, sp, 0x200
    sw v0, 0x3C(s4)
    addiu a0, sp, 0x200
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw s0, 0x3C(s4)
    blez s0, L002F4344
    nop
    sll v0, s0, 3
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x2F
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, 0x6B40
    daddu a2, zero, zero
    jal func_00539830
    addiu a3, zero, 0x8
    sw v0, 0x34(s4)
    b L002F4334
    daddu s1, zero, zero
L002F42A0:
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x14C8
    daddu a3, s1, zero
    addiu t0, t0, 0x14D8
    daddu t1, zero, zero
    jal func_002A46F0
    sll s0, s1, 3
    lw v1, 0x34(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x14C8
    addu v1, v1, s0
    daddu a3, s1, zero
    addiu t0, t0, 0x14E0
    addiu t1, zero, -0x1
    jal func_002A46F0
    sw v0, 0x0(v1)
    lw v1, 0x34(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x14C8
    addu v1, v1, s0
    daddu a3, s1, zero
    addiu t0, t0, 0x14E8
    addiu t1, zero, -0x1
    jal func_002A46F0
    sh v0, 0x4(v1)
    lw v1, 0x34(s4)
    addiu s1, s1, 0x1
    addu v1, v1, s0
    sh v0, 0x6(v1)
L002F4334:
    lw v0, 0x3C(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F42A0
    lui a2, 0x7D
L002F4344:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x14F0
    bnel v0, zero, L002F436C
    lui v0, 0x3F80
    lw v0, 0x0(s4)
    bnez v0, L002F43AC
    nop
    lui v0, 0x3F80
L002F436C:
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    mtc1 v0, $f12
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x14F0
    swc1 $f0, 0x40(s4)
    ori v0, zero, 0xEA60
    mtc1 v0, $f0
    lui a2, 0x7D
    cvt.s.w $f12, $f0
    daddu a0, s4, zero
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x14F8
    swc1 $f0, 0x44(s4)
L002F43AC:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1500
    bnez v0, L002F43D0
    nop
    lw v0, 0x0(s4)
    bnez v0, L002F4424
    nop
L002F43D0:
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1500
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7D
    sw v0, 0x48(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1510
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7D
    sw v0, 0x4C(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1520
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    sw v0, 0x50(s4)
L002F4424:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1530
    bnez v0, L002F4448
    nop
    lw v0, 0x0(s4)
    bnez v0, L002F45A0
    nop
L002F4448:
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1530
    jal ScriptTable_GetBoolOrDefault
    daddu a3, zero, zero
    lui a2, 0x7D
    sw v0, 0x54(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1540
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    sw v0, 0x58(s4)
    lui a2, 0x7D
    lui v0, 0x3F80
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x1550
    lui v0, 0x3F80
    lui a2, 0x7D
    swc1 $f0, 0x5C(s4)
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x1560
    lui a2, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x60(s4)
    daddu a1, s3, zero
    addiu a2, a2, 0x1570
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7D
    sw v0, 0x64(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1580
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7D
    sw v0, 0x68(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1590
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7D
    sw v0, 0x6C(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x15A0
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7D
    sw v0, 0x70(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x15B0
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7D
    sw v0, 0x74(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x15C0
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7D
    sw v0, 0x78(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x15D0
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x7D
    sw v0, 0x7C(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x15E0
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    sw v0, 0x80(s4)
L002F45A0:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x15F0
    bnel v0, zero, L002F45C8
    lw v0, 0x84(s4)
    lw v0, 0x0(s4)
    bnez v0, L002F47F4
    nop
    lw v0, 0x84(s4)
L002F45C8:
    beqz v0, L002F45E4
    nop
    beql v0, zero, L002F45E4
    sw zero, 0x84(s4)
    jal func_000D6C10
    addiu a0, v0, -0x10
    sw zero, 0x84(s4)
L002F45E4:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x15F0
    beqz v0, L002F47F4
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x1F0
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x15F0
    jal SqObject_GetSize
    addiu a0, sp, 0x1F0
    sw v0, 0x90(s4)
    addiu a0, sp, 0x1F0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw s0, 0x90(s4)
    blezl s0, L002F47F4
    sw zero, 0x90(s4)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v0, v0, 3
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x2F
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, 0x6AD0
    daddu a2, zero, zero
    jal func_00539830
    addiu a3, zero, 0x28
    sw v0, 0x84(s4)
    b L002F47E4
    daddu s1, zero, zero
L002F4670:
    lui a2, 0x7D
    addu v0, v0, s1
    daddu a0, s4, zero
    lwc1 $f12, 0x5C(s4)
    daddu a1, s3, zero
    sll s0, v0, 3
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x1550
    lw v0, 0x84(s4)
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addu v0, v0, s0
    swc1 $f0, 0x0(v0)
    lwc1 $f12, 0x60(s4)
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x1560
    lw v0, 0x84(s4)
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addu v0, v0, s0
    swc1 $f0, 0x4(v0)
    lw a3, 0x64(s4)
    jal ScriptTable_GetInt
    addiu a2, a2, 0x1570
    lw v1, 0x84(s4)
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addu v1, v1, s0
    sw v0, 0x8(v1)
    lw a3, 0x68(s4)
    jal ScriptTable_GetInt
    addiu a2, a2, 0x1580
    lw v1, 0x84(s4)
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addu v1, v1, s0
    sw v0, 0xC(v1)
    lw a3, 0x6C(s4)
    jal ScriptTable_GetInt
    addiu a2, a2, 0x1590
    lw v1, 0x84(s4)
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addu v1, v1, s0
    sw v0, 0x10(v1)
    lw a3, 0x70(s4)
    jal ScriptTable_GetInt
    addiu a2, a2, 0x15A0
    lw v1, 0x84(s4)
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addu v1, v1, s0
    sw v0, 0x24(v1)
    lw a3, 0x74(s4)
    jal ScriptTable_GetInt
    addiu a2, a2, 0x15B0
    lw v1, 0x84(s4)
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addu v1, v1, s0
    sw v0, 0x18(v1)
    lw a3, 0x78(s4)
    jal ScriptTable_GetInt
    addiu a2, a2, 0x15C0
    lw v1, 0x84(s4)
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addu v1, v1, s0
    sw v0, 0x1C(v1)
    lw a3, 0x7C(s4)
    jal ScriptTable_GetInt
    addiu a2, a2, 0x15D0
    lw v1, 0x84(s4)
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addu v1, v1, s0
    sw v0, 0x20(v1)
    lw a3, 0x80(s4)
    jal ScriptTable_GetInt
    addiu a2, a2, 0x15E0
    lw v1, 0x84(s4)
    addiu s1, s1, 0x1
    addu v1, v1, s0
    sw v0, 0x24(v1)
L002F47E4:
    lw v0, 0x90(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F4670
    sll v0, s1, 2
L002F47F4:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1600
    bnel v0, zero, L002F481C
    lw v0, 0x88(s4)
    lw v0, 0x0(s4)
    bnez v0, L002F4960
    nop
    lw v0, 0x88(s4)
L002F481C:
    beqz v0, L002F4838
    nop
    beql v0, zero, L002F4838
    sw zero, 0x88(s4)
    jal func_000D6C10
    addiu a0, v0, -0x10
    sw zero, 0x88(s4)
L002F4838:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1600
    beql v0, zero, L002F4960
    sw zero, 0x90(s4)
    lui a2, 0x7D
    addiu a0, sp, 0x1E0
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x1600
    jal SqObject_GetSize
    addiu a0, sp, 0x1E0
    sw v0, 0x90(s4)
    addiu a0, sp, 0x1E0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw s0, 0x90(s4)
    blez s0, L002F4960
    nop
    sll v0, s0, 3
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x2F
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, 0x6B40
    daddu a2, zero, zero
    jal func_00539830
    addiu a3, zero, 0x8
    sw v0, 0x88(s4)
    b L002F4950
    daddu s1, zero, zero
L002F48BC:
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1600
    daddu a3, s1, zero
    addiu t0, t0, 0x14D8
    daddu t1, zero, zero
    jal func_002A46F0
    sll s0, s1, 3
    lw v1, 0x88(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1600
    addu v1, v1, s0
    daddu a3, s1, zero
    addiu t0, t0, 0x14E0
    addiu t1, zero, -0x1
    jal func_002A46F0
    sw v0, 0x0(v1)
    lw v1, 0x88(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1600
    addu v1, v1, s0
    daddu a3, s1, zero
    addiu t0, t0, 0x14E8
    addiu t1, zero, -0x1
    jal func_002A46F0
    sh v0, 0x4(v1)
    lw v1, 0x88(s4)
    addiu s1, s1, 0x1
    addu v1, v1, s0
    sh v0, 0x6(v1)
L002F4950:
    lw v0, 0x90(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F48BC
    lui a2, 0x7D
L002F4960:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1610
    bnez v0, L002F4984
    nop
    lw v0, 0x0(s4)
    bnez v0, L002F49A0
    nop
L002F4984:
    lui a2, 0x7D
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x1610
    swc1 $f0, 0x94(s4)
L002F49A0:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1620
    bnez v0, L002F49C4
    nop
    lw v0, 0x0(s4)
    bnez v0, L002F4A60
    nop
L002F49C4:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1620
    beql v0, zero, L002F4A58
    sw zero, 0x98(s4)
    lui v0, 0x3F80
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x1620
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, a3, 0x1630
    lui v0, 0x3F80
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x98(s4)
    daddu a1, s3, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x1620
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, a3, 0x1638
    lui v0, 0x3F80
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x9C(s4)
    daddu a1, s3, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x1620
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, a3, 0x1640
    b L002F4A60
    swc1 $f0, 0xA0(s4)
L002F4A58:
    sw zero, 0x9C(s4)
    sw zero, 0xA0(s4)
L002F4A60:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1648
    bnez v0, L002F4A84
    nop
    lw v0, 0x0(s4)
    bnez v0, L002F4C30
    nop
L002F4A84:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1648
    beql v0, zero, L002F4C30
    sw zero, 0xA8(s4)
    lui a2, 0x7D
    addiu a0, sp, 0x1D0
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x1648
    jal SqObject_GetSize
    addiu a0, sp, 0x1D0
    sw v0, 0xA8(s4)
    addiu a0, sp, 0x1D0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L002F4C20
    daddu s1, zero, zero
L002F4AD0:
    lui v0, 0x3F00
    addu v1, v1, s1
    lui a2, 0x7D
    sll v1, v1, 2
    lui t0, 0x7D
    addu s0, s4, v1
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1648
    mtc1 v0, $f12
    daddu a3, s1, zero
    addiu t0, t0, 0x1630
    jal func_002A37F0
    sw s1, 0xAC(s0)
    lui v0, 0x3F00
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0xB0(s0)
    daddu a1, s3, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x1648
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1638
    lui v0, 0x3F00
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0xB4(s0)
    daddu a1, s3, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x1648
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1640
    lui v0, 0x3F80
    lui a2, 0x7D
    swc1 $f0, 0xB8(s0)
    lui t0, 0x7D
    sw v0, 0xBC(s0)
    mtc1 v0, $f12
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1648
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1658
    lui v0, 0x3F80
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0xC0(s0)
    daddu a1, s3, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x1648
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1668
    lui a2, 0x7D
    lui t0, 0x7D
    swc1 $f0, 0xC4(s0)
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x1648
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1670
    lui a2, 0x7D
    lui t0, 0x7D
    swc1 $f0, 0xC8(s0)
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x1648
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1678
    addiu a0, s0, 0xC4
    swc1 $f0, 0xCC(s0)
    jal func_00517F30
    daddu a1, a0, zero
    addiu s1, s1, 0x1
L002F4C20:
    lw v0, 0xA8(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F4AD0
    sll v1, s1, 3
L002F4C30:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1680
    bnez v0, L002F4C54
    nop
    lw v0, 0x0(s4)
    bnez v0, L002F4DF4
    nop
L002F4C54:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1680
    beql v0, zero, L002F4DF4
    sw zero, 0x2CC(s4)
    lui a2, 0x7D
    addiu a0, sp, 0x1C0
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x1680
    jal SqObject_GetSize
    addiu a0, sp, 0x1C0
    sw v0, 0x2CC(s4)
    addiu a0, sp, 0x1C0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L002F4DE4
    daddu s1, zero, zero
L002F4CA0:
    lui v0, 0x3F00
    lui a2, 0x7D
    lui t0, 0x7D
    addu s0, s4, v1
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x1680
    daddu a3, s1, zero
    addiu t0, t0, 0x1630
    jal func_002A37F0
    sw s1, 0x2D0(s0)
    lui v0, 0x3F00
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x2D4(s0)
    daddu a1, s3, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x1680
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1638
    lui v0, 0x3F00
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x2D8(s0)
    daddu a1, s3, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x1680
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1640
    lui v0, 0x3F80
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x2DC(s0)
    daddu a1, s3, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x1680
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1690
    lui v0, 0x3F80
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x2E0(s0)
    daddu a1, s3, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x1680
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1668
    lui a2, 0x7D
    lui t0, 0x7D
    swc1 $f0, 0x2E4(s0)
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x1680
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1670
    lui a2, 0x7D
    lui t0, 0x7D
    swc1 $f0, 0x2E8(s0)
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x1680
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1678
    addiu a0, s0, 0x2E4
    swc1 $f0, 0x2EC(s0)
    jal func_00517F30
    daddu a1, a0, zero
    addiu s1, s1, 0x1
L002F4DE4:
    lw v0, 0x2CC(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F4CA0
    sll v1, s1, 5
L002F4DF4:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x16A0
    bnel v0, zero, L002F4E1C
    lw a0, 0x1AC(s4)
    lw v0, 0x0(s4)
    bnez v0, L002F5040
    nop
    lw a0, 0x1AC(s4)
L002F4E1C:
    beqz a0, L002F4E30
    nop
    jal func_000D6C10
    nop
    sw zero, 0x1AC(s4)
L002F4E30:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x16A0
    beql v0, zero, L002F5040
    sw zero, 0x1A8(s4)
    lui a2, 0x7D
    addiu a0, sp, 0x1B0
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x16A0
    jal SqObject_GetSize
    addiu a0, sp, 0x1B0
    sw v0, 0x1A8(s4)
    addiu a0, sp, 0x1B0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v1, 0x1A8(s4)
    sll v0, v1, 3
    addu v0, v0, v1
    jal func_000D6BE0
    sll a0, v0, 2
    sw v0, 0x1AC(s4)
    b L002F5030
    daddu s1, zero, zero
L002F4E94:
    lw v1, 0x1AC(s4)
    addu a0, v0, s1
    lui a2, 0x7D
    sll s0, a0, 2
    lui v0, 0x3F00
    addu v1, v1, s0
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    sw s1, 0x0(v1)
    mtc1 v0, $f12
    addiu a2, a2, 0x16A0
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1630
    lw v1, 0x1AC(s4)
    lui v0, 0x3F00
    mtc1 v0, $f12
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    addiu a2, a2, 0x16A0
    daddu a3, s1, zero
    swc1 $f0, 0x4(v0)
    jal func_002A37F0
    addiu t0, t0, 0x1638
    lw v1, 0x1AC(s4)
    lui v0, 0x3F00
    mtc1 v0, $f12
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    addiu a2, a2, 0x16A0
    daddu a3, s1, zero
    swc1 $f0, 0x8(v0)
    jal func_002A37F0
    addiu t0, t0, 0x1640
    lw v0, 0x1AC(s4)
    lui v1, 0x3F80
    lui a2, 0x7D
    lui t0, 0x7D
    mtc1 v1, $f12
    daddu a0, s4, zero
    addu v0, v0, s0
    daddu a1, s3, zero
    swc1 $f0, 0xC(v0)
    addiu a2, a2, 0x16A0
    lw v0, 0x1AC(s4)
    daddu a3, s1, zero
    addiu t0, t0, 0x1658
    addu v0, v0, s0
    jal func_002A37F0
    sw v1, 0x10(v0)
    lw v1, 0x1AC(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    addiu a2, a2, 0x16A0
    daddu a3, s1, zero
    swc1 $f0, 0x14(v0)
    jal func_002A37F0
    addiu t0, t0, 0x1668
    lw v0, 0x1AC(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addu v0, v0, s0
    addiu a2, a2, 0x16A0
    daddu a3, s1, zero
    addiu t0, t0, 0x1670
    jal func_002A37F0
    swc1 $f0, 0x18(v0)
    lw v0, 0x1AC(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addu v0, v0, s0
    addiu a2, a2, 0x16A0
    daddu a3, s1, zero
    addiu t0, t0, 0x1678
    jal func_002A37F0
    swc1 $f0, 0x1C(v0)
    lw v0, 0x1AC(s4)
    addu v0, v0, s0
    swc1 $f0, 0x20(v0)
    lw v0, 0x1AC(s4)
    addu v0, v0, s0
    addiu a0, v0, 0x18
    jal func_00517F30
    daddu a1, a0, zero
    addiu s1, s1, 0x1
L002F5030:
    lw v0, 0x1A8(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F4E94
    sll v0, s1, 3
L002F5040:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x16B8
    bnel v0, zero, L002F5068
    lw v0, 0x1B4(s4)
    lw v0, 0x0(s4)
    bnez v0, L002F5290
    nop
    lw v0, 0x1B4(s4)
L002F5068:
    beqz v0, L002F5084
    nop
    beql v0, zero, L002F5084
    sw zero, 0x1B4(s4)
    jal func_000D6C10
    addiu a0, v0, -0x10
    sw zero, 0x1B4(s4)
L002F5084:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x16B8
    beql v0, zero, L002F5290
    sw zero, 0x1B0(s4)
    lui a2, 0x7D
    addiu a0, sp, 0x1A0
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x16B8
    jal SqObject_GetSize
    addiu a0, sp, 0x1A0
    sw v0, 0x1B0(s4)
    addiu a0, sp, 0x1A0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw s0, 0x1B0(s4)
    sll v0, s0, 2
    addu v0, v0, s0
    sll v0, v0, 2
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x2F
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, 0x6B90
    daddu a2, zero, zero
    jal func_00539830
    addiu a3, zero, 0x14
    sw v0, 0x1B4(s4)
    b L002F5280
    daddu s2, zero, zero
L002F5108:
    lui a2, 0x7D
    addu v0, v0, s2
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    sll s0, v0, 2
    addiu a2, a2, 0x16B8
    daddu a3, s2, zero
    addiu t0, t0, 0x14D8
    jal func_002A46F0
    daddu t1, zero, zero
    lw v1, 0x1B4(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x16B8
    addu v1, v1, s0
    daddu a3, s2, zero
    addiu t0, t0, 0x16C8
    daddu t1, zero, zero
    jal func_002A46F0
    sw v0, 0x0(v1)
    lw v1, 0x1B4(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addu v1, v1, s0
    addiu a2, a2, 0x16B8
    daddu a3, s2, zero
    addiu t0, t0, 0x16D8
    jal func_002A37F0
    sw v0, 0x4(v1)
    lw v0, 0x1B4(s4)
    daddu s1, zero, zero
    addu v0, v0, s0
    swc1 $f0, 0x10(v0)
L002F51A4:
    lui a1, 0x7D
    addiu a0, sp, 0x70
    addiu a1, a1, 0x16E0
    jal func_00681230
    daddu a2, s1, zero
    lui a2, 0x7D
    addiu a0, sp, 0x190
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x16B8
    addiu a0, sp, 0x180
    addiu a1, sp, 0x190
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    addiu a0, sp, 0x180
    jal func_001F5230
    addiu a1, sp, 0x70
    daddu s5, v0, zero
    addiu a0, sp, 0x180
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x190
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beql s5, zero, L002F5240
    addiu s1, s1, 0x1
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x16B8
    daddu a3, s2, zero
    addiu t0, sp, 0x70
    jal func_002A46F0
    daddu t1, zero, zero
    lw v1, 0x1B4(s4)
    addu v1, s0, v1
    addu v1, v1, s1
    sb v0, 0x8(v1)
    addiu s1, s1, 0x1
L002F5240:
    slti v0, s1, 0x7
    bnez v0, L002F51A4
    nop
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x16B8
    daddu a3, s2, zero
    addiu t0, t0, 0x16F0
    jal func_002A46F0
    addiu t1, zero, -0x1
    lw v1, 0x1B4(s4)
    addiu s2, s2, 0x1
    addu v1, v1, s0
    sb v0, 0xF(v1)
L002F5280:
    lw v0, 0x1B0(s4)
    slt v0, s2, v0
    bnel v0, zero, L002F5108
    sll v0, s2, 2
L002F5290:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1700
    bnez v0, L002F52B4
    nop
    lw v0, 0x0(s4)
    bnez v0, L002F5364
    nop
L002F52B4:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1700
    beql v0, zero, L002F5348
    lwc1 $f0, 0x98(s4)
    lui v0, 0x3F80
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x1700
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, a3, 0x1630
    lui v0, 0x3F80
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x1B8(s4)
    daddu a1, s3, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x1700
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, a3, 0x1638
    lui v0, 0x3F80
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x1BC(s4)
    daddu a1, s3, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x1700
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, a3, 0x1640
    b L002F5364
    swc1 $f0, 0x1C0(s4)
L002F5348:
    swc1 $f0, 0x1B8(s4)
    lwc1 $f0, 0x9C(s4)
    swc1 $f0, 0x1BC(s4)
    lwc1 $f0, 0xA0(s4)
    swc1 $f0, 0x1C0(s4)
    lwc1 $f0, 0xA4(s4)
    swc1 $f0, 0x1C4(s4)
L002F5364:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1720
    bnez v0, L002F5388
    nop
    lw v0, 0x0(s4)
    bnez v0, L002F55B0
    nop
L002F5388:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1720
    beql v0, zero, L002F553C
    lw v0, 0xA8(s4)
    lui a2, 0x7D
    addiu a0, sp, 0x170
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x1720
    jal SqObject_GetSize
    addiu a0, sp, 0x170
    sw v0, 0x1C8(s4)
    addiu a0, sp, 0x170
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L002F5524
    daddu s1, zero, zero
L002F53D4:
    lui v0, 0x3F00
    addu v1, v1, s1
    lui a2, 0x7D
    sll v1, v1, 2
    lui t0, 0x7D
    addu s0, s4, v1
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1720
    mtc1 v0, $f12
    daddu a3, s1, zero
    addiu t0, t0, 0x1630
    jal func_002A37F0
    sw s1, 0x1CC(s0)
    lui v0, 0x3F00
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x1D0(s0)
    daddu a1, s3, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x1720
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1638
    lui v0, 0x3F00
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x1D4(s0)
    daddu a1, s3, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x1720
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1640
    lui v0, 0x3F80
    lui a2, 0x7D
    swc1 $f0, 0x1D8(s0)
    lui t0, 0x7D
    sw v0, 0x1DC(s0)
    mtc1 v0, $f12
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1720
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1658
    lui v0, 0x3F80
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    swc1 $f0, 0x1E0(s0)
    daddu a1, s3, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x1720
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1668
    lui a2, 0x7D
    lui t0, 0x7D
    swc1 $f0, 0x1E4(s0)
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x1720
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1670
    lui a2, 0x7D
    lui t0, 0x7D
    swc1 $f0, 0x1E8(s0)
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x1720
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1678
    swc1 $f0, 0x1EC(s0)
    addiu a0, s0, 0x1E4
    jal func_00517F30
    addiu a1, s0, 0xC4
    addiu s1, s1, 0x1
L002F5524:
    lw v0, 0x1C8(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F53D4
    sll v1, s1, 3
    b L002F55B0
    nop
L002F553C:
    daddu a0, zero, zero
    b L002F55A0
    sw v0, 0x1C8(s4)
L002F5548:
    addu v0, v0, a0
    sll v0, v0, 2
    addiu a0, a0, 0x1
    addu v1, s4, v0
    lw v0, 0xAC(v1)
    sw v0, 0x1CC(v1)
    lwc1 $f3, 0xB0(v1)
    lwc1 $f2, 0xB4(v1)
    lwc1 $f1, 0xB8(v1)
    lwc1 $f0, 0xBC(v1)
    swc1 $f3, 0x1D0(v1)
    swc1 $f2, 0x1D4(v1)
    swc1 $f1, 0x1D8(v1)
    swc1 $f0, 0x1DC(v1)
    lwc1 $f0, 0xC0(v1)
    swc1 $f0, 0x1E0(v1)
    lwc1 $f2, 0xC4(v1)
    lwc1 $f1, 0xC8(v1)
    lwc1 $f0, 0xCC(v1)
    swc1 $f2, 0x1E4(v1)
    swc1 $f1, 0x1E8(v1)
    swc1 $f0, 0x1EC(v1)
L002F55A0:
    lw v0, 0xA8(s4)
    slt v0, a0, v0
    bnel v0, zero, L002F5548
    sll v0, a0, 3
L002F55B0:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1740
    bnel v0, zero, L002F55D8
    lw v0, 0x3B0(s4)
    lw v0, 0x0(s4)
    bnez v0, L002F56FC
    nop
    lw v0, 0x3B0(s4)
L002F55D8:
    beqz v0, L002F55F4
    nop
    beql v0, zero, L002F55F4
    sw zero, 0x3B0(s4)
    jal func_000D6C10
    addiu a0, v0, -0x10
    sw zero, 0x3B0(s4)
L002F55F4:
    lui a1, 0x7D
    daddu a0, s3, zero
    addiu a1, a1, 0x1740
    jal func_001F5230
    sw zero, 0x3B4(s4)
    beqz v0, L002F56FC
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x160
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x1740
    jal SqObject_GetSize
    addiu a0, sp, 0x160
    sw v0, 0x3B4(s4)
    addiu a0, sp, 0x160
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw s0, 0x3B4(s4)
    sll v0, s0, 3
    addu v0, v0, s0
    sll v0, v0, 2
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x2F
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, 0x6190
    daddu a2, zero, zero
    jal func_00539830
    addiu a3, zero, 0x24
    sw v0, 0x3B0(s4)
    b L002F56EC
    daddu s1, zero, zero
L002F567C:
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1740
    daddu a3, s1, zero
    addiu t0, t0, 0x1758
    jal func_002A5690
    daddu t1, zero, zero
    daddu a1, v0, zero
    sll v0, s1, 3
    addu v1, v0, s1
    lw v0, 0x3B0(s4)
    sll s0, v1, 2
    jal func_002F61D0
    addu a0, v0, s0
    lwc1 $f12, 0x94(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1740
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1760
    lw v0, 0x3B0(s4)
    addiu s1, s1, 0x1
    addu v0, v0, s0
    swc1 $f0, 0x20(v0)
L002F56EC:
    lw v0, 0x3B4(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F567C
    lui a2, 0x7D
L002F56FC:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1770
    bnel v0, zero, L002F5724
    lw a0, 0x3B8(s4)
    lw v0, 0x0(s4)
    bnez v0, L002F5858
    nop
    lw a0, 0x3B8(s4)
L002F5724:
    beqz a0, L002F5738
    nop
    jal func_000D6C10
    nop
    sw zero, 0x3B8(s4)
L002F5738:
    lui a1, 0x7D
    daddu a0, s3, zero
    addiu a1, a1, 0x1770
    jal func_001F5230
    sw zero, 0x3BC(s4)
    beqz v0, L002F5858
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x150
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x1770
    jal SqObject_GetSize
    addiu a0, sp, 0x150
    sw v0, 0x3BC(s4)
    addiu a0, sp, 0x150
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v0, 0x3BC(s4)
    jal func_000D6BE0
    sll a0, v0, 5
    sw v0, 0x3B8(s4)
    b L002F5848
    daddu s1, zero, zero
L002F5798:
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1770
    daddu a3, s1, zero
    addiu t0, t0, 0x1758
    jal func_002A5690
    daddu t1, zero, zero
    daddu a1, v0, zero
    sll s0, s1, 5
    lw v0, 0x3B8(s4)
    jal func_002F61D0
    addu a0, v0, s0
    lw v0, 0x3B8(s4)
    jal func_00681AF0
    addu a0, v0, s0
    lw v1, 0x3B8(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1770
    addu v1, v1, s0
    daddu a3, s1, zero
    addiu t0, t0, 0x1780
    addiu t1, zero, 0xFF
    jal func_002A46F0
    sh v0, 0x1A(v1)
    lw v1, 0x3B8(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1770
    addu v1, v1, s0
    daddu a3, s1, zero
    addiu t0, t0, 0x1788
    addiu t1, zero, 0xFF
    jal func_002A46F0
    sh v0, 0x1C(v1)
    lw v1, 0x3B8(s4)
    addiu s1, s1, 0x1
    addu v1, v1, s0
    sh v0, 0x1E(v1)
L002F5848:
    lw v0, 0x3BC(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F5798
    lui a2, 0x7D
L002F5858:
    lui a1, 0x7D
    sw zero, 0x3C0(s4)
    daddu a0, s3, zero
    addiu a1, a1, 0x1790
    jal func_001F5230
    sw zero, 0x3F0(s4)
    bnel v0, zero, L002F5888
    lw v0, 0x3E8(s4)
    lw v0, 0x0(s4)
    bnez v0, L002F59CC
    nop
    lw v0, 0x3E8(s4)
L002F5888:
    beqz v0, L002F58A4
    nop
    beql v0, zero, L002F58A4
    sw zero, 0x3E8(s4)
    jal func_000D6C10
    addiu a0, v0, -0x10
    sw zero, 0x3E8(s4)
L002F58A4:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1790
    beql v0, zero, L002F59CC
    sw zero, 0x3F0(s4)
    lui a2, 0x7D
    addiu a0, sp, 0x140
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x1790
    jal SqObject_GetSize
    addiu a0, sp, 0x140
    sw v0, 0x3F0(s4)
    addiu a0, sp, 0x140
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw s0, 0x3F0(s4)
    blez s0, L002F59CC
    nop
    sll v0, s0, 3
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x2F
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, 0x6B40
    daddu a2, zero, zero
    jal func_00539830
    addiu a3, zero, 0x8
    sw v0, 0x3E8(s4)
    b L002F59BC
    daddu s1, zero, zero
L002F5928:
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1790
    daddu a3, s1, zero
    addiu t0, t0, 0x14D8
    daddu t1, zero, zero
    jal func_002A46F0
    sll s0, s1, 3
    lw v1, 0x3E8(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1790
    addu v1, v1, s0
    daddu a3, s1, zero
    addiu t0, t0, 0x14E0
    addiu t1, zero, -0x1
    jal func_002A46F0
    sw v0, 0x0(v1)
    lw v1, 0x3E8(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1790
    addu v1, v1, s0
    daddu a3, s1, zero
    addiu t0, t0, 0x14E8
    addiu t1, zero, -0x1
    jal func_002A46F0
    sh v0, 0x4(v1)
    lw v1, 0x3E8(s4)
    addiu s1, s1, 0x1
    addu v1, v1, s0
    sh v0, 0x6(v1)
L002F59BC:
    lw v0, 0x3F0(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F5928
    lui a2, 0x7D
L002F59CC:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x17A0
    bnel v0, zero, L002F59F4
    lw v0, 0x3F4(s4)
    lw v0, 0x0(s4)
    bnez v0, L002F5AD8
    nop
    lw v0, 0x3F4(s4)
L002F59F4:
    beqz v0, L002F5A10
    nop
    beql v0, zero, L002F5A10
    sw zero, 0x3F4(s4)
    jal func_000D6C10
    addiu a0, v0, -0x10
    sw zero, 0x3F4(s4)
L002F5A10:
    lui a1, 0x7D
    daddu a0, s3, zero
    addiu a1, a1, 0x17A0
    jal func_001F5230
    sw zero, 0x3F8(s4)
    beqz v0, L002F5AD8
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x130
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x17A0
    jal SqObject_GetSize
    addiu a0, sp, 0x130
    sw v0, 0x3F8(s4)
    addiu a0, sp, 0x130
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw s0, 0x3F8(s4)
    sll v0, s0, 5
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x2F
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, 0x61C0
    daddu a2, zero, zero
    jal func_00539830
    addiu a3, zero, 0x20
    sw v0, 0x3F4(s4)
    b L002F5AC8
    daddu s0, zero, zero
L002F5A90:
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x17A0
    daddu a3, s0, zero
    addiu t0, t0, 0x1758
    jal func_002A5690
    daddu t1, zero, zero
    daddu a1, v0, zero
    sll v1, s0, 5
    lw v0, 0x3F4(s4)
    jal func_002F61D0
    addu a0, v0, v1
    addiu s0, s0, 0x1
L002F5AC8:
    lw v0, 0x3F8(s4)
    slt v0, s0, v0
    bnel v0, zero, L002F5A90
    lui a2, 0x7D
L002F5AD8:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x17A8
    bnel v0, zero, L002F5B00
    lw v0, 0x3FC(s4)
    lw v0, 0x0(s4)
    bnez v0, L002F5BE4
    nop
    lw v0, 0x3FC(s4)
L002F5B00:
    beqz v0, L002F5B1C
    nop
    beql v0, zero, L002F5B1C
    sw zero, 0x3FC(s4)
    jal func_000D6C10
    addiu a0, v0, -0x10
    sw zero, 0x3FC(s4)
L002F5B1C:
    lui a1, 0x7D
    daddu a0, s3, zero
    addiu a1, a1, 0x17A8
    jal func_001F5230
    sw zero, 0x400(s4)
    beqz v0, L002F5BE4
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x120
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x17A8
    jal SqObject_GetSize
    addiu a0, sp, 0x120
    sw v0, 0x400(s4)
    addiu a0, sp, 0x120
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw s0, 0x400(s4)
    sll v0, s0, 5
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x2F
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, 0x61C0
    daddu a2, zero, zero
    jal func_00539830
    addiu a3, zero, 0x20
    sw v0, 0x3FC(s4)
    b L002F5BD4
    daddu s0, zero, zero
L002F5B9C:
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x17A8
    daddu a3, s0, zero
    addiu t0, t0, 0x1758
    jal func_002A5690
    daddu t1, zero, zero
    daddu a1, v0, zero
    sll v1, s0, 5
    lw v0, 0x3FC(s4)
    jal func_002F61D0
    addu a0, v0, v1
    addiu s0, s0, 0x1
L002F5BD4:
    lw v0, 0x400(s4)
    slt v0, s0, v0
    bnel v0, zero, L002F5B9C
    lui a2, 0x7D
L002F5BE4:
    lui a1, 0x7D
    sw zero, 0x404(s4)
    daddu a0, s3, zero
    addiu a1, a1, 0x17B0
    jal func_001F5230
    sw zero, 0x430(s4)
    bnel v0, zero, L002F5C14
    lw v0, 0x42C(s4)
    lw v0, 0x0(s4)
    bnez v0, L002F5D28
    nop
    lw v0, 0x42C(s4)
L002F5C14:
    beqz v0, L002F5C30
    nop
    beql v0, zero, L002F5C30
    sw zero, 0x42C(s4)
    jal func_000D6C10
    addiu a0, v0, -0x10
    sw zero, 0x42C(s4)
L002F5C30:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x17B0
    beql v0, zero, L002F5D28
    sw zero, 0x430(s4)
    lui a2, 0x7D
    addiu a0, sp, 0x110
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x17B0
    jal SqObject_GetSize
    addiu a0, sp, 0x110
    sw v0, 0x430(s4)
    addiu a0, sp, 0x110
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw s0, 0x430(s4)
    blez s0, L002F5D28
    nop
    sll v0, s0, 3
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x2F
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, 0x6B40
    daddu a2, zero, zero
    jal func_00539830
    addiu a3, zero, 0x8
    sw v0, 0x42C(s4)
    b L002F5D18
    daddu s1, zero, zero
L002F5CB4:
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x17B0
    daddu a3, s1, zero
    addiu t0, t0, 0x14D8
    daddu t1, zero, zero
    jal func_002A46F0
    sll s0, s1, 3
    lw v1, 0x42C(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x17B0
    addu v1, v1, s0
    daddu a3, s1, zero
    addiu t0, t0, 0x14E0
    addiu t1, zero, -0x1
    jal func_002A46F0
    sw v0, 0x0(v1)
    lw v1, 0x42C(s4)
    addiu s1, s1, 0x1
    addu v1, v1, s0
    sh v0, 0x4(v1)
L002F5D18:
    lw v0, 0x430(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F5CB4
    lui a2, 0x7D
L002F5D28:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x17C0
    bnez v0, L002F5D4C
    nop
    lw v0, 0x0(s4)
    bnez v0, L002F5DA4
    nop
L002F5D4C:
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x17C0
    jal ScriptTable_GetBoolOrDefault
    daddu a3, zero, zero
    sw v0, 0x444(s4)
    lui a2, 0x7D
    lui v0, 0x3F00
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x17D0
    lwc1 $f12, -0x7E24(gp)
    lui a2, 0x7D
    swc1 $f0, 0x448(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x17E0
    swc1 $f0, 0x44C(s4)
L002F5DA4:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x17F0
    bnel v0, zero, L002F5DCC
    lw v0, 0x454(s4)
    lw v0, 0x0(s4)
    bnez v0, L002F5FC4
    nop
    lw v0, 0x454(s4)
L002F5DCC:
    beqz v0, L002F5DE8
    nop
    beql v0, zero, L002F5DE8
    sw zero, 0x454(s4)
    jal func_000D6C10
    addiu a0, v0, -0x10
    sw zero, 0x454(s4)
L002F5DE8:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x17F0
    beqz v0, L002F5FC4
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x100
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x17F0
    jal SqObject_GetSize
    addiu a0, sp, 0x100
    sw v0, 0x450(s4)
    addiu a0, sp, 0x100
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw s0, 0x450(s4)
    sll v0, s0, 1
    addu v0, v0, s0
    sll v0, v0, 2
    addu v0, v0, s0
    sll v0, v0, 2
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x2F
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, 0x3B90
    daddu a2, zero, zero
    jal func_00539830
    addiu a3, zero, 0x34
    sw v0, 0x454(s4)
    b L002F5FB4
    daddu s1, zero, zero
L002F5E74:
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x17F0
    daddu a3, s1, zero
    addiu t0, t0, 0x1758
    jal func_002A5690
    daddu t1, zero, zero
    daddu a1, v0, zero
    sll v0, s1, 1
    addu v1, v0, s1
    sll v1, v1, 2
    lw v0, 0x454(s4)
    addu v1, v1, s1
    sll s0, v1, 2
    jal func_006819D8
    addu a0, v0, s0
    lwc1 $f12, -0x7EF8(gp)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x17F0
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1800
    lw v0, 0x454(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    lwc1 $f12, -0x7EE4(gp)
    daddu a1, s3, zero
    addu v0, v0, s0
    addiu a2, a2, 0x17F0
    daddu a3, s1, zero
    addiu t0, t0, 0x1808
    jal func_002A37F0
    swc1 $f0, 0x20(v0)
    lw v1, 0x454(s4)
    lui v0, 0x3F00
    mtc1 v0, $f12
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    addiu a2, a2, 0x17F0
    daddu a3, s1, zero
    swc1 $f0, 0x24(v0)
    jal func_002A37F0
    addiu t0, t0, 0x1810
    lw v1, 0x454(s4)
    lui v0, 0x3F00
    mtc1 v0, $f12
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    addiu a2, a2, 0x17F0
    daddu a3, s1, zero
    swc1 $f0, 0x28(v0)
    jal func_002A37F0
    addiu t0, t0, 0x1820
    lw v0, 0x454(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x17F0
    addu v0, v0, s0
    daddu a3, s1, zero
    addiu t0, t0, 0x1830
    addiu t1, zero, 0x20
    jal func_002A46F0
    swc1 $f0, 0x2C(v0)
    lw v1, 0x454(s4)
    addiu s1, s1, 0x1
    addu v1, v1, s0
    sw v0, 0x30(v1)
L002F5FB4:
    lw v0, 0x450(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F5E74
    lui a2, 0x7D
L002F5FC4:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1838
    beql v0, zero, L002F60B0
    ld ra, 0x60(sp)
    lw a0, 0x45C(s4)
    beqz a0, L002F5FF4
    nop
    jal func_000D6C10
    nop
    sw zero, 0x45C(s4)
L002F5FF4:
    lui a2, 0x7D
    addiu a0, sp, 0xF0
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x1838
    jal SqObject_GetSize
    addiu a0, sp, 0xF0
    sw v0, 0x458(s4)
    addiu a0, sp, 0xF0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v0, 0x458(s4)
    jal func_000D6BE0
    sll a0, v0, 3
    sw v0, 0x45C(s4)
    b L002F609C
    daddu s1, zero, zero
L002F6038:
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1838
    daddu a3, s1, zero
    addiu t0, t0, 0x1848
    daddu t1, zero, zero
    jal func_002A46F0
    sll s0, s1, 3
    lw v1, 0x45C(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addu v1, v1, s0
    addiu a2, a2, 0x1838
    daddu a3, s1, zero
    addiu t0, t0, 0x1850
    jal func_002A37F0
    sw v0, 0x0(v1)
    lw v1, 0x45C(s4)
    addiu s1, s1, 0x1
    addu v1, v1, s0
    swc1 $f0, 0x4(v1)
L002F609C:
    lw v1, 0x458(s4)
    slt v1, s1, v1
    bnel v1, zero, L002F6038
    lui a2, 0x7D
    ld ra, 0x60(sp)
L002F60B0:
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x220
}
#pragma schedule on
/* CNutsStage_vfunc00 was func_002F3E50 (address 0x002F3E50); evidence: analysis/naming/names.csv */
