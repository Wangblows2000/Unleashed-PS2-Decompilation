/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D23E0(void);
extern "C" void func_000D26F0(void);
extern "C" void func_000D2760(void);
extern "C" void func_000D50D0(void);
extern "C" void func_000D5160(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_000FD090(void);
extern "C" void func_000FD0C0(void);
extern "C" void func_000FD520(void);
extern "C" void func_000FDEA0(void);
extern "C" void Vector_Insert(void);
extern "C" void func_000FEAD0(void);
extern "C" void func_00119B70(void);
extern "C" void sq_pushobject(void);
extern "C" void sq_getstring_Wrapper(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_001F5340(void);
extern "C" void func_00216E00(void);
extern "C" void func_00217340(void);
extern "C" void func_002173B0(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00219340(void);
extern "C" void func_00219350(void);
extern "C" void func_002194A0(void);
extern "C" void StdVectorString_Reserve(void);
extern "C" void func_00222FD0(void);
extern "C" void func_00222FE0(void);
extern "C" void LoadNcpFilesFromArchive(void);
extern "C" void func_00223330(void);
extern "C" void func_0027BDD0(void);
extern "C" void func_0027C0D0(void);
extern "C" void func_0027C740(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_00307EC0(void);
extern "C" void func_00307F60(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0027B030(void) {
    addiu sp, sp, -0x120
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, -0x52B0(gp)
    bnez v0, L0027B09C
    daddu s0, a0, zero
    lb v0, -0x533C(gp)
    bnez v0, L0027B090
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x1290
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0027B090:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L0027B09C:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    lhu v1, 0x40(s0)
    daddu s2, v0, zero
    addiu v0, zero, 0x21C
    beq v1, v0, L0027BAD4
    addiu a0, zero, 0x1
    addiu v0, zero, 0x216
    beql v1, v0, L0027BA64
    dsll32 v0, a0, 24
    addiu v0, zero, 0x1E5
    beql v1, v0, L0027B610
    dsll32 v0, a0, 24
    addiu v0, zero, 0x1D9
    beql v1, v0, L0027B5B8
    dsll32 v0, a0, 24
    addiu v0, zero, 0x1D6
    beql v1, v0, L0027B58C
    dsll32 v0, a0, 24
    addiu v0, zero, 0x1C0
    beql v1, v0, L0027B3D8
    dsll32 v0, a0, 24
    addiu v0, zero, 0x1B2
    beql v1, v0, L0027B380
    dsll32 v0, a0, 24
    addiu v0, zero, 0x1AF
    beql v1, v0, L0027B354
    dsll32 v0, a0, 24
    beql v1, zero, L0027B11C
    lui a0, 0x7D
    b L0027BAF0
    sh zero, 0x40(s0)
L0027B11C:
    daddu a1, zero, zero
    jal func_000D50D0
    addiu a0, a0, -0x5220
    daddu s1, v0, zero
    lw v0, -0x4C5C(gp)
    bnel v0, zero, L0027B178
    lw a1, -0x4C5C(gp)
    lb v0, -0x5200(gp)
    bnel v0, zero, L0027B170
    addiu v0, gp, -0x51FC
    jal func_00307EC0
    addiu a0, gp, -0x51FC
    lui a1, 0x30
    lui a2, 0x88
    addiu a0, gp, -0x51FC
    addiu a1, a1, 0x7F00
    jal func_00539F80
    addiu a2, a2, 0x12C0
    addiu v0, zero, 0x1
    sb v0, -0x5200(gp)
    addiu v0, gp, -0x51FC
L0027B170:
    sw v0, -0x4C5C(gp)
    lw a1, -0x4C5C(gp)
L0027B178:
    addiu a0, sp, 0xF8
    jal func_00307F60
    daddu a2, s1, zero
    jal func_000D5160
    daddu a0, s1, zero
    lui a2, 0x7D
    addiu a0, sp, 0xE8
    addiu a1, sp, 0xF8
    jal func_001F5340
    addiu a2, a2, -0x5210
    jal func_000D26F0
    addiu a0, s0, 0x44
    jal SqObject_GetSize
    addiu a0, sp, 0xE8
    daddu a1, v0, zero
    jal StdVectorString_Reserve
    addiu a0, s0, 0x44
    b L0027B254
    daddu s1, zero, zero
L0027B1C4:
    addiu a1, sp, 0xE8
    jal SquirrelObject_GetValueInt
    daddu a2, s1, zero
    ldr a1, 0xCC(sp)
    ldl a1, 0xD3(sp)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getstring_Wrapper
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s3, v0, zero
    daddu a1, s3, zero
    jal func_000DCC90
    addiu a0, sp, 0xB8
    lw a1, 0x48(s0)
    addiu a0, s0, 0x44
    lw v0, 0x4C(s0)
    addiu a2, zero, 0x1
    addiu a3, sp, 0xB8
    sll v1, a1, 1
    addu v1, v1, a1
    sll v1, v1, 2
    jal Vector_Insert
    addu a1, v0, v1
    addiu a0, sp, 0xB8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xC8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu s1, s1, 0x1
L0027B254:
    jal SqObject_GetSize
    addiu a0, sp, 0xE8
    slt v0, s1, v0
    bnel v0, zero, L0027B1C4
    addiu a0, sp, 0xC8
    addiu a0, sp, 0xE8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xF8
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L0027B280:
    addiu v0, zero, 0x1
L0027B284:
    sw v0, 0x80(s0)
    lw v0, 0x0(s2)
L0027B28C:
    andi v0, v0, 0x8
    sltu v0, zero, v0
    xori v0, v0, 0x1
    beql v0, zero, L0027B2A4
    addiu a0, zero, 0xA
    addiu a0, zero, 0x1
L0027B2A4:
    lw v1, 0x10(s2)
    andi v0, v1, 0x20
    beql v0, zero, L0027B2C4
    andi v0, v1, 0x10
    lw v0, 0x50(s0)
    addu v0, v0, a0
    b L0027B2D8
    sw v0, 0x50(s0)
L0027B2C4:
    beql v0, zero, L0027B2DC
    lw v1, 0x48(s0)
    lw v0, 0x50(s0)
    subu v0, v0, a0
    sw v0, 0x50(s0)
L0027B2D8:
    lw v1, 0x48(s0)
L0027B2DC:
    lw v0, -0x6BA4(gp)
    addiu v1, v1, -0x1
    slt at, v0, v1
    beqz at, L0027B2F8
    sw v1, 0x11C(sp)
    b L0027B2FC
    addiu a0, sp, 0x11C
L0027B2F8:
    addiu a0, gp, -0x6BA4
L0027B2FC:
    lw v1, 0x0(a0)
    lw v0, 0x50(s0)
    slt at, v1, v0
    beql at, zero, L0027B310
    addiu a0, s0, 0x50
L0027B310:
    lw v1, 0x0(a0)
    sw v1, 0x50(s0)
    lw v0, -0x6BA0(gp)
    slt at, v1, v0
    beql at, zero, L0027B32C
    addiu v0, s0, 0x50
    addiu v0, gp, -0x6BA0
L0027B32C:
    lw v0, 0x0(v0)
    sw v0, 0x50(s0)
    lw v1, 0x8(s2)
    andi v0, v1, 0x1
    beql v0, zero, L0027B368
    andi v0, v1, 0x2
    addiu v0, zero, 0x1AF
    daddu a0, zero, zero
    sh v0, 0x40(s0)
    dsll32 v0, a0, 24
L0027B354:
    dsra32 v0, v0, 24
    bnel v0, zero, L0027B3F0
    addiu v0, zero, 0x2
    b L0027BAF4
    addiu v0, zero, 0x1
L0027B368:
    beql v0, zero, L0027B394
    lui v0, 0x7D
    addiu v0, zero, 0x1B2
    daddu a0, zero, zero
    sh v0, 0x40(s0)
    dsll32 v0, a0, 24
L0027B380:
    dsra32 v0, v0, 24
    bnez v0, L0027BAEC
    nop
    b L0027BAF4
    addiu v0, zero, 0x1
L0027B394:
    lw a0, -0x52C0(v0)
L0027B398:
    lw v0, 0x50(s0)
    lw v1, 0x54(s0)
    subu v0, v0, v1
    bgezl v0, L0027B3B8
    slt v0, v0, a0
    addiu v0, v1, -0x1
    b L0027B398
    sw v0, 0x54(s0)
L0027B3B8:
    bnel v0, zero, L0027B3CC
    addiu v0, zero, 0x1C0
    addiu v0, v1, 0x1
    b L0027B398
    sw v0, 0x54(s0)
L0027B3CC:
    daddu a0, zero, zero
    sh v0, 0x40(s0)
    dsll32 v0, a0, 24
L0027B3D8:
    dsra32 v0, v0, 24
    bnel v0, zero, L0027B28C
    lw v0, 0x0(s2)
    b L0027BAF4
    addiu v0, zero, 0x1
L0027B3EC:
    addiu v0, zero, 0x2
L0027B3F0:
    sw v0, 0x80(s0)
    lw a0, 0x84(s0)
    beql a0, zero, L0027B410
    addiu a0, zero, 0x2C
    jal func_000FD0C0
    addiu a1, zero, 0x1
    sw zero, 0x84(s0)
    addiu a0, zero, 0x2C
L0027B410:
    jal func_000D6BD0
    nop
    daddu s1, v0, zero
    beql s1, zero, L0027B434
    lw a0, 0x84(s0)
    jal func_000FD090
    daddu a0, s1, zero
    daddu s1, v0, zero
    lw a0, 0x84(s0)
L0027B434:
    beql a0, s1, L0027B44C
    lw a0, 0x50(s0)
    jal func_000FD0C0
    addiu a1, zero, 0x1
    sw s1, 0x84(s0)
    lw a0, 0x50(s0)
L0027B44C:
    lw v0, 0x4C(s0)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    andi v0, v0, 0x1
    beql v0, zero, L0027B474
    addiu a1, v1, 0x1
    lw a1, 0x8(v1)
L0027B474:
    lw a0, 0x84(s0)
    jal func_000FD520
    addiu a2, zero, 0xB
    lw a1, 0x84(s0)
    lui a2, 0x7D
    addiu a0, sp, 0xA8
    jal func_000FDEA0
    addiu a2, a2, -0x5208
    addiu a0, s0, 0x58
    addiu v0, sp, 0xA8
    beql a0, v0, L0027B4C8
    addiu a0, sp, 0xA8
    lw v1, 0xAC(sp)
    lw a1, 0xB0(sp)
    lb a3, 0x108(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    jal func_0027BDD0
    addu a2, a1, v0
    addiu a0, sp, 0xA8
L0027B4C8:
    jal func_000D23E0
    daddu a1, zero, zero
    lw v0, 0x5C(s0)
    beql v0, zero, L0027B284
    addiu v0, zero, 0x1
    lw v1, 0x10(s2)
L0027B4E0:
    andi v0, v1, 0x20
    beql v0, zero, L0027B4FC
    andi v0, v1, 0x10
    lw v0, 0x64(s0)
    addiu v0, v0, 0x1
    b L0027B510
    sw v0, 0x64(s0)
L0027B4FC:
    beql v0, zero, L0027B514
    lw v1, 0x5C(s0)
    lw v0, 0x64(s0)
    addiu v0, v0, -0x1
    sw v0, 0x64(s0)
L0027B510:
    lw v1, 0x5C(s0)
L0027B514:
    lw v0, -0x6B9C(gp)
    addiu v1, v1, -0x1
    slt at, v0, v1
    beqz at, L0027B530
    sw v1, 0x118(sp)
    b L0027B534
    addiu a0, sp, 0x118
L0027B530:
    addiu a0, gp, -0x6B9C
L0027B534:
    lw v1, 0x0(a0)
    lw v0, 0x64(s0)
    slt at, v1, v0
    beql at, zero, L0027B548
    addiu a0, s0, 0x64
L0027B548:
    lw v1, 0x0(a0)
    sw v1, 0x64(s0)
    lw v0, -0x6B98(gp)
    slt at, v1, v0
    beql at, zero, L0027B564
    addiu v0, s0, 0x64
    addiu v0, gp, -0x6B98
L0027B564:
    lw v0, 0x0(v0)
    sw v0, 0x64(s0)
    lw v1, 0x8(s2)
    andi v0, v1, 0x1
    beql v0, zero, L0027B5A0
    andi v0, v1, 0x2
    addiu v0, zero, 0x1D6
    daddu a0, zero, zero
    sh v0, 0x40(s0)
    dsll32 v0, a0, 24
L0027B58C:
    dsra32 v0, v0, 24
    bnel v0, zero, L0027B624
    addiu a0, s0, 0x18
    b L0027BAF4
    addiu v0, zero, 0x1
L0027B5A0:
    beql v0, zero, L0027B5CC
    lui v0, 0x7D
    addiu v0, zero, 0x1D9
    daddu a0, zero, zero
    sh v0, 0x40(s0)
    dsll32 v0, a0, 24
L0027B5B8:
    dsra32 v0, v0, 24
    bnez v0, L0027B280
    nop
    b L0027BAF4
    addiu v0, zero, 0x1
L0027B5CC:
    lw a0, -0x52B8(v0)
L0027B5D0:
    lw v0, 0x64(s0)
    lw v1, 0x68(s0)
    subu v0, v0, v1
    bgezl v0, L0027B5F0
    slt v0, v0, a0
    addiu v0, v1, -0x1
    b L0027B5D0
    sw v0, 0x68(s0)
L0027B5F0:
    bnel v0, zero, L0027B604
    addiu v0, zero, 0x1E5
    addiu v0, v1, 0x1
    b L0027B5D0
    sw v0, 0x68(s0)
L0027B604:
    daddu a0, zero, zero
    sh v0, 0x40(s0)
    dsll32 v0, a0, 24
L0027B610:
    dsra32 v0, v0, 24
    bnel v0, zero, L0027B4E0
    lw v1, 0x10(s2)
    b L0027BAF4
    addiu v0, zero, 0x1
L0027B624:
    jal func_00222FD0
    nop
    lw a1, 0x84(s0)
    jal LoadNcpFilesFromArchive
    addiu a0, s0, 0x18
    lw a0, 0x64(s0)
    lw v0, 0x60(s0)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu a1, v0, v1
    lw v0, 0x0(a1)
    andi v0, v0, 0x1
    beql v0, zero, L0027B668
    lbu v0, 0x0(a1)
    b L0027B670
    lw v0, 0x4(a1)
L0027B668:
    dsll32 v0, v0, 24
    dsrl32 v0, v0, 25
L0027B670:
    addiu a3, v0, -0x5
    addiu a0, sp, 0x98
    jal func_00223330
    daddu a2, zero, zero
    lw v0, 0x98(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0027B694
    addiu a1, sp, 0x99
    lw a1, 0xA0(sp)
L0027B694:
    jal func_00222FE0
    addiu a0, s0, 0x18
    daddu a1, v0, zero
    jal func_00216E00
    addiu a0, s0, 0x28
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, zero, 0x3
    addiu a0, s0, 0x6C
    jal func_0027C740
    sw v0, 0x80(s0)
    addiu a0, sp, 0xD8
    addiu a1, s0, 0x28
    jal func_00219340
    daddu a2, zero, zero
    lw v0, 0xDC(sp)
    beqz v0, L0027B854
    daddu s3, zero, zero
    b L0027B844
    addiu s1, sp, 0x50
L0027B6E8:
    sll v0, v1, 2
    addu v0, s1, v0
    addiu v1, v1, 0x1
    sw zero, 0x0(v0)
    sltiu v0, v1, 0x3
    bnez v0, L0027B6E8
    nop
    sll v0, s3, 1
    sw zero, 0x5C(sp)
    addu v0, v0, s3
    sw zero, 0x60(sp)
    sll v1, v0, 2
    sw zero, 0x64(sp)
    lw v0, 0xE0(sp)
    addiu a0, sp, 0x50
    sb zero, 0x68(sp)
    sw zero, 0x6C(sp)
    jal func_000FEAD0
    addu a1, v0, v1
    lw v0, 0x50(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0027B748
    addiu a2, sp, 0x51
    lw a2, 0x58(sp)
L0027B748:
    addiu a0, sp, 0x90
    addiu a1, s0, 0x28
    daddu a3, zero, zero
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
    lw v0, 0x50(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0027B788
    addiu a1, sp, 0x51
    lw a1, 0x58(sp)
L0027B788:
    jal func_002178B0
    addiu a0, s0, 0x28
    lw v0, 0x50(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0027B7A4
    addiu a1, sp, 0x51
    lw a1, 0x58(sp)
L0027B7A4:
    jal func_00217340
    addiu a0, s0, 0x28
    lw v0, 0x50(sp)
    andi v0, v0, 0x1
    beql v0, zero, L0027B7C0
    addiu a2, sp, 0x51
    lw a2, 0x58(sp)
L0027B7C0:
    addiu a0, sp, 0x80
    jal func_00219350
    addiu a1, s0, 0x28
    addiu a0, sp, 0x5C
    addiu v0, sp, 0x80
    beql a0, v0, L0027B800
    addiu a0, sp, 0x80
    lw v1, 0x84(sp)
    lw a1, 0x88(sp)
    lb a3, 0x104(sp)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    jal func_0027BDD0
    addu a2, a1, v0
    addiu a0, sp, 0x80
L0027B800:
    jal func_000D23E0
    daddu a1, zero, zero
    lw v1, 0x70(s0)
    addiu a0, s0, 0x6C
    lw v0, 0x74(s0)
    addiu a2, zero, 0x1
    addiu a3, sp, 0x50
    sll v1, v1, 5
    jal func_0027C0D0
    addu a1, v0, v1
    addiu a0, sp, 0x5C
    jal func_000D23E0
    daddu a1, zero, zero
    addiu a0, sp, 0x50
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s3, s3, 0x1
L0027B844:
    lw v0, 0xDC(sp)
    sltu v0, s3, v0
    bnel v0, zero, L0027B6E8
    daddu v1, zero, zero
L0027B854:
    addiu a0, sp, 0xD8
    jal func_000D23E0
    daddu a1, zero, zero
    lw v1, 0x10(s2)
L0027B864:
    andi v0, v1, 0x20
    beql v0, zero, L0027B880
    andi v0, v1, 0x10
    lw v0, 0x78(s0)
    addiu v0, v0, 0x1
    b L0027B894
    sw v0, 0x78(s0)
L0027B880:
    beql v0, zero, L0027B898
    lw v1, 0x70(s0)
    lw v0, 0x78(s0)
    addiu v0, v0, -0x1
    sw v0, 0x78(s0)
L0027B894:
    lw v1, 0x70(s0)
L0027B898:
    lw v0, -0x6B94(gp)
    addiu v1, v1, -0x1
    slt at, v0, v1
    beqz at, L0027B8B4
    sw v1, 0x114(sp)
    b L0027B8B8
    addiu a0, sp, 0x114
L0027B8B4:
    addiu a0, gp, -0x6B94
L0027B8B8:
    lw v1, 0x0(a0)
    lw v0, 0x78(s0)
    slt at, v1, v0
    beql at, zero, L0027B8CC
    addiu a0, s0, 0x78
L0027B8CC:
    lw v1, 0x0(a0)
    sw v1, 0x78(s0)
    lw v0, -0x6B90(gp)
    slt at, v1, v0
    beql at, zero, L0027B8E8
    addiu v0, s0, 0x78
    addiu v0, gp, -0x6B90
L0027B8E8:
    lw v0, 0x0(v0)
    sw v0, 0x78(s0)
    sll a0, v0, 5
    lw v0, 0x74(s0)
    lw v1, 0x10(s2)
    addu s1, v0, a0
    andi v0, v1, 0x40
    beql v0, zero, L0027B91C
    andi v0, v1, 0x80
    lw v0, 0x1C(s1)
    addiu v0, v0, -0x1
    b L0027B930
    sw v0, 0x1C(s1)
L0027B91C:
    beql v0, zero, L0027B934
    lw v0, 0x10(s1)
    lw v0, 0x1C(s1)
    addiu v0, v0, 0x1
    sw v0, 0x1C(s1)
L0027B930:
    lw v0, 0x10(s1)
L0027B934:
    addiu v1, v0, -0x1
    sw v1, 0x110(sp)
    lw v0, 0x1C(s1)
    slt at, v1, v0
    beql at, zero, L0027B950
    addiu v0, s1, 0x1C
    addiu v0, sp, 0x110
L0027B950:
    lw v1, 0x0(v0)
    sw v1, 0x1C(s1)
    lw v0, -0x6B8C(gp)
    slt at, v1, v0
    beql at, zero, L0027B96C
    addiu v0, s1, 0x1C
    addiu v0, gp, -0x6B8C
L0027B96C:
    lw v0, 0x0(v0)
    sw v0, 0x1C(s1)
    lw v1, 0x8(s2)
    andi v0, v1, 0x1
    beql v0, zero, L0027BA4C
    andi v0, v1, 0x2
    lw v1, 0x78(s0)
    lw v0, 0x74(s0)
    sll v1, v1, 5
    addu v0, v0, v1
    lbu v0, 0x18(v0)
    bnel v0, zero, L0027BA2C
    lw v0, 0x0(s1)
    lw a0, 0x1C(s1)
    lw v0, 0x14(s1)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    andi v0, v0, 0x1
    beql v0, zero, L0027B9CC
    addiu a3, v1, 0x1
    lw a3, 0x8(v1)
L0027B9CC:
    lw v0, 0x0(s1)
    andi v0, v0, 0x1
    beql v0, zero, L0027B9E0
    addiu a2, s1, 0x1
    lw a2, 0x8(s1)
L0027B9E0:
    addiu a0, sp, 0x78
    addiu a1, s0, 0x28
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    lw v0, 0x0(s1)
    andi v0, v0, 0x1
    beql v0, zero, L0027BA1C
    addiu a1, s1, 0x1
    lw a1, 0x8(s1)
L0027BA1C:
    jal func_00217920
    addiu a0, s0, 0x28
    b L0027BA7C
    daddu s3, zero, zero
L0027BA2C:
    andi v0, v0, 0x1
    beql v0, zero, L0027BA3C
    addiu a1, s1, 0x1
    lw a1, 0x8(s1)
L0027BA3C:
    jal func_00217340
    addiu a0, s0, 0x28
    b L0027BA78
    nop
L0027BA4C:
    beqz v0, L0027BA78
    nop
    addiu v0, zero, 0x216
    daddu a0, zero, zero
    sh v0, 0x40(s0)
    dsll32 v0, a0, 24
L0027BA64:
    dsra32 v0, v0, 24
    bnez v0, L0027B3EC
    nop
    b L0027BAF4
    addiu v0, zero, 0x1
L0027BA78:
    daddu s3, zero, zero
L0027BA7C:
    b L0027BABC
    lw v0, 0x70(s0)
L0027BA84:
    sll v1, s3, 5
    addu s1, v0, v1
    lw v0, 0x0(s1)
    andi v0, v0, 0x1
    beql v0, zero, L0027BAA0
    addiu a1, s1, 0x1
    lw a1, 0x8(s1)
L0027BAA0:
    jal func_002173B0
    addiu a0, s0, 0x28
    sltu v0, zero, v0
    addiu s3, s3, 0x1
    xori v0, v0, 0x1
    sb v0, 0x18(s1)
    lw v0, 0x70(s0)
L0027BABC:
    sltu v0, s3, v0
    bnel v0, zero, L0027BA84
    lw v0, 0x74(s0)
    addiu v0, zero, 0x21C
    daddu a0, zero, zero
    sh v0, 0x40(s0)
L0027BAD4:
    dsll32 v0, a0, 24
    dsra32 v0, v0, 24
    bnel v0, zero, L0027B864
    lw v1, 0x10(s2)
    b L0027BAF4
    addiu v0, zero, 0x1
L0027BAEC:
    sh zero, 0x40(s0)
L0027BAF0:
    addiu v0, zero, 0x3
L0027BAF4:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

