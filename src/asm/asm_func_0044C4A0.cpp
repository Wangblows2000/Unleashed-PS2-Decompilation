/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED300(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001F7D20(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9D00(void);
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
extern "C" void func_003D36F0(void);
extern "C" void func_003D3A20(void);
extern "C" void GimSonicBreakablePiece_Construct(void);
extern "C" void func_0044BBD0(void);
extern "C" void func_0044CE50(void);
extern "C" void func_004DE0A0(void);
extern "C" void func_004E3900(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_0044C4A0(void) {
    addiu sp, sp, -0x190
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lhu v0, 0x4(a0)
    andi v0, v0, 0x1
    beqz v0, L0044C4D4
    daddu s0, a1, zero
    b L0044CC70
    daddu v0, zero, zero
L0044C4D4:
    lw a1, 0x10(s0)
    jal func_002A6730
    addiu a0, zero, 0x13
    bnel v0, zero, L0044C500
    addiu a0, sp, 0x130
    lw a1, 0x10(s0)
    jal func_002A6730
    addiu a0, zero, 0x16
    beql v0, zero, L0044CC70
    addiu v0, zero, 0x1
    addiu a0, sp, 0x130
L0044C500:
    jal CVector_Construct49
    nop
    addiu a0, sp, 0x178
    jal Message_MsgGetDamageInfo_MakeSharedPtr
    addiu a1, sp, 0x130
    lw v1, 0x178(sp)
    lw v0, 0x17C(sp)
    sw v1, 0x170(sp)
    beqz v0, L0044C538
    sw v0, 0x174(sp)
    lw v1, 0x174(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0044C538:
    lw a3, 0x0(s0)
    lui a1, 0x80
    addiu a0, s1, 0x20
    addiu a1, a1, -0x4D00
    addiu a2, zero, 0x115
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x170
    lw s2, 0x174(sp)
    beql s2, zero, L0044C5A4
    lw s2, 0x17C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0044C5A0
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0044C5A0
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0044C5A0:
    lw s2, 0x17C(sp)
L0044C5A4:
    beql s2, zero, L0044C5F0
    lw v1, 0x1FC(s1)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0044C5EC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L0044C5EC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L0044C5EC:
    lw v1, 0x1FC(s1)
L0044C5F0:
    lw v0, 0x13C(sp)
    bnel v1, v0, L0044C610
    lw v0, 0x130(sp)
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    b L0044CC70
    sw v1, 0x15C(sp)
L0044C610:
    addiu a0, sp, 0x50
    addiu a1, s1, 0x210
    addiu a2, sp, 0x150
    sw v0, 0x1F0(s1)
    lw v0, 0x134(sp)
    sw v0, 0x1F4(s1)
    lw v0, 0x138(sp)
    sw v0, 0x1F8(s1)
    lw v0, 0x13C(sp)
    sw v0, 0x1FC(s1)
    lb v0, 0x140(sp)
    sb v0, 0x200(s1)
    lbu v0, 0x141(sp)
    sb v0, 0x201(s1)
    lbu v0, 0x142(sp)
    sb v0, 0x202(s1)
    lbu v0, 0x143(sp)
    sb v0, 0x203(s1)
    lbu v0, 0x144(sp)
    sb v0, 0x204(s1)
    lbu v0, 0x145(sp)
    sb v0, 0x205(s1)
    lb v0, 0x146(sp)
    sb v0, 0x206(s1)
    lbu v0, 0x147(sp)
    sb v0, 0x207(s1)
    lwc1 $f1, 0x148(sp)
    lwc1 $f0, 0x14C(sp)
    swc1 $f1, 0x208(s1)
    jal func_000DB420
    swc1 $f0, 0x20C(s1)
    lui a0, 0x85
    addiu a0, a0, -0x5D40
    sw a0, 0x5C(sp)
    lw v1, 0x1F8(s1)
    lw v0, 0x1EC(s1)
    subu v0, v0, v1
    sw v0, 0x1EC(s1)
    sw a0, 0x15C(sp)
    lw v0, 0x1EC(s1)
    bgtzl v0, L0044CB4C
    lhu v1, 0x4(s1)
    lw v0, 0x1A8(s1)
    beql v0, zero, L0044C6F0
    lw v0, 0x1AC(s1)
    addiu a0, sp, 0xC0
    jal func_001F9D00
    addiu a1, s1, 0xC0
    lw a0, 0x1A8(s1)
    addiu a1, sp, 0xC0
    jal func_003D3A20
    addiu a2, zero, 0x1
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    lw v0, 0x1AC(s1)
L0044C6F0:
    beql v0, zero, L0044C720
    lw v0, 0x1B0(s1)
    addiu a0, sp, 0xB0
    jal func_001F9D00
    addiu a1, s1, 0xC0
    lw a0, 0x1AC(s1)
    jal func_003D36F0
    addiu a1, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    lw v0, 0x1B0(s1)
L0044C720:
    beql v0, zero, L0044C78C
    addiu a0, sp, 0xE0
    addiu a0, sp, 0xA0
    jal func_001F9D00
    addiu a1, s1, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xA0
    sw v0, 0x9C(sp)
    addiu a2, sp, 0x90
    lui v0, 0x3F00
    sw zero, 0x90(sp)
    sw v0, 0x94(sp)
    jal func_000ED300
    sw zero, 0x98(sp)
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x1
    sw v0, 0x9C(sp)
    jal func_004DE0A0
    sw v0, 0xAC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x12C(sp)
    addiu a0, sp, 0xE0
L0044C78C:
    jal func_001FA490
    addiu a1, s1, 0xC0
    lw a1, 0x1A0(s1)
    jal func_0044BBD0
    addiu a0, sp, 0x80
    addiu a0, sp, 0xE0
    jal func_001FA070
    addiu a1, sp, 0x80
    lui v0, 0x85
    lui v1, 0x80
    addiu v0, v0, -0x5D40
    addiu v1, v1, -0x4E1C
    sw v0, 0x8C(sp)
    lw a1, 0x1A0(s1)
    lw v0, -0x4D3C(gp)
    sll a0, a1, 2
    addu a0, a0, a1
    sll a0, a0, 2
    addu v1, v1, a0
    bnez v0, L0044C828
    lw s2, 0x0(v1)
    lb v0, -0x5284(gp)
    bnez v0, L0044C81C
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
    addiu a2, a2, 0x7C00
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0044C81C:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L0044C828:
    lw a0, -0x4D3C(gp)
    daddu a1, s2, zero
    addiu a2, sp, 0xE0
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x30
    jal func_001F9760
    sw v0, 0xDC(sp)
    addiu a0, zero, 0x1A0
    jal func_000D6BD0
    daddu s3, zero, zero
    daddu s2, v0, zero
    beqz s2, L0044C8C0
    nop
    addiu a0, sp, 0x70
    jal func_001F9D00
    addiu a1, s1, 0xC0
    lw a0, 0x1A0(s1)
    lui v0, 0x80
    addiu v0, v0, -0x4E20
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    lh a0, 0x0(v0)
    jal func_001F7D20
    addiu s3, zero, 0x1
    daddu a1, v0, zero
    daddu a0, s2, zero
    lui v0, 0x3F80
    addiu a2, sp, 0x70
    mtc1 v0, $f12
    jal GimSonicBreakablePiece_Construct
    addiu a3, sp, 0xD0
L0044C8C0:
    beqz s3, L0044C8D4
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
L0044C8D4:
    lui v0, 0x85
    addiu v1, zero, -0x1
    addiu v0, v0, -0x5D40
    sw v1, 0x180(sp)
    sw v0, 0xDC(sp)
    sw v1, 0x184(sp)
    lui v0, 0x80
    lw a0, 0x1A0(s1)
    addiu v0, v0, -0x4E14
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    jal func_00693480
    lw a0, 0x0(v0)
    daddu s2, v0, zero
    addiu a0, sp, 0x60
    jal func_001F9D00
    addiu a1, s1, 0xC0
    beqz s2, L0044CA48
    nop
    lbu a0, 0x8(s2)
    andi v0, a0, 0x1
    beql v0, zero, L0044C980
    dsll32 v0, a0, 30
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x0(s2)
    dsll32 v0, a0, 26
    dsrl32 a1, v1, 31
    lwc1 $f12, 0xC(s2)
    addiu a0, sp, 0x180
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x60
    lbu v0, 0x8(s2)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnel v0, zero, L0044CA18
    lbu t1, 0x8(s2)
    b L0044CA48
    nop
L0044C980:
    dsrl32 v0, v0, 31
    beql v0, zero, L0044CA08
    dsll32 v0, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L0044C9D4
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
    addiu a0, sp, 0x180
    jal func_00327F90
    addiu a3, sp, 0x60
    b L0044CA48
    nop
L0044C9D4:
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s2)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s2)
    addiu a1, v1, 0x2
    dsrl32 t1, v0, 31
    addiu a0, sp, 0x180
    jal func_00327F90
    addiu a3, sp, 0x60
    b L0044CA48
    nop
L0044CA08:
    dsrl32 v0, v0, 31
    beqz v0, L0044CA48
    nop
    lbu t1, 0x8(s2)
L0044CA18:
    lwc1 $f12, 0xC(s2)
    lw a2, 0x4(s2)
    addiu a0, sp, 0x180
    addiu a3, sp, 0x60
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L0044CA48:
    lui v0, 0x85
    lw v1, 0x180(sp)
    addiu v0, v0, -0x5D40
    daddu a0, zero, zero
    b L0044CA7C
    sw v0, 0x6C(sp)
L0044CA60:
    addu v0, v0, sp
    addiu s3, v0, 0x180
    lw v0, 0x0(s3)
    bnel v1, v0, L0044CA7C
    addiu a0, a0, 0x1
    b L0044CA88
    nop
L0044CA7C:
    blezl a0, L0044CA60
    sll v0, a0, 3
    daddu s3, zero, zero
L0044CA88:
    beqz s3, L0044CB34
    nop
    lw s2, 0x4(s3)
    addiu v0, zero, -0x1
    beql s2, v0, L0044CB2C
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0044CAF8
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0044CAE8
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
    addiu a2, a2, 0x7C10
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0044CAE8:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0044CAF8:
    beqz v1, L0044CB28
    nop
    lbu v0, 0x0(v1)
    beqz v0, L0044CB28
    nop
    lw a0, 0x4(v1)
    beqz a0, L0044CB28
    nop
    addiu a2, zero, -0x1
    daddu a1, s2, zero
    jal func_002C5000
    daddu a3, a2, zero
L0044CB28:
    addiu v0, zero, -0x1
L0044CB2C:
    sw v0, 0x4(s3)
    sw v0, 0x0(s3)
L0044CB34:
    jal func_004E3900
    nop
    lhu v0, 0x4(s1)
    ori v0, v0, 0x1
    sh v0, 0x4(s1)
    lhu v1, 0x4(s1)
L0044CB4C:
    lui v0, 0x80
    lui a1, 0x80
    addiu v0, v0, -0x4E10
    addiu a0, sp, 0x168
    addiu a1, a1, -0x4D08
    andi v1, v1, 0x1
    addiu a2, sp, 0x18F
    sltu v1, zero, v1
    addiu a3, sp, 0x188
    sb v1, 0x18F(sp)
    lw t0, 0x1A0(s1)
    sll v1, t0, 2
    addu v1, v1, t0
    sll v1, v1, 2
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jal func_0044CE50
    sw v0, 0x188(sp)
    lw v1, 0x168(sp)
    lw v0, 0x16C(sp)
    sw v1, 0x160(sp)
    beqz v0, L0044CBB8
    sw v0, 0x164(sp)
    lw v1, 0x164(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0044CBB8:
    lw a3, 0x0(s0)
    lui a1, 0x80
    addiu a0, s1, 0x20
    addiu a1, a1, -0x4D00
    addiu a2, zero, 0x15D
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x160
    lw s0, 0x164(sp)
    beql s0, zero, L0044CC24
    lw s0, 0x16C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0044CC20
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0044CC20
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0044CC20:
    lw s0, 0x16C(sp)
L0044CC24:
    beqz s0, L0044CC6C
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0044CC6C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0044CC6C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0044CC6C:
    addiu v0, zero, 0x1
L0044CC70:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x190
}
#pragma schedule on

