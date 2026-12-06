/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BF0(void);
extern "C" void NNTexList_Destruct(void);
extern "C" void func_000FAF80(void);
extern "C" void Gimmick_Destruct(void);
extern "C" void func_001F8110(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void NNModel_Destruct(void);
extern "C" void NNMotion_Destruct(void);
extern "C" void func_004F4980(void);
extern "C" void func_004F4B90(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void GimEvilCrank2_Destruct(void) {
    addiu sp, sp, -0x60
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    beqz s1, L004F3D0C
    daddu s0, a1, zero
    lui v1, 0x86
    lui v0, 0x86
    addiu v1, v1, -0x2D30
    addiu v0, v0, -0x2D00
    sw v1, 0x1C(s1)
    addiu s2, s1, 0x330
    sw v0, 0x48(s1)
    lw v1, 0x330(s1)
    b L004F3ACC
    daddu a0, zero, zero
L004F3AB0:
    addu v0, s1, v0
    addiu s4, v0, 0x330
    lw v0, 0x330(v0)
    bnel v1, v0, L004F3ACC
    addiu a0, a0, 0x1
    b L004F3AD8
    nop
L004F3ACC:
    blezl a0, L004F3AB0
    sll v0, a0, 3
    daddu s4, zero, zero
L004F3AD8:
    beql s4, zero, L004F3B88
    daddu a0, s1, zero
    lw s3, 0x4(s4)
    addiu v0, zero, -0x1
    beql s3, v0, L004F3B7C
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004F3B48
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004F3B38
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7660
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004F3B38:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L004F3B48:
    beqz v1, L004F3B78
    nop
    lbu v0, 0x0(v1)
    beqz v0, L004F3B78
    nop
    lw a0, 0x4(v1)
    beqz a0, L004F3B78
    nop
    addiu a2, zero, -0x1
    daddu a1, s3, zero
    jal func_002C5000
    daddu a3, a2, zero
L004F3B78:
    addiu v0, zero, -0x1
L004F3B7C:
    sw v0, 0x4(s4)
    sw v0, 0x0(s4)
    daddu a0, s1, zero
L004F3B88:
    jal func_001F8110
    nop
    jal func_004F4B90
    daddu a0, s1, zero
    jal func_004F4980
    daddu a0, s1, zero
    lbu v0, 0x170(s1)
    beql v0, zero, L004F3BDC
    addiu v0, s1, 0x330
    lw v0, -0x45A4(gp)
    blez v0, L004F3BD8
    nop
    addiu v0, v0, -0x1
    bnez v0, L004F3BD4
    sw v0, -0x45A4(gp)
    lui a0, 0x8A
    jal func_000FAF80
    addiu a0, a0, -0x7680
    sb zero, -0x45A8(gp)
L004F3BD4:
    sb zero, 0x170(s1)
L004F3BD8:
    addiu v0, s1, 0x330
L004F3BDC:
    beql v0, zero, L004F3CC8
    addiu a0, s1, 0x1E4
    lw v1, 0x0(s2)
    b L004F3C0C
    daddu a0, zero, zero
L004F3BF0:
    addu v0, s1, v0
    addiu s3, v0, 0x330
    lw v0, 0x330(v0)
    bnel v1, v0, L004F3C0C
    addiu a0, a0, 0x1
    b L004F3C18
    nop
L004F3C0C:
    blezl a0, L004F3BF0
    sll v0, a0, 3
    daddu s3, zero, zero
L004F3C18:
    beqz s3, L004F3CC4
    nop
    lw s2, 0x4(s3)
    addiu v0, zero, -0x1
    beql s2, v0, L004F3CBC
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004F3C88
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004F3C78
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7660
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004F3C78:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L004F3C88:
    beqz v1, L004F3CB8
    nop
    lbu v0, 0x0(v1)
    beqz v0, L004F3CB8
    nop
    lw a0, 0x4(v1)
    beqz a0, L004F3CB8
    nop
    addiu a2, zero, -0x1
    daddu a1, s2, zero
    jal func_002C5000
    daddu a3, a2, zero
L004F3CB8:
    addiu v0, zero, -0x1
L004F3CBC:
    sw v0, 0x4(s3)
    sw v0, 0x0(s3)
L004F3CC4:
    addiu a0, s1, 0x1E4
L004F3CC8:
    jal NNMotion_Destruct
    addiu a1, zero, -0x1
    addiu a0, s1, 0x1CC
    jal NNTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s1, 0x1AC
    jal NNModel_Destruct
    addiu a1, zero, -0x1
    daddu a0, s1, zero
    jal Gimmick_Destruct
    daddu a1, zero, zero
    dsll32 v0, s0, 16
    dsra32 v0, v0, 16
    blezl v0, L004F3D10
    daddu v0, s1, zero
    jal func_000D6BF0
    daddu a0, s1, zero
L004F3D0C:
    daddu v0, s1, zero
L004F3D10:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on
/* GimEvilCrank2_Destruct was func_004F3A60 (address 0x004F3A60); evidence: analysis/naming/names.csv */
