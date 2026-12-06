/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_00231AE0(void);
extern "C" void func_002375B0(void);
extern "C" void func_00237630(void);
extern "C" void CPathDatabaseWrapper_Construct(void);
extern "C" void CPathDatabaseWrapper_Destruct(void);
extern "C" void func_00239350(void);
extern "C" void CPathObject_Construct(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void CObj2DPath_Construct(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a1, zero
    sq s2, 0x30(sp)
    daddu s3, a2, zero
    sq s1, 0x20(sp)
    daddu s2, t0, zero
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    daddu s0, a3, zero
    lw v0, -0x5298(gp)
    bnez v0, L00230EE8
    mov.s $f20, $f12
    lb v0, -0x5328(gp)
    bnez v0, L00230EDC
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0xD80
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L00230EDC:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
L00230EE8:
    lw a0, -0x5298(gp)
    jal func_000E5540
    addiu a1, zero, 0xB
    daddu a1, v0, zero
    jal CPathObject_Construct
    daddu a0, s1, zero
    lui v0, 0x85
    daddu a1, s4, zero
    addiu v0, v0, 0x9E0
    addiu a0, sp, 0xA8
    sw v0, 0x1C(s1)
    lui v0, 0x85
    addiu v0, v0, 0xA10
    sw v0, 0x48(s1)
    sb zero, 0x110(s1)
    sw zero, 0x114(s1)
    sw zero, 0x118(s1)
    sw zero, 0x124(s1)
    sw zero, 0x128(s1)
    sw zero, 0x12C(s1)
    sw zero, 0x130(s1)
    sb s2, 0x134(s1)
    jal CPathDatabaseWrapper_Construct
    swc1 $f20, 0x138(s1)
    lw v0, 0x0(s3)
    andi v0, v0, 0x1
    beql v0, zero, L00230F5C
    addiu a2, s3, 0x1
    lw a2, 0x8(s3)
L00230F5C:
    addiu a0, sp, 0xA0
    jal func_00239350
    addiu a1, sp, 0xA8
    lw v0, 0xA0(sp)
    sw v0, 0x114(s1)
    lw s2, 0xA4(sp)
    lw v0, 0x118(s1)
    beql s2, v0, L00230FE8
    lw s2, 0xA4(sp)
    beql s2, zero, L00230F98
    lw s3, 0x118(s1)
    ld v0, 0x0(s2)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s2)
    lw s3, 0x118(s1)
L00230F98:
    beql s3, zero, L00230FE4
    sw s2, 0x118(s1)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00230FE0
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00230FE0
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00230FE0:
    sw s2, 0x118(s1)
L00230FE4:
    lw s2, 0xA4(sp)
L00230FE8:
    beql s2, zero, L00231034
    lw a0, 0x114(s1)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00231030
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00231030
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00231030:
    lw a0, 0x114(s1)
L00231034:
    jal func_002375B0
    daddu a1, s0, zero
    lui a2, 0x7C
    sw v0, 0x11C(s1)
    addiu a0, sp, 0x90
    daddu a1, s0, zero
    jal func_00231AE0
    addiu a2, a2, 0x67F8
    lw a0, 0x114(s1)
    jal func_002375B0
    addiu a1, sp, 0x90
    sw v0, 0x120(s1)
    addiu a0, sp, 0x90
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v1, 0x120(s1)
    lw v0, -0x6C60(gp)
    bnel v1, v0, L002310B4
    lw a1, 0x114(s1)
    lui a2, 0x7C
    daddu a1, s0, zero
    addiu a0, sp, 0x80
    jal func_00231AE0
    addiu a2, a2, 0x6800
    lw a0, 0x114(s1)
    jal func_002375B0
    addiu a1, sp, 0x80
    sw v0, 0x120(s1)
    addiu a0, sp, 0x80
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a1, 0x114(s1)
L002310B4:
    lw a2, 0x11C(s1)
    jal func_00237630
    addiu a0, sp, 0x78
    lw v0, 0x78(sp)
    sw v0, 0x124(s1)
    lw s0, 0x7C(sp)
    lw v0, 0x128(s1)
    beql s0, v0, L00231140
    lw s0, 0x7C(sp)
    beql s0, zero, L002310F0
    lw s2, 0x128(s1)
    ld v0, 0x0(s0)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s0)
    lw s2, 0x128(s1)
L002310F0:
    beql s2, zero, L0023113C
    sw s0, 0x128(s1)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00231138
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00231138
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00231138:
    sw s0, 0x128(s1)
L0023113C:
    lw s0, 0x7C(sp)
L00231140:
    beql s0, zero, L0023118C
    addiu a0, sp, 0xA8
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00231188
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00231188
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00231188:
    addiu a0, sp, 0xA8
L0023118C:
    jal CPathDatabaseWrapper_Destruct
    addiu a1, zero, -0x1
    daddu v0, s1, zero
    ld ra, 0x60(sp)
    lq s4, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on
/* CObj2DPath_Construct was func_00230E60 (address 0x00230E60); evidence: analysis/naming/names.csv */
