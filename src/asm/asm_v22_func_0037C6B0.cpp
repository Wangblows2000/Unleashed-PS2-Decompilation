/* ASM FALLBACK: 4 C attempts did not reproduce the original (blez+nop vs blezl delay-slot store) */
#include "common.h"
extern "C" void func_000D6BF0(void);
extern "C" void CStateMachineBase_Destruct(void);
extern "C" void func_000FAF80(void);
extern "C" void func_0029BB80(void);
extern "C" void CVector_Destruct56(void);
extern "C" void func_0037CF50(void);
extern "C" void func_0037D6E0(void);
extern "C" void func_0037E600(void);
extern "C" void func_00380570(void);
extern "C" void func_00388DD0(void);
extern "C" void func_00405C70(void);
extern "C" void EnemyOpt_Destruct(void);
extern "C" void func_0041BB40(void);
#pragma schedule off
extern "C" asm void EnmBraveHeart_Destruct(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    beqz s2, L0037CA1C
    daddu s1, a1, zero
    lui v0, 0x85
    lui v1, 0x85
    addiu v0, v0, 0x51D0
    addiu v1, v1, 0x5200
    sw v0, 0x1C(s2)
    sw v1, 0x48(s2)
    addiu v0, zero, -0x1
    lw v1, 0xB24(s2)
    beql v1, v0, L0037C70C
    daddu a0, s2, zero
    lui v0, 0x2
    addiu a2, zero, 0x1
    jal func_00380570
    ori a1, v0, 0x3FAE
    daddu a0, s2, zero
L0037C70C:
    jal func_0037E600
    daddu a1, zero, zero
    jal func_0037CF50
    daddu a0, s2, zero
    jal func_0037D6E0
    daddu a0, s2, zero
    lw a0, 0xD80(s2)
    beql a0, zero, L0037C778
    lw a0, 0xD88(s2)
    lhu v0, 0x4(a0)
    beql v0, zero, L0037C774
    sw zero, 0xD80(s2)
    lh v0, 0x6(a0)
    addiu v0, v0, -0x1
    sh v0, 0x6(a0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L0037C770
    nop
    beqz a0, L0037C770
    nop
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0037C770:
    sw zero, 0xD80(s2)
L0037C774:
    lw a0, 0xD88(s2)
L0037C778:
    beql a0, zero, L0037C7A0
    lw a0, 0xD8C(s2)
    beql a0, zero, L0037C79C
    sw zero, 0xD88(s2)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
    sw zero, 0xD88(s2)
L0037C79C:
    lw a0, 0xD8C(s2)
L0037C7A0:
    beql a0, zero, L0037C7F0
    lbu v0, 0x990(s2)
    lhu v0, 0x4(a0)
    beql v0, zero, L0037C7EC
    sw zero, 0xD8C(s2)
    lh v0, 0x6(a0)
    addiu v0, v0, -0x1
    sh v0, 0x6(a0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L0037C7E8
    nop
    beqz a0, L0037C7E8
    nop
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0037C7E8:
    sw zero, 0xD8C(s2)
L0037C7EC:
    lbu v0, 0x990(s2)
L0037C7F0:
    beql v0, zero, L0037C828
    addiu a0, s2, 0xDC4
    lw v0, -0x4B94(gp)
    blez v0, L0037C824
    nop
    addiu v0, v0, -0x1
    bnez v0, L0037C820
    sw v0, -0x4B94(gp)
    lui a0, 0x89
    jal func_000FAF80
    addiu a0, a0, 0xCA0
    sb zero, -0x4B98(gp)
L0037C820:
    sb zero, 0x990(s2)
L0037C824:
    addiu a0, s2, 0xDC4
L0037C828:
    jal func_00388DD0
    addiu a1, zero, -0x1
    addiu v0, s2, 0xD90
    beql v0, zero, L0037C858
    addiu a0, s2, 0xCF0
    addiu v0, s2, 0xDB0
    beqz v0, L0037C854
    nop
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xDBC(s2)
L0037C854:
    addiu a0, s2, 0xCF0
L0037C858:
    jal CVector_Destruct56
    addiu a1, zero, -0x1
    addiu a0, s2, 0xCB0
    jal func_0029BB80
    addiu a1, zero, -0x1
    addiu a0, s2, 0xC04
    beql a0, zero, L0037C890
    addiu a0, s2, 0xBF8
    lui v0, 0x85
    daddu a1, zero, zero
    addiu v0, v0, 0x5280
    jal CStateMachineBase_Destruct
    sw v0, 0xC04(s2)
    addiu a0, s2, 0xBF8
L0037C890:
    jal func_0041BB40
    addiu a1, zero, -0x1
    addiu a0, s2, 0xBF0
    jal func_00405C70
    addiu a1, zero, -0x1
    addiu v0, s2, 0xAE0
    beql v0, zero, L0037C8C0
    addiu v0, s2, 0xAD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAEC(s2)
    addiu v0, s2, 0xAD0
L0037C8C0:
    beql v0, zero, L0037C8D8
    addiu v0, s2, 0xAC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xADC(s2)
    addiu v0, s2, 0xAC0
L0037C8D8:
    beql v0, zero, L0037C8F0
    addiu v0, s2, 0xAB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xACC(s2)
    addiu v0, s2, 0xAB0
L0037C8F0:
    beql v0, zero, L0037C908
    addiu v0, s2, 0xAA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xABC(s2)
    addiu v0, s2, 0xAA0
L0037C908:
    beql v0, zero, L0037C920
    addiu v0, s2, 0xA90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAAC(s2)
    addiu v0, s2, 0xA90
L0037C920:
    beql v0, zero, L0037C938
    addiu v0, s2, 0xA80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xA9C(s2)
    addiu v0, s2, 0xA80
L0037C938:
    beql v0, zero, L0037C950
    addiu v0, s2, 0xA70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xA8C(s2)
    addiu v0, s2, 0xA70
L0037C950:
    beql v0, zero, L0037C968
    addiu v0, s2, 0xA60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xA7C(s2)
    addiu v0, s2, 0xA60
L0037C968:
    beql v0, zero, L0037C980
    addiu v0, s2, 0xA50
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xA6C(s2)
    addiu v0, s2, 0xA50
L0037C980:
    beql v0, zero, L0037C998
    addiu v0, s2, 0xA04
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xA5C(s2)
    addiu v0, s2, 0xA04
L0037C998:
    beql v0, zero, L0037C9FC
    daddu a0, s2, zero
    addiu v0, s2, 0xA08
    beqz v0, L0037C9F8
    nop
    lw s0, 0xA08(s2)
    beqz s0, L0037C9F8
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0037C9F8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0037C9F8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0037C9F8:
    daddu a0, s2, zero
L0037C9FC:
    jal EnemyOpt_Destruct
    daddu a1, zero, zero
    dsll32 v0, s1, 16
    dsra32 v0, v0, 16
    blezl v0, L0037CA20
    daddu v0, s2, zero
    jal func_000D6BF0
    daddu a0, s2, zero
L0037CA1C:
    daddu v0, s2, zero
L0037CA20:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on
/* EnmBraveHeart_Destruct was func_0037C6B0 (address 0x0037C6B0); evidence: analysis/naming/names.csv */
