/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BE0(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5340(void);
extern "C" void func_001F5580(void);
extern "C" void func_00539830(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_003DBF70(void) {
    addiu sp, sp, -0x200
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    sw a2, 0x0(a0)
    daddu s0, a1, zero
    lui a2, 0x7F
    addiu a0, sp, 0x1D0
    jal func_001F5340
    addiu a2, a2, 0x4620
    lw v1, 0x1D4(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x1D0
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s2, v0, 0x1
    sltu v1, zero, s2
    xori v1, v1, 0x1
    beql v1, zero, L003DCB00
    ld ra, 0x50(sp)
    lui a2, 0x7F
    daddu a1, s0, zero
    addiu a0, sp, 0x1F0
    jal func_001F5340
    addiu a2, a2, 0x4620
    jal SqObject_GetSize
    addiu a0, sp, 0x1F0
    sw v0, 0x4(s1)
    lw v0, 0x0(s1)
    bnel v0, zero, L003DC038
    lw s0, 0x4(s1)
    lw s0, 0x4(s1)
    sll v0, s0, 9
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x3E
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, -0x4370
    daddu a2, zero, zero
    jal func_00539830
    addiu a3, zero, 0x200
    b L003DC06C
    sw v0, 0x8(s1)
L003DC038:
    sll v0, s0, 1
    addu v0, v0, s0
    sll v0, v0, 6
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x3E
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, -0x4250
    daddu a2, zero, zero
    jal func_00539830
    addiu a3, zero, 0xC0
    sw v0, 0xC(s1)
L003DC06C:
    b L003DCAE0
    daddu s0, zero, zero
L003DC074:
    addiu a1, sp, 0x1F0
    jal SquirrelObject_GetValueInt
    daddu a2, s0, zero
    lw v1, 0x1C4(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x1C0
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s2, v0, 0x1
    sltu v0, zero, s2
    xori v0, v0, 0x1
    beql v0, zero, L003DCAE0
    addiu s0, s0, 0x1
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x1F0
    jal SquirrelObject_GetValueInt
    daddu a2, s0, zero
    lw v0, 0x0(s1)
    bnel v0, zero, L003DC814
    sll v1, s0, 1
    lw v0, 0x8(s1)
    sll s2, s0, 9
    lui a2, 0x7F
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x4628
    jal func_001F5340
    addu s3, v0, s2
    lw v1, 0x1B4(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x1B0
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC144
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x4628
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC144:
    lui a2, 0x7F
    addiu a0, sp, 0x1A0
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x4630
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x20
    lw v1, 0x1A4(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x1A0
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC1B8
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x4630
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC1B8:
    lui a2, 0x7F
    addiu a0, sp, 0x190
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x4638
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x40
    lw v1, 0x194(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x190
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC22C
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x4638
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC22C:
    lui a2, 0x7F
    addiu a0, sp, 0x180
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x4640
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x60
    lw v1, 0x184(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x180
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC2A0
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x4640
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC2A0:
    lui a2, 0x7F
    addiu a0, sp, 0x170
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x4650
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x80
    lw v1, 0x174(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x170
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC314
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x4650
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC314:
    lui a2, 0x7F
    addiu a0, sp, 0x160
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x4660
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0xA0
    lw v1, 0x164(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x160
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC388
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x4660
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC388:
    lui a2, 0x7F
    addiu a0, sp, 0x150
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x4670
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0xC0
    lw v1, 0x154(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x150
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC3FC
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x4670
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC3FC:
    lui a2, 0x7F
    addiu a0, sp, 0x140
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x4680
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0xE0
    lw v1, 0x144(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x140
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC470
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x4680
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC470:
    lui a2, 0x7F
    addiu a0, sp, 0x130
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x4690
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x100
    lw v1, 0x134(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x130
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC4E4
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x4690
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC4E4:
    lui a2, 0x7F
    addiu a0, sp, 0x120
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x46A0
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x120
    lw v1, 0x124(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x120
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC558
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x46A0
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC558:
    lui a2, 0x7F
    addiu a0, sp, 0x110
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x46B0
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x140
    lw v1, 0x114(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x110
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC5CC
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x46B0
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC5CC:
    lui a2, 0x7F
    addiu a0, sp, 0x100
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x46C0
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x160
    lw v1, 0x104(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x100
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC640
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x46C0
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC640:
    lui a2, 0x7F
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x46D0
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x180
    lw v1, 0xF4(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0xF0
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC6B4
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x46D0
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC6B4:
    lui a2, 0x7F
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x46E0
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x1A0
    lw v1, 0xE4(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0xE0
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC728
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x46E0
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC728:
    lui a2, 0x7F
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x46F0
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x1C0
    lw v1, 0xD4(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0xD0
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC79C
    lw v0, 0x8(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x46F0
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0x8(s1)
L003DC79C:
    lui a2, 0x7F
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x46F8
    addu v0, v0, s2
    jal func_001F5340
    addiu s2, v0, 0x1E0
    lw v1, 0xC4(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0xC0
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s3, v0, 0x1
    sltu v0, zero, s3
    xori v0, v0, 0x1
    beql v0, zero, L003DCAD4
    addiu a0, sp, 0x1E0
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x46F8
    lui a1, 0x7F
    daddu a0, s2, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    b L003DCAD0
    nop
L003DC814:
    lw v0, 0xC(s1)
    addu v1, v1, s0
    lui a2, 0x7F
    sll s2, v1, 6
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x1E0
    addu s3, v0, s2
    jal func_001F5340
    addiu a2, a2, 0x4628
    lw v1, 0xB4(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0xB0
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC890
    lw v0, 0xC(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x4628
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0xC(s1)
L003DC890:
    lui a2, 0x7F
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x4630
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x20
    lw v1, 0xA4(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0xA0
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC904
    lw v0, 0xC(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x4630
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0xC(s1)
L003DC904:
    lui a2, 0x7F
    addiu a0, sp, 0x90
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x4700
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x40
    lw v1, 0x94(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x90
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC978
    lw v0, 0xC(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x4700
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0xC(s1)
L003DC978:
    lui a2, 0x7F
    addiu a0, sp, 0x80
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x4708
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x60
    lw v1, 0x84(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x80
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DC9EC
    lw v0, 0xC(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x4708
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0xC(s1)
L003DC9EC:
    lui a2, 0x7F
    addiu a0, sp, 0x70
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x46B0
    addu v0, v0, s2
    jal func_001F5340
    addiu s3, v0, 0x80
    lw v1, 0x74(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x70
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s4, v0, 0x1
    sltu v0, zero, s4
    xori v0, v0, 0x1
    beql v0, zero, L003DCA60
    lw v0, 0xC(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x46B0
    lui a1, 0x7F
    daddu a0, s3, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
    lw v0, 0xC(s1)
L003DCA60:
    lui a2, 0x7F
    addiu a0, sp, 0x60
    addiu a1, sp, 0x1E0
    addiu a2, a2, 0x46F0
    addu v0, v0, s2
    jal func_001F5340
    addiu s2, v0, 0xA0
    lw v1, 0x64(sp)
    lui v0, 0x100
    ori v0, v0, 0x1
    addiu a0, sp, 0x60
    addiu a1, zero, -0x1
    xor v0, v1, v0
    jal SquirrelObject_Destruct
    sltiu s3, v0, 0x1
    sltu v0, zero, s3
    xori v0, v0, 0x1
    beqz v0, L003DCAD0
    nop
    lui a1, 0x7F
    addiu a0, sp, 0x1E0
    jal func_001F5580
    addiu a1, a1, 0x46F0
    lui a1, 0x7F
    daddu a0, s2, zero
    daddu a2, v0, zero
    jal func_00681230
    addiu a1, a1, 0x4610
L003DCAD0:
    addiu a0, sp, 0x1E0
L003DCAD4:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s0, s0, 0x1
L003DCAE0:
    lw v0, 0x4(s1)
    slt v0, s0, v0
    bnel v0, zero, L003DC074
    addiu a0, sp, 0x1C0
    addiu a0, sp, 0x1F0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x50(sp)
L003DCB00:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x200
}
#pragma schedule on

