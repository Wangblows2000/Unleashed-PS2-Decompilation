/* ASM FALLBACK: 1 C attempt did not reproduce the original (s0/s2 register swap in one loop) */
#include "common.h"
extern "C" void Heap_Alloc(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5230(void);
extern "C" void func_001F5340(void);
extern "C" void ScriptTable_GetFloatAtKeyKey(void);
extern "C" void func_002A37F0(void);
extern "C" void ScriptTable_GetNestedFloat(void);
extern "C" void ScriptTable_GetBoolOrDefault(void);
extern "C" void func_002A46F0(void);
extern "C" void func_002A50D0(void);
extern "C" void func_002F1A10(void);
extern "C" void func_0067ECC8(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void CNutsBattle_vfunc00(void) {
    addiu sp, sp, -0x2C0
    lui a2, 0x76
    sd ra, 0x90(sp)
    addiu a2, a2, -0xD80
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    addiu a1, sp, 0x150
    sq s0, 0x0(sp)
    addiu a0, zero, 0x4
L002F1BB4:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L002F1BB4
    addiu a1, a1, 0x8
    jal func_002F1A10
    daddu a0, s4, zero
    lui a2, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1088
    jal ScriptTable_GetBoolOrDefault
    daddu a3, zero, zero
    sw v0, 0xC(s4)
    daddu s0, zero, zero
    lui v0, 0x3F80
L002F1C00:
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x1090
    daddu a3, s0, zero
    jal func_002A37F0
    addiu t0, t0, 0x10A8
    sll v0, s0, 2
    addu v0, v0, sp
    addiu s0, s0, 0x1
    swc1 $f0, 0x150(v0)
    slti v0, s0, 0x8
    bnel v0, zero, L002F1C00
    lui v0, 0x3F80
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x10B0
    beqz v0, L002F1F84
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x2B0
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x10B0
    jal SqObject_GetSize
    addiu a0, sp, 0x2B0
    sw v0, 0x14(s4)
    addiu a0, sp, 0x2B0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v0, 0x14(s4)
    daddu a1, zero, zero
    daddu a2, zero, zero
    daddu a3, zero, zero
    sll s0, v0, 6
    jal Heap_Alloc
    daddu a0, s0, zero
    daddu a2, s0, zero
    sw v0, 0x10(s4)
    daddu a0, v0, zero
    jal func_0067ECC8
    daddu a1, zero, zero
    b L002F1F74
    daddu s2, zero, zero
L002F1CBC:
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x10B0
    daddu a3, s2, zero
    addiu t0, t0, 0x10C0
    daddu t1, zero, zero
    jal func_002A46F0
    sll s1, s2, 6
    lw v1, 0x10(s4)
    lui a2, 0x7D
    addiu a0, sp, 0x2A0
    daddu a1, s3, zero
    addiu a2, a2, 0x10B0
    addu v1, v1, s1
    jal func_001F5340
    sh v0, 0x0(v1)
    addiu a0, sp, 0x290
    addiu a1, sp, 0x2A0
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lui a2, 0x7D
    addiu a0, sp, 0x280
    addiu a1, sp, 0x290
    jal func_001F5340
    addiu a2, a2, 0x10A8
    jal SqObject_GetSize
    addiu a0, sp, 0x280
    daddu s0, v0, zero
    addiu a0, sp, 0x280
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x290
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x2A0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    bgtzl s0, L002F1DE8
    daddu s0, zero, zero
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x10B0
    daddu a3, s2, zero
    addiu t0, t0, 0x10A8
    jal func_002A46F0
    daddu t1, zero, zero
    lw v1, 0x10(s4)
    addiu a1, zero, 0x1
    addu v1, v1, s1
    sh v0, 0x2(v1)
    lw v0, 0x10(s4)
    addu v0, v0, s1
    lh v0, 0x2(v0)
    mtc1 v0, $f0
    nop
    cvt.s.w $f1, $f0
L002F1DA8:
    sll v1, a1, 2
    lw v0, 0x10(s4)
    addu a0, v1, sp
    lwc1 $f0, 0x150(a0)
    sll v1, a1, 1
    addiu a1, a1, 0x1
    mul.s $f0, $f1, $f0
    addu a0, s1, v0
    addu v1, a0, v1
    slti v0, a1, 0x8
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    bnez v0, L002F1DA8
    sh a0, 0x2(v1)
    b L002F1E30
    nop
L002F1DE8:
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x10B0
    daddu a3, s2, zero
    addiu t0, t0, 0x10A8
    daddu t1, s0, zero
    jal func_002A50D0
    addiu t2, zero, 0x5
    lw a1, 0x10(s4)
    sll a0, s0, 1
    addiu s0, s0, 0x1
    slti v1, s0, 0x8
    addu a1, s1, a1
    addu a0, a1, a0
    bnez v1, L002F1DE8
    sh v0, 0x2(a0)
L002F1E30:
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x10B0
    daddu a3, s2, zero
    addiu t0, t0, 0x10C8
    jal func_002A46F0
    daddu t1, zero, zero
    lw a3, 0x10(s4)
    lui v1, 0x4120
    mtc1 v1, $f12
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    addu v1, a3, s1
    daddu a1, s3, zero
    addiu a2, a2, 0x10B0
    daddu a3, s2, zero
    sh v0, 0x12(v1)
    jal func_002A37F0
    addiu t0, t0, 0x10D8
    lw v0, 0x10(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x10B0
    addu v0, v0, s1
    daddu a3, s2, zero
    addiu t0, t0, 0x10E8
    daddu t1, zero, zero
    jal func_002A46F0
    swc1 $f0, 0x30(v0)
    lw v1, 0x10(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    lui t1, 0x7D
    mtc1 zero, $f12
    daddu a0, s4, zero
    addu v1, v1, s1
    daddu a1, s3, zero
    addiu a2, a2, 0x10B0
    daddu a3, s2, zero
    addiu t0, t0, 0x10F8
    sh v0, 0x14(v1)
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, 0x1100
    lw v0, 0x10(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    lui t1, 0x7D
    mtc1 zero, $f12
    daddu a0, s4, zero
    addu v0, v0, s1
    daddu a1, s3, zero
    addiu a2, a2, 0x10B0
    daddu a3, s2, zero
    addiu t0, t0, 0x10F8
    addiu t1, t1, 0x1108
    jal ScriptTable_GetNestedFloat
    swc1 $f0, 0x20(v0)
    lw v1, 0x10(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui a2, 0x7D
    lui t0, 0x7D
    lui t1, 0x7D
    addu v0, v1, s1
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x10B0
    daddu a3, s2, zero
    addiu t0, t0, 0x10F8
    swc1 $f0, 0x24(v0)
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, 0x1110
    lw v0, 0x10(s4)
    addiu s2, s2, 0x1
    addu v0, v0, s1
    swc1 $f0, 0x28(v0)
L002F1F74:
    lw v0, 0x14(s4)
    slt v0, s2, v0
    bnel v0, zero, L002F1CBC
    lui a2, 0x7D
L002F1F84:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1118
    beqz v0, L002F2070
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x270
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x1118
    jal SqObject_GetSize
    addiu a0, sp, 0x270
    sw v0, 0x1C(s4)
    addiu a0, sp, 0x270
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v0, 0x1C(s4)
    daddu a1, zero, zero
    daddu a2, zero, zero
    daddu a3, zero, zero
    sll s0, v0, 2
    jal Heap_Alloc
    daddu a0, s0, zero
    daddu a2, s0, zero
    sw v0, 0x18(s4)
    daddu a0, v0, zero
    jal func_0067ECC8
    daddu a1, zero, zero
    b L002F2060
    daddu s0, zero, zero
L002F2000:
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x1118
    daddu a3, s0, zero
    jal func_002A37F0
    addiu t0, t0, 0x1128
    lui v0, 0x4334
    sll v1, s0, 2
    mtc1 v0, $f1
    lui a0, 0x4700
    div.s $f1, $f0, $f1
    lw v0, 0x18(s4)
    addiu s0, s0, 0x1
    addu v0, v0, v1
    mtc1 a0, $f0
    nop
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    sw v1, 0x0(v0)
L002F2060:
    lw v0, 0x1C(s4)
    slt v0, s0, v0
    bnel v0, zero, L002F2000
    lui v0, 0x41F0
L002F2070:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1130
    beqz v0, L002F21D0
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x260
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x1130
    jal SqObject_GetSize
    addiu a0, sp, 0x260
    sw v0, 0x24(s4)
    addiu a0, sp, 0x260
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v1, 0x24(s4)
    daddu a1, zero, zero
    daddu a2, zero, zero
    daddu a3, zero, zero
    sll v0, v1, 1
    addu v0, v0, v1
    sll s0, v0, 2
    jal Heap_Alloc
    daddu a0, s0, zero
    daddu a2, s0, zero
    sw v0, 0x20(s4)
    daddu a0, v0, zero
    jal func_0067ECC8
    daddu a1, zero, zero
    b L002F21C0
    daddu s1, zero, zero
L002F20F4:
    lui a2, 0x7D
    addu v0, v0, s1
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    sll s0, v0, 2
    addiu a2, a2, 0x1130
    daddu a3, s1, zero
    addiu t0, t0, 0x10C0
    jal func_002A46F0
    daddu t1, zero, zero
    lw v1, 0x20(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1130
    addu v1, v1, s0
    daddu a3, s1, zero
    addiu t0, t0, 0x1140
    daddu t1, zero, zero
    jal func_002A46F0
    sh v0, 0x0(v1)
    lw v1, 0x20(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addu v1, v1, s0
    addiu a2, a2, 0x1130
    daddu a3, s1, zero
    addiu t0, t0, 0x1148
    jal func_002A37F0
    sh v0, 0x2(v1)
    lw v0, 0x20(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addu v0, v0, s0
    addiu a2, a2, 0x1130
    daddu a3, s1, zero
    addiu t0, t0, 0x1158
    jal func_002A37F0
    swc1 $f0, 0x4(v0)
    lw v0, 0x20(s4)
    addiu s1, s1, 0x1
    addu v0, v0, s0
    swc1 $f0, 0x8(v0)
L002F21C0:
    lw v0, 0x24(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F20F4
    sll v0, s1, 1
L002F21D0:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1170
    beqz v0, L002F2340
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x250
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x1170
    jal SqObject_GetSize
    addiu a0, sp, 0x250
    sw v0, 0x2C(s4)
    addiu a0, sp, 0x250
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v0, 0x2C(s4)
    daddu a1, zero, zero
    daddu a2, zero, zero
    daddu a3, zero, zero
    sll s0, v0, 5
    jal Heap_Alloc
    daddu a0, s0, zero
    daddu a2, s0, zero
    sw v0, 0x28(s4)
    daddu a0, v0, zero
    jal func_0067ECC8
    daddu a1, zero, zero
    b L002F2330
    daddu s1, zero, zero
L002F224C:
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x1170
    daddu a3, s1, zero
    addiu t0, t0, 0x10D8
    jal func_002A37F0
    sll s0, s1, 5
    lw v0, 0x28(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    lui t1, 0x7D
    mtc1 zero, $f12
    daddu a0, s4, zero
    addu v0, v0, s0
    daddu a1, s3, zero
    addiu a2, a2, 0x1170
    daddu a3, s1, zero
    addiu t0, t0, 0x10F8
    addiu t1, t1, 0x1100
    jal ScriptTable_GetNestedFloat
    swc1 $f0, 0x10(v0)
    lw v1, 0x28(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui a2, 0x7D
    lui t0, 0x7D
    lui t1, 0x7D
    addu v0, v1, s0
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1170
    daddu a3, s1, zero
    addiu t0, t0, 0x10F8
    swc1 $f0, 0x0(v0)
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, 0x1108
    lw v0, 0x28(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    lui t1, 0x7D
    mtc1 zero, $f12
    daddu a0, s4, zero
    addu v0, v0, s0
    daddu a1, s3, zero
    addiu a2, a2, 0x1170
    daddu a3, s1, zero
    addiu t0, t0, 0x10F8
    addiu t1, t1, 0x1110
    jal ScriptTable_GetNestedFloat
    swc1 $f0, 0x4(v0)
    lw v0, 0x28(s4)
    addiu s1, s1, 0x1
    addu v0, v0, s0
    swc1 $f0, 0x8(v0)
L002F2330:
    lw v0, 0x2C(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F224C
    lui v0, 0x4120
L002F2340:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1188
    beqz v0, L002F2570
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x240
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x1188
    jal SqObject_GetSize
    addiu a0, sp, 0x240
    sw v0, 0x34(s4)
    addiu a0, sp, 0x240
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v0, 0x34(s4)
    daddu a1, zero, zero
    daddu a2, zero, zero
    daddu a3, zero, zero
    sll s0, v0, 5
    jal Heap_Alloc
    daddu a0, s0, zero
    daddu a2, s0, zero
    sw v0, 0x30(s4)
    daddu a0, v0, zero
    jal func_0067ECC8
    daddu a1, zero, zero
    b L002F2560
    daddu s1, zero, zero
L002F23BC:
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x1188
    daddu a3, s1, zero
    addiu t0, t0, 0x1198
    jal func_002A37F0
    sll s0, s1, 5
    lw v0, 0x30(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addu v0, v0, s0
    addiu a2, a2, 0x1188
    daddu a3, s1, zero
    addiu t0, t0, 0x11A8
    jal func_002A37F0
    swc1 $f0, 0x0(v0)
    lw v1, 0x30(s4)
    lui v0, 0x4000
    mtc1 v0, $f12
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    addiu a2, a2, 0x1188
    daddu a3, s1, zero
    swc1 $f0, 0x4(v0)
    jal func_002A37F0
    addiu t0, t0, 0x11B8
    lw v0, 0x30(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addu v0, v0, s0
    addiu a2, a2, 0x1188
    daddu a3, s1, zero
    addiu t0, t0, 0x11C0
    jal func_002A37F0
    swc1 $f0, 0x8(v0)
    lw v0, 0x30(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 zero, $f12
    daddu a1, s3, zero
    addu v0, v0, s0
    addiu a2, a2, 0x1188
    daddu a3, s1, zero
    addiu t0, t0, 0x11C8
    jal func_002A37F0
    swc1 $f0, 0xC(v0)
    lw v1, 0x30(s4)
    lui v0, 0x42B4
    mtc1 v0, $f12
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    addiu a2, a2, 0x1188
    daddu a3, s1, zero
    swc1 $f0, 0x10(v0)
    jal func_002A37F0
    addiu t0, t0, 0x11D0
    lwc1 $f1, -0x7EAC(gp)
    lw v0, 0x30(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    mul.s $f0, $f1, $f0
    addu v0, v0, s0
    addiu a2, a2, 0x1188
    daddu a3, s1, zero
    addiu t0, t0, 0x11D8
    daddu t1, zero, zero
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    jal func_002A46F0
    sw v1, 0x14(v0)
    lw a3, 0x30(s4)
    lui v1, 0x3F00
    mtc1 v1, $f12
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    addu v1, a3, s0
    daddu a1, s3, zero
    addiu a2, a2, 0x1188
    daddu a3, s1, zero
    sw v0, 0x18(v1)
    jal func_002A37F0
    addiu t0, t0, 0x11E0
    lw v0, 0x30(s4)
    addiu s1, s1, 0x1
    addu v0, v0, s0
    swc1 $f0, 0x1C(v0)
L002F2560:
    lw v0, 0x34(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F23BC
    lui v0, 0x4000
L002F2570:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x11E8
    beqz v0, L002F26C4
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x230
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x11E8
    jal SqObject_GetSize
    addiu a0, sp, 0x230
    sw v0, 0x3C(s4)
    addiu a0, sp, 0x230
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v0, 0x3C(s4)
    daddu a1, zero, zero
    daddu a2, zero, zero
    daddu a3, zero, zero
    sll s0, v0, 4
    jal Heap_Alloc
    daddu a0, s0, zero
    daddu a2, s0, zero
    sw v0, 0x38(s4)
    daddu a0, v0, zero
    jal func_0067ECC8
    daddu a1, zero, zero
    b L002F26B4
    daddu s1, zero, zero
L002F25EC:
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x11E8
    daddu a3, s1, zero
    addiu t0, t0, 0x11F8
    jal func_002A37F0
    sll s0, s1, 4
    lw v1, 0x38(s4)
    lui v0, 0x4000
    mtc1 v0, $f12
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    addiu a2, a2, 0x11E8
    daddu a3, s1, zero
    swc1 $f0, 0x0(v0)
    jal func_002A37F0
    addiu t0, t0, 0x1200
    lw v0, 0x38(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x11E8
    addu v0, v0, s0
    daddu a3, s1, zero
    addiu t0, t0, 0x1208
    addiu t1, zero, 0x3
    jal func_002A46F0
    swc1 $f0, 0x4(v0)
    lw v1, 0x38(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    lwc1 $f12, -0x7EC4(gp)
    daddu a1, s3, zero
    addu v1, v1, s0
    addiu a2, a2, 0x11E8
    daddu a3, s1, zero
    addiu t0, t0, 0x1210
    jal func_002A37F0
    sw v0, 0x8(v1)
    lw v0, 0x38(s4)
    addiu s1, s1, 0x1
    addu v0, v0, s0
    swc1 $f0, 0xC(v0)
L002F26B4:
    lw v0, 0x3C(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F25EC
    lwc1 $f12, -0x7EA8(gp)
L002F26C4:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1220
    beqz v0, L002F27B4
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x220
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x1220
    jal SqObject_GetSize
    addiu a0, sp, 0x220
    sw v0, 0x44(s4)
    addiu a0, sp, 0x220
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v0, 0x44(s4)
    daddu a1, zero, zero
    daddu a2, zero, zero
    daddu a3, zero, zero
    sll s0, v0, 3
    jal Heap_Alloc
    daddu a0, s0, zero
    daddu a2, s0, zero
    sw v0, 0x40(s4)
    daddu a0, v0, zero
    jal func_0067ECC8
    daddu a1, zero, zero
    b L002F27A4
    daddu s1, zero, zero
L002F2740:
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, 0x1220
    daddu a3, s1, zero
    addiu t0, t0, 0x1228
    jal func_002A37F0
    sll s0, s1, 3
    lw v0, 0x40(s4)
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    lwc1 $f12, -0x7EA8(gp)
    daddu a1, s3, zero
    addu v0, v0, s0
    addiu a2, a2, 0x1220
    daddu a3, s1, zero
    addiu t0, t0, 0x1200
    jal func_002A37F0
    swc1 $f0, 0x0(v0)
    lw v0, 0x40(s4)
    addiu s1, s1, 0x1
    addu v0, v0, s0
    swc1 $f0, 0x4(v0)
L002F27A4:
    lw v0, 0x44(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F2740
    lwc1 $f12, -0x7EA4(gp)
L002F27B4:
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x10E8
    beql v0, zero, L002F28B0
    daddu s1, zero, zero
    lui a2, 0x7D
    addiu a0, sp, 0x210
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, a2, 0x10E8
    jal SqObject_GetSize
    addiu a0, sp, 0x210
    sw v0, 0x4C(s4)
    addiu a0, sp, 0x210
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v0, 0x4C(s4)
    daddu a1, zero, zero
    daddu a2, zero, zero
    daddu a3, zero, zero
    sll s0, v0, 3
    jal Heap_Alloc
    daddu a0, s0, zero
    daddu a2, s0, zero
    sw v0, 0x48(s4)
    daddu a0, v0, zero
    jal func_0067ECC8
    daddu a1, zero, zero
    b L002F289C
    daddu s1, zero, zero
L002F2830:
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x10E8
    daddu a3, s1, zero
    addiu t0, t0, 0x1230
    jal func_002A37F0
    sll s0, s1, 3
    lw v1, 0x48(s4)
    lui v0, 0x4120
    mtc1 v0, $f12
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    addiu a2, a2, 0x10E8
    daddu a3, s1, zero
    swc1 $f0, 0x0(v0)
    jal func_002A37F0
    addiu t0, t0, 0x1228
    lw v0, 0x48(s4)
    addiu s1, s1, 0x1
    addu v0, v0, s0
    swc1 $f0, 0x4(v0)
L002F289C:
    lw v0, 0x4C(s4)
    slt v0, s1, v0
    bnel v0, zero, L002F2830
    lui v0, 0x4040
    daddu s1, zero, zero
L002F28B0:
    lui v0, 0x76
    lui a1, 0x7D
    sll s0, s1, 2
    addiu v0, v0, -0xD60
    addu v0, v0, s0
    addiu a0, sp, 0x130
    lw a2, 0x0(v0)
    jal func_00681230
    addiu a1, a1, 0x1240
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, sp, 0x130
    beql v0, zero, L002F2A58
    addiu s1, s1, 0x1
    addiu a0, sp, 0x200
    daddu a1, s3, zero
    jal func_001F5340
    addiu a2, sp, 0x130
    addu s0, s4, s0
    addiu a0, sp, 0x200
    jal SqObject_GetSize
    addiu s2, s0, 0xFC
    sw v0, 0x0(s2)
    addiu a0, sp, 0x200
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v0, 0x0(s2)
    daddu a1, zero, zero
    daddu a2, zero, zero
    daddu a3, zero, zero
    addiu s5, s0, 0x50
    addiu v0, v0, 0x1
    sll s2, v0, 4
    jal Heap_Alloc
    daddu a0, s2, zero
    sw v0, 0x0(s5)
    daddu a0, v0, zero
    daddu a2, s2, zero
    jal func_0067ECC8
    daddu a1, zero, zero
    b L002F2A0C
    daddu s2, zero, zero
L002F2958:
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, sp, 0x130
    daddu a3, s2, zero
    addiu t0, t0, 0x1200
    jal func_002A37F0
    sll s5, s2, 4
    lw v0, 0x50(s0)
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, sp, 0x130
    daddu a3, s2, zero
    addu v0, v0, s5
    addiu t0, t0, 0x1250
    daddu t1, zero, zero
    jal func_002A46F0
    swc1 $f0, 0x0(v0)
    lw v1, 0x50(s0)
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, sp, 0x130
    daddu a3, s2, zero
    addu v1, v1, s5
    addiu t0, t0, 0x1258
    daddu t1, zero, zero
    jal func_002A46F0
    sw v0, 0x4(v1)
    lw v1, 0x50(s0)
    lui t0, 0x7D
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, sp, 0x130
    daddu a3, s2, zero
    addu v1, v1, s5
    addiu t0, t0, 0x1260
    daddu t1, zero, zero
    jal func_002A46F0
    sw v0, 0x8(v1)
    lw v1, 0x50(s0)
    addiu s2, s2, 0x1
    addu v1, v1, s5
    sw v0, 0xC(v1)
L002F2A0C:
    lw v0, 0xFC(s0)
    slt v0, s2, v0
    bnel v0, zero, L002F2958
    lwc1 $f12, -0x7EF8(gp)
    lw v0, 0x50(s0)
    sll a0, s2, 4
    lui v1, 0xBF80
    addu v0, v0, a0
    sw v1, 0x0(v0)
    lw v0, 0x50(s0)
    addu v0, v0, a0
    sw zero, 0x4(v0)
    lw v0, 0x50(s0)
    addu v0, v0, a0
    sw zero, 0x8(v0)
    lw v0, 0x50(s0)
    addu v0, v0, a0
    sw zero, 0xC(v0)
    addiu s1, s1, 0x1
L002F2A58:
    slti v0, s1, 0x2B
    bnez v0, L002F28B0
    nop
    daddu s2, zero, zero
L002F2A68:
    lui v0, 0x76
    lui a1, 0x7D
    sll v1, s2, 2
    addiu v0, v0, -0xD60
    addu v0, v0, v1
    addiu a0, sp, 0x130
    lw a2, 0x0(v0)
    jal func_00681230
    addiu a1, a1, 0x1268
    sll v0, s2, 2
    daddu a0, s3, zero
    addu v0, v0, s2
    addiu a1, sp, 0x130
    sll v0, v0, 2
    addu s1, s4, v0
    sw zero, 0x240(s1)
    jal func_001F5230
    addiu s0, s1, 0x240
    beql v0, zero, L002F2B7C
    addiu s2, s2, 0x1
    addiu v1, zero, 0x1
    lui v0, 0x447A
    lui a3, 0x7D
    sw v1, 0x0(s0)
    mtc1 v0, $f12
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, sp, 0x130
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, a3, 0x1278
    lui v1, 0x41F0
    lui v0, 0x44FA
    mtc1 v1, $f1
    lui a3, 0x7D
    div.s $f0, $f0, $f1
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, sp, 0x130
    addiu a3, a3, 0x1288
    mtc1 v0, $f12
    jal ScriptTable_GetFloatAtKeyKey
    swc1 $f0, 0x230(s1)
    lui v1, 0x41F0
    lui a3, 0x7D
    mtc1 v1, $f1
    addiu v0, zero, 0xBB8
    div.s $f0, $f0, $f1
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, sp, 0x130
    addiu a3, a3, 0x1298
    swc1 $f0, 0x234(s1)
    mtc1 v0, $f0
    jal ScriptTable_GetFloatAtKeyKey
    cvt.s.w $f12, $f0
    lui v1, 0x41F0
    lui v0, 0x3F80
    mtc1 v1, $f1
    lui a3, 0x7D
    div.s $f0, $f0, $f1
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, sp, 0x130
    addiu a3, a3, 0x12A8
    mtc1 v0, $f12
    jal ScriptTable_GetFloatAtKeyKey
    swc1 $f0, 0x238(s1)
    swc1 $f0, 0x23C(s1)
    addiu s2, s2, 0x1
L002F2B7C:
    slti v0, s2, 0x2B
    bnez v0, L002F2A68
    nop
    addiu a0, s4, 0x58C
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x44
    lui s5, 0x7D
    daddu a0, s3, zero
    addiu s5, s5, 0x12B8
    jal func_001F5230
    daddu a1, s5, zero
    beql v0, zero, L002F2E38
    addiu a0, s4, 0x5D0
    lui v0, 0x7D
    addiu a0, sp, 0x1F0
    addiu v0, v0, 0x12C8
    daddu a1, s3, zero
    sw v0, 0x120(sp)
    daddu a2, s5, zero
    lui v0, 0x7D
    daddu s2, zero, zero
    addiu v0, v0, 0x12D0
    daddu s6, zero, zero
    sw v0, 0x110(sp)
    daddu s7, zero, zero
    lui v0, 0x7D
    daddu fp, zero, zero
    addiu v0, v0, 0x12D8
    sw v0, 0x100(sp)
    lui v0, 0x7D
    addiu v0, v0, 0x10A8
    jal func_001F5340
    sw v0, 0xF0(sp)
    jal SqObject_GetSize
    addiu a0, sp, 0x1F0
    sw v0, 0xE0(sp)
    addiu a0, sp, 0x1F0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v0, 0xE0(sp)
    slti at, v0, 0x12
    bnel at, zero, L002F2C38
    addiu s1, s4, 0x58C
    addiu v0, zero, 0x11
    sw v0, 0xE0(sp)
    addiu s1, s4, 0x58C
L002F2C38:
    b L002F2E24
    daddu s0, zero, zero
L002F2C40:
    daddu a1, s3, zero
    jal func_001F5340
    daddu a2, s5, zero
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x1E0
    jal SquirrelObject_GetValueInt
    daddu a2, s0, zero
    lw a1, 0x120(sp)
    jal func_001F5230
    addiu a0, sp, 0x1D0
    sq v0, 0xD0(sp)
    addiu a0, sp, 0x1D0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1E0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lq v0, 0xD0(sp)
    beql v0, zero, L002F2CB4
    addiu a0, sp, 0x1C0
    lw t0, 0x120(sp)
    daddu t1, s2, zero
    daddu a0, s4, zero
    daddu a1, s3, zero
    daddu a2, s5, zero
    jal func_002A46F0
    daddu a3, s0, zero
    daddu s2, v0, zero
    addiu a0, sp, 0x1C0
L002F2CB4:
    daddu a1, s3, zero
    daddu a2, s5, zero
    jal func_001F5340
    sb s2, 0x0(s1)
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x1C0
    jal SquirrelObject_GetValueInt
    daddu a2, s0, zero
    lw a1, 0x110(sp)
    jal func_001F5230
    addiu a0, sp, 0x1B0
    sq v0, 0xC0(sp)
    addiu a0, sp, 0x1B0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1C0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lq v0, 0xC0(sp)
    beql v0, zero, L002F2D2C
    addiu a0, sp, 0x1A0
    lw t0, 0x110(sp)
    daddu t1, s6, zero
    daddu a0, s4, zero
    daddu a1, s3, zero
    daddu a2, s5, zero
    jal func_002A46F0
    daddu a3, s0, zero
    daddu s6, v0, zero
    addiu a0, sp, 0x1A0
L002F2D2C:
    daddu a1, s3, zero
    daddu a2, s5, zero
    jal func_001F5340
    sb s6, 0x2(s1)
    addiu a0, sp, 0x190
    addiu a1, sp, 0x1A0
    jal SquirrelObject_GetValueInt
    daddu a2, s0, zero
    lw a1, 0x100(sp)
    jal func_001F5230
    addiu a0, sp, 0x190
    sq v0, 0xB0(sp)
    addiu a0, sp, 0x190
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1A0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lq v0, 0xB0(sp)
    beql v0, zero, L002F2DA4
    addiu a0, sp, 0x180
    lw t0, 0x100(sp)
    daddu t1, s7, zero
    daddu a0, s4, zero
    daddu a1, s3, zero
    daddu a2, s5, zero
    jal func_002A46F0
    daddu a3, s0, zero
    daddu s7, v0, zero
    addiu a0, sp, 0x180
L002F2DA4:
    daddu a1, s3, zero
    daddu a2, s5, zero
    jal func_001F5340
    sb s7, 0x3(s1)
    addiu a0, sp, 0x170
    addiu a1, sp, 0x180
    jal SquirrelObject_GetValueInt
    daddu a2, s0, zero
    lw a1, 0xF0(sp)
    jal func_001F5230
    addiu a0, sp, 0x170
    sq v0, 0xA0(sp)
    addiu a0, sp, 0x170
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x180
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lq v0, 0xA0(sp)
    beql v0, zero, L002F2E1C
    sb fp, 0x1(s1)
    lw t0, 0xF0(sp)
    daddu t1, fp, zero
    daddu a0, s4, zero
    daddu a1, s3, zero
    daddu a2, s5, zero
    jal func_002A46F0
    daddu a3, s0, zero
    daddu fp, v0, zero
    sb fp, 0x1(s1)
L002F2E1C:
    addiu s0, s0, 0x1
    addiu s1, s1, 0x4
L002F2E24:
    lw v0, 0xE0(sp)
    slt v0, s0, v0
    bnel v0, zero, L002F2C40
    addiu a0, sp, 0x1E0
    addiu a0, s4, 0x5D0
L002F2E38:
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x14
    daddu a0, zero, zero
    lui v1, 0x42C8
L002F2E4C:
    sll v0, a0, 2
    addu v0, s4, v0
    addiu a0, a0, 0x1
    sw v1, 0x5D0(v0)
    slti v0, a0, 0x5
    bnez v0, L002F2E4C
    nop
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x12E0
    beql v0, zero, L002F2ECC
    addiu a0, s4, 0x5E4
    daddu s0, zero, zero
    lui v0, 0x42C8
L002F2E88:
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x12E0
    daddu a3, s0, zero
    jal func_002A37F0
    addiu t0, t0, 0x12D0
    sll v0, s0, 2
    addu v0, s4, v0
    addiu s0, s0, 0x1
    swc1 $f0, 0x5D0(v0)
    slti v0, s0, 0x5
    bnel v0, zero, L002F2E88
    lui v0, 0x42C8
    addiu a0, s4, 0x5E4
L002F2ECC:
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x14
    daddu a0, zero, zero
    lui v1, 0x42C8
L002F2EE0:
    sll v0, a0, 2
    addu v0, s4, v0
    addiu a0, a0, 0x1
    sw v1, 0x5E4(v0)
    slti v0, a0, 0x5
    bnez v0, L002F2EE0
    nop
    lui a1, 0x7D
    daddu a0, s3, zero
    jal func_001F5230
    addiu a1, a1, 0x1300
    beqz v0, L002F2F5C
    nop
    daddu s0, zero, zero
    lui v0, 0x42C8
L002F2F1C:
    lui a2, 0x7D
    lui t0, 0x7D
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    addiu a2, a2, 0x1300
    daddu a3, s0, zero
    jal func_002A37F0
    addiu t0, t0, 0x12D8
    sll v0, s0, 2
    addu v0, s4, v0
    addiu s0, s0, 0x1
    swc1 $f0, 0x5E4(v0)
    slti v0, s0, 0x5
    bnel v0, zero, L002F2F1C
    lui v0, 0x42C8
L002F2F5C:
    lui s2, 0x7D
    daddu a0, s3, zero
    addiu s2, s2, 0x1320
    jal func_001F5230
    daddu a1, s2, zero
    beql v0, zero, L002F3034
    lui v0, 0x3F80
    daddu s1, zero, zero
L002F2F7C:
    sll v1, s1, 4
    lui v0, 0x3F80
    lui t0, 0x7D
    addu s0, s4, v1
    daddu a0, s4, zero
    daddu a1, s3, zero
    mtc1 v0, $f12
    daddu a2, s2, zero
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x10A8
    lui v0, 0x3F80
    lui t0, 0x7D
    swc1 $f0, 0x608(s0)
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    daddu a2, s2, zero
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1338
    lui v0, 0x3F80
    lui t0, 0x7D
    swc1 $f0, 0x60C(s0)
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    daddu a2, s2, zero
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1340
    lui v0, 0x3F80
    lui t0, 0x7D
    swc1 $f0, 0x610(s0)
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    daddu a2, s2, zero
    daddu a3, s1, zero
    jal func_002A37F0
    addiu t0, t0, 0x1350
    addiu s1, s1, 0x1
    slti v0, s1, 0x2
    bnez v0, L002F2F7C
    swc1 $f0, 0x614(s0)
    lui v0, 0x3F80
L002F3034:
    lui a2, 0x7D
    lui a3, 0x7D
    daddu a1, s3, zero
    mtc1 v0, $f12
    daddu a0, s4, zero
    addiu a2, a2, 0x1360
    jal ScriptTable_GetFloatAtKeyKey
    addiu a3, a3, 0x10A8
    swc1 $f0, 0x628(s4)
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x2C0
}
#pragma schedule on
/* CNutsBattle_vfunc00 was func_002F1B70 (address 0x002F1B70); evidence: analysis/naming/names.csv */
