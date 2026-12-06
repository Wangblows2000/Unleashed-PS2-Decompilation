/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void NNTexList_Construct(void);
extern "C" void TObject_Construct(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void Gimmick_Construct2(void);
extern "C" void func_00192810(void);
extern "C" void func_00193B70(void);
extern "C" void func_00193BA0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FE690(void);
extern "C" void func_001FE6E0(void);
extern "C" void func_001FE7A0(void);
extern "C" void Bitset128_ConstructWithBit(void);
extern "C" void func_001FE9D0(void);
extern "C" void func_001FEA90(void);
extern "C" void func_001FEB90(void);
extern "C" void func_001FEE70(void);
extern "C" void func_002A5FC0(void);
extern "C" void NNModel_Construct(void);
extern "C" void StaticGimEvilBox_CreateShapes(void);
extern "C" void func_004CF700(void);
extern "C" void func_004CF7D0(void);
extern "C" void func_004CFA80(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void GimEvilBox_Construct(void) {
    addiu sp, sp, -0x110
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw v0, -0x5298(gp)
    bnez v0, L004CF188
    daddu s0, a1, zero
    lb v0, -0x5328(gp)
    bnez v0, L004CF17C
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x8A
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, -0x7930
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L004CF17C:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
L004CF188:
    lw a0, -0x5298(gp)
    jal func_000E5540
    addiu a1, zero, 0x7
    daddu a2, v0, zero
    daddu a0, s1, zero
    jal Gimmick_Construct2
    daddu a1, s0, zero
    lui v1, 0x86
    lui v0, 0x86
    addiu v1, v1, -0x3930
    addiu v0, v0, -0x3900
    sw v1, 0x1C(s1)
    addiu a0, s1, 0x174
    sw v0, 0x48(s1)
    addiu v1, zero, 0xD
    sb zero, 0x170(s1)
L004CF1C8:
    lw v0, 0x0(s0)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu s0, s0, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L004CF1C8
    nop
    jal NNModel_Construct
    addiu a0, s1, 0x1A8
    jal NNTexList_Construct
    addiu a0, s1, 0x1C8
    sb zero, 0x1E0(s1)
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    sb zero, 0x1E1(s1)
    addiu a0, s1, 0x1F0
    sw v0, 0x1FC(s1)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    sw zero, 0x200(s1)
    lui v1, 0x85
    sw zero, 0x204(s1)
    addiu v1, v1, -0x5D40
    sw zero, 0x208(s1)
    lui v0, 0x3F80
    sw zero, 0x20C(s1)
    sw zero, 0x210(s1)
    sw zero, 0x214(s1)
    sw zero, 0x218(s1)
    sb zero, 0x220(s1)
    sw v1, 0x23C(s1)
    sw zero, 0x230(s1)
    sw v0, 0x234(s1)
    sw zero, 0x238(s1)
    sw v1, 0x24C(s1)
    sw zero, 0x240(s1)
    sw zero, 0x244(s1)
    sw zero, 0x248(s1)
    sw zero, 0x260(s1)
    lw v1, 0x1A4(s1)
    beql v1, zero, L004CF288
    addiu a0, sp, 0xF0
    addiu v0, zero, 0x1
    beq v1, v0, L004CF284
    nop
    sw zero, 0x1A4(s1)
L004CF284:
    addiu a0, sp, 0xF0
L004CF288:
    addiu a1, zero, 0x1B
    jal func_001FE7A0
    addiu a2, zero, 0xF
    daddu s0, v0, zero
    addiu a0, sp, 0xE0
    addiu a1, zero, 0x1B
    addiu a2, zero, 0xB
    jal func_001FEA90
    addiu a3, zero, 0x2B
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    sw v0, 0x200(s1)
    addiu a0, sp, 0xD0
    addiu a1, zero, 0x1B
    jal func_001FE7A0
    addiu a2, zero, 0xF
    daddu s0, v0, zero
    addiu a0, sp, 0xC0
    addiu a1, zero, 0x1B
    addiu a2, zero, 0xB
    addiu a3, zero, 0x2B
    jal func_001FEB90
    addiu t0, zero, 0x23
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    sw v0, 0x204(s1)
    addiu a0, sp, 0xB0
    addiu a1, zero, 0x8
    jal func_001FE7A0
    addiu a2, zero, 0xF
    daddu s0, v0, zero
    jal func_001FE6E0
    addiu a0, sp, 0xA0
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    sw v0, 0x208(s1)
    jal func_001FE690
    addiu a0, sp, 0x90
    daddu s0, v0, zero
    addiu a0, sp, 0x80
    addiu a1, zero, 0x1B
    jal func_001FE9D0
    addiu a2, zero, 0x10
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    sw v0, 0x20C(s1)
    jal func_001FE690
    addiu a0, sp, 0x70
    daddu s0, v0, zero
    addiu a0, sp, 0x60
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0x1D
    daddu a0, s0, zero
    jal func_001FEE70
    daddu a1, v0, zero
    sw v0, 0x210(s1)
    lw v0, -0x4FDC(gp)
    sw v0, 0x214(s1)
    lw s0, -0x4D64(gp)
    jal func_00193BA0
    addiu a0, sp, 0x50
    dsll32 s0, s0, 0
    addiu a0, sp, 0x30
    jal func_00193BA0
    dsra32 s0, s0, 0
    jal func_00193B70
    addiu a0, sp, 0x30
    dsll32 v0, s0, 0
    dsra32 v0, v0, 0
    sltiu v0, v0, 0x80
    bnel v0, zero, L004CF3DC
    dsll32 a1, s0, 0
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F90
    jal func_0067B560
    nop
    dsll32 a1, s0, 0
L004CF3DC:
    addiu a0, sp, 0x30
    dsra32 a1, a1, 0
    jal func_00192810
    addiu a2, zero, 0x1
    lq v0, 0x30(sp)
    addiu a0, sp, 0x50
    jal func_002A5FC0
    sq v0, 0x50(sp)
    sw v0, 0x260(s1)
    lw v0, -0x462C(gp)
    bnel v0, zero, L004CF4A4
    lw v0, -0x4628(gp)
    jal func_000D6BD0
    addiu a0, zero, 0x60
    beqz v0, L004CF49C
    daddu s0, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L004CF474
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L004CF464
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x8A
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, -0x7930
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L004CF464:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L004CF474:
    jal func_000E5540
    addiu a1, zero, 0x3
    daddu a1, v0, zero
    jal TObject_Construct
    daddu a0, s0, zero
    lui v0, 0x86
    daddu a0, s0, zero
    addiu v0, v0, -0x37D0
    jal StaticGimEvilBox_CreateShapes
    sw v0, 0x1C(s0)
L004CF49C:
    sw s0, -0x462C(gp)
    lw v0, -0x4628(gp)
L004CF4A4:
    daddu a0, s1, zero
    addiu v0, v0, 0x1
    jal func_004CF700
    sw v0, -0x4628(gp)
    jal func_004CF7D0
    daddu a0, s1, zero
    jal func_004CFA80
    daddu a0, s1, zero
    lw t9, 0x1C(s1)
    daddu a0, s1, zero
    addiu a1, zero, 0x2
    lw t9, 0x54(t9)
    jalr ra, t9
    addiu a2, zero, 0x7D0
    daddu v0, s1, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on
/* GimEvilBox_Construct was func_004CF120 (address 0x004CF120); evidence: analysis/naming/names.csv */
