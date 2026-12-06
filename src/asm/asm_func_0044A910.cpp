/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001F7D20(void);
extern "C" void func_001F9D00(void);
extern "C" void func_002A6730(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_0044A820(void);
extern "C" void GimSonicBoxPiece_Construct(void);
extern "C" void func_0044BA30(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void GimSonicBox_HandleDamage(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lhu v0, 0x4(a0)
    andi v0, v0, 0x1
    beqz v0, L0044A948
    daddu s0, a1, zero
    b L0044AEC0
    daddu v0, zero, zero
L0044A948:
    jal func_0044A820
    lw a1, 0x10(s0)
    beql v0, zero, L0044AEC0
    addiu v0, zero, 0x1
    lw a0, 0x1A0(s1)
    lui v0, 0x80
    addiu v0, v0, -0x5168
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    lw v0, 0x0(v0)
    beqz v0, L0044AAEC
    nop
    lw a1, 0x10(s0)
    jal func_002A6730
    addiu a0, zero, 0x4
    beql v0, zero, L0044AA44
    addiu a0, zero, 0x1A0
    addiu a0, zero, 0x1A0
    daddu s4, zero, zero
    jal func_000D6BD0
    daddu s3, zero, zero
    daddu s2, v0, zero
    beqz s2, L0044AA18
    nop
    lui v0, 0x4120
    addiu a0, sp, 0xA0
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, s0, 0x30
    addiu a0, sp, 0x90
    addiu a1, s1, 0xC0
    jal func_001F9D00
    addiu s4, zero, 0x1
    lw a0, 0x1A0(s1)
    lui v0, 0x80
    addiu v0, v0, -0x5170
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    lh a0, 0x0(v0)
    jal func_001F7D20
    daddu s3, s4, zero
    daddu a1, v0, zero
    daddu a0, s2, zero
    lui v0, 0x4080
    addiu a2, sp, 0x90
    mtc1 v0, $f12
    jal GimSonicBoxPiece_Construct
    addiu a3, sp, 0xA0
L0044AA18:
    beqz s3, L0044AA2C
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
L0044AA2C:
    beqz s4, L0044AAEC
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0044AAEC
    sw v0, 0xAC(sp)
L0044AA44:
    daddu s4, zero, zero
    jal func_000D6BD0
    daddu s3, zero, zero
    daddu s2, v0, zero
    beqz s2, L0044AAC4
    nop
    lui v0, 0x4000
    addiu a0, sp, 0x80
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, s0, 0x30
    addiu a0, sp, 0x70
    addiu a1, s1, 0xC0
    jal func_001F9D00
    addiu s4, zero, 0x1
    lw a0, 0x1A0(s1)
    lui v0, 0x80
    addiu v0, v0, -0x5170
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    lh a0, 0x0(v0)
    jal func_001F7D20
    daddu s3, s4, zero
    daddu a1, v0, zero
    daddu a0, s2, zero
    lui v0, 0x4080
    addiu a2, sp, 0x70
    mtc1 v0, $f12
    jal GimSonicBoxPiece_Construct
    addiu a3, sp, 0x80
L0044AAC4:
    beqz s3, L0044AAD8
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
L0044AAD8:
    beqz s4, L0044AAEC
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
L0044AAEC:
    lui a1, 0x80
    addiu a0, sp, 0xC0
    jal func_0044BA30
    addiu a1, a1, -0x5140
    lw v1, 0xC0(sp)
    lw v0, 0xC4(sp)
    sw v1, 0xB8(sp)
    beqz v0, L0044AB20
    sw v0, 0xBC(sp)
    lw v1, 0xBC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0044AB20:
    lw a3, 0x0(s0)
    lui a1, 0x80
    addiu a0, s1, 0x20
    addiu a1, a1, -0x5130
    addiu a2, zero, 0x1D0
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xB8
    lw s0, 0xBC(sp)
    beql s0, zero, L0044AB8C
    lw s0, 0xC4(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0044AB88
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0044AB88
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0044AB88:
    lw s0, 0xC4(sp)
L0044AB8C:
    beql s0, zero, L0044ABD8
    addiu v1, zero, -0x1
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0044ABD4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0044ABD4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0044ABD4:
    addiu v1, zero, -0x1
L0044ABD8:
    lui v0, 0x80
    sw v1, 0xC8(sp)
    addiu v0, v0, -0x516C
    sw v1, 0xCC(sp)
    lw a0, 0x1A0(s1)
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    jal func_00693480
    lw a0, 0x0(v0)
    daddu s0, v0, zero
    addiu a0, sp, 0x60
    jal func_001F9D00
    addiu a1, s1, 0xC0
    beqz s0, L0044AD3C
    nop
    lbu a0, 0x8(s0)
    andi v0, a0, 0x1
    beql v0, zero, L0044AC74
    dsll32 v0, a0, 30
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x0(s0)
    dsll32 v0, a0, 26
    dsrl32 a1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a0, sp, 0xC8
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x60
    lbu v0, 0x8(s0)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnel v0, zero, L0044AD0C
    lbu t1, 0x8(s0)
    b L0044AD3C
    nop
L0044AC74:
    dsrl32 v0, v0, 31
    beql v0, zero, L0044ACFC
    dsll32 v0, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L0044ACC8
    dsll32 v0, a0, 27
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a1, v1, 0x4
    dsrl32 t1, v0, 31
    addiu a0, sp, 0xC8
    jal func_00327F90
    addiu a3, sp, 0x60
    b L0044AD3C
    nop
L0044ACC8:
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a1, v1, 0x2
    dsrl32 t1, v0, 31
    addiu a0, sp, 0xC8
    jal func_00327F90
    addiu a3, sp, 0x60
    b L0044AD3C
    nop
L0044ACFC:
    dsrl32 v0, v0, 31
    beqz v0, L0044AD3C
    nop
    lbu t1, 0x8(s0)
L0044AD0C:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, sp, 0xC8
    addiu a3, sp, 0x60
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L0044AD3C:
    lui v0, 0x85
    lw v1, 0xC8(sp)
    addiu v0, v0, -0x5D40
    daddu a0, zero, zero
    b L0044AD70
    sw v0, 0x6C(sp)
L0044AD54:
    addu v0, v0, sp
    addiu s2, v0, 0xC8
    lw v0, 0x0(s2)
    bnel v1, v0, L0044AD70
    addiu a0, a0, 0x1
    b L0044AD7C
    nop
L0044AD70:
    blezl a0, L0044AD54
    sll v0, a0, 3
    daddu s2, zero, zero
L0044AD7C:
    beql s2, zero, L0044AE2C
    lw a1, 0x1A0(s1)
    lw s0, 0x4(s2)
    addiu v0, zero, -0x1
    beql s0, v0, L0044AE20
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0044ADEC
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0044ADDC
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
    addiu a2, a2, 0x7BB0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0044ADDC:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0044ADEC:
    beqz v1, L0044AE1C
    nop
    lbu v0, 0x0(v1)
    beqz v0, L0044AE1C
    nop
    lw a0, 0x4(v1)
    beqz a0, L0044AE1C
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0044AE1C:
    addiu v0, zero, -0x1
L0044AE20:
    sw v0, 0x4(s2)
    sw v0, 0x0(s2)
    lw a1, 0x1A0(s1)
L0044AE2C:
    lui v1, 0x80
    addiu v1, v1, -0x516E
    lw v0, -0x4D3C(gp)
    sll a0, a1, 1
    addu a0, a0, a1
    sll a0, a0, 2
    addu v1, v1, a0
    bnez v0, L0044AE98
    lh s0, 0x0(v1)
    lb v0, -0x5284(gp)
    bnez v0, L0044AE8C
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
    addiu a2, a2, 0x7BC0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L0044AE8C:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L0044AE98:
    lw a0, -0x4D3C(gp)
    daddu a1, s0, zero
    addiu a2, s1, 0xC0
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    lhu v0, 0x4(s1)
    ori v0, v0, 0x1
    sh v0, 0x4(s1)
    addiu v0, zero, 0x1
L0044AEC0:
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on
/* GimSonicBox_HandleDamage was func_0044A910 (address 0x0044A910); evidence: analysis/naming/names.csv */
