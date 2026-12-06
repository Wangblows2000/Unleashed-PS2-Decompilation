/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_00109540(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_0010BB70(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0010BD30(void);
extern "C" void func_00192810(void);
extern "C" void func_00193B70(void);
extern "C" void func_00193BA0(void);
extern "C" void Message_MsgGetPosition_MakeSharedPtr(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FD0F0(void);
extern "C" void func_00201C00(void);
extern "C" void func_002A5FC0(void);
extern "C" void func_002DA830(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void GimEvilFlame_SendDamageToTarget(void) {
    addiu sp, sp, -0x140
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    jal func_00109CA0
    addiu a0, sp, 0x108
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xDC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xCC(sp)
    daddu a0, s0, zero
    jal func_00109540
    daddu a1, zero, zero
    daddu a0, v0, zero
    addiu a1, sp, 0x108
    jal func_001FD0F0
    daddu a2, zero, zero
    lw v0, 0x108(sp)
    bnel v0, zero, L00350814
    lw s1, -0x4D88(gp)
    addiu v0, sp, 0x10C
    lui v1, 0x85
    sw v0, 0x120(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x110(sp)
    addiu a0, sp, 0x128
    sw v1, 0xCC(sp)
    addiu a1, sp, 0x108
    sw v1, 0xDC(sp)
    addiu a2, sp, 0x124
    addiu a3, sp, 0x120
    jal func_00109B10
    sw v0, 0x124(sp)
    b L00350B5C
    ld ra, 0x50(sp)
L00350814:
    lw s2, -0x4D5C(gp)
    jal func_00193BA0
    addiu a0, sp, 0xB0
    dsll32 v1, s2, 0
    dsll32 v0, s1, 0
    dsra32 v1, v1, 0
    dsra32 v0, v0, 0
    sw v1, 0xE0(sp)
    addiu a0, sp, 0x60
    jal func_00193BA0
    sw v0, 0xE4(sp)
    jal func_00193B70
    addiu a0, sp, 0x60
    daddu s1, zero, zero
    sll v0, s1, 2
L00350850:
    addu v0, v0, sp
    lw s2, 0xE0(v0)
    sltiu v0, s2, 0x80
    bnel v0, zero, L00350888
    daddu a1, s2, zero
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F90
    jal func_0067B560
    nop
    daddu a1, s2, zero
L00350888:
    addiu a0, sp, 0x60
    jal func_00192810
    addiu a2, zero, 0x1
    addiu s1, s1, 0x1
    sltiu v0, s1, 0x2
    bnel v0, zero, L00350850
    sll v0, s1, 2
    lq v0, 0x60(sp)
    addiu a0, sp, 0xB0
    jal func_002A5FC0
    sq v0, 0xB0(sp)
    lw s2, 0x110(sp)
    addiu s1, sp, 0x10C
    beq s2, s1, L00350B24
    sw v0, 0x134(sp)
    b L00350B10
    dsll32 v1, s2, 0
L003508CC:
    dsra32 v0, v0, 0
    jal func_00201C00
    lw a0, 0x8(v0)
    jal func_0010BB70
    daddu a0, v0, zero
    daddu s4, v0, zero
    addiu a0, sp, 0x100
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0xD0
    lw v1, 0x100(sp)
    lw v0, 0x104(sp)
    sw v1, 0xF8(sp)
    beqz v0, L00350914
    sw v0, 0xFC(sp)
    lw v1, 0xFC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00350914:
    lui a1, 0x7F
    addiu a0, s0, 0x20
    addiu a1, a1, -0x6C70
    addiu a2, zero, 0x11F
    daddu a3, s4, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xF8
    lw s3, 0xFC(sp)
    beql s3, zero, L00350980
    lw s3, 0x104(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0035097C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0035097C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L0035097C:
    lw s3, 0x104(sp)
L00350980:
    beql s3, zero, L003509CC
    addiu a0, sp, 0xA0
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003509C8
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003509C8
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003509C8:
    addiu a0, sp, 0xA0
L003509CC:
    jal func_001F9D00
    addiu a1, s0, 0xC0
    addiu a0, sp, 0x90
    addiu a1, sp, 0xD0
    jal func_000ED2F0
    addiu a2, sp, 0xA0
    addiu a0, sp, 0x80
    addiu a1, sp, 0xC0
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    jal Vec3_Normalize
    sw v0, 0xAC(sp)
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x134
    addiu a2, sp, 0xD0
    jal func_002DA830
    addiu a3, sp, 0xC0
    lw v1, 0xF0(sp)
    lw v0, 0xF4(sp)
    sw v1, 0xE8(sp)
    beqz v0, L00350A48
    sw v0, 0xEC(sp)
    lw v1, 0xEC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00350A48:
    lui a1, 0x7F
    daddu a3, s4, zero
    addiu a0, s0, 0x20
    addiu a1, a1, -0x6C70
    mtc1 zero, $f12
    addiu a2, zero, 0x124
    jal func_0010BD30
    addiu t0, sp, 0xE8
    lw s3, 0xEC(sp)
    beql s3, zero, L00350AB8
    lw s3, 0xF4(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00350AB4
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00350AB4
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00350AB4:
    lw s3, 0xF4(sp)
L00350AB8:
    beql s3, zero, L00350B04
    dsll32 v0, s2, 0
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00350B00
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00350B00
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00350B00:
    dsll32 v0, s2, 0
L00350B04:
    dsra32 v0, v0, 0
    lw s2, 0x4(v0)
    dsll32 v1, s2, 0
L00350B10:
    dsll32 v0, s1, 0
    dsra32 v1, v1, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L003508CC
    dsll32 v0, s2, 0
L00350B24:
    addiu v0, sp, 0x10C
    lui v1, 0x85
    sw v0, 0x114(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x110(sp)
    addiu a0, sp, 0x11C
    sw v1, 0xCC(sp)
    addiu a1, sp, 0x108
    sw v1, 0xDC(sp)
    addiu a2, sp, 0x118
    addiu a3, sp, 0x114
    jal func_00109B10
    sw v0, 0x118(sp)
    ld ra, 0x50(sp)
L00350B5C:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x140
}
#pragma schedule on
/* GimEvilFlame_SendDamageToTarget was func_00350760 (address 0x00350760); evidence: analysis/naming/names.csv */
