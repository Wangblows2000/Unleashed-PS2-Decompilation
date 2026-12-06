/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E1CD0(void);
extern "C" void func_000E1DB0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001CF060(void);
extern "C" void func_001ED970(void);
extern "C" void Message_MsgGetDamageInfo_MakeSharedPtr(void);
extern "C" void func_002A6730(void);
extern "C" void func_002C1A00(void);
extern "C" void func_002C2510(void);
extern "C" void CVector_Construct49(void);
extern "C" void func_003CC1C0(void);
extern "C" void func_004708C0(void);
extern "C" void func_00474BE0(void);
extern "C" void func_00475BF0(void);
extern "C" void func_004CB8B0(void);
extern "C" void func_004CC940(void);
extern "C" void func_00539F80(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void GimSonicShrineRobo_HandleDamage(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    lhu v0, 0x4(a0)
    andi v0, v0, 0x1
    beqz v0, L00476C20
    daddu s0, a0, zero
    b L00477270
    daddu v0, zero, zero
L00476C20:
    lwc1 $f1, 0x5F0(s0)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1fl L00476C40
    lw a1, 0x10(s2)
    b L00477270
    daddu v0, zero, zero
L00476C40:
    jal func_002A6730
    daddu a0, zero, zero
    beql v0, zero, L00476C78
    addiu a0, sp, 0x50
    daddu a0, s0, zero
    jal func_00475BF0
    addiu a1, zero, 0x5
    daddu a0, s0, zero
    jal func_004708C0
    addiu a1, zero, 0xB
    lw v1, 0x5A8(s0)
    daddu v0, zero, zero
    b L00477270
    sw zero, 0x9C(v1)
L00476C78:
    jal CVector_Construct49
    nop
    addiu a0, sp, 0xA0
    jal Message_MsgGetDamageInfo_MakeSharedPtr
    addiu a1, sp, 0x50
    lw v1, 0xA0(sp)
    lw v0, 0xA4(sp)
    sw v1, 0x98(sp)
    beqz v0, L00476CB0
    sw v0, 0x9C(sp)
    lw v1, 0x9C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00476CB0:
    lw a3, 0x0(s2)
    lui a1, 0x80
    addiu a0, s0, 0x20
    addiu a1, a1, -0x25D0
    addiu a2, zero, 0x7D2
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x98
    lw s1, 0x9C(sp)
    beql s1, zero, L00476D1C
    lw s1, 0xA4(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00476D18
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00476D18
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00476D18:
    lw s1, 0xA4(sp)
L00476D1C:
    beql s1, zero, L00476D68
    lw v1, 0x5CC(s0)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00476D64
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00476D64
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00476D64:
    lw v1, 0x5CC(s0)
L00476D68:
    lw v0, 0x5C(sp)
    bnel v1, v0, L00476D88
    lw v0, 0x50(sp)
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    b L00477270
    sw v1, 0x7C(sp)
L00476D88:
    addiu a0, sp, 0x40
    addiu a1, s0, 0x5E0
    addiu a2, sp, 0x70
    sw v0, 0x5C0(s0)
    lw v0, 0x54(sp)
    sw v0, 0x5C4(s0)
    lw v0, 0x58(sp)
    sw v0, 0x5C8(s0)
    lw v0, 0x5C(sp)
    sw v0, 0x5CC(s0)
    lb v0, 0x60(sp)
    sb v0, 0x5D0(s0)
    lbu v0, 0x61(sp)
    sb v0, 0x5D1(s0)
    lbu v0, 0x62(sp)
    sb v0, 0x5D2(s0)
    lbu v0, 0x63(sp)
    sb v0, 0x5D3(s0)
    lbu v0, 0x64(sp)
    sb v0, 0x5D4(s0)
    lbu v0, 0x65(sp)
    sb v0, 0x5D5(s0)
    lb v0, 0x66(sp)
    sb v0, 0x5D6(s0)
    lbu v0, 0x67(sp)
    sb v0, 0x5D7(s0)
    lwc1 $f1, 0x68(sp)
    lwc1 $f0, 0x6C(sp)
    swc1 $f1, 0x5D8(s0)
    jal func_000DB420
    swc1 $f0, 0x5DC(s0)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4C(sp)
    mtc1 zero, $f0
    lwc1 $f2, 0x5C8(s0)
    lwc1 $f1, 0x5F0(s0)
    cvt.s.w $f2, $f2
    sub.s $f1, $f1, $f2
    c.lt.s $f1, $f0
    bc1f L00476E34
    swc1 $f1, 0x5F0(s0)
    swc1 $f0, 0x5F0(s0)
L00476E34:
    lwc1 $f1, 0x5F0(s0)
    lui v0, 0x42C8
    mtc1 v0, $f0
    nop
    c.eq.s $f0, $f1
    bc1fl L00476E58
    lui v0, 0x4248
    b L00476E7C
    sb zero, 0x56E(s0)
L00476E58:
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1tl L00476E78
    addiu v0, zero, 0x2
    addiu v0, zero, 0x1
    b L00476E7C
    sb v0, 0x56E(s0)
L00476E78:
    sb v0, 0x56E(s0)
L00476E7C:
    lwc1 $f1, 0x5F0(s0)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L00476F8C
    addiu a0, sp, 0x90
    lw a1, 0x10(s2)
    jal func_002A6730
    addiu a0, zero, 0x1
    beql v0, zero, L00476ED4
    lw a1, 0x10(s2)
    daddu a0, s0, zero
    jal func_004708C0
    addiu a1, zero, 0x8
    lw a0, 0x5A8(s0)
    lui v1, 0x41F0
    lui v0, 0x4120
    sw v1, 0xA0(a0)
    sw v1, 0x9C(a0)
    sw v0, 0xA4(a0)
    b L00476F50
    sw zero, 0x98(a0)
L00476ED4:
    jal func_002A6730
    addiu a0, zero, 0x2
    beql v0, zero, L00476F10
    lw a1, 0x10(s2)
    daddu a0, s0, zero
    jal func_004708C0
    addiu a1, zero, 0x9
    lw a0, 0x5A8(s0)
    lui v1, 0x41F0
    lui v0, 0x4120
    sw v1, 0xA0(a0)
    sw v1, 0x9C(a0)
    sw v0, 0xA4(a0)
    b L00476F50
    sw zero, 0x98(a0)
L00476F10:
    jal func_002A6730
    addiu a0, zero, 0x3
    beql v0, zero, L00476F54
    daddu a0, s0, zero
    jal func_004CC940
    lw a0, 0x664(s0)
    daddu a0, s0, zero
    jal func_004708C0
    addiu a1, zero, 0x7
    lw a0, 0x5A8(s0)
    lui v1, 0x420C
    lui v0, 0x4130
    sw v1, 0xA0(a0)
    sw v1, 0x9C(a0)
    sw v0, 0xA4(a0)
    sw zero, 0x98(a0)
L00476F50:
    daddu a0, s0, zero
L00476F54:
    jal func_00474BE0
    addiu a1, zero, 0x1
    jal func_00680488
    nop
    bgez v0, L00476F78
    andi v1, v0, 0x1
    beqz v1, L00476F78
    nop
    addiu v1, v1, -0x2
L00476F78:
    beql v1, zero, L00476F84
    addiu s1, zero, 0x1
    daddu s1, zero, zero
L00476F84:
    b L004770DC
    addiu v0, zero, 0x1
L00476F8C:
    addiu a1, sp, 0xAC
    jal func_001CF060
    sw zero, 0xAC(sp)
    lw v1, 0x90(sp)
    lw v0, 0x94(sp)
    sw v1, 0x88(sp)
    beqz v0, L00476FBC
    sw v0, 0x8C(sp)
    lw v1, 0x8C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00476FBC:
    lw a3, 0x0(s2)
    lui a1, 0x80
    addiu a0, s0, 0x20
    addiu a1, a1, -0x25D0
    addiu a2, zero, 0x7FE
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x88
    lw s1, 0x8C(sp)
    beql s1, zero, L00477028
    lw s1, 0x94(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00477024
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00477024
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00477024:
    lw s1, 0x94(sp)
L00477028:
    beql s1, zero, L00477074
    daddu a0, s0, zero
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00477070
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00477070
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00477070:
    daddu a0, s0, zero
L00477074:
    jal func_004708C0
    addiu a1, zero, 0xA
    lw a2, 0x5A8(s0)
    lui v1, 0x41F0
    lui v0, 0x4120
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    sw v1, 0xA0(a2)
    sw v1, 0x9C(a2)
    sw v0, 0xA4(a2)
    jal func_00474BE0
    sw zero, 0x98(a2)
    lw v0, 0x694(s0)
    lwc1 $f12, 0x230(v0)
    swc1 $f12, 0x648(s0)
    lw a0, 0x5A8(s0)
    jal func_004CB8B0
    addiu a1, zero, 0x8
    lw v0, -0x4634(gp)
    beql v0, zero, L004770D8
    addiu s1, zero, 0x3
    lw v0, 0x694(s0)
    lwc1 $f0, 0x234(v0)
    swc1 $f0, 0x648(s0)
    addiu s1, zero, 0x3
L004770D8:
    addiu v0, zero, 0x1
L004770DC:
    sb v0, 0x600(s0)
    lbu v0, 0x600(s0)
    beql v0, zero, L0047715C
    sw zero, 0x5F8(s0)
    lui v0, 0x4234
    sw v0, 0x5F8(s0)
    lw v0, -0x52B0(gp)
    bnel v0, zero, L0047714C
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L0047713C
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
    addiu a2, a2, 0x7F50
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L0047713C:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L0047714C:
    jal func_000E1CD0
    daddu a1, zero, zero
    b L004771C0
    lw v0, -0x4D0C(gp)
L0047715C:
    lw v0, -0x52B0(gp)
    bnel v0, zero, L004771B4
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004771A4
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
    addiu a2, a2, 0x7F50
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L004771A4:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004771B4:
    jal func_000E1DB0
    daddu a1, zero, zero
    lw v0, -0x4D0C(gp)
L004771C0:
    bnel v0, zero, L00477214
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L00477204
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
    addiu a2, a2, 0x7F70
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00477204:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L00477214:
    beql v1, zero, L00477244
    lw a0, -0x5028(gp)
    lbu v0, 0x0(v1)
    beqz v0, L00477240
    nop
    lw a0, 0x8(v1)
    beqz a0, L00477240
    nop
    daddu a2, s1, zero
    jal func_002C1A00
    addiu a1, zero, 0x6
L00477240:
    lw a0, -0x5028(gp)
L00477244:
    jal func_001ED970
    nop
    lwc1 $f1, 0x5F0(s0)
    daddu a0, v0, zero
    lwc1 $f0, 0x5FC(s0)
    jal func_003CC1C0
    mul.s $f12, $f1, $f0
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x7C(sp)
L00477270:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on
/* GimSonicShrineRobo_HandleDamage was func_00476BF0 (address 0x00476BF0); evidence: analysis/naming/names.csv */
