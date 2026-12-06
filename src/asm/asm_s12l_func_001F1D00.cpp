/* ASM FALLBACK: 3 C attempts did not reproduce the original (register allocation and stack layout differ) */
#include "common.h"
extern "C" void func_001F1180(void);
extern "C" void func_001F9760(void);
extern "C" void func_0054A410(void);
extern "C" void func_0054A4D0(void);
extern "C" void func_0054A510(void);
extern "C" void func_00552420(void);
extern "C" void func_00552A30(void);
extern "C" void func_00584000(void);
extern "C" void hkpBroadPhaseBorder_Construct(void);
extern "C" void hkpWorld_Construct2(void);
extern "C" void func_005F36F0(void);
extern "C" void hkpWorldCinfo_Construct(void);
extern "C" void func_005F3B60(void);
extern "C" void func_005F3BB0(void);
extern "C" void func_0064C630(void);
extern "C" void func_0064C840(void);
extern "C" void func_0064C8B0(void);
#pragma schedule off
extern "C" asm void CVector_Construct12(void) {
    addiu sp, sp, -0x150
    lui v0, 0x85
    sd ra, 0x40(sp)
    addiu v0, v0, -0x5D40
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    sw zero, 0x0(a0)
    daddu s0, a0, zero
    sw zero, 0x4(a0)
    daddu a1, s1, zero
    sb zero, 0x9(a0)
    sw v0, 0x1C(a0)
    jal func_001F9760
    addiu a0, s0, 0x10
    bnel s3, zero, L001F1D58
    addiu v0, zero, 0x1
    b L001F1D5C
    sb zero, 0x8(s0)
L001F1D58:
    sb v0, 0x8(s0)
L001F1D5C:
    jal hkpWorldCinfo_Construct
    addiu a0, sp, 0x80
    addiu a0, sp, 0x80
    jal func_005F3BB0
    addiu a1, zero, 0x5
    lui v0, 0x1
    addiu a0, sp, 0x80
    ori v0, v0, 0x3880
    mtc1 v0, $f0
    jal func_005F3B60
    cvt.s.w $f12, $f0
    daddu a1, s1, zero
    jal func_001F1180
    addiu a0, sp, 0x50
    lwc1 $f1, 0x50(sp)
    lui v0, 0x43C8
    lwc1 $f0, -0x777C(gp)
    sw v0, 0xDC(sp)
    lwc1 $f2, 0x54(sp)
    addiu v0, zero, 0x1
    swc1 $f1, 0x90(sp)
    sb v0, 0x131(sp)
    swc1 $f0, 0xD0(sp)
    lwc1 $f1, 0x58(sp)
    lwc1 $f0, 0x5C(sp)
    swc1 $f2, 0x94(sp)
    swc1 $f1, 0x98(sp)
    swc1 $f0, 0x9C(sp)
    lbu v0, 0x8(s0)
    beql v0, zero, L001F1DE4
    addiu v0, zero, 0x2
    addiu v0, zero, 0x3
    b L001F1DE8
    sb v0, 0x131(sp)
L001F1DE4:
    sb v0, 0x131(sp)
L001F1DE8:
    lw a0, -0x5018(gp)
    addiu a1, zero, 0x30
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x30
    daddu s2, v0, zero
    beqz s2, L001F1ED4
    sh v1, 0x4(v0)
    lui v1, 0x85
    lui v0, 0x86
    addiu v1, v1, -0x5170
    lui a0, 0x85
    sw v1, 0x0(s2)
    addiu v0, v0, -0x24B0
    sw v0, 0x0(s2)
    addiu v1, zero, 0x1
    lui v0, 0x85
    sh v1, 0x6(s2)
    addiu v0, v0, -0xC30
    lui v1, 0x85
    sw v0, 0x8(s2)
    addiu v1, v1, -0xC50
    lui v0, 0x85
    sw v1, 0xC(s2)
    addiu v0, v0, -0xC60
    lui v1, 0x85
    sw v0, 0x10(s2)
    addiu v1, v1, -0xC70
    lui v0, 0x85
    sw v1, 0x14(s2)
    addiu v0, v0, -0xCF0
    lui v1, 0x85
    sw v0, 0x0(s2)
    addiu v1, v1, -0xCDC
    lui v0, 0x85
    sw v1, 0x8(s2)
    addiu v0, v0, -0xCCC
    lui v1, 0x85
    sw v0, 0xC(s2)
    addiu v1, v1, -0xCB4
    lui v0, 0x85
    sw v1, 0x10(s2)
    addiu v0, v0, -0xCA4
    lui v1, 0x85
    sw v0, 0x14(s2)
    addiu v1, v1, -0xD70
    lui v0, 0x85
    sw zero, 0x20(s2)
    sw v1, 0x0(s2)
    addiu v0, v0, -0xD5C
    lui v1, 0x85
    sw v0, 0x8(s2)
    addiu a0, a0, -0xD4C
    lui v0, 0x85
    addiu v1, v1, -0xD34
    sw a0, 0xC(s2)
    addiu v0, v0, -0xD24
    sw v1, 0x10(s2)
    sw v0, 0x14(s2)
L001F1ED4:
    lw a0, -0x5018(gp)
    addiu a1, zero, 0x310
    addiu a2, zero, 0x2E
    jal func_00552A30
    sw s2, 0xD4(sp)
    addiu v1, zero, 0x310
    daddu s1, v0, zero
    beqz s1, L001F1F0C
    sh v1, 0x4(v0)
    daddu a0, s1, zero
    addiu a1, sp, 0x80
    jal hkpWorld_Construct2
    ori a2, zero, 0xC3B4
    daddu s1, v0, zero
L001F1F0C:
    lw a0, 0x0(s0)
    beql a0, zero, L001F1F60
    sw s1, 0x0(s0)
    lhu v0, 0x4(a0)
    beql v0, zero, L001F1F5C
    sw zero, 0x0(s0)
    lh v0, 0x6(a0)
    addiu v0, v0, -0x1
    sh v0, 0x6(a0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L001F1F58
    nop
    beqz a0, L001F1F58
    nop
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001F1F58:
    sw zero, 0x0(s0)
L001F1F5C:
    sw s1, 0x0(s0)
L001F1F60:
    lhu v0, 0x4(s2)
    beql v0, zero, L001F1FA8
    lw s1, 0x0(s0)
    lh v0, 0x6(s2)
    addiu v0, v0, -0x1
    sh v0, 0x6(s2)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L001F1FA4
    nop
    beqz s2, L001F1FA4
    nop
    lw t9, 0x0(s2)
    daddu a0, s2, zero
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001F1FA4:
    lw s1, 0x0(s0)
L001F1FA8:
    beqz s1, L001F1FC4
    sw s1, 0x14C(sp)
    jal func_0054A410
    addiu a0, s1, 0x98
    lw v0, 0x54(s1)
    jal func_0054A410
    addiu a0, v0, 0x8
L001F1FC4:
    lbu v0, 0x8(s0)
    beql v0, zero, L001F2054
    lw a0, -0x5018(gp)
    jal func_0064C630
    addiu a0, sp, 0x60
    lw v0, 0x0(s0)
    lw a0, -0x5018(gp)
    sw v0, 0x60(sp)
    sw s3, 0x64(sp)
    lw v0, 0x84(a0)
    beqz v0, L001F2010
    addiu a1, a0, 0x84
    lw v1, 0x4(a1)
    addiu v1, v1, -0x1
    sw v1, 0x4(a1)
    lw v1, 0x0(a1)
    lw v1, 0x0(v1)
    b L001F2014
    sw v1, 0x0(a1)
L001F2010:
    daddu v0, zero, zero
L001F2014:
    beql v0, zero, L001F2024
    addiu a1, zero, 0xC
    b L001F202C
    nop
L001F2024:
    jal func_00552420
    nop
L001F202C:
    beql v0, zero, L001F2044
    lw a0, 0x4(s0)
    daddu a0, v0, zero
    jal func_0064C840
    addiu a1, sp, 0x60
    lw a0, 0x4(s0)
L001F2044:
    addiu a1, zero, 0x1
    jal func_0064C8B0
    sw v0, 0x4(s0)
    lw a0, -0x5018(gp)
L001F2054:
    addiu a1, zero, 0x30
    jal func_00552A30
    addiu a2, zero, 0xD
    addiu v1, zero, 0x30
    daddu s1, v0, zero
    beqz s1, L001F20A4
    sh v1, 0x4(v0)
    lw a1, 0x0(s0)
    daddu a0, s1, zero
    jal hkpBroadPhaseBorder_Construct
    daddu a2, zero, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, -0xDC0
    addiu v1, v1, -0xDAC
    sw v0, 0x0(s1)
    lui v0, 0x85
    sw v1, 0x8(s1)
    addiu v0, v0, -0xD9C
    sw v0, 0xC(s1)
L001F20A4:
    lw a0, 0x0(s0)
    jal func_005F36F0
    daddu a1, s1, zero
    lhu v0, 0x4(s1)
    beql v0, zero, L001F20F8
    lw s1, 0x0(s0)
    lh v0, 0x6(s1)
    addiu v0, v0, -0x1
    sh v0, 0x6(s1)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L001F20F4
    nop
    beqz s1, L001F20F4
    nop
    lw t9, 0x0(s1)
    daddu a0, s1, zero
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001F20F4:
    lw s1, 0x0(s0)
L001F20F8:
    beql s1, zero, L001F2110
    lw a0, 0x74(s1)
    addiu a0, s1, 0x98
    jal func_0054A510
    addiu a1, zero, 0x1
    lw a0, 0x74(s1)
L001F2110:
    jal func_00584000
    nop
    lw s1, 0x14C(sp)
    beqz s1, L001F2138
    nop
    lw v0, 0x54(s1)
    jal func_0054A4D0
    addiu a0, v0, 0x8
    jal func_0054A4D0
    addiu a0, s1, 0x98
L001F2138:
    lui v1, 0x85
    daddu v0, s0, zero
    addiu v1, v1, -0x5170
    sw v1, 0x80(sp)
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on
/* CVector_Construct12 was func_001F1D00 (address 0x001F1D00); evidence: analysis/naming/names.csv */
