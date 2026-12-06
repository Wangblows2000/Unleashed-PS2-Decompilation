/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void DisplayerBase_Destruct(void);
extern "C" void func_000D6BF0(void);
extern "C" void NNTexList_Destruct(void);
extern "C" void CVector_Destruct(void);
extern "C" void func_000FAF80(void);
extern "C" void func_000FD0C0(void);
extern "C" void CMessageManager_Construct(void);
extern "C" void func_00109FD0(void);
extern "C" void CTransformObject_Destruct2(void);
extern "C" void CVector_Destruct35(void);
extern "C" void CVector_Destruct36(void);
extern "C" void CVector_Destruct37(void);
extern "C" void NNhkMotionObject_Destruct(void);
extern "C" void func_0029BB80(void);
extern "C" void func_002A34F0(void);
extern "C" void CPyramidCollision_Destruct(void);
extern "C" void CPyramidBar_Destruct(void);
extern "C" void CPyramidColumn_Destruct(void);
extern "C" void func_002F1500(void);
extern "C" void CNutsEvilMotion_Destruct(void);
extern "C" void CVector_Destruct56(void);
extern "C" void CPyramidCatch_Destruct(void);
extern "C" void CVector_Destruct66(void);
extern "C" void func_00388DD0(void);
extern "C" void func_003EACA0(void);
extern "C" void func_003EB550(void);
extern "C" void func_003EBC70(void);
extern "C" void CVector_Destruct79(void);
extern "C" void func_003EC550(void);
extern "C" void func_003ED170(void);
extern "C" void func_003EDDE0(void);
extern "C" void func_003EE080(void);
extern "C" void CPyramidHandle_Destruct(void);
extern "C" void func_004E2E60(void);
extern "C" void ClassLifeGaugeManage_Destruct(void);
extern "C" void func_00539630(void);
extern "C" void func_005396D0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void CEvilSonic_Destruct(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    beqz s2, L002464C4
    daddu s1, a1, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x12A0
    addiu v0, v0, 0x12D0
    sw v1, 0x1C(s2)
    sw v0, 0x48(s2)
    lw a0, 0x374(s2)
    beql a0, zero, L00245DCC
    lw a0, 0x55C(s2)
    lhu v0, 0x4(a0)
    beql v0, zero, L00245DC8
    sw zero, 0x374(s2)
    lh v0, 0x6(a0)
    addiu v0, v0, -0x1
    sh v0, 0x6(a0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L00245DC4
    nop
    beqz a0, L00245DC4
    nop
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00245DC4:
    sw zero, 0x374(s2)
L00245DC8:
    lw a0, 0x55C(s2)
L00245DCC:
    beql a0, zero, L00245DF4
    lw a0, 0x378(s2)
    beql a0, zero, L00245DF0
    sw zero, 0x55C(s2)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
    sw zero, 0x55C(s2)
L00245DF0:
    lw a0, 0x378(s2)
L00245DF4:
    beql a0, zero, L00245E44
    lw a0, 0x424(s2)
    lhu v0, 0x4(a0)
    beql v0, zero, L00245E40
    sw zero, 0x378(s2)
    lh v0, 0x6(a0)
    addiu v0, v0, -0x1
    sh v0, 0x6(a0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L00245E3C
    nop
    beqz a0, L00245E3C
    nop
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00245E3C:
    sw zero, 0x378(s2)
L00245E40:
    lw a0, 0x424(s2)
L00245E44:
    beql a0, zero, L00245E5C
    lw a0, 0x564(s2)
    jal func_002F1500
    addiu a1, zero, 0x1
    sw zero, 0x424(s2)
    lw a0, 0x564(s2)
L00245E5C:
    beql a0, zero, L00245E74
    lw a0, 0x568(s2)
    jal CNutsEvilMotion_Destruct
    addiu a1, zero, 0x1
    sw zero, 0x564(s2)
    lw a0, 0x568(s2)
L00245E74:
    beql a0, zero, L00245E8C
    lw a0, 0x574(s2)
    jal func_000D6BF0
    nop
    sw zero, 0x568(s2)
    lw a0, 0x574(s2)
L00245E8C:
    beql a0, zero, L00245EA8
    lw v1, 0x570(s2)
    lui a1, 0x40
    jal func_00539630
    addiu a1, a1, -0x7260
    sw zero, 0x574(s2)
    lw v1, 0x570(s2)
L00245EA8:
    beql v1, zero, L00245EC4
    lbu v0, 0x370(s2)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x570(s2)
    lbu v0, 0x370(s2)
L00245EC4:
    beql v0, zero, L00245EFC
    daddu s0, s2, zero
    lw v0, -0x4EB0(gp)
    blez v0, L00245EF8
    nop
    addiu v0, v0, -0x1
    bnez v0, L00245EF4
    sw v0, -0x4EB0(gp)
    lui a0, 0x88
    jal func_000FAF80
    addiu a0, a0, 0xF70
    sb zero, -0x4EB4(gp)
L00245EF4:
    sb zero, 0x370(s2)
L00245EF8:
    daddu s0, s2, zero
L00245EFC:
    beql s2, zero, L00245F0C
    lw v0, -0x51E8(gp)
    addiu s0, s2, 0x20
    lw v0, -0x51E8(gp)
L00245F0C:
    bnel v0, zero, L00245F60
    lw a0, -0x51E8(gp)
    lb v0, -0x5220(gp)
    bnez v0, L00245F50
    nop
    lui a0, 0x88
    jal CMessageManager_Construct
    addiu a0, a0, -0x3840
    lui a0, 0x88
    lui a1, 0x11
    lui a2, 0x88
    addiu a0, a0, -0x3840
    addiu a1, a1, -0x62A0
    jal func_00539F80
    addiu a2, a2, 0xFA0
    addiu v0, zero, 0x1
    sb v0, -0x5220(gp)
L00245F50:
    lui v0, 0x88
    addiu v0, v0, -0x3840
    sw v0, -0x51E8(gp)
    lw a0, -0x51E8(gp)
L00245F60:
    jal func_00109FD0
    daddu a1, s0, zero
    addiu a0, s2, 0x3520
    beqz a0, L00245F88
    sw zero, -0x4EAC(gp)
    lui a1, 0xE
    addiu a2, zero, 0x10
    addiu a1, a1, -0x4C30
    jal func_005396D0
    addiu a3, zero, 0x2
L00245F88:
    addiu v0, s2, 0x3500
    beql v0, zero, L00245FAC
    addiu a0, s2, 0x34B0
    beqz v0, L00245FA8
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x350C(s2)
L00245FA8:
    addiu a0, s2, 0x34B0
L00245FAC:
    beqz a0, L00245FC8
    nop
    lui a1, 0xE
    addiu a2, zero, 0x10
    addiu a1, a1, -0x4C30
    jal func_005396D0
    addiu a3, zero, 0x4
L00245FC8:
    lui a1, 0x24
    addiu a0, s2, 0x3410
    addiu a1, a1, 0x5C10
    addiu a2, zero, 0x50
    jal func_005396D0
    addiu a3, zero, 0x2
    addiu v0, s2, 0x340C
    beql v0, zero, L00246014
    addiu a0, s2, 0x2F40
    lw a0, 0x340C(s2)
    beqz a0, L00246010
    nop
    beql a0, zero, L00246010
    sw zero, 0x340C(s2)
    jal func_003ED170
    addiu a1, zero, 0x1
    sw zero, 0x340C(s2)
    sw zero, 0x340C(s2)
L00246010:
    addiu a0, s2, 0x2F40
L00246014:
    jal ClassLifeGaugeManage_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x2F14
    jal func_004E2E60
    addiu a1, zero, -0x1
    addiu a0, s2, 0x2ED0
    jal CVector_Destruct79
    addiu a1, zero, -0x1
    addiu a0, s2, 0x2E70
    jal func_003EACA0
    addiu a1, zero, -0x1
    lui a1, 0x24
    addiu a0, s2, 0x2BD0
    addiu a1, a1, 0x5CE0
    addiu a2, zero, 0x20
    jal func_005396D0
    addiu a3, zero, 0x10
    addiu v0, s2, 0x2AB0
    beql v0, zero, L00246098
    addiu a0, s2, 0x2830
    addiu v0, s2, 0x2BC0
    beqz v0, L0024607C
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2BCC(s2)
L0024607C:
    lui a1, 0xE
    addiu a2, zero, 0x10
    addiu a0, s2, 0x2AC0
    addiu a1, a1, -0x4C30
    jal func_005396D0
    daddu a3, a2, zero
    addiu a0, s2, 0x2830
L00246098:
    jal func_003EBC70
    addiu a1, zero, -0x1
    addiu a0, s2, 0x2820
    jal func_003EB550
    addiu a1, zero, -0x1
    addiu a0, s2, 0x2810
    jal func_00388DD0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x27B0
    jal CVector_Destruct66
    addiu a1, zero, -0x1
    addiu v0, s2, 0x2710
    beql v0, zero, L002460EC
    addiu v0, s2, 0x26C0
    addiu v0, s2, 0x2730
    beqz v0, L002460E8
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x273C(s2)
L002460E8:
    addiu v0, s2, 0x26C0
L002460EC:
    beql v0, zero, L00246110
    addiu a0, s2, 0x25B0
    addiu v0, s2, 0x26E0
    beqz v0, L0024610C
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x26EC(s2)
L0024610C:
    addiu a0, s2, 0x25B0
L00246110:
    jal CVector_Destruct56
    addiu a1, zero, -0x1
    addiu a0, s2, 0x2520
    jal CVector_Destruct56
    addiu a1, zero, -0x1
    lui a1, 0x2F
    addiu a0, s2, 0x1E60
    addiu a1, a1, 0x6F40
    addiu a2, zero, 0x90
    jal func_005396D0
    addiu a3, zero, 0xC
    addiu v0, s2, 0x1E00
    beql v0, zero, L00246164
    addiu v0, s2, 0x1DF0
    addiu v0, s2, 0x1E50
    beqz v0, L00246160
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1E5C(s2)
L00246160:
    addiu v0, s2, 0x1DF0
L00246164:
    beql v0, zero, L0024617C
    addiu v0, s2, 0x1DE0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1DFC(s2)
    addiu v0, s2, 0x1DE0
L0024617C:
    beql v0, zero, L00246194
    addiu v0, s2, 0x1DD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1DEC(s2)
    addiu v0, s2, 0x1DD0
L00246194:
    beql v0, zero, L002461AC
    addiu v0, s2, 0x1DB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1DDC(s2)
    addiu v0, s2, 0x1DB0
L002461AC:
    beql v0, zero, L002461C4
    addiu v0, s2, 0x1DA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1DBC(s2)
    addiu v0, s2, 0x1DA0
L002461C4:
    beqz v0, L002461D8
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1DAC(s2)
L002461D8:
    lui a1, 0x2B
    addiu a0, s2, 0x1BA0
    addiu a1, a1, -0xFE0
    addiu a2, zero, 0x100
    jal func_005396D0
    addiu a3, zero, 0x2
    addiu a0, s2, 0x19E0
    jal CPyramidColumn_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x1830
    jal CPyramidCollision_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x1680
    jal CPyramidCollision_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x14D0
    jal CPyramidCollision_Destruct
    addiu a1, zero, -0x1
    addiu v0, s2, 0x14C0
    beql v0, zero, L0024623C
    addiu v0, s2, 0x14A0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x14CC(s2)
    addiu v0, s2, 0x14A0
L0024623C:
    beql v0, zero, L00246254
    addiu v0, s2, 0x1490
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x14AC(s2)
    addiu v0, s2, 0x1490
L00246254:
    beql v0, zero, L0024626C
    addiu v0, s2, 0x1480
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x149C(s2)
    addiu v0, s2, 0x1480
L0024626C:
    beql v0, zero, L00246284
    addiu a0, s2, 0x1260
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x148C(s2)
    addiu a0, s2, 0x1260
L00246284:
    beql a0, zero, L002462A4
    addiu v0, s2, 0xA50
    lui v0, 0x85
    daddu a1, zero, zero
    addiu v0, v0, 0x72E0
    jal func_002A34F0
    sw v0, 0x1268(s2)
    addiu v0, s2, 0xA50
L002462A4:
    beql v0, zero, L00246340
    addiu a0, s2, 0xA1C
    addiu a0, s2, 0x1248
    jal func_003EE080
    addiu a1, zero, -0x1
    addiu a0, s2, 0x1240
    jal func_003EDDE0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x1200
    jal CVector_Destruct36
    addiu a1, zero, -0x1
    addiu a0, s2, 0x11F4
    jal func_003EC550
    addiu a1, zero, -0x1
    addiu a0, s2, 0xFE0
    jal CPyramidHandle_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xE30
    jal CPyramidCatch_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xC70
    jal CPyramidBar_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xC10
    jal CVector_Destruct35
    addiu a1, zero, -0x1
    addiu a0, s2, 0xBC0
    jal CVector_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xBB0
    jal CVector_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xBA0
    jal CVector_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xB90
    jal CVector_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0xA1C
L00246340:
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x9F0
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x9C4
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x998
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x96C
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x938
    jal func_0029BB80
    addiu a1, zero, -0x1
    addiu a0, s2, 0x920
    jal NNTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x860
    jal NNhkMotionObject_Destruct
    addiu a1, zero, -0x1
    lui a1, 0x28
    addiu a0, s2, 0x740
    addiu a1, a1, -0x3730
    addiu a2, zero, 0x90
    jal func_005396D0
    addiu a3, zero, 0x2
    lui a1, 0x28
    addiu a0, s2, 0x6C0
    addiu a1, a1, -0x6950
    addiu a2, zero, 0x40
    jal func_005396D0
    addiu a3, zero, 0x2
    addiu v0, s2, 0x650
    beql v0, zero, L002463FC
    addiu a0, s2, 0x580
    lui v1, 0x85
    addiu v0, s2, 0x6A0
    addiu v1, v1, 0x19F8
    beqz v0, L002463F8
    sw v1, 0x6B0(s2)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6AC(s2)
L002463F8:
    addiu a0, s2, 0x580
L002463FC:
    jal CVector_Destruct37
    addiu a1, zero, -0x1
    addiu a0, s2, 0x530
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x504
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x4D8
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x4AC
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x480
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu v0, s2, 0x470
    beql v0, zero, L0024645C
    addiu v0, s2, 0x460
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x47C(s2)
    addiu v0, s2, 0x460
L0024645C:
    beql v0, zero, L00246474
    addiu v0, s2, 0x450
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x46C(s2)
    addiu v0, s2, 0x450
L00246474:
    beql v0, zero, L0024648C
    addiu v0, s2, 0x440
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x45C(s2)
    addiu v0, s2, 0x440
L0024648C:
    beql v0, zero, L002464A4
    daddu a0, s2, zero
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x44C(s2)
    daddu a0, s2, zero
L002464A4:
    jal CTransformObject_Destruct2
    daddu a1, zero, zero
    dsll32 v0, s1, 16
    dsra32 v0, v0, 16
    blezl v0, L002464C8
    daddu v0, s2, zero
    jal func_000D6BF0
    daddu a0, s2, zero
L002464C4:
    daddu v0, s2, zero
L002464C8:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on
/* CEvilSonic_Destruct was func_00245D40 (address 0x00245D40); evidence: analysis/naming/names.csv */
