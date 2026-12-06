/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001F8130(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA070(void);
extern "C" void func_001FA490(void);
extern "C" void Message_MsgGetDamageInfo_MakeSharedPtr(void);
extern "C" void func_002A6730(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void CVector_Construct49(void);
extern "C" void func_00327F90(void);
extern "C" void func_0044CE50(void);
extern "C" void func_00465E40(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_004667F0(void) {
    addiu sp, sp, -0x180
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lhu v0, 0x4(a0)
    andi v0, v0, 0x1
    beqz v0, L00466824
    daddu s0, a1, zero
    b L004671B4
    daddu v0, zero, zero
L00466824:
    lw a1, 0x10(s0)
    jal func_002A6730
    addiu a0, zero, 0x13
    bnel v0, zero, L00466850
    addiu a0, sp, 0x110
    lw a1, 0x10(s0)
    jal func_002A6730
    addiu a0, zero, 0x16
    beql v0, zero, L004671B4
    addiu v0, zero, 0x1
    addiu a0, sp, 0x110
L00466850:
    jal CVector_Construct49
    nop
    addiu a0, sp, 0x160
    jal Message_MsgGetDamageInfo_MakeSharedPtr
    addiu a1, sp, 0x110
    lw v1, 0x160(sp)
    lw v0, 0x164(sp)
    sw v1, 0x158(sp)
    beqz v0, L00466888
    sw v0, 0x15C(sp)
    lw v1, 0x15C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00466888:
    lw a3, 0x0(s0)
    lui a1, 0x80
    addiu a0, s1, 0x20
    addiu a1, a1, -0x3780
    addiu a2, zero, 0x125
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x158
    lw s2, 0x15C(sp)
    beql s2, zero, L004668F4
    lw s2, 0x164(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004668F0
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004668F0
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004668F0:
    lw s2, 0x164(sp)
L004668F4:
    beql s2, zero, L00466940
    lbu v1, 0x125(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0046693C
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0046693C
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0046693C:
    lbu v1, 0x125(sp)
L00466940:
    addiu v0, zero, 0x1
    bnel v1, v0, L00466960
    lw v1, 0x1DC(s1)
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    b L004671B4
    sw v1, 0x13C(sp)
L00466960:
    lw v0, 0x11C(sp)
    bnel v1, v0, L00466980
    lw v0, 0x110(sp)
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    b L004671B4
    sw v1, 0x13C(sp)
L00466980:
    addiu a0, sp, 0x50
    addiu a1, s1, 0x1F0
    addiu a2, sp, 0x130
    sw v0, 0x1D0(s1)
    lw v0, 0x114(sp)
    sw v0, 0x1D4(s1)
    lw v0, 0x118(sp)
    sw v0, 0x1D8(s1)
    lw v0, 0x11C(sp)
    sw v0, 0x1DC(s1)
    lb v0, 0x120(sp)
    sb v0, 0x1E0(s1)
    lbu v0, 0x121(sp)
    sb v0, 0x1E1(s1)
    lbu v0, 0x122(sp)
    sb v0, 0x1E2(s1)
    lbu v0, 0x123(sp)
    sb v0, 0x1E3(s1)
    lbu v0, 0x124(sp)
    sb v0, 0x1E4(s1)
    lbu v0, 0x125(sp)
    sb v0, 0x1E5(s1)
    lb v0, 0x126(sp)
    sb v0, 0x1E6(s1)
    lbu v0, 0x127(sp)
    sb v0, 0x1E7(s1)
    lwc1 $f1, 0x128(sp)
    lwc1 $f0, 0x12C(sp)
    swc1 $f1, 0x1E8(s1)
    jal func_000DB420
    swc1 $f0, 0x1EC(s1)
    lui a0, 0x85
    addiu a0, a0, -0x5D40
    sw a0, 0x5C(sp)
    lh v1, 0x1D8(s1)
    lh v0, 0x1CE(s1)
    subu v0, v0, v1
    sh v0, 0x1CE(s1)
    sw a0, 0x13C(sp)
    lh v0, 0x1CE(s1)
    blezl v0, L00466D6C
    lw a0, 0x1A8(s1)
    lui a1, 0x7C
    addiu a0, sp, 0xD0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lh a1, 0x1CC(s1)
    lw a0, 0x1A4(s1)
    lh v1, 0x1CE(s1)
    divu a0, a1
    subu v1, a0, v1
    nop
    mflo v0
    divu v1, v0
    mflo v1
    slt v0, v1, a1
    bnez v0, L00466A6C
    lw a2, 0x1AC(s1)
    addiu v1, a1, -0x1
L00466A6C:
    lw v0, 0x1B0(s1)
    sll v1, v1, 5
    addu v0, v0, v1
    beq a2, v0, L00466B14
    sw v0, 0x1AC(s1)
    addiu a0, sp, 0xD0
    jal func_001F9D70
    addiu a1, s0, 0x40
    lw a1, 0x1A0(s1)
    lui v1, 0x80
    addiu v1, v1, -0x38BC
    lw v0, -0x4D3C(gp)
    sll a0, a1, 1
    addu a0, a0, a1
    sll a0, a0, 3
    addu v1, v1, a0
    bnez v0, L00466AFC
    lh s2, 0x0(v1)
    lb v0, -0x5284(gp)
    bnez v0, L00466AF0
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x7E80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00466AF0:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L00466AFC:
    lw a0, -0x4D3C(gp)
    daddu a1, s2, zero
    addiu a2, sp, 0xD0
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
L00466B14:
    addiu v1, zero, -0x1
    lui v0, 0x80
    sw v1, 0x170(sp)
    addiu v0, v0, -0x38B4
    sw v1, 0x174(sp)
    lw a0, 0x1A0(s1)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 3
    addu v0, v0, v1
    jal func_00693480
    lw a0, 0x0(v0)
    daddu s2, v0, zero
    addiu a0, sp, 0x80
    jal func_001F9D00
    addiu a1, s1, 0xC0
    beqz s2, L00466C7C
    nop
    lbu a0, 0x8(s2)
    andi v0, a0, 0x1
    beql v0, zero, L00466BB4
    dsll32 v0, a0, 30
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x0(s2)
    dsll32 v0, a0, 26
    dsrl32 a1, v1, 31
    lwc1 $f12, 0xC(s2)
    addiu a0, sp, 0x170
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x80
    lbu v0, 0x8(s2)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnel v0, zero, L00466C4C
    lbu t1, 0x8(s2)
    b L00466C7C
    nop
L00466BB4:
    dsrl32 v0, v0, 31
    beql v0, zero, L00466C3C
    dsll32 v0, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00466C08
    dsll32 v0, a0, 27
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s2)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s2)
    addiu a1, v1, 0x4
    dsrl32 t1, v0, 31
    addiu a0, sp, 0x170
    jal func_00327F90
    addiu a3, sp, 0x80
    b L00466C7C
    nop
L00466C08:
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s2)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s2)
    addiu a1, v1, 0x2
    dsrl32 t1, v0, 31
    addiu a0, sp, 0x170
    jal func_00327F90
    addiu a3, sp, 0x80
    b L00466C7C
    nop
L00466C3C:
    dsrl32 v0, v0, 31
    beqz v0, L00466C7C
    nop
    lbu t1, 0x8(s2)
L00466C4C:
    lwc1 $f12, 0xC(s2)
    lw a2, 0x4(s2)
    addiu a0, sp, 0x170
    addiu a3, sp, 0x80
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L00466C7C:
    lui v0, 0x85
    lw v1, 0x170(sp)
    addiu v0, v0, -0x5D40
    daddu a0, zero, zero
    b L00466CB0
    sw v0, 0x8C(sp)
L00466C94:
    addu v0, v0, sp
    addiu s3, v0, 0x170
    lw v0, 0x0(s3)
    bnel v1, v0, L00466CB0
    addiu a0, a0, 0x1
    b L00466CBC
    nop
L00466CB0:
    blezl a0, L00466C94
    sll v0, a0, 3
    daddu s3, zero, zero
L00466CBC:
    beql s3, zero, L00467090
    lhu v1, 0x4(s1)
    lw s2, 0x4(s3)
    addiu v0, zero, -0x1
    beql s2, v0, L00466D60
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L00466D2C
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00466D1C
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
    addiu a2, a2, 0x7E90
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00466D1C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L00466D2C:
    beqz v1, L00466D5C
    nop
    lbu v0, 0x0(v1)
    beqz v0, L00466D5C
    nop
    lw a0, 0x4(v1)
    beqz a0, L00466D5C
    nop
    addiu a2, zero, -0x1
    daddu a1, s2, zero
    jal func_002C5000
    daddu a3, a2, zero
L00466D5C:
    addiu v0, zero, -0x1
L00466D60:
    sw v0, 0x4(s3)
    b L0046708C
    sw v0, 0x0(s3)
L00466D6C:
    jal func_001F8130
    addiu a1, zero, 0x1
    addiu a0, sp, 0x90
    jal func_001FA490
    addiu a1, s1, 0xC0
    lw a1, 0x1A0(s1)
    jal func_00465E40
    addiu a0, sp, 0x70
    addiu a0, sp, 0x90
    jal func_001FA070
    addiu a1, sp, 0x70
    lui v0, 0x85
    lui v1, 0x80
    addiu v0, v0, -0x5D40
    addiu v1, v1, -0x38BA
    sw v0, 0x7C(sp)
    lw a1, 0x1A0(s1)
    lw v0, -0x4D3C(gp)
    sll a0, a1, 1
    addu a0, a0, a1
    sll a0, a0, 3
    addu v1, v1, a0
    bnez v0, L00466E14
    lh s2, 0x0(v1)
    lb v0, -0x5284(gp)
    bnez v0, L00466E08
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x7E80
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00466E08:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L00466E14:
    lw a0, -0x4D3C(gp)
    daddu a1, s2, zero
    addiu a2, sp, 0x90
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    addiu v1, zero, -0x1
    lui v0, 0x80
    sw v1, 0x168(sp)
    addiu v0, v0, -0x38B0
    sw v1, 0x16C(sp)
    lw a0, 0x1A0(s1)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 3
    addu v0, v0, v1
    jal func_00693480
    lw a0, 0x0(v0)
    daddu s2, v0, zero
    addiu a0, sp, 0x60
    jal func_001F9D00
    addiu a1, s1, 0xC0
    beqz s2, L00466F94
    nop
    lbu a0, 0x8(s2)
    andi v0, a0, 0x1
    beql v0, zero, L00466ECC
    dsll32 v0, a0, 30
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x0(s2)
    dsll32 v0, a0, 26
    dsrl32 a1, v1, 31
    lwc1 $f12, 0xC(s2)
    addiu a0, sp, 0x168
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x60
    lbu v0, 0x8(s2)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnel v0, zero, L00466F64
    lbu t1, 0x8(s2)
    b L00466F94
    nop
L00466ECC:
    dsrl32 v0, v0, 31
    beql v0, zero, L00466F54
    dsll32 v0, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00466F20
    dsll32 v0, a0, 27
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s2)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s2)
    addiu a1, v1, 0x4
    dsrl32 t1, v0, 31
    addiu a0, sp, 0x168
    jal func_00327F90
    addiu a3, sp, 0x60
    b L00466F94
    nop
L00466F20:
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s2)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s2)
    addiu a1, v1, 0x2
    dsrl32 t1, v0, 31
    addiu a0, sp, 0x168
    jal func_00327F90
    addiu a3, sp, 0x60
    b L00466F94
    nop
L00466F54:
    dsrl32 v0, v0, 31
    beqz v0, L00466F94
    nop
    lbu t1, 0x8(s2)
L00466F64:
    lwc1 $f12, 0xC(s2)
    lw a2, 0x4(s2)
    addiu a0, sp, 0x168
    addiu a3, sp, 0x60
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L00466F94:
    lui v0, 0x85
    lw v1, 0x168(sp)
    addiu v0, v0, -0x5D40
    daddu a0, zero, zero
    b L00466FC8
    sw v0, 0x6C(sp)
L00466FAC:
    addu v0, v0, sp
    addiu s3, v0, 0x168
    lw v0, 0x0(s3)
    bnel v1, v0, L00466FC8
    addiu a0, a0, 0x1
    b L00466FD4
    nop
L00466FC8:
    blezl a0, L00466FAC
    sll v0, a0, 3
    daddu s3, zero, zero
L00466FD4:
    beql s3, zero, L00467084
    lhu v0, 0x4(s1)
    lw s2, 0x4(s3)
    addiu v0, zero, -0x1
    beql s2, v0, L00467078
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L00467044
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00467034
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
    addiu a2, a2, 0x7E90
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00467034:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L00467044:
    beqz v1, L00467074
    nop
    lbu v0, 0x0(v1)
    beqz v0, L00467074
    nop
    lw a0, 0x4(v1)
    beqz a0, L00467074
    nop
    addiu a2, zero, -0x1
    daddu a1, s2, zero
    jal func_002C5000
    daddu a3, a2, zero
L00467074:
    addiu v0, zero, -0x1
L00467078:
    sw v0, 0x4(s3)
    sw v0, 0x0(s3)
    lhu v0, 0x4(s1)
L00467084:
    ori v0, v0, 0x1
    sh v0, 0x4(s1)
L0046708C:
    lhu v1, 0x4(s1)
L00467090:
    lui v0, 0x80
    lui a1, 0x80
    addiu v0, v0, -0x38AC
    addiu a0, sp, 0x150
    addiu a1, a1, -0x3788
    andi v1, v1, 0x1
    addiu a2, sp, 0x17F
    sltu v1, zero, v1
    addiu a3, sp, 0x178
    sb v1, 0x17F(sp)
    lw t0, 0x1A0(s1)
    sll v1, t0, 1
    addu v1, v1, t0
    sll v1, v1, 3
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jal func_0044CE50
    sw v0, 0x178(sp)
    lw v1, 0x150(sp)
    lw v0, 0x154(sp)
    sw v1, 0x148(sp)
    beqz v0, L004670FC
    sw v0, 0x14C(sp)
    lw v1, 0x14C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L004670FC:
    lw a3, 0x0(s0)
    lui a1, 0x80
    addiu a0, s1, 0x20
    addiu a1, a1, -0x3780
    addiu a2, zero, 0x174
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x148
    lw s0, 0x14C(sp)
    beql s0, zero, L00467168
    lw s0, 0x154(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00467164
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00467164
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00467164:
    lw s0, 0x154(sp)
L00467168:
    beqz s0, L004671B0
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L004671B0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L004671B0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L004671B0:
    addiu v0, zero, 0x1
L004671B4:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x180
}
#pragma schedule on

