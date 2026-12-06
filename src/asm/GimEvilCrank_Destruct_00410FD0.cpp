/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BF0(void);
extern "C" void NNTexList_Destruct(void);
extern "C" void func_000FAF80(void);
extern "C" void Gimmick_Destruct(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void NNModel_Destruct(void);
extern "C" void NNMotion_Destruct(void);
extern "C" void func_00411410(void);
extern "C" void func_004115C0(void);
extern "C" void func_004117A0(void);
extern "C" void func_005396D0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void GimEvilCrank_Destruct(void) {
    addiu sp, sp, -0x60
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    beqz s1, L00411294
    daddu s0, a1, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x7F50
    addiu v0, v0, 0x7F80
    sw v1, 0x1C(s1)
    addiu s2, s1, 0x290
    sw v0, 0x48(s1)
    lw v1, 0x290(s1)
    b L0041103C
    daddu a0, zero, zero
L00411020:
    addu v0, s1, v0
    addiu s4, v0, 0x290
    lw v0, 0x290(v0)
    bnel v1, v0, L0041103C
    addiu a0, a0, 0x1
    b L00411048
    nop
L0041103C:
    blezl a0, L00411020
    sll v0, a0, 3
    daddu s4, zero, zero
L00411048:
    beql s4, zero, L004110F8
    daddu a0, s1, zero
    lw s3, 0x4(s4)
    addiu v0, zero, -0x1
    beql s3, v0, L004110EC
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004110B8
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004110A8
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x20E0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004110A8:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L004110B8:
    beqz v1, L004110E8
    nop
    lbu v0, 0x0(v1)
    beqz v0, L004110E8
    nop
    lw a0, 0x4(v1)
    beqz a0, L004110E8
    nop
    addiu a2, zero, -0x1
    daddu a1, s3, zero
    jal func_002C5000
    daddu a3, a2, zero
L004110E8:
    addiu v0, zero, -0x1
L004110EC:
    sw v0, 0x4(s4)
    sw v0, 0x0(s4)
    daddu a0, s1, zero
L004110F8:
    jal func_004117A0
    nop
    jal func_004115C0
    daddu a0, s1, zero
    jal func_00411410
    daddu a0, s1, zero
    lbu v0, 0x170(s1)
    beql v0, zero, L0041114C
    addiu v0, s1, 0x290
    lw v0, -0x4974(gp)
    blez v0, L00411148
    nop
    addiu v0, v0, -0x1
    bnez v0, L00411144
    sw v0, -0x4974(gp)
    lui a0, 0x89
    jal func_000FAF80
    addiu a0, a0, 0x20C0
    sb zero, -0x4978(gp)
L00411144:
    sb zero, 0x170(s1)
L00411148:
    addiu v0, s1, 0x290
L0041114C:
    beqz v0, L00411234
    nop
    lw v1, 0x0(s2)
    b L0041117C
    daddu a0, zero, zero
L00411160:
    addu v0, s1, v0
    addiu s3, v0, 0x290
    lw v0, 0x290(v0)
    bnel v1, v0, L0041117C
    addiu a0, a0, 0x1
    b L00411188
    nop
L0041117C:
    blezl a0, L00411160
    sll v0, a0, 3
    daddu s3, zero, zero
L00411188:
    beqz s3, L00411234
    nop
    lw s2, 0x4(s3)
    addiu v0, zero, -0x1
    beql s2, v0, L0041122C
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004111F8
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004111E8
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x20E0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004111E8:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L004111F8:
    beqz v1, L00411228
    nop
    lbu v0, 0x0(v1)
    beqz v0, L00411228
    nop
    lw a0, 0x4(v1)
    beqz a0, L00411228
    nop
    addiu a2, zero, -0x1
    daddu a1, s2, zero
    jal func_002C5000
    daddu a3, a2, zero
L00411228:
    addiu v0, zero, -0x1
L0041122C:
    sw v0, 0x4(s3)
    sw v0, 0x0(s3)
L00411234:
    lui a1, 0xE
    addiu a0, s1, 0x250
    addiu a1, a1, -0x4C30
    addiu a2, zero, 0x10
    jal func_005396D0
    addiu a3, zero, 0x2
    addiu a0, s1, 0x1F0
    jal NNMotion_Destruct
    addiu a1, zero, -0x1
    addiu a0, s1, 0x1D8
    jal NNTexList_Destruct
    addiu a1, zero, -0x1
    addiu a0, s1, 0x1B8
    jal NNModel_Destruct
    addiu a1, zero, -0x1
    daddu a0, s1, zero
    jal Gimmick_Destruct
    daddu a1, zero, zero
    dsll32 v0, s0, 16
    dsra32 v0, v0, 16
    blezl v0, L00411298
    daddu v0, s1, zero
    jal func_000D6BF0
    daddu a0, s1, zero
L00411294:
    daddu v0, s1, zero
L00411298:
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
/* GimEvilCrank_Destruct was func_00410FD0 (address 0x00410FD0); evidence: analysis/naming/names.csv */
