/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void List_InsertPtr(void);
extern "C" void func_001F25A0(void);
extern "C" void CShapeCollision_Construct(void);
extern "C" void func_001FE690(void);
extern "C" void Bitset128_ConstructWithBit(void);
extern "C" void func_001FEE70(void);
extern "C" void func_00200B20(void);
extern "C" void func_00200B60(void);
extern "C" void func_00200FE0(void);
extern "C" void CRigidBody_Construct2(void);
extern "C" void func_00225DC0(void);
extern "C" void func_00225F70(void);
extern "C" void func_00552A30(void);
extern "C" void func_00553B80(void);
extern "C" void hkErrStream_Construct2(void);
extern "C" void hkBaseObject_Construct36(void);
extern "C" void func_00555C20(void);
extern "C" void func_005BAE50(void);
extern "C" void func_005F4340(void);
extern "C" void func_005F4430(void);
extern "C" void hkBinaryPackfileReader_Construct(void);
extern "C" void func_00654FF0(void);
extern "C" void func_00657D30(void);
#pragma schedule off
extern "C" asm void RigidBodyList_LoadPackfile(void) {
    addiu sp, sp, -0x3D0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, a2, zero
    sq s6, 0x60(sp)
    daddu s7, a1, zero
    sq s5, 0x50(sp)
    daddu s6, t0, zero
    sq s4, 0x40(sp)
    addiu a1, zero, 0x88
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    addiu a2, zero, 0x6
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a0, -0x5018(gp)
    sw a3, 0x13C(sp)
    sw t1, 0x138(sp)
    sw t2, 0x134(sp)
    jal func_00552A30
    sw t3, 0x130(sp)
    addiu v1, zero, 0x88
    daddu s0, v0, zero
    beqz s0, L002254A8
    sh v1, 0x4(v0)
    jal hkBinaryPackfileReader_Construct
    daddu a0, s0, zero
    daddu s0, v0, zero
L002254A8:
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    daddu a1, s7, zero
    lw t9, 0x38(t9)
    jalr ra, t9
    daddu a2, fp, zero
    lw a1, -0x5010(gp)
    jal func_00657D30
    daddu a0, s0, zero
    beql v0, zero, L00225538
    lw t9, 0x0(s0)
    addiu a0, sp, 0x388
    addiu a1, sp, 0x160
    jal hkErrStream_Construct2
    addiu a2, zero, 0x200
    lui a1, 0x7C
    addiu a0, sp, 0x388
    jal func_00555C20
    addiu a1, a1, 0x5CF0
    lw a0, -0x5014(gp)
    lui t0, 0x7C
    addiu a1, zero, 0x1
    daddu a2, zero, zero
    addiu a3, sp, 0x160
    addiu t0, t0, 0x5D20
    lw t9, 0x0(a0)
    lw t9, 0x14(t9)
    jalr ra, t9
    addiu t1, zero, 0x41
    lui v0, 0x85
    addiu a0, sp, 0x388
    addiu v0, v0, -0xE20
    daddu a1, zero, zero
    jal hkBaseObject_Construct36
    sw v0, 0x388(sp)
    lw t9, 0x0(s0)
L00225538:
    lw t9, 0x34(t9)
    jalr ra, t9
    daddu a0, s0, zero
    sw v0, 0x3CC(sp)
    lhu v1, 0x4(v0)
    beql v1, zero, L00225564
    addiu v0, s4, 0x1C
    lh v1, 0x6(v0)
    addiu v1, v1, 0x1
    sh v1, 0x6(v0)
    addiu v0, s4, 0x1C
L00225564:
    addiu a0, sp, 0x3AC
    sw v0, 0x3A8(sp)
    addiu a1, s4, 0x18
    addiu a2, sp, 0x3A8
    jal List_InsertPtr
    addiu a3, sp, 0x3CC
    lui a0, 0x83
    jal func_00553B80
    addiu a0, a0, -0x4E20
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    lw t9, 0x1C(t9)
    jalr ra, t9
    daddu a1, v0, zero
    lui a0, 0x83
    daddu s1, v0, zero
    jal func_00553B80
    addiu a0, a0, -0x71C0
    daddu a0, s1, zero
    daddu a1, v0, zero
    jal func_00654FF0
    daddu a2, zero, zero
    lhu v1, 0x4(s0)
    beqz v1, L00225600
    sq v0, 0x110(sp)
    lh v1, 0x6(s0)
    addiu v1, v1, -0x1
    sh v1, 0x6(s0)
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bnel v1, zero, L00225ABC
    daddu s2, zero, zero
    beqz s0, L00225600
    nop
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00225600:
    daddu s2, zero, zero
    b L00225ABC
    nop
L0022560C:
    sll a0, s2, 2
    daddu s1, zero, zero
    lw v1, 0xC(v1)
    addu v1, v1, a0
    lw v1, 0x0(v1)
    addiu v1, v1, 0x8
    b L00225AA4
    sq v1, 0x100(sp)
L0022562C:
    sll v1, s1, 2
    lw v0, 0x0(v0)
    addu v0, v0, v1
    lw a0, 0x0(v0)
    lw t9, 0x0(a0)
    lw t9, 0x20(t9)
    jalr ra, t9
    nop
    daddu s0, v0, zero
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    beql v0, zero, L00225674
    sw v0, 0x3C4(sp)
    lw a1, 0x138(sp)
    daddu a0, v0, zero
    jal CRigidBody_Construct2
    daddu a2, s0, zero
    sw v0, 0x3C4(sp)
L00225674:
    jal func_005F4340
    daddu a0, s0, zero
    lw a1, 0x3C4(sp)
    daddu a0, s6, zero
    lw s3, 0x134(sp)
    jal func_001F25A0
    daddu s5, zero, zero
    lui a0, 0x7C
    addiu a1, sp, 0x3C8
    jal func_005BAE50
    addiu a0, a0, 0x5D38
    lw v0, 0x3C8(sp)
    daddu a0, s0, zero
    jal func_005F4430
    sq v0, 0xF0(sp)
    lw a0, 0x78(s0)
    b L002256DC
    daddu a1, zero, zero
L002256BC:
    sll v1, a1, 4
    addu v0, v0, v1
    lw v1, 0x0(v0)
    lq v0, 0xF0(sp)
    bnel v0, v1, L002256DC
    addiu a1, a1, 0x1
    b L002256EC
    addiu v0, zero, 0x1
L002256DC:
    slt v0, a1, a0
    bnel v0, zero, L002256BC
    lw v0, 0x74(s0)
    daddu v0, zero, zero
L002256EC:
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    beqz v0, L0022578C
    nop
    lw v0, 0x3C8(sp)
    daddu a0, s0, zero
    jal func_005F4430
    sq v0, 0xE0(sp)
    lw a1, 0x78(s0)
    b L00225740
    daddu a2, zero, zero
L00225718:
    sll v1, a2, 4
    addu a0, v0, v1
    lw v1, 0x0(a0)
    lq v0, 0xE0(sp)
    bnel v0, v1, L00225740
    addiu a2, a2, 0x1
    ld v0, 0x8(a0)
    addiu v1, sp, 0x380
    b L00225754
    sd v0, 0x380(sp)
L00225740:
    slt v0, a2, a1
    bnel v0, zero, L00225718
    lw v0, 0x74(s0)
    sd zero, 0x380(sp)
    addiu v1, sp, 0x380
L00225754:
    lw v0, 0x0(v1)
    beqz v0, L0022578C
    sw v0, 0x120(sp)
    addiu a0, sp, 0x150
    jal func_001FE690
    addiu s5, zero, 0x1
    daddu s3, v0, zero
    addiu a0, sp, 0x140
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x10
    daddu a0, s3, zero
    jal func_001FEE70
    daddu a1, v0, zero
    daddu s3, v0, zero
L0022578C:
    lui a0, 0x7C
    addiu a1, sp, 0x3C8
    jal func_005BAE50
    addiu a0, a0, 0x5D40
    lw v0, 0x3C8(sp)
    daddu a0, s0, zero
    jal func_005F4430
    sq v0, 0xD0(sp)
    lw a0, 0x78(s0)
    b L002257D8
    daddu a1, zero, zero
L002257B8:
    sll v1, a1, 4
    addu v0, v0, v1
    lw v1, 0x0(v0)
    lq v0, 0xD0(sp)
    bnel v0, v1, L002257D8
    addiu a1, a1, 0x1
    b L002257E8
    addiu v0, zero, 0x1
L002257D8:
    slt v0, a1, a0
    bnel v0, zero, L002257B8
    lw v0, 0x74(s0)
    daddu v0, zero, zero
L002257E8:
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    beqz v0, L00225864
    nop
    lw v0, 0x3C8(sp)
    daddu a0, s0, zero
    jal func_005F4430
    sq v0, 0xC0(sp)
    lw a1, 0x78(s0)
    b L0022583C
    daddu a2, zero, zero
L00225814:
    sll v1, a2, 4
    addu a0, v0, v1
    lw v1, 0x0(a0)
    lq v0, 0xC0(sp)
    bnel v0, v1, L0022583C
    addiu a2, a2, 0x1
    ld v0, 0x8(a0)
    addiu v1, sp, 0x378
    b L00225850
    sd v0, 0x378(sp)
L0022583C:
    slt v0, a2, a1
    bnel v0, zero, L00225814
    lw v0, 0x74(s0)
    sd zero, 0x378(sp)
    addiu v1, sp, 0x378
L00225850:
    lw v0, 0x0(v1)
    beqz v0, L00225864
    nop
    lw s3, -0x4F4C(gp)
    daddu s5, zero, zero
L00225864:
    lui a0, 0x7C
    addiu a1, sp, 0x3C8
    jal func_005BAE50
    addiu a0, a0, 0x5D48
    lw v0, 0x3C8(sp)
    daddu a0, s0, zero
    jal func_005F4430
    sq v0, 0xB0(sp)
    lw a0, 0x78(s0)
    b L002258B0
    daddu a1, zero, zero
L00225890:
    sll v1, a1, 4
    addu v0, v0, v1
    lw v1, 0x0(v0)
    lq v0, 0xB0(sp)
    bnel v0, v1, L002258B0
    addiu a1, a1, 0x1
    b L002258C0
    addiu v0, zero, 0x1
L002258B0:
    slt v0, a1, a0
    bnel v0, zero, L00225890
    lw v0, 0x74(s0)
    daddu v0, zero, zero
L002258C0:
    dsll32 v0, v0, 24
    dsra32 v0, v0, 24
    beql v0, zero, L00225940
    lw a0, 0x3C4(sp)
    lw v0, 0x3C8(sp)
    daddu a0, s0, zero
    jal func_005F4430
    sq v0, 0xA0(sp)
    lw a1, 0x78(s0)
    b L00225914
    daddu a2, zero, zero
L002258EC:
    sll v1, a2, 4
    addu a0, v0, v1
    lw v1, 0x0(a0)
    lq v0, 0xA0(sp)
    bnel v0, v1, L00225914
    addiu a2, a2, 0x1
    ld v0, 0x8(a0)
    addiu v1, sp, 0x370
    b L00225928
    sd v0, 0x370(sp)
L00225914:
    slt v0, a2, a1
    bnel v0, zero, L002258EC
    lw v0, 0x74(s0)
    sd zero, 0x370(sp)
    addiu v1, sp, 0x370
L00225928:
    lw v1, 0x0(v1)
    addiu v0, zero, 0x1
    bne v1, v0, L0022593C
    nop
    lw s3, -0x4F50(gp)
L0022593C:
    lw a0, 0x3C4(sp)
L00225940:
    lw t9, 0x0(a0)
    lw t9, 0x14(t9)
    jalr ra, t9
    daddu a1, s3, zero
    beql s5, zero, L002259F0
    lw v0, 0x130(sp)
    jal func_005F4430
    daddu a0, s0, zero
    lw s5, 0x10(s0)
    jal func_000D6BD0
    addiu a0, zero, 0x10
    daddu s0, v0, zero
    beql s0, zero, L00225988
    lw v0, 0x120(sp)
    jal func_00225DC0
    daddu a0, s0, zero
    daddu s0, v0, zero
    lw v0, 0x120(sp)
L00225988:
    addiu a0, zero, 0x44
    sw v0, 0x0(s0)
    lw v0, 0x3C4(sp)
    jal func_000D6BD0
    sw v0, 0x8(s0)
    beql v0, zero, L002259B8
    sw v0, 0xC(s0)
    daddu a1, s5, zero
    daddu a2, s3, zero
    jal CShapeCollision_Construct
    daddu a0, v0, zero
    sw v0, 0xC(s0)
L002259B8:
    daddu a0, v0, zero
    lw t9, 0x0(v0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a1, s6, zero
    addiu v0, s4, 0x10
    daddu a3, s0, zero
    sw v0, 0x3B0(sp)
    addiu a0, sp, 0x3B4
    addiu a1, s4, 0xC
    jal func_00225F70
    addiu a2, sp, 0x3B0
    b L00225AA4
    addiu s1, s1, 0x1
L002259F0:
    beql v0, zero, L00225A88
    addiu v0, s4, 0x4
    lw v0, 0x24(s4)
    bnel v0, zero, L00225A28
    daddu a0, s0, zero
    jal func_000D6BD0
    addiu a0, zero, 0x18
    beql v0, zero, L00225A24
    sw v0, 0x24(s4)
    lw a1, 0x138(sp)
    jal func_00200B20
    daddu a0, v0, zero
    sw v0, 0x24(s4)
L00225A24:
    daddu a0, s0, zero
L00225A28:
    jal func_005F4430
    nop
    lui a1, 0x7C
    lw s0, 0x10(s0)
    addiu a0, sp, 0x360
    jal func_000DCC90
    addiu a1, a1, 0x5D50
    lw a0, 0x24(s4)
    daddu a2, s0, zero
    daddu a3, s3, zero
    jal func_00200B60
    addiu a1, sp, 0x360
    addiu a0, sp, 0x360
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu v0, s4, 0x4
    addiu a0, sp, 0x3A4
    sw v0, 0x3A0(sp)
    daddu a1, s4, zero
    addiu a2, sp, 0x3A0
    jal List_InsertPtr
    addiu a3, sp, 0x3C4
    b L00225AA0
    nop
L00225A88:
    addiu a0, sp, 0x39C
    sw v0, 0x398(sp)
    daddu a1, s4, zero
    addiu a2, sp, 0x398
    jal List_InsertPtr
    addiu a3, sp, 0x3C4
L00225AA0:
    addiu s1, s1, 0x1
L00225AA4:
    lq v1, 0x100(sp)
    lw v1, 0x4(v1)
    slt v1, s1, v1
    bnel v1, zero, L0022562C
    lq v0, 0x100(sp)
    addiu s2, s2, 0x1
L00225ABC:
    lq v1, 0x110(sp)
    lw v1, 0x10(v1)
    slt v1, s2, v1
    bnel v1, zero, L0022560C
    lq v1, 0x110(sp)
    lw a0, 0x24(s4)
    beql a0, zero, L00225AE8
    lw v1, 0x13C(sp)
    jal func_00200FE0
    daddu a1, zero, zero
    lw v1, 0x13C(sp)
L00225AE8:
    sw s7, 0x2C(s4)
    sw fp, 0x30(s4)
    sw v1, 0x28(s4)
    sw s6, 0x34(s4)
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
    addiu sp, sp, 0x3D0
}
#pragma schedule on
/* RigidBodyList_LoadPackfile was func_00225430 (address 0x00225430); evidence: analysis/naming/names.csv */
