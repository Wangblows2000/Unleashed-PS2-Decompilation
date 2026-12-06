/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2F60(void);
extern "C" void DisplayerListArray_Create(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000D8FB0(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E1750(void);
extern "C" void func_000E1BB0(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E52E0(void);
extern "C" void func_000E52F0(void);
extern "C" void func_000E5300(void);
extern "C" void func_000E5540(void);
extern "C" void func_000FC820(void);
extern "C" void func_000FD090(void);
extern "C" void func_00216C70(void);
extern "C" void func_00222DC0(void);
extern "C" void func_0029DFE0(void);
extern "C" void func_003457F0(void);
extern "C" void func_00539F80(void);
extern "C" void func_00680470(void);
#pragma schedule off
extern "C" asm void func_0044D720(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    jal func_000FD090
    daddu s0, a1, zero
    jal func_000FD090
    addiu a0, s1, 0x2C
    jal func_000FD090
    addiu a0, s1, 0x58
    jal func_000FD090
    addiu a0, s1, 0x84
    sw zero, 0xB0(s1)
    addiu a0, s1, 0xC0
    sw zero, 0xB4(s1)
    sw zero, 0xB8(s1)
    jal func_00216C70
    sw zero, 0xBC(s1)
    jal func_00216C70
    addiu a0, s1, 0xD8
    jal func_00216C70
    addiu a0, s1, 0xF0
    jal func_00222DC0
    addiu a0, s1, 0x108
    sw zero, 0x118(s1)
    addiu a0, zero, 0xD0
    sw zero, 0x11C(s1)
    sw zero, 0x120(s1)
    jal func_000D6BD0
    sw s0, 0x128(s1)
    beqz v0, L0044D814
    daddu s0, v0, zero
    lw v0, -0x5298(gp)
    bnel v0, zero, L0044D7FC
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L0044D7EC
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x7C20
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L0044D7EC:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L0044D7FC:
    jal func_000E5540
    addiu a1, zero, 0xD
    daddu a0, s0, zero
    jal func_003457F0
    daddu a1, v0, zero
    daddu s0, v0, zero
L0044D814:
    sw s0, 0xBC(s1)
    sw zero, 0x12C(s1)
    jal func_000D8FB0
    lw a0, 0x128(s1)
    lw v0, -0x52B0(gp)
    bnel v0, zero, L0044D87C
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L0044D86C
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x7C40
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0044D86C:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L0044D87C:
    jal func_000E1750
    nop
    lw v0, -0x52B0(gp)
    bnel v0, zero, L0044D8DC
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L0044D8CC
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x7C40
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0044D8CC:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L0044D8DC:
    jal func_000E1BB0
    daddu a1, zero, zero
    lw a0, 0x128(s1)
    lw t9, 0x0(a0)
    lw t9, 0x30(t9)
    jalr ra, t9
    nop
    lui a1, 0x7A
    daddu a0, v0, zero
    jal func_0029DFE0
    addiu a1, a1, 0x6CD8
    sh zero, 0x134(s1)
    lw v0, -0x530C(gp)
    bnel v0, zero, L0044D964
    lw a0, -0x530C(gp)
    lb v0, -0x531C(gp)
    bnez v0, L0044D954
    nop
    lui a0, 0x87
    jal func_000D2F60
    addiu a0, a0, 0x71D0
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x89
    addiu a0, a0, 0x71D0
    addiu a1, a1, 0x2F90
    jal func_00539F80
    addiu a2, a2, 0x7C30
    addiu v0, zero, 0x1
    sb v0, -0x531C(gp)
L0044D954:
    lui v0, 0x87
    addiu v0, v0, 0x71D0
    sw v0, -0x530C(gp)
    lw a0, -0x530C(gp)
L0044D964:
    jal DisplayerListArray_Create
    nop
    jal func_000FC820
    nop
    sw v0, 0x130(s1)
    lw v0, -0x5298(gp)
    bnel v0, zero, L0044D9D0
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L0044D9C0
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x7C20
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L0044D9C0:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L0044D9D0:
    jal func_000E5300
    nop
    lw v0, -0x5298(gp)
    bnel v0, zero, L0044DA30
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L0044DA20
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x7C20
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L0044DA20:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L0044DA30:
    jal func_000E52F0
    addiu a1, zero, 0x2
    lw v0, -0x5298(gp)
    bnel v0, zero, L0044DA90
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L0044DA80
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x7C20
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L0044DA80:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L0044DA90:
    jal func_000E52E0
    nop
    lui v0, 0xDEAD
    jal func_00680470
    ori a0, v0, 0xCAB
    daddu v0, s1, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

