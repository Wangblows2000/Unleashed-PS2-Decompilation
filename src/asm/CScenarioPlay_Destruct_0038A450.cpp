/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BF0(void);
extern "C" void TObject_Destruct(void);
extern "C" void func_000EFA30(void);
extern "C" void func_000FAF80(void);
extern "C" void func_000FD0C0(void);
extern "C" void CMessageManager_Construct(void);
extern "C" void func_00109FD0(void);
extern "C" void CMessageActor_Destruct(void);
extern "C" void func_00298C50(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5410(void);
extern "C" void CNutsScenario_Destruct(void);
extern "C" void func_0041BD40(void);
extern "C" void func_0042D1F0(void);
extern "C" void func_0042D200(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void CScenarioPlay_Destruct(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    beqz s2, L0038A7EC
    daddu s1, a1, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x5A10
    addiu v0, v0, 0x5A40
    sw v1, 0x1C(s2)
    sw v0, 0x48(s2)
    lbu v0, 0x234(s2)
    beql v0, zero, L0038A4C4
    daddu s0, s2, zero
    lw v0, -0x4B7C(gp)
    blez v0, L0038A4C0
    nop
    addiu v0, v0, -0x1
    bnez v0, L0038A4BC
    sw v0, -0x4B7C(gp)
    lui a0, 0x89
    jal func_000FAF80
    addiu a0, a0, 0xD50
    sb zero, -0x4B80(gp)
L0038A4BC:
    sb zero, 0x234(s2)
L0038A4C0:
    daddu s0, s2, zero
L0038A4C4:
    beql s2, zero, L0038A4D4
    lw v0, -0x51E8(gp)
    addiu s0, s2, 0x20
    lw v0, -0x51E8(gp)
L0038A4D4:
    bnel v0, zero, L0038A528
    lw a0, -0x51E8(gp)
    lb v0, -0x5220(gp)
    bnez v0, L0038A518
    nop
    lui a0, 0x88
    jal CMessageManager_Construct
    addiu a0, a0, -0x3840
    lui a0, 0x88
    lui a1, 0x11
    lui a2, 0x89
    addiu a0, a0, -0x3840
    addiu a1, a1, -0x62A0
    jal func_00539F80
    addiu a2, a2, 0xD90
    addiu v0, zero, 0x1
    sb v0, -0x5220(gp)
L0038A518:
    lui v0, 0x88
    addiu v0, v0, -0x3840
    sw v0, -0x51E8(gp)
    lw a0, -0x51E8(gp)
L0038A528:
    jal func_00109FD0
    daddu a1, s0, zero
    lw v0, -0x4B74(gp)
    bnel v0, s2, L0038A544
    lw a1, 0x1D0(s2)
    sw zero, -0x4B74(gp)
    lw a1, 0x1D0(s2)
L0038A544:
    addiu v0, zero, -0x1
    beql a1, v0, L0038A56C
    lw v0, 0x4C(s2)
    lw v0, -0x5288(gp)
    lw a0, 0x6F8(v0)
    beqz a0, L0038A568
    nop
    jal func_00298C50
    daddu a2, zero, zero
L0038A568:
    lw v0, 0x4C(s2)
L0038A56C:
    bnel v0, zero, L0038A664
    lw v1, 0x4C(s2)
    lw a0, -0x5288(gp)
    beqz a0, L0038A588
    nop
    jal func_000EFA30
    daddu a1, zero, zero
L0038A588:
    jal func_0042D1F0
    nop
    daddu a0, v0, zero
    jal func_0042D200
    addiu a1, zero, 0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0038A5F4
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0038A5E4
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
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0038A5E4:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0038A5F4:
    lw v0, 0x4(v1)
    beqz v0, L0038A660
    nop
    bnel v1, zero, L0038A654
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0038A644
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
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0038A644:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0038A654:
    lw a0, 0x4(v0)
    jal func_002C5410
    daddu a1, zero, zero
L0038A660:
    lw v1, 0x4C(s2)
L0038A664:
    addiu v0, zero, 0x1
    bnel v1, v0, L0038A738
    lw a0, 0x1DC(s2)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0038A6C8
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0038A6B8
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
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0038A6B8:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0038A6C8:
    lw v0, 0x4(v1)
    beqz v0, L0038A734
    nop
    bnel v1, zero, L0038A728
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0038A718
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
    addiu a2, a2, 0xD70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0038A718:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L0038A728:
    lw a0, 0x4(v0)
    jal func_002C5410
    daddu a1, zero, zero
L0038A734:
    lw a0, 0x1DC(s2)
L0038A738:
    jal func_0041BD40
    nop
    lw v0, 0x4C(s2)
    bnel v0, zero, L0038A758
    lw v1, 0x1E8(s2)
    addiu v0, zero, 0x1
    sw v0, -0x6BB4(gp)
    lw v1, 0x1E8(s2)
L0038A758:
    beql v1, zero, L0038A774
    lw v1, 0x1EC(s2)
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x1E8(s2)
    lw v1, 0x1EC(s2)
L0038A774:
    beql v1, zero, L0038A790
    addiu a0, s2, 0x124
    lhu v0, 0x4(v1)
    ori v0, v0, 0x1
    sh v0, 0x4(v1)
    sw zero, 0x1EC(s2)
    addiu a0, s2, 0x124
L0038A790:
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0xF8
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0xCC
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x50
    jal CNutsScenario_Destruct
    addiu a1, zero, -0x1
    addiu a0, s2, 0x20
    jal CMessageActor_Destruct
    daddu a1, zero, zero
    daddu a0, s2, zero
    jal TObject_Destruct
    daddu a1, zero, zero
    dsll32 v0, s1, 16
    dsra32 v0, v0, 16
    blezl v0, L0038A7F0
    daddu v0, s2, zero
    jal func_000D6BF0
    daddu a0, s2, zero
L0038A7EC:
    daddu v0, s2, zero
L0038A7F0:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on
/* CScenarioPlay_Destruct was func_0038A450 (address 0x0038A450); evidence: analysis/naming/names.csv */
