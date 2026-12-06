/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void Heap_Alloc(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SqObject_GetSize(void);
extern "C" void func_001F5230(void);
extern "C" void func_001F5340(void);
extern "C" void ScriptTable_GetFloat(void);
extern "C" void func_002A37F0(void);
extern "C" void ScriptTable_GetNestedFloat(void);
extern "C" void ScriptTable_GetInt(void);
extern "C" void func_002A46F0(void);
extern "C" void func_0067ECC8(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void CNutsSonicShrineRobo_vfunc00(void) {
    addiu sp, sp, -0xB0
    lui v0, 0x80
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    daddu s3, a1, zero
    sq s2, 0x20(sp)
    lw a1, -0x13E8(v0)
    daddu a0, s3, zero
    sq s1, 0x10(sp)
    jal func_001F5230
    sq s0, 0x0(sp)
    beqz v0, L004892D4
    nop
    lui v0, 0x80
    addiu a0, sp, 0xA0
    lw s1, -0x13E8(v0)
    daddu a1, s3, zero
    jal func_001F5340
    daddu a2, s1, zero
    jal SqObject_GetSize
    addiu a0, sp, 0xA0
    daddu s5, v0, zero
    addiu a0, sp, 0xA0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s5, 1
    daddu a1, zero, zero
    addu v0, v0, s5
    daddu a2, zero, zero
    sll s0, v0, 3
    daddu a3, zero, zero
    jal Heap_Alloc
    daddu a0, s0, zero
    daddu a2, s0, zero
    sw v0, 0xC(s4)
    daddu a0, v0, zero
    jal func_0067ECC8
    daddu a1, zero, zero
    b L004892C8
    daddu s2, zero, zero
L0048916C:
    lui v0, 0x3F80
    addu v1, v1, s2
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    sll s0, v1, 3
    daddu a1, s3, zero
    mtc1 v0, $f12
    daddu a2, s1, zero
    daddu a3, s2, zero
    addiu t0, t0, -0x1398
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1388
    lw v1, 0xC(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x0(v0)
    addiu t0, t0, -0x1398
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1380
    lw v1, 0xC(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x4(v0)
    addiu t0, t0, -0x1398
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1378
    lw v1, 0xC(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x8(v0)
    addiu t0, t0, -0x1370
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1388
    lw v1, 0xC(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0xC(v0)
    addiu t0, t0, -0x1370
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1380
    lw v1, 0xC(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x10(v0)
    addiu t0, t0, -0x1370
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1378
    lw v0, 0xC(s4)
    addiu s2, s2, 0x1
    addu v0, v0, s0
    swc1 $f0, 0x14(v0)
L004892C8:
    slt v0, s2, s5
    bnel v0, zero, L0048916C
    sll v1, s2, 1
L004892D4:
    lui v0, 0x80
    lw a1, -0x13D0(v0)
    jal func_001F5230
    daddu a0, s3, zero
    beqz v0, L004894C0
    nop
    lui v0, 0x80
    addiu a0, sp, 0x90
    lw s1, -0x13D0(v0)
    daddu a1, s3, zero
    jal func_001F5340
    daddu a2, s1, zero
    jal SqObject_GetSize
    addiu a0, sp, 0x90
    daddu s5, v0, zero
    addiu a0, sp, 0x90
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s5, 1
    daddu a1, zero, zero
    addu v0, v0, s5
    daddu a2, zero, zero
    sll s0, v0, 3
    daddu a3, zero, zero
    jal Heap_Alloc
    daddu a0, s0, zero
    daddu a2, s0, zero
    sw v0, 0x10(s4)
    daddu a0, v0, zero
    jal func_0067ECC8
    daddu a1, zero, zero
    b L004894B4
    daddu s2, zero, zero
L00489358:
    lui v0, 0x3F80
    addu v1, v1, s2
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    sll s0, v1, 3
    daddu a1, s3, zero
    mtc1 v0, $f12
    daddu a2, s1, zero
    daddu a3, s2, zero
    addiu t0, t0, -0x1398
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1388
    lw v1, 0x10(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x0(v0)
    addiu t0, t0, -0x1398
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1380
    lw v1, 0x10(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x4(v0)
    addiu t0, t0, -0x1398
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1378
    lw v1, 0x10(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x8(v0)
    addiu t0, t0, -0x1370
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1388
    lw v1, 0x10(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0xC(v0)
    addiu t0, t0, -0x1370
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1380
    lw v1, 0x10(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x10(v0)
    addiu t0, t0, -0x1370
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1378
    lw v0, 0x10(s4)
    addiu s2, s2, 0x1
    addu v0, v0, s0
    swc1 $f0, 0x14(v0)
L004894B4:
    slt v0, s2, s5
    bnel v0, zero, L00489358
    sll v1, s2, 1
L004894C0:
    lui v0, 0x80
    lw a1, -0x13B8(v0)
    jal func_001F5230
    daddu a0, s3, zero
    beql v0, zero, L004897A4
    lwc1 $f12, -0x7744(gp)
    lui v0, 0x80
    addiu a0, sp, 0x80
    lw s1, -0x13B8(v0)
    daddu a1, s3, zero
    jal func_001F5340
    daddu a2, s1, zero
    jal SqObject_GetSize
    addiu a0, sp, 0x80
    daddu s5, v0, zero
    addiu a0, sp, 0x80
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll s0, s5, 6
    daddu a1, zero, zero
    daddu a0, s0, zero
    daddu a2, zero, zero
    jal Heap_Alloc
    daddu a3, zero, zero
    daddu a2, s0, zero
    sw v0, 0x14(s4)
    daddu a0, v0, zero
    jal func_0067ECC8
    daddu a1, zero, zero
    b L00489794
    daddu s2, zero, zero
L0048953C:
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    addiu t0, t0, -0x1360
    addiu t1, t1, -0x1350
    jal ScriptTable_GetNestedFloat
    sll s0, s2, 6
    lw v1, 0x14(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x0(v0)
    addiu t0, t0, -0x1360
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1348
    lw v1, 0x14(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x4(v0)
    addiu t0, t0, -0x1360
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1340
    lw v1, 0x14(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x8(v0)
    addiu t0, t0, -0x1338
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1350
    lw v1, 0x14(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x10(v0)
    addiu t0, t0, -0x1338
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1348
    lw v1, 0x14(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x14(v0)
    addiu t0, t0, -0x1338
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1340
    lw v1, 0x14(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x18(v0)
    addiu t0, t0, -0x1330
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1350
    lw v1, 0x14(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x20(v0)
    addiu t0, t0, -0x1330
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1348
    lw v1, 0x14(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    lui t1, 0x80
    daddu a0, s4, zero
    addu v0, v1, s0
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s2, zero
    swc1 $f0, 0x24(v0)
    addiu t0, t0, -0x1330
    jal ScriptTable_GetNestedFloat
    addiu t1, t1, -0x1340
    lw v1, 0x14(s4)
    lui v0, 0x3F80
    mtc1 v0, $f12
    lui t0, 0x80
    daddu a0, s4, zero
    daddu a1, s3, zero
    addu v0, v1, s0
    daddu a2, s1, zero
    daddu a3, s2, zero
    addiu t0, t0, -0x1320
    jal func_002A37F0
    swc1 $f0, 0x28(v0)
    lw v0, 0x14(s4)
    lui t0, 0x80
    mtc1 zero, $f12
    daddu a0, s4, zero
    daddu a1, s3, zero
    daddu a2, s1, zero
    addu v0, v0, s0
    daddu a3, s2, zero
    addiu t0, t0, -0x1310
    jal func_002A37F0
    swc1 $f0, 0x30(v0)
    lw v0, 0x14(s4)
    addiu s2, s2, 0x1
    addu v0, v0, s0
    swc1 $f0, 0x34(v0)
L00489794:
    slt v0, s2, s5
    bnel v0, zero, L0048953C
    lui v0, 0x3F80
    lwc1 $f12, -0x7744(gp)
L004897A4:
    lui a2, 0x80
    daddu a0, s4, zero
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x1300
    lwc1 $f12, -0x7744(gp)
    lui a2, 0x80
    swc1 $f0, 0x18(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x12F0
    lui a2, 0x80
    daddu a0, s4, zero
    swc1 $f0, 0x1C(s4)
    daddu a1, s3, zero
    mtc1 zero, $f12
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x12E0
    lui v0, 0x3F80
    lui a2, 0x80
    swc1 $f0, 0x20(s4)
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x12D0
    lui v0, 0x3F80
    lui a2, 0x80
    swc1 $f0, 0x24(s4)
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x12B0
    lui v0, 0x4120
    lui a2, 0x80
    swc1 $f0, 0x28(s4)
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x1298
    lui v0, 0x4120
    lui a2, 0x80
    swc1 $f0, 0x2C(s4)
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x1288
    lui a2, 0x80
    daddu a0, s4, zero
    swc1 $f0, 0x30(s4)
    daddu a1, s3, zero
    mtc1 zero, $f12
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x1270
    lui a2, 0x80
    daddu a0, s4, zero
    swc1 $f0, 0x34(s4)
    daddu a1, s3, zero
    mtc1 zero, $f12
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x1260
    lui v0, 0x4000
    lui a2, 0x80
    swc1 $f0, 0x38(s4)
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x1250
    lui v0, 0x4000
    lui a2, 0x80
    swc1 $f0, 0x44(s4)
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x1230
    lui a2, 0x80
    daddu a0, s4, zero
    swc1 $f0, 0x48(s4)
    daddu a1, s3, zero
    addiu a2, a2, -0x1218
    jal ScriptTable_GetInt
    addiu a3, zero, 0x3C
    lui a2, 0x80
    sw v0, 0x3C(s4)
    daddu a0, s4, zero
    daddu a1, s3, zero
    addiu a2, a2, -0x1208
    jal ScriptTable_GetInt
    addiu a3, zero, 0x3C
    sw v0, 0x40(s4)
    lui a2, 0x80
    lui v0, 0x4120
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x11F8
    lui v0, 0x41A0
    lui a2, 0x80
    swc1 $f0, 0x4C(s4)
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x11E8
    lui v0, 0x42A0
    lui a2, 0x80
    swc1 $f0, 0x50(s4)
    daddu a0, s4, zero
    mtc1 v0, $f12
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x11D8
    lui a2, 0x80
    daddu a0, s4, zero
    swc1 $f0, 0x54(s4)
    daddu a1, s3, zero
    addiu a2, a2, -0x11C0
    jal ScriptTable_GetInt
    daddu a3, zero, zero
    lui a2, 0x80
    sw v0, 0x58(s4)
    mtc1 zero, $f12
    daddu a0, s4, zero
    daddu a1, s3, zero
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x11A8
    lui a2, 0x80
    daddu a0, s4, zero
    swc1 $f0, 0x60(s4)
    daddu a1, s3, zero
    mtc1 zero, $f12
    jal ScriptTable_GetFloat
    addiu a2, a2, -0x1198
    swc1 $f0, 0x64(s4)
    lw v1, 0x58(s4)
    beql v1, zero, L00489AE0
    ld ra, 0x60(sp)
    lui v0, 0x80
    lw a1, -0x13A0(v0)
    jal func_001F5230
    daddu a0, s3, zero
    beqz v0, L00489ADC
    nop
    lui v0, 0x80
    addiu a0, sp, 0x70
    lw s1, -0x13A0(v0)
    daddu a1, s3, zero
    jal func_001F5340
    daddu a2, s1, zero
    jal SqObject_GetSize
    addiu a0, sp, 0x70
    daddu s0, v0, zero
    addiu a0, sp, 0x70
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lw v1, 0x58(s4)
    sll v0, s0, 2
    daddu a1, zero, zero
    daddu a2, zero, zero
    daddu a3, zero, zero
    mult s2, v1, v0
    jal Heap_Alloc
    daddu a0, s2, zero
    daddu a2, s2, zero
    sw v0, 0x5C(s4)
    daddu a0, v0, zero
    jal func_0067ECC8
    daddu a1, zero, zero
    b L00489AD0
    daddu s5, zero, zero
L00489A68:
    b L00489ABC
    daddu s2, zero, zero
L00489A70:
    addiu a2, s2, 0x1
    addiu a0, sp, 0xAC
    jal func_00681230
    addiu a1, a1, -0x1188
    daddu a0, s4, zero
    daddu a1, s3, zero
    daddu a2, s1, zero
    daddu a3, s5, zero
    addiu t0, sp, 0xAC
    jal func_002A46F0
    daddu t1, zero, zero
    lw a0, 0x58(s4)
    lw v1, 0x5C(s4)
    mult a0, s5, a0
    addu a0, s2, a0
    sll a0, a0, 2
    addiu s2, s2, 0x1
    addu v1, v1, a0
    sw v0, 0x0(v1)
L00489ABC:
    lw v1, 0x58(s4)
    slt v1, s2, v1
    bnel v1, zero, L00489A70
    lui a1, 0x80
    addiu s5, s5, 0x1
L00489AD0:
    slt v1, s5, s0
    bnez v1, L00489A68
    nop
L00489ADC:
    ld ra, 0x60(sp)
L00489AE0:
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on
/* CNutsSonicShrineRobo_vfunc00 was func_004890C0 (address 0x004890C0); evidence: analysis/naming/names.csv */
