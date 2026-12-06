/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BE0(void);
extern "C" void CVector_Destruct(void);
extern "C" void func_000DB420(void);
extern "C" void func_000E5FD0(void);
extern "C" void func_000E6010(void);
extern "C" void func_000E6190(void);
extern "C" void func_000E61D0(void);
extern "C" void func_000E6220(void);
extern "C" void func_00119B70(void);
extern "C" void sq_pushobject(void);
extern "C" void sq_getinteger_Wrapper4(void);
extern "C" void func_001F4520(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_CopyConstruct(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5340(void);
extern "C" void CVector_Construct36(void);
extern "C" void ScriptTable_GetIntIfNotNull(void);
extern "C" void func_002906E0(void);
extern "C" void func_002907C0(void);
extern "C" void func_00290820(void);
extern "C" void func_00307EC0(void);
extern "C" void func_00307F60(void);
extern "C" void func_00307FF0(void);
extern "C" void func_00539830(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_002913F0(void) {
    addiu sp, sp, -0x1610
    sd ra, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s0, a1, zero
    beqz s0, L00296664
    swc1 $f20, 0x0(sp)
    lw v0, -0x4C5C(gp)
    bnel v0, zero, L00291474
    lw s7, -0x4C5C(gp)
    lb v0, -0x5200(gp)
    bnel v0, zero, L0029146C
    addiu v0, gp, -0x51FC
    jal func_00307EC0
    addiu a0, gp, -0x51FC
    lui a1, 0x30
    lui a2, 0x88
    addiu a0, gp, -0x51FC
    addiu a1, a1, 0x7F00
    jal func_00539F80
    addiu a2, a2, 0x1410
    addiu v0, zero, 0x1
    sb v0, -0x5200(gp)
    addiu v0, gp, -0x51FC
L0029146C:
    sw v0, -0x4C5C(gp)
    lw s7, -0x4C5C(gp)
L00291474:
    daddu a2, s0, zero
    addiu a0, sp, 0x1498
    jal func_00307F60
    daddu a1, s7, zero
    lui a1, 0x7D
    addiu a0, sp, 0x1498
    addiu a1, a1, -0x4738
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s4, 0x574
    lui a1, 0x7D
    addiu a0, sp, 0x1498
    addiu a1, a1, -0x4728
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s4, 0x588
    lui a1, 0x7D
    addiu a0, sp, 0x1498
    addiu a1, a1, -0x4720
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s4, 0x574
    lui a1, 0x7D
    addiu a0, sp, 0x1498
    addiu a1, a1, -0x4710
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s4, 0x588
    lui a1, 0x7D
    addiu a0, sp, 0x1498
    addiu a1, a1, -0x4700
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s4, 0x578
    lui a1, 0x7D
    addiu a0, sp, 0x1498
    addiu a1, a1, -0x46F0
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s4, 0x58C
    lui a1, 0x7D
    addiu a0, sp, 0x1498
    addiu a1, a1, -0x46E0
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s4, 0x57C
    lui a1, 0x7D
    addiu a0, sp, 0x1498
    addiu a1, a1, -0x46D0
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s4, 0x590
    lui a1, 0x7D
    addiu a0, sp, 0x1498
    addiu a1, a1, -0x46C0
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s4, 0x580
    lui a1, 0x7D
    addiu a0, sp, 0x1498
    addiu a1, a1, -0x46B0
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s4, 0x594
    lui a1, 0x7D
    addiu a0, sp, 0x1498
    addiu a1, a1, -0x46A0
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s4, 0x584
    lui a1, 0x7D
    addiu a0, sp, 0x1498
    addiu a1, a1, -0x4690
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s4, 0x598
    lui a2, 0x7D
    addiu a0, sp, 0x6B8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4680
    lw v1, 0x6BC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x6B8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00291690
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x1488
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4680
    jal SqObject_GetSize
    addiu a0, sp, 0x1488
    daddu s0, v0, zero
    daddu s1, zero, zero
    slt at, s1, s0
L002915E0:
    beql at, zero, L00291678
    addiu s1, s1, 0x1
    addiu a0, sp, 0x6A8
    addiu a1, sp, 0x1488
    jal SquirrelObject_GetValueInt
    daddu a2, s1, zero
    lw v1, 0x6AC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x6A8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s2, v0, 0x1
    sltu v0, zero, s2
    xori v0, v0, 0x1
    beqz v0, L00291674
    nop
    addiu a0, sp, 0x1478
    addiu a1, sp, 0x1488
    jal SquirrelObject_GetValueInt
    daddu a2, s1, zero
    sll v0, s1, 3
    lui a1, 0x7D
    addu s2, s4, v0
    addiu a0, sp, 0x1478
    addiu a1, a1, -0x4670
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s2, 0x59C
    lui a1, 0x7D
    addiu a2, s2, 0x5A0
    addiu a0, sp, 0x1478
    jal ScriptTable_GetIntIfNotNull
    addiu a1, a1, -0x4668
    addiu a0, sp, 0x1478
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00291674:
    addiu s1, s1, 0x1
L00291678:
    slti v0, s1, 0x10
    bnel v0, zero, L002915E0
    slt at, s1, s0
    addiu a0, sp, 0x1488
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00291690:
    lui a2, 0x7D
    addiu a0, sp, 0x698
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4660
    lw v1, 0x69C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x698
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00291810
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x688
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4658
    lw v1, 0x68C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x688
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00291810
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x1468
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4658
    lui a2, 0x7D
    addiu a0, sp, 0x1458
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4660
    addiu a0, sp, 0x1148
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1468
    jal func_002907C0
    addiu a0, sp, 0x1148
    daddu s1, v0, zero
    addiu a0, sp, 0x1148
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1138
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1458
    addiu a0, sp, 0x1138
    jal func_00290820
    daddu a1, s1, zero
    daddu s0, v0, zero
    addiu a0, sp, 0x1138
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s1, 2
    addu v0, v0, s1
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s1, zero
    daddu a1, zero, zero
    b L002917E0
    addiu a0, zero, -0x1
L002917CC:
    addu v1, v1, a1
    sll v1, v1, 4
    addiu a1, a1, 0x1
    addu v1, v0, v1
    sw a0, 0x4(v1)
L002917E0:
    slt v1, a1, s1
    bnel v1, zero, L002917CC
    sll v1, a1, 2
    sw s1, 0x4B4(s4)
    addiu a0, sp, 0x1458
    sw s0, 0x4B8(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw v0, 0x4BC(s4)
    addiu a0, sp, 0x1468
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00291810:
    lui a2, 0x7D
    addiu a0, sp, 0x678
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4648
    lw v1, 0x67C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x678
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00291A2C
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x668
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4630
    lw v1, 0x66C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x668
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00291A2C
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x1448
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4630
    lui a2, 0x7D
    addiu a0, sp, 0x1438
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4648
    addiu a0, sp, 0x1128
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1448
    jal func_002907C0
    addiu a0, sp, 0x1128
    daddu s3, v0, zero
    addiu a0, sp, 0x1128
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1118
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1438
    addiu a0, sp, 0x1118
    jal func_00290820
    daddu a1, s3, zero
    daddu s1, v0, zero
    addiu a0, sp, 0x1118
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s3, 2
    addu v0, v0, s3
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s3, zero
    daddu s0, v0, zero
    daddu a0, zero, zero
    b L00291968
    addiu v1, zero, 0x2
L00291950:
    addu v0, v0, a0
    sll v0, v0, 4
    addiu a0, a0, 0x1
    addu v0, s0, v0
    sw v1, 0x4(v0)
    sw zero, 0x10(v0)
L00291968:
    slt v0, a0, s3
    bnel v0, zero, L00291950
    sll v0, a0, 2
    b L002919FC
    daddu s2, zero, zero
L0029197C:
    addiu a1, sp, 0x1438
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lw v1, 0x65C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x658
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s5, v0, 0x1
    sltu v0, zero, s5
    xori v0, v0, 0x1
    beql v0, zero, L002919FC
    addiu s2, s2, 0x1
    addiu a0, sp, 0x1428
    addiu a1, sp, 0x1438
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    sll v0, s2, 2
    lui a1, 0x7D
    addu v0, v0, s2
    addiu a0, sp, 0x1428
    sll v0, v0, 4
    addiu a1, a1, -0x4618
    addu v0, s0, v0
    jal ScriptTable_GetIntIfNotNull
    addiu a2, v0, 0x10
    addiu a0, sp, 0x1428
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L002919FC:
    slt v0, s2, s3
    bnel v0, zero, L0029197C
    addiu a0, sp, 0x658
    sw s3, 0x4C0(s4)
    addiu a0, sp, 0x1438
    sw s1, 0x4C4(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s0, 0x4C8(s4)
    addiu a0, sp, 0x1448
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00291A2C:
    lui a2, 0x7D
    addiu a0, sp, 0x648
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4610
    lw v1, 0x64C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x648
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00291C50
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x638
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4600
    lw v1, 0x63C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x638
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00291C50
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x1418
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4600
    lui a2, 0x7D
    addiu a0, sp, 0x1408
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4610
    addiu a0, sp, 0x1108
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1418
    jal func_002907C0
    addiu a0, sp, 0x1108
    daddu s3, v0, zero
    addiu a0, sp, 0x1108
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x10F8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1408
    addiu a0, sp, 0x10F8
    jal func_00290820
    daddu a1, s3, zero
    daddu s1, v0, zero
    addiu a0, sp, 0x10F8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s3, 2
    addu v0, v0, s3
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s3, zero
    daddu s0, v0, zero
    daddu a0, zero, zero
    b L00291B84
    addiu v1, zero, 0x4
L00291B6C:
    addu v0, v0, a0
    sll v0, v0, 4
    addiu a0, a0, 0x1
    addu v0, s0, v0
    sw v1, 0x4(v0)
    sw zero, 0x10(v0)
L00291B84:
    slt v0, a0, s3
    bnel v0, zero, L00291B6C
    sll v0, a0, 2
    b L00291C18
    daddu s2, zero, zero
L00291B98:
    addiu a1, sp, 0x1408
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lw v1, 0x62C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x628
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s5, v0, 0x1
    sltu v0, zero, s5
    xori v0, v0, 0x1
    beql v0, zero, L00291C18
    addiu s2, s2, 0x1
    addiu a0, sp, 0x13F8
    addiu a1, sp, 0x1408
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    sll v0, s2, 2
    lui a1, 0x7D
    addu v0, v0, s2
    addiu a0, sp, 0x13F8
    sll v0, v0, 4
    addiu a1, a1, -0x4618
    addu v0, s0, v0
    jal ScriptTable_GetIntIfNotNull
    addiu a2, v0, 0x10
    addiu a0, sp, 0x13F8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L00291C18:
    slt v0, s2, s3
    bnel v0, zero, L00291B98
    addiu a0, sp, 0x628
    sw s3, 0x4CC(s4)
    addiu a0, sp, 0x1408
    sw s1, 0x4D0(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s0, 0x4D4(s4)
    addiu a0, sp, 0x1418
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    b L00291E6C
    nop
L00291C50:
    lui a2, 0x7D
    addiu a0, sp, 0x618
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4660
    lw v1, 0x61C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x618
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00291E6C
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x608
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4658
    lw v1, 0x60C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x608
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00291E6C
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x13E8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4658
    lui a2, 0x7D
    addiu a0, sp, 0x13D8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4660
    addiu a0, sp, 0x10E8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x13E8
    jal func_002907C0
    addiu a0, sp, 0x10E8
    daddu s3, v0, zero
    addiu a0, sp, 0x10E8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x10D8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x13D8
    addiu a0, sp, 0x10D8
    jal func_00290820
    daddu a1, s3, zero
    daddu s1, v0, zero
    addiu a0, sp, 0x10D8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s3, 2
    addu v0, v0, s3
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s3, zero
    daddu s0, v0, zero
    daddu a0, zero, zero
    b L00291DA8
    addiu v1, zero, 0x4
L00291D90:
    addu v0, v0, a0
    sll v0, v0, 4
    addiu a0, a0, 0x1
    addu v0, s0, v0
    sw v1, 0x4(v0)
    sw zero, 0x10(v0)
L00291DA8:
    slt v0, a0, s3
    bnel v0, zero, L00291D90
    sll v0, a0, 2
    b L00291E3C
    daddu s2, zero, zero
L00291DBC:
    addiu a1, sp, 0x13D8
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lw v1, 0x5FC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x5F8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s5, v0, 0x1
    sltu v0, zero, s5
    xori v0, v0, 0x1
    beql v0, zero, L00291E3C
    addiu s2, s2, 0x1
    addiu a0, sp, 0x13C8
    addiu a1, sp, 0x13D8
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    sll v0, s2, 2
    lui a1, 0x7D
    addu v0, v0, s2
    addiu a0, sp, 0x13C8
    sll v0, v0, 4
    addiu a1, a1, -0x4618
    addu v0, s0, v0
    jal ScriptTable_GetIntIfNotNull
    addiu a2, v0, 0x10
    addiu a0, sp, 0x13C8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L00291E3C:
    slt v0, s2, s3
    bnel v0, zero, L00291DBC
    addiu a0, sp, 0x5F8
    sw s3, 0x4CC(s4)
    addiu a0, sp, 0x13D8
    sw s1, 0x4D0(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s0, 0x4D4(s4)
    addiu a0, sp, 0x13E8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00291E6C:
    lui a2, 0x7D
    addiu a0, sp, 0x5E8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x45E8
    lw v1, 0x5EC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x5E8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00292470
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x5D8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x45D0
    lw v1, 0x5DC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x5D8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00292470
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x13B8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x45D0
    lui a2, 0x7D
    addiu a0, sp, 0x13A8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x45E8
    addiu a0, sp, 0x10C8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x13B8
    jal func_002907C0
    addiu a0, sp, 0x10C8
    daddu s3, v0, zero
    addiu a0, sp, 0x10C8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x10B8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x13A8
    addiu a0, sp, 0x10B8
    jal func_00290820
    daddu a1, s3, zero
    daddu s6, v0, zero
    addiu a0, sp, 0x10B8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s3, 2
    addu v0, v0, s3
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s3, zero
    daddu s1, v0, zero
    b L00292028
    daddu s2, zero, zero
L00291FA8:
    addiu v0, zero, 0x6
    addu v1, v1, s2
    addiu a0, sp, 0x270
    sll v1, v1, 4
    addu s0, s1, v1
    jal CVector_Construct36
    sw v0, 0x4(s0)
    lbu v0, 0x270(sp)
    addiu a0, sp, 0xA0
    addiu a1, s0, 0x20
    addiu a2, sp, 0x280
    sb v0, 0x10(s0)
    lbu v0, 0x271(sp)
    sb v0, 0x11(s0)
    lwc1 $f0, 0x274(sp)
    jal func_000DB420
    swc1 $f0, 0x14(s0)
    addiu a0, sp, 0xA0
    jal CVector_Destruct
    addiu a1, zero, -0x1
    lwc1 $f0, 0x290(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu s2, s2, 0x1
    swc1 $f0, 0x30(s0)
    lwc1 $f0, 0x294(sp)
    swc1 $f0, 0x34(s0)
    lwc1 $f0, 0x298(sp)
    swc1 $f0, 0x38(s0)
    lwc1 $f0, 0x29C(sp)
    swc1 $f0, 0x3C(s0)
    sw v0, 0x28C(sp)
L00292028:
    slt v0, s2, s3
    bnel v0, zero, L00291FA8
    sll v1, s2, 2
    b L00292440
    daddu s2, zero, zero
L0029203C:
    addiu a1, sp, 0x13A8
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lw v1, 0x5CC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x5C8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beql v0, zero, L00292440
    addiu s2, s2, 0x1
    addiu a0, sp, 0x1398
    addiu a1, sp, 0x13A8
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    sll v0, s2, 2
    lui a2, 0x7D
    addu v0, v0, s2
    addiu a0, sp, 0x10A8
    sll v0, v0, 4
    addiu a1, sp, 0x1398
    addu v0, s1, v0
    addiu a2, a2, -0x45B0
    jal func_001F5340
    addiu s0, v0, 0x10
    ldr a1, 0x10AC(sp)
    ldl a1, 0x10B3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s5, v0, zero
    sltu v0, zero, s5
    addiu a0, sp, 0x10A8
    sb v0, 0x0(s0)
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x1098
    addiu a1, sp, 0x1398
    jal func_001F5340
    addiu a2, a2, -0x4590
    ldr a1, 0x109C(sp)
    ldl a1, 0x10A3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s5, v0, zero
    sltu v0, zero, s5
    addiu a0, sp, 0x1098
    sb v0, 0x1(s0)
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x1088
    addiu a1, sp, 0x1398
    jal func_001F5340
    addiu a2, a2, -0x4570
    ldr a1, 0x108C(sp)
    ldl a1, 0x1093(sp)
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
    addiu a0, sp, 0x1088
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x4(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x1078
    addiu a1, sp, 0x1398
    jal func_001F5340
    addiu a2, a2, -0x4550
    lui a2, 0x7D
    addiu a0, sp, 0x1068
    addiu a1, sp, 0x1078
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0x106C(sp)
    ldl a1, 0x1073(sp)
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
    addiu a0, sp, 0x1068
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x10(s0)
    addiu a0, sp, 0x1078
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x1058
    addiu a1, sp, 0x1398
    jal func_001F5340
    addiu a2, a2, -0x4550
    lui a2, 0x7D
    addiu a0, sp, 0x1048
    addiu a1, sp, 0x1058
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0x104C(sp)
    ldl a1, 0x1053(sp)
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
    addiu a0, sp, 0x1048
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x14(s0)
    addiu a0, sp, 0x1058
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x1038
    addiu a1, sp, 0x1398
    jal func_001F5340
    addiu a2, a2, -0x4550
    lui a2, 0x7D
    addiu a0, sp, 0x1028
    addiu a1, sp, 0x1038
    jal func_001F5340
    addiu a2, a2, -0x4528
    ldr a1, 0x102C(sp)
    ldl a1, 0x1033(sp)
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
    addiu a0, sp, 0x1028
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x18(s0)
    addiu a0, sp, 0x1038
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x1018
    addiu a1, sp, 0x1398
    jal func_001F5340
    addiu a2, a2, -0x4520
    ldr a1, 0x101C(sp)
    ldl a1, 0x1023(sp)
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
    addiu a0, sp, 0x1018
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x20(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x1008
    addiu a1, sp, 0x1398
    jal func_001F5340
    addiu a2, a2, -0x4510
    ldr a1, 0x100C(sp)
    ldl a1, 0x1013(sp)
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
    addiu a0, sp, 0x1008
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x24(s0)
    lui a2, 0x7D
    addiu a0, sp, 0xFF8
    addiu a1, sp, 0x1398
    jal func_001F5340
    addiu a2, a2, -0x44F0
    ldr a1, 0xFFC(sp)
    ldl a1, 0x1003(sp)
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
    addiu a0, sp, 0xFF8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x28(s0)
    lui a1, 0x7D
    addiu a2, s0, 0x2C
    addiu a0, sp, 0x1398
    jal func_002906E0
    addiu a1, a1, -0x44D0
    addiu a0, sp, 0x1398
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L00292440:
    slt v0, s2, s3
    bnel v0, zero, L0029203C
    addiu a0, sp, 0x5C8
    sw s3, 0x4D8(s4)
    addiu a0, sp, 0x13A8
    sw s6, 0x4DC(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s1, 0x4E0(s4)
    addiu a0, sp, 0x13B8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00292470:
    lui a2, 0x7D
    addiu a0, sp, 0x5B8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x44C0
    lw v1, 0x5BC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x5B8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L002926D4
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x5A8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x44B0
    lw v1, 0x5AC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x5A8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L002926D4
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x1388
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x44B0
    lui a2, 0x7D
    addiu a0, sp, 0x1378
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x44C0
    addiu a0, sp, 0xFE8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1388
    jal func_002907C0
    addiu a0, sp, 0xFE8
    daddu s2, v0, zero
    addiu a0, sp, 0xFE8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xFD8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1378
    addiu a0, sp, 0xFD8
    jal func_00290820
    daddu a1, s2, zero
    daddu s5, v0, zero
    addiu a0, sp, 0xFD8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s2, 2
    addu v0, v0, s2
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s2, zero
    daddu s0, v0, zero
    daddu a1, zero, zero
    addiu a0, zero, 0x7
    b L002925CC
    addiu v1, zero, -0x1
L002925B4:
    addu v0, v0, a1
    sll v0, v0, 4
    addiu a1, a1, 0x1
    addu v0, s0, v0
    sw a0, 0x4(v0)
    sw v1, 0x10(v0)
L002925CC:
    slt v0, a1, s2
    bnel v0, zero, L002925B4
    sll v0, a1, 2
    b L002926A4
    daddu s1, zero, zero
L002925E0:
    addiu a1, sp, 0x1378
    jal SquirrelObject_GetValueInt
    daddu a2, s1, zero
    lw v1, 0x59C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x598
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s3, v0, 0x1
    sltu v0, zero, s3
    xori v0, v0, 0x1
    beql v0, zero, L002926A4
    addiu s1, s1, 0x1
    addiu a0, sp, 0x1368
    addiu a1, sp, 0x1378
    jal SquirrelObject_GetValueInt
    daddu a2, s1, zero
    lui a2, 0x7D
    addiu a0, sp, 0xFC8
    addiu a1, sp, 0x1368
    jal func_001F5340
    addiu a2, a2, -0x44A0
    ldr a1, 0xFCC(sp)
    ldl a1, 0xFD3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s3, v0, zero
    sll v0, s1, 2
    addiu a0, sp, 0xFC8
    addu v0, v0, s1
    addiu a1, zero, -0x1
    sll v0, v0, 4
    addu v0, s0, v0
    jal SquirrelObject_Destruct
    sw s3, 0x10(v0)
    addiu a0, sp, 0x1368
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s1, s1, 0x1
L002926A4:
    slt v0, s1, s2
    bnel v0, zero, L002925E0
    addiu a0, sp, 0x598
    sw s2, 0x4E4(s4)
    addiu a0, sp, 0x1378
    sw s5, 0x4E8(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s0, 0x4EC(s4)
    addiu a0, sp, 0x1388
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L002926D4:
    lui a2, 0x7D
    addiu a0, sp, 0x588
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4498
    lw v1, 0x58C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x588
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00292D40
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x578
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4488
    lw v1, 0x57C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x578
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00292D40
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x1358
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4488
    lui a2, 0x7D
    addiu a0, sp, 0x1348
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4498
    addiu a0, sp, 0xFB8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1358
    jal func_002907C0
    addiu a0, sp, 0xFB8
    daddu s3, v0, zero
    addiu a0, sp, 0xFB8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xFA8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1348
    addiu a0, sp, 0xFA8
    jal func_00290820
    daddu a1, s3, zero
    daddu s6, v0, zero
    addiu a0, sp, 0xFA8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s3, 2
    addu v0, v0, s3
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s3, zero
    daddu s1, v0, zero
    b L00292898
    daddu s2, zero, zero
L00292810:
    addiu v0, zero, 0x8
    addu v1, v1, s2
    addiu a0, sp, 0x230
    sll v1, v1, 4
    addu s0, s1, v1
    jal func_000E6220
    sw v0, 0x4(s0)
    lw v0, 0x230(sp)
    addiu s2, s2, 0x1
    sw v0, 0x10(s0)
    lw v0, 0x234(sp)
    sw v0, 0x14(s0)
    lwc1 $f2, 0x238(sp)
    lwc1 $f1, 0x23C(sp)
    lwc1 $f0, 0x240(sp)
    swc1 $f2, 0x18(s0)
    swc1 $f1, 0x1C(s0)
    swc1 $f0, 0x20(s0)
    lwc1 $f2, 0x244(sp)
    lwc1 $f1, 0x248(sp)
    lwc1 $f0, 0x24C(sp)
    swc1 $f2, 0x24(s0)
    swc1 $f1, 0x28(s0)
    swc1 $f0, 0x2C(s0)
    lw v0, 0x250(sp)
    sw v0, 0x30(s0)
    lw v0, 0x254(sp)
    sw v0, 0x34(s0)
    lwc1 $f2, 0x258(sp)
    lwc1 $f1, 0x25C(sp)
    lwc1 $f0, 0x260(sp)
    swc1 $f2, 0x38(s0)
    swc1 $f1, 0x3C(s0)
    swc1 $f0, 0x40(s0)
L00292898:
    slt v0, s2, s3
    bnel v0, zero, L00292810
    sll v1, s2, 2
    b L00292D10
    daddu s2, zero, zero
L002928AC:
    addiu a1, sp, 0x1348
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lw v1, 0x56C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x568
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beql v0, zero, L00292D10
    addiu s2, s2, 0x1
    addiu a0, sp, 0x1338
    addiu a1, sp, 0x1348
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    sll v0, s2, 2
    lui a2, 0x7D
    addu v0, v0, s2
    addiu a0, sp, 0xF98
    sll v0, v0, 4
    addiu a1, sp, 0x1338
    addu v0, s1, v0
    addiu a2, a2, -0x4478
    jal func_001F5340
    addiu s0, v0, 0x10
    ldr a1, 0xF9C(sp)
    ldl a1, 0xFA3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s5, v0, zero
    addiu a0, sp, 0xF98
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s5, 0x0(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x558
    addiu a1, sp, 0x1338
    jal func_001F5340
    addiu a2, a2, -0x4670
    lw v1, 0x55C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x558
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s5, v0, 0x1
    sltu v0, zero, s5
    xori v0, v0, 0x1
    beqz v0, L00292A00
    nop
    lui a2, 0x7D
    addiu a0, sp, 0xF88
    addiu a1, sp, 0x1338
    jal func_001F5340
    addiu a2, a2, -0x4670
    ldr a1, 0xF8C(sp)
    ldl a1, 0xF93(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s5, v0, zero
    addiu a0, sp, 0xF88
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s5, 0x4(s0)
L00292A00:
    lui a2, 0x7D
    addiu a0, sp, 0xF78
    addiu a1, sp, 0x1338
    jal func_001F5340
    addiu a2, a2, -0x4470
    lui a2, 0x7D
    addiu a0, sp, 0xF68
    addiu a1, sp, 0xF78
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0xF6C(sp)
    ldl a1, 0xF73(sp)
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
    addiu a0, sp, 0xF68
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x8(s0)
    addiu a0, sp, 0xF78
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xF58
    addiu a1, sp, 0x1338
    jal func_001F5340
    addiu a2, a2, -0x4470
    lui a2, 0x7D
    addiu a0, sp, 0xF48
    addiu a1, sp, 0xF58
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0xF4C(sp)
    ldl a1, 0xF53(sp)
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
    addiu a0, sp, 0xF48
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0xC(s0)
    addiu a0, sp, 0xF58
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xF38
    addiu a1, sp, 0x1338
    jal func_001F5340
    addiu a2, a2, -0x4470
    lui a2, 0x7D
    addiu a0, sp, 0xF28
    addiu a1, sp, 0xF38
    jal func_001F5340
    addiu a2, a2, -0x4528
    ldr a1, 0xF2C(sp)
    ldl a1, 0xF33(sp)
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
    addiu a0, sp, 0xF28
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x10(s0)
    addiu a0, sp, 0xF38
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x548
    addiu a1, sp, 0x1338
    jal func_001F5340
    addiu a2, a2, -0x4460
    lw v1, 0x54C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x548
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s5, v0, 0x1
    sltu v0, zero, s5
    xori v0, v0, 0x1
    beqz v0, L00292C9C
    nop
    lui a2, 0x7D
    addiu a0, sp, 0xF18
    addiu a1, sp, 0x1338
    jal func_001F5340
    addiu a2, a2, -0x4460
    lui a2, 0x7D
    addiu a0, sp, 0xF08
    addiu a1, sp, 0xF18
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0xF0C(sp)
    ldl a1, 0xF13(sp)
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
    addiu a0, sp, 0xF08
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x14(s0)
    addiu a0, sp, 0xF18
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xEF8
    addiu a1, sp, 0x1338
    jal func_001F5340
    addiu a2, a2, -0x4460
    lui a2, 0x7D
    addiu a0, sp, 0xEE8
    addiu a1, sp, 0xEF8
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0xEEC(sp)
    ldl a1, 0xEF3(sp)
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
    addiu a0, sp, 0xEE8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x18(s0)
    addiu a0, sp, 0xEF8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00292C9C:
    lui a1, 0x7D
    addiu a0, sp, 0x1338
    addiu a1, a1, -0x4458
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s0, 0x20
    lui a1, 0x7D
    addiu a0, sp, 0x1338
    addiu a1, a1, -0x4450
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s0, 0x24
    lui a1, 0x7D
    addiu a0, sp, 0x1338
    addiu a1, a1, -0x4440
    jal func_002906E0
    addiu a2, s0, 0x28
    lui a1, 0x7D
    addiu a0, sp, 0x1338
    addiu a1, a1, -0x4430
    jal func_002906E0
    addiu a2, s0, 0x2C
    lui a1, 0x7D
    addiu a2, s0, 0x30
    addiu a0, sp, 0x1338
    jal func_002906E0
    addiu a1, a1, -0x4420
    addiu a0, sp, 0x1338
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L00292D10:
    slt v0, s2, s3
    bnel v0, zero, L002928AC
    addiu a0, sp, 0x568
    sw s3, 0x4F0(s4)
    addiu a0, sp, 0x1348
    sw s6, 0x4F4(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s1, 0x4F8(s4)
    addiu a0, sp, 0x1358
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00292D40:
    lui a2, 0x7D
    addiu a0, sp, 0x538
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4410
    lw v1, 0x53C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x538
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L002933E8
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x528
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4400
    lw v1, 0x52C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x528
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L002933E8
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x1328
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4400
    lui a2, 0x7D
    addiu a0, sp, 0x1318
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4410
    addiu a0, sp, 0xED8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1328
    jal func_002907C0
    addiu a0, sp, 0xED8
    daddu s3, v0, zero
    addiu a0, sp, 0xED8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xEC8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1318
    addiu a0, sp, 0xEC8
    jal func_00290820
    daddu a1, s3, zero
    daddu s6, v0, zero
    addiu a0, sp, 0xEC8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s3, 2
    addu v0, v0, s3
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s3, zero
    daddu s1, v0, zero
    b L00292F1C
    daddu s2, zero, zero
L00292E7C:
    addiu v0, zero, 0x9
    addu v1, v1, s2
    addiu a0, sp, 0x1F0
    sll v1, v1, 4
    addu s0, s1, v1
    jal func_000E61D0
    sw v0, 0x4(s0)
    lw v0, 0x1F0(sp)
    addiu s2, s2, 0x1
    sw v0, 0x10(s0)
    lw v0, 0x1F4(sp)
    sw v0, 0x14(s0)
    lw v0, 0x1F8(sp)
    sw v0, 0x18(s0)
    lwc1 $f2, 0x1FC(sp)
    lwc1 $f1, 0x200(sp)
    lwc1 $f0, 0x204(sp)
    swc1 $f2, 0x1C(s0)
    swc1 $f1, 0x20(s0)
    swc1 $f0, 0x24(s0)
    lwc1 $f2, 0x208(sp)
    lwc1 $f1, 0x20C(sp)
    lwc1 $f0, 0x210(sp)
    swc1 $f2, 0x28(s0)
    swc1 $f1, 0x2C(s0)
    swc1 $f0, 0x30(s0)
    lwc1 $f2, 0x214(sp)
    lwc1 $f1, 0x218(sp)
    lwc1 $f0, 0x21C(sp)
    swc1 $f2, 0x34(s0)
    swc1 $f1, 0x38(s0)
    swc1 $f0, 0x3C(s0)
    lw v0, 0x220(sp)
    sw v0, 0x40(s0)
    lwc1 $f2, 0x224(sp)
    lwc1 $f1, 0x228(sp)
    lwc1 $f0, 0x22C(sp)
    swc1 $f2, 0x44(s0)
    swc1 $f1, 0x48(s0)
    swc1 $f0, 0x4C(s0)
L00292F1C:
    slt v0, s2, s3
    bnel v0, zero, L00292E7C
    sll v1, s2, 2
    b L002933B8
    daddu s2, zero, zero
L00292F30:
    addiu a1, sp, 0x1318
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lw v1, 0x51C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x518
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beql v0, zero, L002933B8
    addiu s2, s2, 0x1
    addiu a0, sp, 0x1308
    addiu a1, sp, 0x1318
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    sll v0, s2, 2
    lui a2, 0x7D
    addu v0, v0, s2
    addiu a0, sp, 0xEB8
    sll v0, v0, 4
    addiu a1, sp, 0x1308
    addu v0, s1, v0
    addiu a2, a2, -0x4670
    jal func_001F5340
    addiu s0, v0, 0x10
    ldr a1, 0xEBC(sp)
    ldl a1, 0xEC3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s5, v0, zero
    addiu a0, sp, 0xEB8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s5, 0x0(s0)
    lui a2, 0x7D
    addiu a0, sp, 0xEA8
    addiu a1, sp, 0x1308
    jal func_001F5340
    addiu a2, a2, -0x43F0
    ldr a1, 0xEAC(sp)
    ldl a1, 0xEB3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s5, v0, zero
    addiu a0, sp, 0xEA8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s5, 0x4(s0)
    lui a2, 0x7D
    addiu a0, sp, 0xE98
    addiu a1, sp, 0x1308
    jal func_001F5340
    addiu a2, a2, -0x43E0
    ldr a1, 0xE9C(sp)
    ldl a1, 0xEA3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s5, v0, zero
    addiu a0, sp, 0xE98
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s5, 0x8(s0)
    lui a2, 0x7D
    addiu a0, sp, 0xE88
    addiu a1, sp, 0x1308
    jal func_001F5340
    addiu a2, a2, -0x43D0
    ldr a1, 0xE8C(sp)
    ldl a1, 0xE93(sp)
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
    addiu a0, sp, 0xE88
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0xC(s0)
    lui a2, 0x7D
    addiu a0, sp, 0xE78
    addiu a1, sp, 0x1308
    jal func_001F5340
    addiu a2, a2, -0x43C0
    ldr a1, 0xE7C(sp)
    ldl a1, 0xE83(sp)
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
    addiu a0, sp, 0xE78
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x10(s0)
    lui a2, 0x7D
    addiu a0, sp, 0xE68
    addiu a1, sp, 0x1308
    jal func_001F5340
    addiu a2, a2, -0x43B0
    ldr a1, 0xE6C(sp)
    ldl a1, 0xE73(sp)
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
    addiu a0, sp, 0xE68
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x14(s0)
    lui a2, 0x7D
    addiu a0, sp, 0xE58
    addiu a1, sp, 0x1308
    jal func_001F5340
    addiu a2, a2, -0x43A0
    ldr a1, 0xE5C(sp)
    ldl a1, 0xE63(sp)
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
    addiu a0, sp, 0xE58
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x18(s0)
    lui a2, 0x7D
    addiu a0, sp, 0xE48
    addiu a1, sp, 0x1308
    jal func_001F5340
    addiu a2, a2, -0x4390
    ldr a1, 0xE4C(sp)
    ldl a1, 0xE53(sp)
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
    addiu a0, sp, 0xE48
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x1C(s0)
    lui a2, 0x7D
    addiu a0, sp, 0xE38
    addiu a1, sp, 0x1308
    jal func_001F5340
    addiu a2, a2, -0x4380
    ldr a1, 0xE3C(sp)
    ldl a1, 0xE43(sp)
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
    addiu a0, sp, 0xE38
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x20(s0)
    lui a2, 0x7D
    addiu a0, sp, 0xE28
    addiu a1, sp, 0x1308
    jal func_001F5340
    addiu a2, a2, -0x4370
    ldr a1, 0xE2C(sp)
    ldl a1, 0xE33(sp)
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
    addiu a0, sp, 0xE28
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x24(s0)
    lui a2, 0x7D
    addiu a0, sp, 0xE18
    addiu a1, sp, 0x1308
    jal func_001F5340
    addiu a2, a2, -0x4368
    ldr a1, 0xE1C(sp)
    ldl a1, 0xE23(sp)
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
    addiu a0, sp, 0xE18
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x28(s0)
    lui a1, 0x7D
    addiu a0, sp, 0x1308
    addiu a1, a1, -0x4450
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s0, 0x30
    lui a1, 0x7D
    addiu a0, sp, 0x1308
    addiu a1, a1, -0x4440
    jal func_002906E0
    addiu a2, s0, 0x34
    lui a1, 0x7D
    addiu a0, sp, 0x1308
    addiu a1, a1, -0x4430
    jal func_002906E0
    addiu a2, s0, 0x38
    lui a1, 0x7D
    addiu a2, s0, 0x3C
    addiu a0, sp, 0x1308
    jal func_002906E0
    addiu a1, a1, -0x4420
    addiu a0, sp, 0x1308
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L002933B8:
    slt v0, s2, s3
    bnel v0, zero, L00292F30
    addiu a0, sp, 0x518
    sw s3, 0x4FC(s4)
    addiu a0, sp, 0x1318
    sw s6, 0x500(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s1, 0x504(s4)
    addiu a0, sp, 0x1328
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L002933E8:
    lui a2, 0x7D
    addiu a0, sp, 0x508
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4360
    lw v1, 0x50C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x508
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00293AB0
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x4F8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4350
    lw v1, 0x4FC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x4F8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00293AB0
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x12F8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4350
    lui a2, 0x7D
    addiu a0, sp, 0x12E8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4360
    addiu a0, sp, 0xE08
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x12F8
    jal func_002907C0
    addiu a0, sp, 0xE08
    daddu s3, v0, zero
    addiu a0, sp, 0xE08
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xDF8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x12E8
    addiu a0, sp, 0xDF8
    jal func_00290820
    daddu a1, s3, zero
    daddu s6, v0, zero
    addiu a0, sp, 0xDF8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s3, 2
    addu v0, v0, s3
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s3, zero
    daddu s1, v0, zero
    b L002935A4
    daddu s2, zero, zero
L00293524:
    addiu v0, zero, 0xA
    addu v1, v1, s2
    addiu a0, sp, 0x1C0
    sll v1, v1, 4
    addu s0, s1, v1
    jal func_000E6190
    sw v0, 0x4(s0)
    lw v0, 0x1C0(sp)
    addiu s2, s2, 0x1
    sw v0, 0x10(s0)
    lwc1 $f2, 0x1C4(sp)
    lwc1 $f1, 0x1C8(sp)
    lwc1 $f0, 0x1CC(sp)
    swc1 $f2, 0x14(s0)
    swc1 $f1, 0x18(s0)
    swc1 $f0, 0x1C(s0)
    lwc1 $f2, 0x1D0(sp)
    lwc1 $f1, 0x1D4(sp)
    lwc1 $f0, 0x1D8(sp)
    swc1 $f2, 0x20(s0)
    swc1 $f1, 0x24(s0)
    swc1 $f0, 0x28(s0)
    lwc1 $f0, 0x1DC(sp)
    swc1 $f0, 0x2C(s0)
    lw v0, 0x1E0(sp)
    sw v0, 0x30(s0)
    lwc1 $f2, 0x1E4(sp)
    lwc1 $f1, 0x1E8(sp)
    lwc1 $f0, 0x1EC(sp)
    swc1 $f2, 0x34(s0)
    swc1 $f1, 0x38(s0)
    swc1 $f0, 0x3C(s0)
L002935A4:
    slt v0, s2, s3
    bnel v0, zero, L00293524
    sll v1, s2, 2
    b L00293A80
    daddu s2, zero, zero
L002935B8:
    addiu a1, sp, 0x12E8
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lw v1, 0x4EC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x4E8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beql v0, zero, L00293A80
    addiu s2, s2, 0x1
    addiu a0, sp, 0x12D8
    addiu a1, sp, 0x12E8
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    sll v0, s2, 2
    lui a2, 0x7D
    addu v0, v0, s2
    addiu a0, sp, 0x4D8
    sll v0, v0, 4
    addiu a1, sp, 0x12D8
    addu v0, s1, v0
    addiu a2, a2, -0x4670
    jal func_001F5340
    addiu s0, v0, 0x10
    lw v1, 0x4DC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x4D8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s5, v0, 0x1
    sltu v0, zero, s5
    xori v0, v0, 0x1
    beqz v0, L002936B4
    nop
    lui a2, 0x7D
    addiu a0, sp, 0xDE8
    addiu a1, sp, 0x12D8
    jal func_001F5340
    addiu a2, a2, -0x4670
    ldr a1, 0xDEC(sp)
    ldl a1, 0xDF3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s5, v0, zero
    addiu a0, sp, 0xDE8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s5, 0x0(s0)
L002936B4:
    lui a2, 0x7D
    addiu a0, sp, 0xDD8
    addiu a1, sp, 0x12D8
    jal func_001F5340
    addiu a2, a2, -0x4470
    lui a2, 0x7D
    addiu a0, sp, 0xDC8
    addiu a1, sp, 0xDD8
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0xDCC(sp)
    ldl a1, 0xDD3(sp)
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
    addiu a0, sp, 0xDC8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x4(s0)
    addiu a0, sp, 0xDD8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xDB8
    addiu a1, sp, 0x12D8
    jal func_001F5340
    addiu a2, a2, -0x4470
    lui a2, 0x7D
    addiu a0, sp, 0xDA8
    addiu a1, sp, 0xDB8
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0xDAC(sp)
    ldl a1, 0xDB3(sp)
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
    addiu a0, sp, 0xDA8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x8(s0)
    addiu a0, sp, 0xDB8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xD98
    addiu a1, sp, 0x12D8
    jal func_001F5340
    addiu a2, a2, -0x4470
    lui a2, 0x7D
    addiu a0, sp, 0xD88
    addiu a1, sp, 0xD98
    jal func_001F5340
    addiu a2, a2, -0x4528
    ldr a1, 0xD8C(sp)
    ldl a1, 0xD93(sp)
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
    addiu a0, sp, 0xD88
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0xC(s0)
    addiu a0, sp, 0xD98
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xD78
    addiu a1, sp, 0x12D8
    jal func_001F5340
    addiu a2, a2, -0x4338
    lui a2, 0x7D
    addiu a0, sp, 0xD68
    addiu a1, sp, 0xD78
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0xD6C(sp)
    ldl a1, 0xD73(sp)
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
    addiu a0, sp, 0xD68
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x10(s0)
    addiu a0, sp, 0xD78
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xD58
    addiu a1, sp, 0x12D8
    jal func_001F5340
    addiu a2, a2, -0x4338
    lui a2, 0x7D
    addiu a0, sp, 0xD48
    addiu a1, sp, 0xD58
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0xD4C(sp)
    ldl a1, 0xD53(sp)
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
    addiu a0, sp, 0xD48
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x14(s0)
    addiu a0, sp, 0xD58
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xD38
    addiu a1, sp, 0x12D8
    jal func_001F5340
    addiu a2, a2, -0x4338
    lui a2, 0x7D
    addiu a0, sp, 0xD28
    addiu a1, sp, 0xD38
    jal func_001F5340
    addiu a2, a2, -0x4528
    ldr a1, 0xD2C(sp)
    ldl a1, 0xD33(sp)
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
    addiu a0, sp, 0xD28
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x18(s0)
    addiu a0, sp, 0xD38
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x4C8
    addiu a1, sp, 0x12D8
    jal func_001F5340
    addiu a2, a2, -0x4368
    lw v1, 0x4CC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x4C8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s5, v0, 0x1
    sltu v0, zero, s5
    xori v0, v0, 0x1
    beqz v0, L00293A20
    nop
    lui a2, 0x7D
    addiu a0, sp, 0xD18
    addiu a1, sp, 0x12D8
    jal func_001F5340
    addiu a2, a2, -0x4368
    ldr a1, 0xD1C(sp)
    ldl a1, 0xD23(sp)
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
    addiu a0, sp, 0xD18
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x1C(s0)
L00293A20:
    lui a1, 0x7D
    addiu a0, sp, 0x12D8
    addiu a1, a1, -0x4450
    jal ScriptTable_GetIntIfNotNull
    addiu a2, s0, 0x20
    lui a1, 0x7D
    addiu a0, sp, 0x12D8
    addiu a1, a1, -0x4440
    jal func_002906E0
    addiu a2, s0, 0x24
    lui a1, 0x7D
    addiu a0, sp, 0x12D8
    addiu a1, a1, -0x4430
    jal func_002906E0
    addiu a2, s0, 0x28
    lui a1, 0x7D
    addiu a2, s0, 0x2C
    addiu a0, sp, 0x12D8
    jal func_002906E0
    addiu a1, a1, -0x4420
    addiu a0, sp, 0x12D8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L00293A80:
    slt v0, s2, s3
    bnel v0, zero, L002935B8
    addiu a0, sp, 0x4E8
    sw s3, 0x508(s4)
    addiu a0, sp, 0x12E8
    sw s6, 0x50C(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s1, 0x510(s4)
    addiu a0, sp, 0x12F8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00293AB0:
    lui a2, 0x7D
    addiu a0, sp, 0x4B8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4330
    lw v1, 0x4BC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x4B8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00293F7C
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x4A8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4320
    lw v1, 0x4AC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x4A8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00293F7C
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x12C8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4320
    lui a2, 0x7D
    addiu a0, sp, 0x12B8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4330
    addiu a0, sp, 0xD08
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x12C8
    jal func_002907C0
    addiu a0, sp, 0xD08
    daddu s2, v0, zero
    addiu a0, sp, 0xD08
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xCF8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x12B8
    addiu a0, sp, 0xCF8
    jal func_00290820
    daddu a1, s2, zero
    daddu s5, v0, zero
    addiu a0, sp, 0xCF8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s2, 2
    addu v0, v0, s2
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s2, zero
    daddu s0, v0, zero
    blez s2, L00293C84
    daddu a0, zero, zero
    lwc1 $f6, -0x7EC0(gp)
    lui v0, 0x4118
    lwc1 $f5, -0x7EB0(gp)
    sw zero, 0x1A0(sp)
    lwc1 $f4, -0x7EF8(gp)
    sw v0, 0x1A4(sp)
    sw zero, 0x1A8(sp)
    swc1 $f6, 0x1B0(sp)
    sw zero, 0x1AC(sp)
    swc1 $f5, 0x1B4(sp)
    swc1 $f4, 0x1B8(sp)
    addiu v1, zero, 0xB
    lwc1 $f2, 0x1A4(sp)
    lwc1 $f1, 0x1A8(sp)
    lwc1 $f0, 0x1AC(sp)
    swc1 $f2, 0x2A8(sp)
    swc1 $f1, 0x2AC(sp)
    lwc1 $f3, 0x1A0(sp)
    b L00293C78
    swc1 $f0, 0x2B0(sp)
L00293C3C:
    addu v0, v0, a0
    sll v0, v0, 4
    addiu a0, a0, 0x1
    addu v0, s0, v0
    sw v1, 0x4(v0)
    lwc1 $f2, 0x2A8(sp)
    swc1 $f3, 0x10(v0)
    lwc1 $f1, 0x2AC(sp)
    swc1 $f2, 0x14(v0)
    lwc1 $f0, 0x2B0(sp)
    swc1 $f1, 0x18(v0)
    swc1 $f0, 0x1C(v0)
    swc1 $f6, 0x20(v0)
    swc1 $f5, 0x24(v0)
    swc1 $f4, 0x28(v0)
L00293C78:
    slt v0, a0, s2
    bnel v0, zero, L00293C3C
    sll v0, a0, 2
L00293C84:
    b L00293F4C
    daddu s1, zero, zero
L00293C8C:
    addiu a1, sp, 0x12B8
    jal SquirrelObject_GetValueInt
    daddu a2, s1, zero
    lw v1, 0x49C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x498
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s3, v0, 0x1
    sltu v0, zero, s3
    xori v0, v0, 0x1
    beql v0, zero, L00293F4C
    addiu s1, s1, 0x1
    addiu a0, sp, 0x12A8
    addiu a1, sp, 0x12B8
    jal SquirrelObject_GetValueInt
    daddu a2, s1, zero
    sll v0, s1, 2
    lui a2, 0x7D
    addu v0, v0, s1
    addiu a0, sp, 0xCE8
    sll v0, v0, 4
    addiu a1, sp, 0x12A8
    addu v0, s0, v0
    addiu a2, a2, -0x4308
    jal func_001F5340
    addiu s3, v0, 0x10
    ldr a1, 0xCEC(sp)
    ldl a1, 0xCF3(sp)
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
    addiu a0, sp, 0xCE8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x0(s3)
    lui a2, 0x7D
    addiu a0, sp, 0xCD8
    addiu a1, sp, 0x12A8
    jal func_001F5340
    addiu a2, a2, -0x4550
    lui a2, 0x7D
    addiu a0, sp, 0xCC8
    addiu a1, sp, 0xCD8
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0xCCC(sp)
    ldl a1, 0xCD3(sp)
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
    addiu a0, sp, 0xCC8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x4(s3)
    addiu a0, sp, 0xCD8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xCB8
    addiu a1, sp, 0x12A8
    jal func_001F5340
    addiu a2, a2, -0x4550
    lui a2, 0x7D
    addiu a0, sp, 0xCA8
    addiu a1, sp, 0xCB8
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0xCAC(sp)
    ldl a1, 0xCB3(sp)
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
    addiu a0, sp, 0xCA8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x8(s3)
    addiu a0, sp, 0xCB8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xC98
    addiu a1, sp, 0x12A8
    jal func_001F5340
    addiu a2, a2, -0x4520
    ldr a1, 0xC9C(sp)
    ldl a1, 0xCA3(sp)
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
    addiu a0, sp, 0xC98
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x10(s3)
    lui a2, 0x7D
    addiu a0, sp, 0xC88
    addiu a1, sp, 0x12A8
    jal func_001F5340
    addiu a2, a2, -0x4510
    ldr a1, 0xC8C(sp)
    ldl a1, 0xC93(sp)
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
    addiu a0, sp, 0xC88
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x14(s3)
    lui a2, 0x7D
    addiu a0, sp, 0xC78
    addiu a1, sp, 0x12A8
    jal func_001F5340
    addiu a2, a2, -0x44F0
    ldr a1, 0xC7C(sp)
    ldl a1, 0xC83(sp)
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
    addiu a0, sp, 0xC78
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x18(s3)
    addiu a0, sp, 0x12A8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s1, s1, 0x1
L00293F4C:
    slt v0, s1, s2
    bnel v0, zero, L00293C8C
    addiu a0, sp, 0x498
    sw s2, 0x514(s4)
    addiu a0, sp, 0x12B8
    sw s5, 0x518(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s0, 0x51C(s4)
    addiu a0, sp, 0x12C8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00293F7C:
    lui a2, 0x7D
    addiu a0, sp, 0x488
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x42F8
    lw v1, 0x48C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x488
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00294688
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x478
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x42E0
    lw v1, 0x47C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x478
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00294688
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x1298
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x42E0
    lui a2, 0x7D
    addiu a0, sp, 0x1288
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x42F8
    addiu a0, sp, 0xC68
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1298
    jal func_002907C0
    addiu a0, sp, 0xC68
    daddu s2, v0, zero
    addiu a0, sp, 0xC68
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xC58
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1288
    addiu a0, sp, 0xC58
    jal func_00290820
    daddu a1, s2, zero
    daddu s5, v0, zero
    addiu a0, sp, 0xC58
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s2, 2
    addu v0, v0, s2
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s2, zero
    daddu s0, v0, zero
    blez s2, L00294194
    daddu a1, zero, zero
    lui v0, 0x40A0
    sw zero, 0x170(sp)
    sw v0, 0x174(sp)
    daddu a0, zero, zero
    lui v0, 0xC0A0
    sw zero, 0x17C(sp)
    sw v0, 0x178(sp)
    addiu v1, zero, 0xC
    lui v0, 0x3F80
    sw zero, 0x184(sp)
    sw v0, 0x180(sp)
    sw zero, 0x188(sp)
    sw zero, 0x18C(sp)
    sw zero, 0x190(sp)
    sw zero, 0x194(sp)
    lwc1 $f2, 0x17C(sp)
    lwc1 $f1, 0x180(sp)
    lwc1 $f0, 0x184(sp)
    swc1 $f2, 0x2C8(sp)
    swc1 $f1, 0x2CC(sp)
    lwc1 $f2, 0x188(sp)
    swc1 $f0, 0x2D0(sp)
    lwc1 $f1, 0x18C(sp)
    swc1 $f2, 0x2B8(sp)
    lwc1 $f0, 0x190(sp)
    swc1 $f1, 0x2BC(sp)
    b L00294188
    swc1 $f0, 0x2C0(sp)
L00294128:
    addu v0, v0, a1
    sll v0, v0, 4
    addiu a1, a1, 0x1
    addu v0, s0, v0
    lwc1 $f0, 0x170(sp)
    sw v1, 0x4(v0)
    lwc1 $f3, 0x174(sp)
    lwc1 $f2, 0x178(sp)
    swc1 $f0, 0x10(v0)
    swc1 $f3, 0x14(v0)
    swc1 $f2, 0x18(v0)
    lwc1 $f1, 0x2C8(sp)
    lwc1 $f0, 0x2CC(sp)
    lwc1 $f3, 0x2D0(sp)
    swc1 $f1, 0x1C(v0)
    swc1 $f0, 0x20(v0)
    lwc1 $f2, 0x2B8(sp)
    swc1 $f3, 0x24(v0)
    lwc1 $f1, 0x2BC(sp)
    swc1 $f2, 0x28(v0)
    lwc1 $f0, 0x2C0(sp)
    swc1 $f1, 0x2C(v0)
    swc1 $f0, 0x30(v0)
    sw a0, 0x34(v0)
L00294188:
    slt v0, a1, s2
    bnel v0, zero, L00294128
    sll v0, a1, 2
L00294194:
    b L00294658
    daddu s1, zero, zero
L0029419C:
    addiu a1, sp, 0x1288
    jal SquirrelObject_GetValueInt
    daddu a2, s1, zero
    lw v1, 0x46C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x468
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s3, v0, 0x1
    sltu v0, zero, s3
    xori v0, v0, 0x1
    beql v0, zero, L00294658
    addiu s1, s1, 0x1
    addiu a0, sp, 0x1278
    addiu a1, sp, 0x1288
    jal SquirrelObject_GetValueInt
    daddu a2, s1, zero
    sll v0, s1, 2
    lui a2, 0x7D
    addu v0, v0, s1
    addiu a0, sp, 0xC48
    sll v0, v0, 4
    addiu a1, sp, 0x1278
    addu v0, s0, v0
    addiu a2, a2, -0x4470
    jal func_001F5340
    addiu s3, v0, 0x10
    lui a2, 0x7D
    addiu a0, sp, 0xC38
    addiu a1, sp, 0xC48
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0xC3C(sp)
    ldl a1, 0xC43(sp)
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
    addiu a0, sp, 0xC38
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x0(s3)
    addiu a0, sp, 0xC48
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xC28
    addiu a1, sp, 0x1278
    jal func_001F5340
    addiu a2, a2, -0x4470
    lui a2, 0x7D
    addiu a0, sp, 0xC18
    addiu a1, sp, 0xC28
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0xC1C(sp)
    ldl a1, 0xC23(sp)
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
    addiu a0, sp, 0xC18
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x4(s3)
    addiu a0, sp, 0xC28
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xC08
    addiu a1, sp, 0x1278
    jal func_001F5340
    addiu a2, a2, -0x4470
    lui a2, 0x7D
    addiu a0, sp, 0xBF8
    addiu a1, sp, 0xC08
    jal func_001F5340
    addiu a2, a2, -0x4528
    ldr a1, 0xBFC(sp)
    ldl a1, 0xC03(sp)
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
    addiu a0, sp, 0xBF8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x8(s3)
    addiu a0, sp, 0xC08
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xBE8
    addiu a1, sp, 0x1278
    jal func_001F5340
    addiu a2, a2, -0x42D0
    lui a2, 0x7D
    addiu a0, sp, 0xBD8
    addiu a1, sp, 0xBE8
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0xBDC(sp)
    ldl a1, 0xBE3(sp)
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
    addiu a0, sp, 0xBD8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0xC(s3)
    addiu a0, sp, 0xBE8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xBC8
    addiu a1, sp, 0x1278
    jal func_001F5340
    addiu a2, a2, -0x42D0
    lui a2, 0x7D
    addiu a0, sp, 0xBB8
    addiu a1, sp, 0xBC8
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0xBBC(sp)
    ldl a1, 0xBC3(sp)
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
    addiu a0, sp, 0xBB8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x10(s3)
    addiu a0, sp, 0xBC8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xBA8
    addiu a1, sp, 0x1278
    jal func_001F5340
    addiu a2, a2, -0x42D0
    lui a2, 0x7D
    addiu a0, sp, 0xB98
    addiu a1, sp, 0xBA8
    jal func_001F5340
    addiu a2, a2, -0x4528
    ldr a1, 0xB9C(sp)
    ldl a1, 0xBA3(sp)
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
    addiu a0, sp, 0xB98
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x14(s3)
    addiu a0, sp, 0xBA8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xB88
    addiu a1, sp, 0x1278
    jal func_001F5340
    addiu a2, a2, -0x42C8
    lui a2, 0x7D
    addiu a0, sp, 0xB78
    addiu a1, sp, 0xB88
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0xB7C(sp)
    ldl a1, 0xB83(sp)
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
    addiu a0, sp, 0xB78
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x18(s3)
    addiu a0, sp, 0xB88
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xB68
    addiu a1, sp, 0x1278
    jal func_001F5340
    addiu a2, a2, -0x42C8
    lui a2, 0x7D
    addiu a0, sp, 0xB58
    addiu a1, sp, 0xB68
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0xB5C(sp)
    ldl a1, 0xB63(sp)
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
    addiu a0, sp, 0xB58
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x1C(s3)
    addiu a0, sp, 0xB68
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xB48
    addiu a1, sp, 0x1278
    jal func_001F5340
    addiu a2, a2, -0x42C8
    lui a2, 0x7D
    addiu a0, sp, 0xB38
    addiu a1, sp, 0xB48
    jal func_001F5340
    addiu a2, a2, -0x4528
    ldr a1, 0xB3C(sp)
    ldl a1, 0xB43(sp)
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
    addiu a0, sp, 0xB38
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x20(s3)
    addiu a0, sp, 0xB48
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a1, 0x7D
    addiu a2, s3, 0x24
    addiu a0, sp, 0x1278
    jal ScriptTable_GetIntIfNotNull
    addiu a1, a1, -0x4670
    addiu a0, sp, 0x1278
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s1, s1, 0x1
L00294658:
    slt v0, s1, s2
    bnel v0, zero, L0029419C
    addiu a0, sp, 0x468
    sw s2, 0x520(s4)
    addiu a0, sp, 0x1288
    sw s5, 0x524(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s0, 0x528(s4)
    addiu a0, sp, 0x1298
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00294688:
    lui a2, 0x7D
    addiu a0, sp, 0x458
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x42C0
    lw v1, 0x45C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x458
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L002948E4
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x448
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x42B0
    lw v1, 0x44C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x448
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L002948E4
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x1268
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x42B0
    lui a2, 0x7D
    addiu a0, sp, 0x1258
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x42C0
    addiu a0, sp, 0xB28
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1268
    jal func_002907C0
    addiu a0, sp, 0xB28
    daddu s2, v0, zero
    addiu a0, sp, 0xB28
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB18
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1258
    addiu a0, sp, 0xB18
    jal func_00290820
    daddu a1, s2, zero
    daddu s5, v0, zero
    addiu a0, sp, 0xB18
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s2, 2
    addu v0, v0, s2
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s2, zero
    daddu s0, v0, zero
    daddu a3, zero, zero
    addiu a2, zero, 0xE
    addiu a1, zero, -0x1
    lui a0, 0x41C8
    b L002947F4
    lui v1, 0x40A0
L002947D4:
    addu v0, v0, a3
    sll v0, v0, 4
    addiu a3, a3, 0x1
    addu v0, s0, v0
    sw a2, 0x4(v0)
    sw a1, 0x10(v0)
    sw a0, 0x14(v0)
    sw v1, 0x18(v0)
L002947F4:
    slt v0, a3, s2
    bnel v0, zero, L002947D4
    sll v0, a3, 2
    b L002948B4
    daddu s1, zero, zero
L00294808:
    addiu a1, sp, 0x1258
    jal SquirrelObject_GetValueInt
    daddu a2, s1, zero
    lw v1, 0x43C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x438
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s3, v0, 0x1
    sltu v0, zero, s3
    xori v0, v0, 0x1
    beql v0, zero, L002948B4
    addiu s1, s1, 0x1
    addiu a0, sp, 0x1248
    addiu a1, sp, 0x1258
    jal SquirrelObject_GetValueInt
    daddu a2, s1, zero
    sll v0, s1, 2
    lui a1, 0x7D
    addu v0, v0, s1
    addiu a0, sp, 0x1248
    sll v0, v0, 4
    addiu a1, a1, -0x44A0
    addu v0, s0, v0
    addiu s3, v0, 0x10
    jal ScriptTable_GetIntIfNotNull
    daddu a2, s3, zero
    lui a1, 0x7D
    addiu a0, sp, 0x1248
    addiu a1, a1, -0x42A0
    jal func_002906E0
    addiu a2, s3, 0x4
    lui a1, 0x7D
    addiu a2, s3, 0x8
    addiu a0, sp, 0x1248
    jal func_002906E0
    addiu a1, a1, -0x4298
    addiu a0, sp, 0x1248
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s1, s1, 0x1
L002948B4:
    slt v0, s1, s2
    bnel v0, zero, L00294808
    addiu a0, sp, 0x438
    sw s2, 0x52C(s4)
    addiu a0, sp, 0x1258
    sw s5, 0x530(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s0, 0x534(s4)
    addiu a0, sp, 0x1268
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L002948E4:
    lui a2, 0x7D
    addiu a0, sp, 0x428
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4288
    lw v1, 0x42C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x428
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00294F74
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x418
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4278
    lw v1, 0x41C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x418
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00294F74
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x1238
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4278
    lui a2, 0x7D
    addiu a0, sp, 0x1228
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4288
    addiu a0, sp, 0xB08
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1238
    jal func_002907C0
    addiu a0, sp, 0xB08
    daddu s3, v0, zero
    addiu a0, sp, 0xB08
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xAF8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1228
    addiu a0, sp, 0xAF8
    jal func_00290820
    daddu a1, s3, zero
    daddu s6, v0, zero
    addiu a0, sp, 0xAF8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s3, 2
    addu v0, v0, s3
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s3, zero
    daddu s1, v0, zero
    blez s3, L00294B08
    daddu a0, zero, zero
    lui v0, 0x41F0
    lui v1, 0x40A0
    sw v0, 0x140(sp)
    mtc1 v1, $f5
    lui v0, 0x4120
    sw zero, 0x144(sp)
    sw zero, 0x148(sp)
    mtc1 v0, $f4
    sw v1, 0x14C(sp)
    sw v1, 0x158(sp)
    sw v0, 0x150(sp)
    addiu v1, zero, 0x10
    sw v0, 0x15C(sp)
    sw zero, 0x154(sp)
    sw zero, 0x160(sp)
    sw zero, 0x164(sp)
    sw zero, 0x168(sp)
    lwc1 $f2, 0x14C(sp)
    lwc1 $f1, 0x150(sp)
    lwc1 $f0, 0x154(sp)
    swc1 $f2, 0x2E8(sp)
    swc1 $f1, 0x2EC(sp)
    lwc1 $f2, 0x160(sp)
    swc1 $f0, 0x2F0(sp)
    lwc1 $f1, 0x164(sp)
    swc1 $f2, 0x2D8(sp)
    lwc1 $f0, 0x168(sp)
    swc1 $f1, 0x2DC(sp)
    b L00294AFC
    swc1 $f0, 0x2E0(sp)
L00294A98:
    addu v0, v0, a0
    sll v0, v0, 4
    addiu a0, a0, 0x1
    addu v0, s1, v0
    lwc1 $f0, 0x140(sp)
    sw v1, 0x4(v0)
    lwc1 $f3, 0x144(sp)
    lwc1 $f2, 0x148(sp)
    swc1 $f0, 0x10(v0)
    swc1 $f3, 0x14(v0)
    swc1 $f2, 0x18(v0)
    lwc1 $f1, 0x2E8(sp)
    lwc1 $f0, 0x2EC(sp)
    lwc1 $f3, 0x2F0(sp)
    swc1 $f1, 0x1C(v0)
    swc1 $f0, 0x20(v0)
    swc1 $f3, 0x24(v0)
    swc1 $f5, 0x28(v0)
    lwc1 $f2, 0x2D8(sp)
    swc1 $f4, 0x2C(v0)
    lwc1 $f1, 0x2DC(sp)
    swc1 $f2, 0x30(v0)
    lwc1 $f0, 0x2E0(sp)
    swc1 $f1, 0x34(v0)
    swc1 $f0, 0x38(v0)
L00294AFC:
    slt v0, a0, s3
    bnel v0, zero, L00294A98
    sll v0, a0, 2
L00294B08:
    b L00294F44
    daddu s2, zero, zero
L00294B10:
    addiu a1, sp, 0x1228
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lw v1, 0x40C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x408
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beql v0, zero, L00294F44
    addiu s2, s2, 0x1
    addiu a0, sp, 0x1218
    addiu a1, sp, 0x1228
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    sll v0, s2, 2
    lui a2, 0x7D
    addu v0, v0, s2
    addiu a0, sp, 0xAE8
    sll v0, v0, 4
    addiu a1, sp, 0x1218
    addu v0, s1, v0
    addiu a2, a2, -0x4460
    jal func_001F5340
    addiu s0, v0, 0x10
    lui a2, 0x7D
    addiu a0, sp, 0xAD8
    addiu a1, sp, 0xAE8
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0xADC(sp)
    ldl a1, 0xAE3(sp)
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
    addiu a0, sp, 0xAD8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x0(s0)
    addiu a0, sp, 0xAE8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xAC8
    addiu a1, sp, 0x1218
    jal func_001F5340
    addiu a2, a2, -0x4460
    lui a2, 0x7D
    addiu a0, sp, 0xAB8
    addiu a1, sp, 0xAC8
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0xABC(sp)
    ldl a1, 0xAC3(sp)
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
    addiu a0, sp, 0xAB8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x4(s0)
    addiu a0, sp, 0xAC8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xAA8
    addiu a1, sp, 0x1218
    jal func_001F5340
    addiu a2, a2, -0x4268
    lui a2, 0x7D
    addiu a0, sp, 0xA98
    addiu a1, sp, 0xAA8
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0xA9C(sp)
    ldl a1, 0xAA3(sp)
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
    addiu a0, sp, 0xA98
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0xC(s0)
    addiu a0, sp, 0xAA8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xA88
    addiu a1, sp, 0x1218
    jal func_001F5340
    addiu a2, a2, -0x4268
    lui a2, 0x7D
    addiu a0, sp, 0xA78
    addiu a1, sp, 0xA88
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0xA7C(sp)
    ldl a1, 0xA83(sp)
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
    addiu a0, sp, 0xA78
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x10(s0)
    addiu a0, sp, 0xA88
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xA68
    addiu a1, sp, 0x1218
    jal func_001F5340
    addiu a2, a2, -0x4260
    ldr a1, 0xA6C(sp)
    ldl a1, 0xA73(sp)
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
    addiu a0, sp, 0xA68
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x18(s0)
    lui a2, 0x7D
    addiu a0, sp, 0xA58
    addiu a1, sp, 0x1218
    jal func_001F5340
    addiu a2, a2, -0x4258
    ldr a1, 0xA5C(sp)
    ldl a1, 0xA63(sp)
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
    addiu a0, sp, 0xA58
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x1C(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x3F8
    addiu a1, sp, 0x1218
    jal func_001F5340
    addiu a2, a2, -0x4338
    lw v1, 0x3FC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x3F8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s5, v0, 0x1
    sltu v0, zero, s5
    xori v0, v0, 0x1
    beql v0, zero, L00294F38
    addiu a0, sp, 0x1218
    lui a2, 0x7D
    addiu a0, sp, 0xA48
    addiu a1, sp, 0x1218
    jal func_001F5340
    addiu a2, a2, -0x4338
    lui a2, 0x7D
    addiu a0, sp, 0xA38
    addiu a1, sp, 0xA48
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0xA3C(sp)
    ldl a1, 0xA43(sp)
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
    addiu a0, sp, 0xA38
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x20(s0)
    addiu a0, sp, 0xA48
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0xA28
    addiu a1, sp, 0x1218
    jal func_001F5340
    addiu a2, a2, -0x4338
    lui a2, 0x7D
    addiu a0, sp, 0xA18
    addiu a1, sp, 0xA28
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0xA1C(sp)
    ldl a1, 0xA23(sp)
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
    addiu a0, sp, 0xA18
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x24(s0)
    addiu a0, sp, 0xA28
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x1218
L00294F38:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L00294F44:
    slt v0, s2, s3
    bnel v0, zero, L00294B10
    addiu a0, sp, 0x408
    sw s3, 0x538(s4)
    addiu a0, sp, 0x1228
    sw s6, 0x53C(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s1, 0x540(s4)
    addiu a0, sp, 0x1238
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00294F74:
    lui a2, 0x7D
    addiu a0, sp, 0x3E8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4250
    lw v1, 0x3EC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x3E8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L002955A8
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x3D8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4248
    lw v1, 0x3DC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x3D8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L002955A8
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x1208
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4248
    lui a2, 0x7D
    addiu a0, sp, 0x11F8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4250
    addiu a0, sp, 0xA08
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1208
    jal func_002907C0
    addiu a0, sp, 0xA08
    daddu s3, v0, zero
    addiu a0, sp, 0xA08
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x9F8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x11F8
    addiu a0, sp, 0x9F8
    jal func_00290820
    daddu a1, s3, zero
    daddu s6, v0, zero
    addiu a0, sp, 0x9F8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s3, 2
    addu v0, v0, s3
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s3, zero
    daddu s1, v0, zero
    blez s3, L00295174
    daddu a0, zero, zero
    sw zero, 0x110(sp)
    addiu v1, zero, 0x11
    sw zero, 0x114(sp)
    sw zero, 0x118(sp)
    sw zero, 0x11C(sp)
    sw zero, 0x120(sp)
    sw zero, 0x124(sp)
    sw zero, 0x128(sp)
    sw zero, 0x12C(sp)
    sw zero, 0x130(sp)
    lwc1 $f2, 0x11C(sp)
    lwc1 $f1, 0x120(sp)
    lwc1 $f0, 0x124(sp)
    swc1 $f2, 0x308(sp)
    swc1 $f1, 0x30C(sp)
    lwc1 $f2, 0x128(sp)
    swc1 $f0, 0x310(sp)
    lwc1 $f1, 0x12C(sp)
    swc1 $f2, 0x2F8(sp)
    lwc1 $f0, 0x130(sp)
    swc1 $f1, 0x2FC(sp)
    b L00295168
    swc1 $f0, 0x300(sp)
L0029510C:
    addu v0, v0, a0
    sll v0, v0, 4
    addiu a0, a0, 0x1
    addu v0, s1, v0
    lwc1 $f0, 0x110(sp)
    sw v1, 0x4(v0)
    lwc1 $f3, 0x114(sp)
    lwc1 $f2, 0x118(sp)
    swc1 $f0, 0x10(v0)
    swc1 $f3, 0x14(v0)
    swc1 $f2, 0x18(v0)
    lwc1 $f1, 0x308(sp)
    lwc1 $f0, 0x30C(sp)
    lwc1 $f3, 0x310(sp)
    swc1 $f1, 0x1C(v0)
    swc1 $f0, 0x20(v0)
    lwc1 $f2, 0x2F8(sp)
    swc1 $f3, 0x24(v0)
    lwc1 $f1, 0x2FC(sp)
    swc1 $f2, 0x28(v0)
    lwc1 $f0, 0x300(sp)
    swc1 $f1, 0x2C(v0)
    swc1 $f0, 0x30(v0)
L00295168:
    slt v0, a0, s3
    bnel v0, zero, L0029510C
    sll v0, a0, 2
L00295174:
    b L00295578
    daddu s2, zero, zero
L0029517C:
    addiu a1, sp, 0x11F8
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lw v1, 0x3CC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x3C8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beql v0, zero, L00295578
    addiu s2, s2, 0x1
    addiu a0, sp, 0x11E8
    addiu a1, sp, 0x11F8
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    sll v0, s2, 2
    lui a2, 0x7D
    addu v0, v0, s2
    addiu a0, sp, 0x9E8
    sll v0, v0, 4
    addiu a1, sp, 0x11E8
    addu v0, s1, v0
    addiu a2, a2, -0x4470
    jal func_001F5340
    addiu s0, v0, 0x10
    lui a2, 0x7D
    addiu a0, sp, 0x9D8
    addiu a1, sp, 0x9E8
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0x9DC(sp)
    ldl a1, 0x9E3(sp)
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
    addiu a0, sp, 0x9D8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x0(s0)
    addiu a0, sp, 0x9E8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x9C8
    addiu a1, sp, 0x11E8
    jal func_001F5340
    addiu a2, a2, -0x4470
    lui a2, 0x7D
    addiu a0, sp, 0x9B8
    addiu a1, sp, 0x9C8
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0x9BC(sp)
    ldl a1, 0x9C3(sp)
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
    addiu a0, sp, 0x9B8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x4(s0)
    addiu a0, sp, 0x9C8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x9A8
    addiu a1, sp, 0x11E8
    jal func_001F5340
    addiu a2, a2, -0x4470
    lui a2, 0x7D
    addiu a0, sp, 0x998
    addiu a1, sp, 0x9A8
    jal func_001F5340
    addiu a2, a2, -0x4528
    ldr a1, 0x99C(sp)
    ldl a1, 0x9A3(sp)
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
    addiu a0, sp, 0x998
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x8(s0)
    addiu a0, sp, 0x9A8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x988
    addiu a1, sp, 0x11E8
    jal func_001F5340
    addiu a2, a2, -0x4460
    lui a2, 0x7D
    addiu a0, sp, 0x978
    addiu a1, sp, 0x988
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0x97C(sp)
    ldl a1, 0x983(sp)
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
    addiu a0, sp, 0x978
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0xC(s0)
    addiu a0, sp, 0x988
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x968
    addiu a1, sp, 0x11E8
    jal func_001F5340
    addiu a2, a2, -0x4460
    lui a2, 0x7D
    addiu a0, sp, 0x958
    addiu a1, sp, 0x968
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0x95C(sp)
    ldl a1, 0x963(sp)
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
    addiu a0, sp, 0x958
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x10(s0)
    addiu a0, sp, 0x968
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x3B8
    addiu a1, sp, 0x11E8
    jal func_001F5340
    addiu a2, a2, -0x4268
    lw v1, 0x3BC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x3B8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s5, v0, 0x1
    sltu v0, zero, s5
    xori v0, v0, 0x1
    beql v0, zero, L0029556C
    addiu a0, sp, 0x11E8
    lui a2, 0x7D
    addiu a0, sp, 0x948
    addiu a1, sp, 0x11E8
    jal func_001F5340
    addiu a2, a2, -0x4268
    lui a2, 0x7D
    addiu a0, sp, 0x938
    addiu a1, sp, 0x948
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0x93C(sp)
    ldl a1, 0x943(sp)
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
    addiu a0, sp, 0x938
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x18(s0)
    addiu a0, sp, 0x948
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x928
    addiu a1, sp, 0x11E8
    jal func_001F5340
    addiu a2, a2, -0x4268
    lui a2, 0x7D
    addiu a0, sp, 0x918
    addiu a1, sp, 0x928
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0x91C(sp)
    ldl a1, 0x923(sp)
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
    addiu a0, sp, 0x918
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x1C(s0)
    addiu a0, sp, 0x928
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x11E8
L0029556C:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L00295578:
    slt v0, s2, s3
    bnel v0, zero, L0029517C
    addiu a0, sp, 0x3C8
    sw s3, 0x544(s4)
    addiu a0, sp, 0x11F8
    sw s6, 0x548(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s1, 0x54C(s4)
    addiu a0, sp, 0x1208
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L002955A8:
    lui a2, 0x7D
    addiu a0, sp, 0x3A8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4238
    lw v1, 0x3AC(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x3A8
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00295BF0
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x398
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4228
    lw v1, 0x39C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x398
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00295BF0
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x11D8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4228
    lui a2, 0x7D
    addiu a0, sp, 0x11C8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4238
    addiu a0, sp, 0x908
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x11D8
    jal func_002907C0
    addiu a0, sp, 0x908
    daddu s3, v0, zero
    addiu a0, sp, 0x908
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x8F8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x11C8
    addiu a0, sp, 0x8F8
    jal func_00290820
    daddu a1, s3, zero
    daddu s6, v0, zero
    addiu a0, sp, 0x8F8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s3, 2
    addu v0, v0, s3
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s3, zero
    daddu s1, v0, zero
    b L00295764
    daddu s2, zero, zero
L002956E4:
    addiu v0, zero, 0x12
    addu v1, v1, s2
    addiu a0, sp, 0xE0
    sll v1, v1, 4
    addu s0, s1, v1
    jal func_000E6010
    sw v0, 0x4(s0)
    lw v0, 0xE0(sp)
    addiu s2, s2, 0x1
    sw v0, 0x10(s0)
    lwc1 $f2, 0xE4(sp)
    lwc1 $f1, 0xE8(sp)
    lwc1 $f0, 0xEC(sp)
    swc1 $f2, 0x14(s0)
    swc1 $f1, 0x18(s0)
    swc1 $f0, 0x1C(s0)
    lwc1 $f2, 0xF0(sp)
    lwc1 $f1, 0xF4(sp)
    lwc1 $f0, 0xF8(sp)
    swc1 $f2, 0x20(s0)
    swc1 $f1, 0x24(s0)
    swc1 $f0, 0x28(s0)
    lwc1 $f0, 0xFC(sp)
    swc1 $f0, 0x2C(s0)
    lwc1 $f0, 0x100(sp)
    swc1 $f0, 0x30(s0)
    lwc1 $f2, 0x104(sp)
    lwc1 $f1, 0x108(sp)
    lwc1 $f0, 0x10C(sp)
    swc1 $f2, 0x34(s0)
    swc1 $f1, 0x38(s0)
    swc1 $f0, 0x3C(s0)
L00295764:
    slt v0, s2, s3
    bnel v0, zero, L002956E4
    sll v1, s2, 2
    b L00295BC0
    daddu s2, zero, zero
L00295778:
    addiu a1, sp, 0x11C8
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lw v1, 0x38C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x388
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beql v0, zero, L00295BC0
    addiu s2, s2, 0x1
    addiu a0, sp, 0x11B8
    addiu a1, sp, 0x11C8
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    sll v0, s2, 2
    lui a2, 0x7D
    addu v0, v0, s2
    addiu a0, sp, 0x8E8
    sll v0, v0, 4
    addiu a1, sp, 0x11B8
    addu v0, s1, v0
    addiu a2, a2, -0x44A0
    jal func_001F5340
    addiu s0, v0, 0x10
    ldr a1, 0x8EC(sp)
    ldl a1, 0x8F3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s5, v0, zero
    addiu a0, sp, 0x8E8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s5, 0x0(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x8D8
    addiu a1, sp, 0x11B8
    jal func_001F5340
    addiu a2, a2, -0x4460
    lui a2, 0x7D
    addiu a0, sp, 0x8C8
    addiu a1, sp, 0x8D8
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0x8CC(sp)
    ldl a1, 0x8D3(sp)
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
    addiu a0, sp, 0x8C8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x4(s0)
    addiu a0, sp, 0x8D8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x8B8
    addiu a1, sp, 0x11B8
    jal func_001F5340
    addiu a2, a2, -0x4460
    lui a2, 0x7D
    addiu a0, sp, 0x8A8
    addiu a1, sp, 0x8B8
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0x8AC(sp)
    ldl a1, 0x8B3(sp)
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
    addiu a0, sp, 0x8A8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x8(s0)
    addiu a0, sp, 0x8B8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x898
    addiu a1, sp, 0x11B8
    jal func_001F5340
    addiu a2, a2, -0x4268
    lui a2, 0x7D
    addiu a0, sp, 0x888
    addiu a1, sp, 0x898
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0x88C(sp)
    ldl a1, 0x893(sp)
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
    addiu a0, sp, 0x888
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x10(s0)
    addiu a0, sp, 0x898
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x878
    addiu a1, sp, 0x11B8
    jal func_001F5340
    addiu a2, a2, -0x4268
    lui a2, 0x7D
    addiu a0, sp, 0x868
    addiu a1, sp, 0x878
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0x86C(sp)
    ldl a1, 0x873(sp)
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
    addiu a0, sp, 0x868
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x14(s0)
    addiu a0, sp, 0x878
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x858
    addiu a1, sp, 0x11B8
    jal func_001F5340
    addiu a2, a2, -0x4260
    ldr a1, 0x85C(sp)
    ldl a1, 0x863(sp)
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
    addiu a0, sp, 0x858
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x1C(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x848
    addiu a1, sp, 0x11B8
    jal func_001F5340
    addiu a2, a2, -0x4258
    ldr a1, 0x84C(sp)
    ldl a1, 0x853(sp)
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
    addiu a0, sp, 0x848
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x20(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x838
    addiu a1, sp, 0x11B8
    jal func_001F5340
    addiu a2, a2, -0x4338
    lui a2, 0x7D
    addiu a0, sp, 0x828
    addiu a1, sp, 0x838
    jal func_001F5340
    addiu a2, a2, -0x4538
    ldr a1, 0x82C(sp)
    ldl a1, 0x833(sp)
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
    addiu a0, sp, 0x828
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x24(s0)
    addiu a0, sp, 0x838
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    lui a2, 0x7D
    addiu a0, sp, 0x818
    addiu a1, sp, 0x11B8
    jal func_001F5340
    addiu a2, a2, -0x4338
    lui a2, 0x7D
    addiu a0, sp, 0x808
    addiu a1, sp, 0x818
    jal func_001F5340
    addiu a2, a2, -0x4530
    ldr a1, 0x80C(sp)
    ldl a1, 0x813(sp)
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
    addiu a0, sp, 0x808
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x28(s0)
    addiu a0, sp, 0x818
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x11B8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L00295BC0:
    slt v0, s2, s3
    bnel v0, zero, L00295778
    addiu a0, sp, 0x388
    sw s3, 0x550(s4)
    addiu a0, sp, 0x11C8
    sw s6, 0x554(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s1, 0x558(s4)
    addiu a0, sp, 0x11D8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00295BF0:
    lui a2, 0x7D
    addiu a0, sp, 0x378
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4218
    lw v1, 0x37C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x378
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00296228
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x368
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4208
    lw v1, 0x36C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x368
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L00296228
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x11A8
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4208
    lui a2, 0x7D
    addiu a0, sp, 0x1198
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x4218
    addiu a0, sp, 0x7F8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x11A8
    jal func_002907C0
    addiu a0, sp, 0x7F8
    daddu s3, v0, zero
    addiu a0, sp, 0x7F8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x7E8
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1198
    addiu a0, sp, 0x7E8
    jal func_00290820
    daddu a1, s3, zero
    daddu s6, v0, zero
    addiu a0, sp, 0x7E8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s3, 2
    addu v0, v0, s3
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s3, zero
    daddu s1, v0, zero
    b L00295DAC
    daddu s2, zero, zero
L00295D2C:
    addiu v0, zero, 0x13
    addu v1, v1, s2
    addiu a0, sp, 0xB0
    sll v1, v1, 4
    addu s0, s1, v1
    jal func_000E5FD0
    sw v0, 0x4(s0)
    lw v0, 0xB0(sp)
    addiu s2, s2, 0x1
    sw v0, 0x10(s0)
    lw v0, 0xB4(sp)
    sw v0, 0x14(s0)
    lw v0, 0xB8(sp)
    sw v0, 0x18(s0)
    lwc1 $f2, 0xBC(sp)
    lwc1 $f1, 0xC0(sp)
    lwc1 $f0, 0xC4(sp)
    swc1 $f2, 0x1C(s0)
    swc1 $f1, 0x20(s0)
    swc1 $f0, 0x24(s0)
    lwc1 $f2, 0xC8(sp)
    lwc1 $f1, 0xCC(sp)
    lwc1 $f0, 0xD0(sp)
    swc1 $f2, 0x28(s0)
    swc1 $f1, 0x2C(s0)
    swc1 $f0, 0x30(s0)
    lwc1 $f2, 0xD4(sp)
    lwc1 $f1, 0xD8(sp)
    lwc1 $f0, 0xDC(sp)
    swc1 $f2, 0x34(s0)
    swc1 $f1, 0x38(s0)
    swc1 $f0, 0x3C(s0)
L00295DAC:
    slt v0, s2, s3
    bnel v0, zero, L00295D2C
    sll v1, s2, 2
    b L002961F8
    daddu s2, zero, zero
L00295DC0:
    addiu a1, sp, 0x1198
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lw v1, 0x35C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x358
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beql v0, zero, L002961F8
    addiu s2, s2, 0x1
    addiu a0, sp, 0x1188
    addiu a1, sp, 0x1198
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    sll v0, s2, 2
    lui a2, 0x7D
    addu v0, v0, s2
    addiu a0, sp, 0x7D8
    sll v0, v0, 4
    addiu a1, sp, 0x1188
    addu v0, s1, v0
    addiu a2, a2, -0x4670
    jal func_001F5340
    addiu s0, v0, 0x10
    ldr a1, 0x7DC(sp)
    ldl a1, 0x7E3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s5, v0, zero
    addiu a0, sp, 0x7D8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s5, 0x0(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x7C8
    addiu a1, sp, 0x1188
    jal func_001F5340
    addiu a2, a2, -0x43F0
    ldr a1, 0x7CC(sp)
    ldl a1, 0x7D3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s5, v0, zero
    addiu a0, sp, 0x7C8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s5, 0x4(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x7B8
    addiu a1, sp, 0x1188
    jal func_001F5340
    addiu a2, a2, -0x43E0
    ldr a1, 0x7BC(sp)
    ldl a1, 0x7C3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s5, v0, zero
    addiu a0, sp, 0x7B8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s5, 0x8(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x7A8
    addiu a1, sp, 0x1188
    jal func_001F5340
    addiu a2, a2, -0x43D0
    ldr a1, 0x7AC(sp)
    ldl a1, 0x7B3(sp)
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
    addiu a0, sp, 0x7A8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0xC(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x798
    addiu a1, sp, 0x1188
    jal func_001F5340
    addiu a2, a2, -0x43C0
    ldr a1, 0x79C(sp)
    ldl a1, 0x7A3(sp)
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
    addiu a0, sp, 0x798
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x10(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x788
    addiu a1, sp, 0x1188
    jal func_001F5340
    addiu a2, a2, -0x43B0
    ldr a1, 0x78C(sp)
    ldl a1, 0x793(sp)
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
    addiu a0, sp, 0x788
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x14(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x778
    addiu a1, sp, 0x1188
    jal func_001F5340
    addiu a2, a2, -0x43A0
    ldr a1, 0x77C(sp)
    ldl a1, 0x783(sp)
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
    addiu a0, sp, 0x778
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x18(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x768
    addiu a1, sp, 0x1188
    jal func_001F5340
    addiu a2, a2, -0x4390
    ldr a1, 0x76C(sp)
    ldl a1, 0x773(sp)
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
    addiu a0, sp, 0x768
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x1C(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x758
    addiu a1, sp, 0x1188
    jal func_001F5340
    addiu a2, a2, -0x4380
    ldr a1, 0x75C(sp)
    ldl a1, 0x763(sp)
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
    addiu a0, sp, 0x758
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x20(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x748
    addiu a1, sp, 0x1188
    jal func_001F5340
    addiu a2, a2, -0x4370
    ldr a1, 0x74C(sp)
    ldl a1, 0x753(sp)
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
    addiu a0, sp, 0x748
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x24(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x738
    addiu a1, sp, 0x1188
    jal func_001F5340
    addiu a2, a2, -0x4368
    ldr a1, 0x73C(sp)
    ldl a1, 0x743(sp)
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
    addiu a0, sp, 0x738
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x28(s0)
    addiu a0, sp, 0x1188
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L002961F8:
    slt v0, s2, s3
    bnel v0, zero, L00295DC0
    addiu a0, sp, 0x358
    sw s3, 0x55C(s4)
    addiu a0, sp, 0x1198
    sw s6, 0x560(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s1, 0x564(s4)
    addiu a0, sp, 0x11A8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00296228:
    lui a2, 0x7D
    addiu a0, sp, 0x348
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x41F8
    lw v1, 0x34C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x348
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beql v0, zero, L00296650
    daddu a0, s7, zero
    lui a2, 0x7D
    addiu a0, sp, 0x338
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x41E8
    lw v1, 0x33C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x338
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beqz v0, L0029664C
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x1178
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x41E8
    lui a2, 0x7D
    addiu a0, sp, 0x1168
    addiu a1, sp, 0x1498
    jal func_001F5340
    addiu a2, a2, -0x41F8
    addiu a0, sp, 0x728
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1178
    jal func_002907C0
    addiu a0, sp, 0x728
    daddu s3, v0, zero
    addiu a0, sp, 0x728
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x718
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0x1168
    addiu a0, sp, 0x718
    jal func_00290820
    daddu a1, s3, zero
    daddu s6, v0, zero
    addiu a0, sp, 0x718
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    sll v0, s3, 2
    addu v0, v0, s3
    sll v0, v0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xE
    lui a2, 0xE
    daddu a0, v0, zero
    addiu a1, a1, 0x5EE0
    addiu a2, a2, 0x5E20
    addiu a3, zero, 0x50
    jal func_00539830
    daddu t0, s3, zero
    daddu s1, v0, zero
    daddu a3, zero, zero
    addiu a2, zero, 0x14
    addiu a1, zero, -0x1
    lui a0, 0x40A0
    b L0029639C
    lui v1, 0x3F80
L00296374:
    addu v0, v0, a3
    sll v0, v0, 4
    addiu a3, a3, 0x1
    addu v0, s1, v0
    sw a2, 0x4(v0)
    sw a1, 0x10(v0)
    sw zero, 0x14(v0)
    sw a0, 0x18(v0)
    sw zero, 0x1C(v0)
    sw v1, 0x20(v0)
L0029639C:
    slt v0, a3, s3
    bnel v0, zero, L00296374
    sll v0, a3, 2
    b L0029661C
    daddu s2, zero, zero
L002963B0:
    addiu a1, sp, 0x1168
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    lw v1, 0x32C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x328
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s0, v0, 0x1
    sltu v0, zero, s0
    xori v0, v0, 0x1
    beql v0, zero, L0029661C
    addiu s2, s2, 0x1
    addiu a0, sp, 0x1158
    addiu a1, sp, 0x1168
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    sll v0, s2, 2
    lui a2, 0x7D
    addu v0, v0, s2
    addiu a0, sp, 0x708
    sll v0, v0, 4
    addiu a1, sp, 0x1158
    addu v0, s1, v0
    addiu a2, a2, -0x44A0
    jal func_001F5340
    addiu s0, v0, 0x10
    ldr a1, 0x70C(sp)
    ldl a1, 0x713(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s5, v0, zero
    addiu a0, sp, 0x708
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s5, 0x0(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x6F8
    addiu a1, sp, 0x1158
    jal func_001F5340
    addiu a2, a2, -0x4370
    ldr a1, 0x6FC(sp)
    ldl a1, 0x703(sp)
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
    addiu a0, sp, 0x6F8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x4(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x318
    addiu a1, sp, 0x1158
    jal func_001F5340
    addiu a2, a2, -0x41D8
    lw v1, 0x31C(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x318
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s5, v0, 0x1
    sltu v0, zero, s5
    xori v0, v0, 0x1
    beqz v0, L0029655C
    nop
    lui a2, 0x7D
    addiu a0, sp, 0x6E8
    addiu a1, sp, 0x1158
    jal func_001F5340
    addiu a2, a2, -0x41D8
    ldr a1, 0x6EC(sp)
    ldl a1, 0x6F3(sp)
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
    addiu a0, sp, 0x6E8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x8(s0)
L0029655C:
    lui a2, 0x7D
    addiu a0, sp, 0x6D8
    addiu a1, sp, 0x1158
    jal func_001F5340
    addiu a2, a2, -0x4260
    ldr a1, 0x6DC(sp)
    ldl a1, 0x6E3(sp)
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
    addiu a0, sp, 0x6D8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0xC(s0)
    lui a2, 0x7D
    addiu a0, sp, 0x6C8
    addiu a1, sp, 0x1158
    jal func_001F5340
    addiu a2, a2, -0x4258
    ldr a1, 0x6CC(sp)
    ldl a1, 0x6D3(sp)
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
    addiu a0, sp, 0x6C8
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    swc1 $f20, 0x10(s0)
    addiu a0, sp, 0x1158
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L0029661C:
    slt v0, s2, s3
    bnel v0, zero, L002963B0
    addiu a0, sp, 0x328
    sw s3, 0x568(s4)
    addiu a0, sp, 0x1168
    sw s6, 0x56C(s4)
    addiu a1, zero, -0x1
    jal SquirrelObject_Destruct
    sw s1, 0x570(s4)
    addiu a0, sp, 0x1178
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L0029664C:
    daddu a0, s7, zero
L00296650:
    jal func_00307FF0
    nop
    addiu a0, sp, 0x1498
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L00296664:
    ld ra, 0x90(sp)
    lwc1 $f20, 0x0(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1610
}
#pragma schedule on

