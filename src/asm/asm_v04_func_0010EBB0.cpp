/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void DisplayerBase_Destruct(void);
extern "C" void func_000D6BF0(void);
extern "C" void TObject_Destruct(void);
extern "C" void func_000FAF80(void);
extern "C" void CMessageManager_Construct(void);
extern "C" void func_00109FD0(void);
extern "C" void CMessageActor_Destruct(void);
extern "C" void func_00110340(void);
extern "C" void func_00111FA0(void);
extern "C" void func_001ECFA0(void);
extern "C" void func_001F34F0(void);
extern "C" void func_00225B30(void);
extern "C" void CNutsStage_Destruct(void);
extern "C" void CNutsSeeThrough_Destruct(void);
extern "C" void func_00362FC0(void);
extern "C" void CIdPostOffice_Destruct(void);
extern "C" void func_00363C70(void);
extern "C" void func_00399C40(void);
extern "C" void func_00505340(void);
extern "C" void func_00506F90(void);
extern "C" void func_005396D0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void CStageDisplay_Destruct(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    beqz s1, L0010EE8C
    daddu s0, a1, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x5050
    addiu v0, v0, -0x5020
    sw v1, 0x1C(s1)
    daddu s2, zero, zero
    sw v0, 0x48(s1)
    sll v0, s2, 2
L0010EBF4:
    addu v0, s1, v0
    lw a0, 0x78(v0)
    beqz a0, L0010EC10
    addiu s3, v0, 0x78
    jal func_001F34F0
    lw a1, 0x20(a0)
    sw zero, 0x0(s3)
L0010EC10:
    addiu s2, s2, 0x1
    slti v0, s2, 0x4
    bnel v0, zero, L0010EBF4
    sll v0, s2, 2
    daddu s2, zero, zero
    sll v0, s2, 2
L0010EC28:
    addu v0, s1, v0
    lw a0, 0x88(v0)
    beqz a0, L0010EC44
    addiu s3, v0, 0x88
    jal func_001F34F0
    lw a1, 0x20(a0)
    sw zero, 0x0(s3)
L0010EC44:
    addiu s2, s2, 0x1
    slti v0, s2, 0x3
    bnel v0, zero, L0010EC28
    sll v0, s2, 2
    daddu s2, zero, zero
L0010EC58:
    jal func_001ECFA0
    lw a0, -0x5028(gp)
    daddu a1, v0, zero
    sll v0, s2, 3
    subu v0, v0, s2
    sll v0, v0, 3
    addu v0, s1, v0
    jal func_00225B30
    addiu a0, v0, 0xF0
    addiu s2, s2, 0x1
    slti v0, s2, 0x3
    bnez v0, L0010EC58
    nop
    beqz s1, L0010EC98
    daddu s2, s1, zero
    addiu s2, s1, 0x20
L0010EC98:
    lw v0, -0x51E8(gp)
    bnel v0, zero, L0010ECF0
    lw a0, -0x51E8(gp)
    lb v0, -0x5220(gp)
    bnez v0, L0010ECE0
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
    addiu a2, a2, -0x730
    addiu v0, zero, 0x1
    sb v0, -0x5220(gp)
L0010ECE0:
    lui v0, 0x88
    addiu v0, v0, -0x3840
    sw v0, -0x51E8(gp)
    lw a0, -0x51E8(gp)
L0010ECF0:
    jal func_00109FD0
    daddu a1, s2, zero
    lbu v0, 0x4C(s1)
    beql v0, zero, L0010ED34
    sw zero, -0x51CC(gp)
    lw v0, -0x51E0(gp)
    blez v0, L0010ED30
    nop
    addiu v0, v0, -0x1
    bnez v0, L0010ED2C
    sw v0, -0x51E0(gp)
    lui a0, 0x88
    jal func_000FAF80
    addiu a0, a0, -0x740
    sb zero, -0x51E4(gp)
L0010ED2C:
    sb zero, 0x4C(s1)
L0010ED30:
    sw zero, -0x51CC(gp)
L0010ED34:
    jal func_00110340
    sw zero, -0x51DC(gp)
    lw a0, 0x64(s1)
    beql a0, zero, L0010ED58
    lw a0, 0x60(s1)
    jal func_00505340
    addiu a1, zero, 0x1
    sw zero, 0x64(s1)
    lw a0, 0x60(s1)
L0010ED58:
    beql a0, zero, L0010ED70
    lw a0, 0x5C(s1)
    jal func_00506F90
    addiu a1, zero, 0x1
    sw zero, 0x60(s1)
    lw a0, 0x5C(s1)
L0010ED70:
    beql a0, zero, L0010ED88
    addiu a0, s1, 0x948
    jal func_00399C40
    addiu a1, zero, 0x1
    sw zero, 0x5C(s1)
    addiu a0, s1, 0x948
L0010ED88:
    jal func_00363C70
    addiu a1, zero, -0x1
    addiu a0, s1, 0x944
    jal func_00363C70
    addiu a1, zero, -0x1
    addiu a0, s1, 0x8AC
    jal CIdPostOffice_Destruct
    addiu a1, zero, -0x1
    addiu a0, s1, 0x894
    jal CIdPostOffice_Destruct
    addiu a1, zero, -0x1
    addiu a0, s1, 0x870
    jal func_00362FC0
    addiu a1, zero, -0x1
    addiu a0, s1, 0x84C
    jal func_00362FC0
    addiu a1, zero, -0x1
    addiu a0, s1, 0x73C
    jal CNutsSeeThrough_Destruct
    addiu a1, zero, -0x1
    addiu a0, s1, 0x2DC
    jal CNutsStage_Destruct
    addiu a1, zero, -0x1
    addiu a0, s1, 0x2CC
    jal func_00111FA0
    addiu a1, zero, -0x1
    addiu a0, s1, 0x2A0
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    addiu a0, s1, 0x274
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    addiu a0, s1, 0x248
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    addiu a0, s1, 0x21C
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    addiu a0, s1, 0x1F0
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    addiu a0, s1, 0x1C4
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    addiu a0, s1, 0x198
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    lui a1, 0x22
    addiu a0, s1, 0xF0
    addiu a1, a1, 0x52C0
    addiu a2, zero, 0x38
    jal func_005396D0
    addiu a3, zero, 0x3
    addiu a0, s1, 0x20
    jal CMessageActor_Destruct
    daddu a1, zero, zero
    daddu a0, s1, zero
    jal TObject_Destruct
    daddu a1, zero, zero
    dsll32 v0, s0, 16
    dsra32 v0, v0, 16
    blezl v0, L0010EE90
    daddu v0, s1, zero
    jal func_000D6BF0
    daddu a0, s1, zero
L0010EE8C:
    daddu v0, s1, zero
L0010EE90:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on
/* CStageDisplay_Destruct was func_0010EBB0 (address 0x0010EBB0); evidence: analysis/naming/names.csv */
