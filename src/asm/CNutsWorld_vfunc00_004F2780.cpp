/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SqObject_GetSize(void);
extern "C" void func_001F5230(void);
extern "C" void func_001F5340(void);
extern "C" void ScriptTable_GetFloat(void);
extern "C" void ScriptTable_GetFloatAtKeyKey(void);
extern "C" void func_002A37F0(void);
extern "C" void ScriptTable_GetBoolOrDefault(void);
extern "C" void ScriptTable_GetInt(void);
extern "C" void func_00517F30(void);
#pragma schedule off
extern "C" asm void CNutsWorld_vfunc00(void) {
    addiu sp, sp, -0x80
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    daddu s0, a1, zero
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x4A40
    bnez v0, L004F27C4
    nop
    lw v0, 0x0(s1)
    bnez v0, L004F28C0
    nop
L004F27C4:
    lui a2, 0x81
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x4A40
    jal ScriptTable_GetBoolOrDefault
    daddu a3, zero, zero
    lui a2, 0x81
    sw v0, 0xC(s1)
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x4A50
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x81
    sw v0, 0x10(s1)
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x4A60
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x81
    sw v0, 0x14(s1)
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x4A70
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x81
    sw v0, 0x18(s1)
    mtc1 zero, $f12
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x4A80
    lui a2, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x1C(s1)
    daddu a1, s0, zero
    mtc1 zero, $f12
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x4A90
    lui a2, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x20(s1)
    daddu a1, s0, zero
    mtc1 zero, $f12
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x4A98
    lui a2, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x24(s1)
    daddu a1, s0, zero
    mtc1 zero, $f12
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x4AA8
    lui a2, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x28(s1)
    daddu a1, s0, zero
    addiu a2, a2, 0x4AB0
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    sw v0, 0x2C(s1)
L004F28C0:
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x4AC0
    bnel v0, zero, L004F28E8
    lui v0, 0x3F80
    lw v0, 0x0(s1)
    bnez v0, L004F2928
    nop
    lui v0, 0x3F80
L004F28E8:
    lui a2, 0x81
    daddu a0, s1, zero
    daddu a1, s0, zero
    mtc1 v0, $f12
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x4AC0
    swc1 $f0, 0x30(s1)
    ori v0, zero, 0xEA60
    mtc1 v0, $f0
    lui a2, 0x81
    cvt.s.w $f12, $f0
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x4AC8
    swc1 $f0, 0x34(s1)
L004F2928:
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x4AD0
    bnez v0, L004F294C
    nop
    lw v0, 0x0(s1)
    bnez v0, L004F29A0
    nop
L004F294C:
    lui a2, 0x81
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x4AD0
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x81
    sw v0, 0x38(s1)
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x4AE0
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x81
    sw v0, 0x3C(s1)
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x4AF0
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    sw v0, 0x40(s1)
L004F29A0:
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x4B00
    bnez v0, L004F29C4
    nop
    lw v0, 0x0(s1)
    bnez v0, L004F2A60
    nop
L004F29C4:
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x4B00
    beql v0, zero, L004F2A58
    sw zero, 0x44(s1)
    lui v0, 0x3F80
    lui a2, 0x81
    lui a3, 0x81
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    addiu a2, a2, 0x4B00
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, a3, 0x4B10
    lui v0, 0x3F80
    lui a2, 0x81
    lui a3, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x44(s1)
    daddu a1, s0, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4B00
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, a3, 0x4B18
    lui v0, 0x3F80
    lui a2, 0x81
    lui a3, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x48(s1)
    daddu a1, s0, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4B00
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, a3, 0x4B20
    b L004F2A60
    swc1 $f0, 0x4C(s1)
L004F2A58:
    sw zero, 0x48(s1)
    sw zero, 0x4C(s1)
L004F2A60:
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x4B28
    bnez v0, L004F2A84
    nop
    lw v0, 0x0(s1)
    bnez v0, L004F2C30
    nop
L004F2A84:
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x4B28
    beql v0, zero, L004F2C30
    sw zero, 0x54(s1)
    lui a2, 0x81
    addiu a0, sp, 0x70
    daddu a1, s0, zero
    jal func_001F5340
    addiu a2, a2, 0x4B28
    jal SqObject_GetSize
    addiu a0, sp, 0x70
    sw v0, 0x54(s1)
    addiu a0, sp, 0x70
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L004F2C20
    daddu s3, zero, zero
L004F2AD0:
    lui v0, 0x3F00
    addu v1, v1, s3
    lui a2, 0x81
    sll v1, v1, 2
    lui t0, 0x81
    addu s2, s1, v1
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x4B28
    mtc1 v0, $f12
    daddu a3, s3, zero
    addiu t0, t0, 0x4B10
    jal func_002A37F0
    sw s3, 0x58(s2)
    lui v0, 0x3F00
    lui a2, 0x81
    lui t0, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x5C(s2)
    daddu a1, s0, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4B28
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B18
    lui v0, 0x3F00
    lui a2, 0x81
    lui t0, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x60(s2)
    daddu a1, s0, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4B28
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B20
    lui v0, 0x3F80
    lui a2, 0x81
    swc1 $f0, 0x64(s2)
    lui t0, 0x81
    sw v0, 0x68(s2)
    mtc1 v0, $f12
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x4B28
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B38
    lui v0, 0x3F80
    lui a2, 0x81
    lui t0, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x6C(s2)
    daddu a1, s0, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4B28
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B48
    lui a2, 0x81
    lui t0, 0x81
    swc1 $f0, 0x70(s2)
    daddu a0, s1, zero
    mtc1 zero, $f12
    daddu a1, s0, zero
    addiu a2, a2, 0x4B28
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B50
    lui a2, 0x81
    lui t0, 0x81
    swc1 $f0, 0x74(s2)
    daddu a0, s1, zero
    mtc1 zero, $f12
    daddu a1, s0, zero
    addiu a2, a2, 0x4B28
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B58
    addiu a0, s2, 0x70
    swc1 $f0, 0x78(s2)
    jal func_00517F30
    daddu a1, a0, zero
    addiu s3, s3, 0x1
L004F2C20:
    lw v0, 0x54(s1)
    slt v0, s3, v0
    bnel v0, zero, L004F2AD0
    sll v1, s3, 3
L004F2C30:
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x4B60
    bnez v0, L004F2C54
    nop
    lw v0, 0x0(s1)
    bnez v0, L004F2DF4
    nop
L004F2C54:
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x4B60
    beql v0, zero, L004F2DF4
    sw zero, 0x164(s1)
    lui a2, 0x81
    addiu a0, sp, 0x60
    daddu a1, s0, zero
    jal func_001F5340
    addiu a2, a2, 0x4B60
    jal SqObject_GetSize
    addiu a0, sp, 0x60
    sw v0, 0x164(s1)
    addiu a0, sp, 0x60
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L004F2DE4
    daddu s3, zero, zero
L004F2CA0:
    lui v0, 0x3F00
    lui a2, 0x81
    lui t0, 0x81
    addu s2, s1, v1
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    addiu a2, a2, 0x4B60
    daddu a3, s3, zero
    addiu t0, t0, 0x4B10
    jal func_002A37F0
    sw s3, 0x168(s2)
    lui v0, 0x3F00
    lui a2, 0x81
    lui t0, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x16C(s2)
    daddu a1, s0, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4B60
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B18
    lui v0, 0x3F00
    lui a2, 0x81
    lui t0, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x170(s2)
    daddu a1, s0, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4B60
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B20
    lui v0, 0x3F80
    lui a2, 0x81
    lui t0, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x174(s2)
    daddu a1, s0, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4B60
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B70
    lui v0, 0x3F80
    lui a2, 0x81
    lui t0, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x178(s2)
    daddu a1, s0, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4B60
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B48
    lui a2, 0x81
    lui t0, 0x81
    swc1 $f0, 0x17C(s2)
    daddu a0, s1, zero
    mtc1 zero, $f12
    daddu a1, s0, zero
    addiu a2, a2, 0x4B60
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B50
    lui a2, 0x81
    lui t0, 0x81
    swc1 $f0, 0x180(s2)
    daddu a0, s1, zero
    mtc1 zero, $f12
    daddu a1, s0, zero
    addiu a2, a2, 0x4B60
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B58
    addiu a0, s2, 0x17C
    swc1 $f0, 0x184(s2)
    jal func_00517F30
    daddu a1, a0, zero
    addiu s3, s3, 0x1
L004F2DE4:
    lw v0, 0x164(s1)
    slt v0, s3, v0
    bnel v0, zero, L004F2CA0
    sll v1, s3, 5
L004F2DF4:
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x4B80
    bnez v0, L004F2E18
    nop
    lw v0, 0x0(s1)
    bnez v0, L004F2EC8
    nop
L004F2E18:
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x4B80
    beql v0, zero, L004F2EAC
    lwc1 $f0, 0x44(s1)
    lui v0, 0x3F80
    lui a2, 0x81
    lui a3, 0x81
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    addiu a2, a2, 0x4B80
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, a3, 0x4B10
    lui v0, 0x3F80
    lui a2, 0x81
    lui a3, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x248(s1)
    daddu a1, s0, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4B80
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, a3, 0x4B18
    lui v0, 0x3F80
    lui a2, 0x81
    lui a3, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x24C(s1)
    daddu a1, s0, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4B80
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, a3, 0x4B20
    b L004F2EC8
    swc1 $f0, 0x250(s1)
L004F2EAC:
    swc1 $f0, 0x248(s1)
    lwc1 $f0, 0x48(s1)
    swc1 $f0, 0x24C(s1)
    lwc1 $f0, 0x4C(s1)
    swc1 $f0, 0x250(s1)
    lwc1 $f0, 0x50(s1)
    swc1 $f0, 0x254(s1)
L004F2EC8:
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x4BA0
    bnez v0, L004F2EEC
    nop
    lw v0, 0x0(s1)
    bnez v0, L004F3114
    nop
L004F2EEC:
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x4BA0
    beql v0, zero, L004F30A0
    lw v0, 0x54(s1)
    lui a2, 0x81
    addiu a0, sp, 0x50
    daddu a1, s0, zero
    jal func_001F5340
    addiu a2, a2, 0x4BA0
    jal SqObject_GetSize
    addiu a0, sp, 0x50
    sw v0, 0x258(s1)
    addiu a0, sp, 0x50
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L004F3088
    daddu s3, zero, zero
L004F2F38:
    lui v0, 0x3F00
    addu v1, v1, s3
    lui a2, 0x81
    sll v1, v1, 2
    lui t0, 0x81
    addu s2, s1, v1
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x4BA0
    mtc1 v0, $f12
    daddu a3, s3, zero
    addiu t0, t0, 0x4B10
    jal func_002A37F0
    sw s3, 0x25C(s2)
    lui v0, 0x3F00
    lui a2, 0x81
    lui t0, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x260(s2)
    daddu a1, s0, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4BA0
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B18
    lui v0, 0x3F00
    lui a2, 0x81
    lui t0, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x264(s2)
    daddu a1, s0, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4BA0
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B20
    lui v0, 0x3F80
    lui a2, 0x81
    swc1 $f0, 0x268(s2)
    lui t0, 0x81
    sw v0, 0x26C(s2)
    mtc1 v0, $f12
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x4BA0
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B38
    lui v0, 0x3F80
    lui a2, 0x81
    lui t0, 0x81
    daddu a0, s1, zero
    swc1 $f0, 0x270(s2)
    daddu a1, s0, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4BA0
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B48
    lui a2, 0x81
    lui t0, 0x81
    swc1 $f0, 0x274(s2)
    daddu a0, s1, zero
    mtc1 zero, $f12
    daddu a1, s0, zero
    addiu a2, a2, 0x4BA0
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B50
    lui a2, 0x81
    lui t0, 0x81
    swc1 $f0, 0x278(s2)
    daddu a0, s1, zero
    mtc1 zero, $f12
    daddu a1, s0, zero
    addiu a2, a2, 0x4BA0
    daddu a3, s3, zero
    jal func_002A37F0
    addiu t0, t0, 0x4B58
    swc1 $f0, 0x27C(s2)
    addiu a0, s2, 0x274
    jal func_00517F30
    addiu a1, s2, 0x70
    addiu s3, s3, 0x1
L004F3088:
    lw v0, 0x258(s1)
    slt v0, s3, v0
    bnel v0, zero, L004F2F38
    sll v1, s3, 3
    b L004F3114
    nop
L004F30A0:
    daddu a0, zero, zero
    b L004F3104
    sw v0, 0x258(s1)
L004F30AC:
    addu v0, v0, a0
    sll v0, v0, 2
    addiu a0, a0, 0x1
    addu v1, s1, v0
    lw v0, 0x58(v1)
    sw v0, 0x25C(v1)
    lwc1 $f3, 0x5C(v1)
    lwc1 $f2, 0x60(v1)
    lwc1 $f1, 0x64(v1)
    lwc1 $f0, 0x68(v1)
    swc1 $f3, 0x260(v1)
    swc1 $f2, 0x264(v1)
    swc1 $f1, 0x268(v1)
    swc1 $f0, 0x26C(v1)
    lwc1 $f0, 0x6C(v1)
    swc1 $f0, 0x270(v1)
    lwc1 $f2, 0x70(v1)
    lwc1 $f1, 0x74(v1)
    lwc1 $f0, 0x78(v1)
    swc1 $f2, 0x274(v1)
    swc1 $f1, 0x278(v1)
    swc1 $f0, 0x27C(v1)
L004F3104:
    lw v0, 0x54(s1)
    slt v0, a0, v0
    bnel v0, zero, L004F30AC
    sll v0, a0, 3
L004F3114:
    lui a1, 0x81
    daddu a0, s0, zero
    jal func_001F5230
    addiu a1, a1, 0x4BB8
    bnez v0, L004F3138
    nop
    lw v1, 0x0(s1)
    bnel v1, zero, L004F31D4
    ld ra, 0x40(sp)
L004F3138:
    lui a2, 0x81
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x4BB8
    jal ScriptTable_GetBoolOrDefault
    daddu a3, zero, zero
    lui a2, 0x81
    sw v0, 0x35C(s1)
    daddu a0, s1, zero
    daddu a1, s0, zero
    addiu a2, a2, 0x4BC8
    jal ScriptTable_GetInt
    addiu a3, zero, 0x1
    sw v0, 0x360(s1)
    lui a2, 0x81
    lui v0, 0x3F80
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x4BD8
    lui v0, 0x3F80
    lui a2, 0x81
    swc1 $f0, 0x364(s1)
    daddu a0, s1, zero
    mtc1 v0, $f12
    daddu a1, s0, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, 0x4BE8
    lui v0, 0x4300
    lui a2, 0x81
    daddu a1, s0, zero
    daddu a0, s1, zero
    mtc1 v0, $f12
    addiu a2, a2, 0x4BF8
    jal ScriptTable_GetFloat
    swc1 $f0, 0x368(s1)
    swc1 $f0, 0x36C(s1)
    ld ra, 0x40(sp)
L004F31D4:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on
/* CNutsWorld_vfunc00 was func_004F2780 (address 0x004F2780); evidence: analysis/naming/names.csv */
