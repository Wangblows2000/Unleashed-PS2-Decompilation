/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BE0(void);
extern "C" void SquirrelObject_Destruct(void);
extern "C" void SquirrelObject_CopyConstruct(void);
extern "C" void SquirrelObject_OperatorAssign(void);
extern "C" void SqObject_GetSize(void);
extern "C" void SquirrelObject_GetValueInt(void);
extern "C" void func_002A4060(void);
extern "C" void func_002A52E0(void);
extern "C" void func_00539830(void);
extern "C" void func_0067ECC8(void);
#pragma schedule off
extern "C" asm void func_0048EB00(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    addiu a0, zero, 0x14
    jal func_000D6BD0
    sq s0, 0x0(sp)
    sw v0, 0x0(s3)
    daddu a0, v0, zero
    daddu a1, zero, zero
    jal func_0067ECC8
    addiu a2, zero, 0x14
    addiu a0, sp, 0xE0
    daddu a1, s4, zero
    jal SquirrelObject_GetValueInt
    daddu a2, zero, zero
    addiu a0, sp, 0xD0
    jal SquirrelObject_CopyConstruct
    addiu a1, sp, 0xE0
    lw v0, 0x0(s3)
    addiu v1, zero, 0x1
    addiu a0, sp, 0xC0
    addiu a1, sp, 0xE0
    daddu a2, zero, zero
    daddu s6, zero, zero
    jal SquirrelObject_GetValueInt
    sw v1, 0x10(v0)
    addiu a0, sp, 0xB0
    addiu a1, sp, 0xC0
    jal SquirrelObject_GetValueInt
    daddu a2, zero, zero
    jal SqObject_GetSize
    addiu a0, sp, 0xB0
    slt s0, zero, v0
    addiu a0, sp, 0xB0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0xC0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    beql s0, zero, L0048EBDC
    lw v0, 0x0(s3)
    jal SqObject_GetSize
    addiu a0, sp, 0xE0
    lw v1, 0x0(s3)
    addiu s6, zero, 0x1
    sw v0, 0x10(v1)
    lw v0, 0x0(s3)
L0048EBDC:
    lw v0, 0x10(v0)
    jal func_000D6BE0
    sll a0, v0, 2
    lw v1, 0x0(s3)
    daddu s2, zero, zero
    b L0048ED54
    sw v0, 0x0(v1)
L0048EBF8:
    sll v0, s0, 5
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x49
    lui a2, 0x49
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, -0xF80
    addiu a2, a2, -0x2EF0
    jal func_00539830
    addiu a3, zero, 0x20
    lw v1, 0x0(s3)
    sll a0, s2, 2
    lw v1, 0x0(v1)
    addu v1, v1, a0
    sw v0, 0x0(v1)
    lw v0, 0x0(s3)
    lw v0, 0x0(v0)
    addu v0, v0, a0
    beqz s6, L0048EC74
    lw s1, 0x0(v0)
    addiu a0, sp, 0xA0
    addiu a1, sp, 0xE0
    jal SquirrelObject_GetValueInt
    daddu a2, s2, zero
    addiu a0, sp, 0xD0
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0xA0
    addiu a0, sp, 0xA0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
L0048EC74:
    b L0048ED40
    daddu s0, zero, zero
L0048EC7C:
    daddu a0, s5, zero
    mtc1 zero, $f12
    addiu a1, sp, 0xD0
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x10E8
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x0(s1)
    addiu a1, sp, 0xD0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x10E0
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x4(s1)
    addiu a1, sp, 0xD0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x10D8
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x8(s1)
    addiu a1, sp, 0xD0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x10D0
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x10(s1)
    addiu a1, sp, 0xD0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x10C8
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x14(s1)
    addiu a1, sp, 0xD0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x10C0
    swc1 $f0, 0x18(s1)
    addiu s0, s0, 0x1
    addiu s1, s1, 0x20
L0048ED40:
    lw v0, 0x10(s5)
    sltu v0, s0, v0
    bnel v0, zero, L0048EC7C
    lui a3, 0x80
    addiu s2, s2, 0x1
L0048ED54:
    lw v0, 0x0(s3)
    lw v0, 0x10(v0)
    sltu v0, s2, v0
    bnel v0, zero, L0048EBF8
    lw s0, 0x10(s5)
    addiu a0, sp, 0xD0
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    addiu a0, sp, 0x90
    daddu a1, s4, zero
    jal SquirrelObject_GetValueInt
    addiu a2, zero, 0x1
    addiu a0, sp, 0xE0
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x90
    addiu a0, sp, 0x90
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal func_000D6BE0
    addiu a0, zero, 0x84
    lw v1, 0x0(s3)
    daddu s0, zero, zero
    sw v0, 0x4(v1)
    lw v0, 0x0(s3)
    lw s1, 0x4(v0)
L0048EDB8:
    lui a3, 0x80
    daddu a0, s5, zero
    mtc1 zero, $f12
    addiu a1, sp, 0xE0
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x10B0
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x0(s1)
    addiu a1, sp, 0xE0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x10A0
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x4(s1)
    addiu a1, sp, 0xE0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x1090
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x8(s1)
    addiu a1, sp, 0xE0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x1080
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0xC(s1)
    addiu a1, sp, 0xE0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x1078
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x10(s1)
    addiu a1, sp, 0xE0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x1070
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x14(s1)
    addiu a1, sp, 0xE0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x1068
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x18(s1)
    addiu a1, sp, 0xE0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x1060
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x1C(s1)
    addiu a1, sp, 0xE0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x1058
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x20(s1)
    addiu a1, sp, 0xE0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x1050
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x24(s1)
    addiu a1, sp, 0xE0
    daddu a2, s0, zero
    addiu a3, a3, -0x1048
    jal func_002A52E0
    daddu t0, zero, zero
    sw v0, 0x28(s1)
    addiu s0, s0, 0x1
    slti v0, s0, 0x3
    bnez v0, L0048EDB8
    addiu s1, s1, 0x2C
    jal SqObject_GetSize
    daddu a0, s4, zero
    slti at, v0, 0x3
    bnel at, zero, L0048F044
    addiu a0, sp, 0xE0
    daddu a1, s4, zero
    addiu a0, sp, 0x80
    jal SquirrelObject_GetValueInt
    addiu a2, zero, 0x2
    addiu a0, sp, 0xE0
    jal SquirrelObject_OperatorAssign
    addiu a1, sp, 0x80
    addiu a0, sp, 0x80
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    jal SqObject_GetSize
    addiu a0, sp, 0xE0
    lw v1, 0x0(s3)
    sw v0, 0xC(v1)
    lw v0, 0x0(s3)
    lw s0, 0xC(v0)
    beqz s0, L0048F040
    nop
    sll v0, s0, 4
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0xF
    lui a2, 0xE
    daddu t0, s0, zero
    daddu a0, v0, zero
    addiu a1, a1, -0x42A0
    addiu a2, a2, -0x4C30
    jal func_00539830
    addiu a3, zero, 0x10
    lw v1, 0x0(s3)
    sw v0, 0x8(v1)
    lw v0, 0x0(s3)
    lw s1, 0x8(v0)
    b L0048F02C
    daddu s0, zero, zero
L0048EFC8:
    daddu a0, s5, zero
    mtc1 zero, $f12
    addiu a1, sp, 0xE0
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x10E8
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x0(s1)
    addiu a1, sp, 0xE0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x10E0
    lui a3, 0x80
    daddu a0, s5, zero
    swc1 $f0, 0x4(s1)
    addiu a1, sp, 0xE0
    mtc1 zero, $f12
    daddu a2, s0, zero
    jal func_002A4060
    addiu a3, a3, -0x10D8
    swc1 $f0, 0x8(s1)
    addiu s0, s0, 0x1
    addiu s1, s1, 0x10
L0048F02C:
    lw v0, 0x0(s3)
    lw v0, 0xC(v0)
    sltu v0, s0, v0
    bnel v0, zero, L0048EFC8
    lui a3, 0x80
L0048F040:
    addiu a0, sp, 0xE0
L0048F044:
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    ld ra, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on

