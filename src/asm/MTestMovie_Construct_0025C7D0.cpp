/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2F60(void);
extern "C" void DisplayerListArray_Create(void);
extern "C" void FadeAdaptor_Construct(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000D85D0(void);
extern "C" void func_000D8FB0(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E1BB0(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E52F0(void);
extern "C" void func_000E5300(void);
extern "C" void func_000FD090(void);
extern "C" void func_00222DC0(void);
extern "C" void func_0023B8E0(void);
extern "C" void func_0023B930(void);
extern "C" void MovieManager_Construct(void);
extern "C" void func_0023B9F0(void);
extern "C" void func_0029DFE0(void);
extern "C" void func_00539F80(void);
extern "C" void func_00680470(void);
#pragma schedule off
extern "C" asm void MTestMovie_Construct(void) {
    addiu sp, sp, -0x50
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_000D85D0
    daddu s0, a0, zero
    lui v0, 0x85
    addiu a0, zero, 0x7C
    addiu v0, v0, 0x17B0
    jal func_000D6BD0
    sw v0, 0x0(s0)
    beqz v0, L0025C838
    daddu s1, v0, zero
    addiu a0, s1, 0x4
    jal func_000FD090
    sw s0, 0x0(s1)
    jal FadeAdaptor_Construct
    addiu a0, s1, 0x30
    jal func_00222DC0
    addiu a0, s1, 0x44
    sw zero, 0x58(s1)
    sw zero, 0x68(s1)
    sw zero, 0x6C(s1)
    sw zero, 0x70(s1)
    sw zero, 0x74(s1)
    sw zero, 0x78(s1)
L0025C838:
    daddu a0, s0, zero
    jal func_000D8FB0
    sw s1, 0x4(s0)
    lw v0, -0x52B0(gp)
    bnel v0, zero, L0025C89C
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L0025C88C
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x1000
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0025C88C:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L0025C89C:
    jal func_000E1BB0
    daddu a1, zero, zero
    lw t9, 0x0(s0)
    lw t9, 0x30(t9)
    jalr ra, t9
    daddu a0, s0, zero
    lui a1, 0x7A
    daddu a0, v0, zero
    jal func_0029DFE0
    addiu a1, a1, 0x6CD8
    lw v0, 0x4(s0)
    sh zero, 0x54(v0)
    lw v0, -0x530C(gp)
    bnel v0, zero, L0025C924
    lw a0, -0x530C(gp)
    lb v0, -0x531C(gp)
    bnez v0, L0025C914
    nop
    lui a0, 0x87
    jal func_000D2F60
    addiu a0, a0, 0x71D0
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x88
    addiu a0, a0, 0x71D0
    addiu a1, a1, 0x2F90
    jal func_00539F80
    addiu a2, a2, 0x1010
    addiu v0, zero, 0x1
    sb v0, -0x531C(gp)
L0025C914:
    lui v0, 0x87
    addiu v0, v0, 0x71D0
    sw v0, -0x530C(gp)
    lw a0, -0x530C(gp)
L0025C924:
    jal DisplayerListArray_Create
    nop
    lw v0, -0x5298(gp)
    bnel v0, zero, L0025C984
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L0025C974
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
    addiu a2, a2, 0x1020
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L0025C974:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L0025C984:
    jal func_000E5300
    nop
    lw v0, -0x5298(gp)
    bnel v0, zero, L0025C9E4
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L0025C9D4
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
    addiu a2, a2, 0x1020
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L0025C9D4:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L0025C9E4:
    jal func_000E52F0
    addiu a1, zero, 0x2
    jal func_0023B930
    addiu a0, sp, 0x30
    addiu v0, zero, 0x1
    addiu v1, zero, 0x280
    sw v0, 0x30(sp)
    addiu v0, zero, 0x1E0
    sw v0, 0x38(sp)
    lw v0, -0x4EC0(gp)
    bnez v0, L0025CA5C
    sw v1, 0x34(sp)
    lb v0, -0x4EBC(gp)
    bnez v0, L0025CA50
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x88
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, 0x1030
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L0025CA50:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
L0025CA5C:
    lw a0, -0x4EC0(gp)
    addiu a1, sp, 0x30
    jal func_0023B9F0
    addiu a2, zero, 0xB
    addiu a0, sp, 0x30
    jal func_0023B8E0
    addiu a1, zero, -0x1
    lui v0, 0xDEAD
    jal func_00680470
    ori a0, v0, 0xCAB
    daddu v0, s0, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on
/* MTestMovie_Construct was func_0025C7D0 (address 0x0025C7D0); evidence: analysis/naming/names.csv */
