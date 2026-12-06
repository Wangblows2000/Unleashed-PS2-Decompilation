/* ASM FALLBACK: 4 C attempts did not reproduce the original (constant 1 CSE into saved register) */
#include "common.h"
extern "C" void DisplayerBase_Destruct(void);
extern "C" void func_000D2F60(void);
extern "C" void func_000D3110(void);
extern "C" void func_000D6BF0(void);
extern "C" void TObject_Destruct(void);
extern "C" void func_000FD0C0(void);
extern "C" void MovieManager_Construct(void);
extern "C" void func_0023BC40(void);
extern "C" void func_0023BDB0(void);
extern "C" void func_002E4B50(void);
extern "C" void func_0030A500(void);
extern "C" void func_0040E580(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void CScenarioMovie_Destruct(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    beqz s1, L004E066C
    daddu s0, a1, zero
    lui v0, 0x86
    addiu v0, v0, -0x30E0
    sw v0, 0x1C(s1)
    lw v0, -0x530C(gp)
    bnel v0, zero, L004E0370
    lw a0, -0x530C(gp)
    lb v0, -0x531C(gp)
    bnez v0, L004E0360
    nop
    lui a0, 0x87
    jal func_000D2F60
    addiu a0, a0, 0x71D0
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x8A
    addiu a0, a0, 0x71D0
    addiu a1, a1, 0x2F90
    jal func_00539F80
    addiu a2, a2, -0x77A0
    addiu v0, zero, 0x1
    sb v0, -0x531C(gp)
L004E0360:
    lui v0, 0x87
    addiu v0, v0, 0x71D0
    sw v0, -0x530C(gp)
    lw a0, -0x530C(gp)
L004E0370:
    jal func_000D3110
    addiu a1, zero, 0x2
    lw a0, 0x4(v0)
    addiu v1, zero, -0x2
    and v1, a0, v1
    sw v1, 0x4(v0)
    lw v0, -0x530C(gp)
    bnel v0, zero, L004E03E0
    lw a0, -0x530C(gp)
    lb v0, -0x531C(gp)
    bnez v0, L004E03D0
    nop
    lui a0, 0x87
    jal func_000D2F60
    addiu a0, a0, 0x71D0
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x8A
    addiu a0, a0, 0x71D0
    addiu a1, a1, 0x2F90
    jal func_00539F80
    addiu a2, a2, -0x77A0
    addiu v0, zero, 0x1
    sb v0, -0x531C(gp)
L004E03D0:
    lui v0, 0x87
    addiu v0, v0, 0x71D0
    sw v0, -0x530C(gp)
    lw a0, -0x530C(gp)
L004E03E0:
    jal func_000D3110
    addiu a1, zero, 0x3
    lw a0, 0x4(v0)
    addiu v1, zero, -0x2
    and v1, a0, v1
    sw v1, 0x4(v0)
    lw v0, -0x530C(gp)
    bnel v0, zero, L004E0450
    lw a0, -0x530C(gp)
    lb v0, -0x531C(gp)
    bnez v0, L004E0440
    nop
    lui a0, 0x87
    jal func_000D2F60
    addiu a0, a0, 0x71D0
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x8A
    addiu a0, a0, 0x71D0
    addiu a1, a1, 0x2F90
    jal func_00539F80
    addiu a2, a2, -0x77A0
    addiu v0, zero, 0x1
    sb v0, -0x531C(gp)
L004E0440:
    lui v0, 0x87
    addiu v0, v0, 0x71D0
    sw v0, -0x530C(gp)
    lw a0, -0x530C(gp)
L004E0450:
    jal func_000D3110
    addiu a1, zero, 0x4
    lw a0, 0x4(v0)
    addiu v1, zero, -0x2
    and v1, a0, v1
    sw v1, 0x4(v0)
    lw v0, -0x530C(gp)
    bnel v0, zero, L004E04C0
    lw a0, -0x530C(gp)
    lb v0, -0x531C(gp)
    bnez v0, L004E04B0
    nop
    lui a0, 0x87
    jal func_000D2F60
    addiu a0, a0, 0x71D0
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x8A
    addiu a0, a0, 0x71D0
    addiu a1, a1, 0x2F90
    jal func_00539F80
    addiu a2, a2, -0x77A0
    addiu v0, zero, 0x1
    sb v0, -0x531C(gp)
L004E04B0:
    lui v0, 0x87
    addiu v0, v0, 0x71D0
    sw v0, -0x530C(gp)
    lw a0, -0x530C(gp)
L004E04C0:
    jal func_000D3110
    addiu a1, zero, 0x5
    lw a0, 0x4(v0)
    addiu v1, zero, -0x2
    and v1, a0, v1
    sw v1, 0x4(v0)
    lw v0, -0x530C(gp)
    bnel v0, zero, L004E0530
    lw a0, -0x530C(gp)
    lb v0, -0x531C(gp)
    bnez v0, L004E0520
    nop
    lui a0, 0x87
    jal func_000D2F60
    addiu a0, a0, 0x71D0
    lui a0, 0x87
    lui a1, 0xD
    lui a2, 0x8A
    addiu a0, a0, 0x71D0
    addiu a1, a1, 0x2F90
    jal func_00539F80
    addiu a2, a2, -0x77A0
    addiu v0, zero, 0x1
    sb v0, -0x531C(gp)
L004E0520:
    lui v0, 0x87
    addiu v0, v0, 0x71D0
    sw v0, -0x530C(gp)
    lw a0, -0x530C(gp)
L004E0530:
    jal func_000D3110
    addiu a1, zero, 0x6
    lw a0, 0x4(v0)
    addiu v1, zero, -0x2
    and v1, a0, v1
    sw v1, 0x4(v0)
    lw v0, -0x4EC0(gp)
    bnel v0, zero, L004E05A0
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L004E0590
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x8A
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, -0x7790
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L004E0590:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L004E05A0:
    jal func_0023BDB0
    lw a1, 0x4C(s1)
    lw a0, 0x94(s1)
    jal func_0030A500
    addiu a1, zero, 0x1
    jal func_0040E580
    nop
    addiu v1, zero, 0x1
    sb v1, 0x5C(v0)
    lw v0, -0x4EC0(gp)
    bnel v0, zero, L004E061C
    lw a0, -0x4EC0(gp)
    lb v0, -0x4EBC(gp)
    bnez v0, L004E060C
    nop
    lui a0, 0x88
    jal MovieManager_Construct
    addiu a0, a0, 0xE70
    lui a0, 0x88
    lui a1, 0x24
    lui a2, 0x8A
    addiu a0, a0, 0xE70
    addiu a1, a1, -0x4670
    jal func_00539F80
    addiu a2, a2, -0x7790
    addiu v0, zero, 0x1
    sb v0, -0x4EBC(gp)
L004E060C:
    lui v0, 0x88
    addiu v0, v0, 0xE70
    sw v0, -0x4EC0(gp)
    lw a0, -0x4EC0(gp)
L004E061C:
    jal func_0023BC40
    nop
    addiu a0, s1, 0xA0
    jal func_002E4B50
    addiu a1, zero, -0x1
    addiu a0, s1, 0x68
    jal func_000FD0C0
    addiu a1, zero, -0x1
    addiu a0, s1, 0x20
    jal DisplayerBase_Destruct
    addiu a1, zero, -0x1
    daddu a0, s1, zero
    jal TObject_Destruct
    daddu a1, zero, zero
    dsll32 v0, s0, 16
    dsra32 v0, v0, 16
    blezl v0, L004E0670
    daddu v0, s1, zero
    jal func_000D6BF0
    daddu a0, s1, zero
L004E066C:
    daddu v0, s1, zero
L004E0670:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on
/* CScenarioMovie_Destruct was func_004E02F0 (address 0x004E02F0); evidence: analysis/naming/names.csv */
