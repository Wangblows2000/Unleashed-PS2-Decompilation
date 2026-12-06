/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000ED2F0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00164070(void);
extern "C" void func_0016E880(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_00189010(void);
extern "C" void func_001919A0(void);
extern "C" void func_001E07F0(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_003910E0(void);
extern "C" void Message_MsgExternalTakeGetVelocity_MakeSharedPtr(void);
extern "C" void Message_MsgExternalTakeAddVelocity_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void CSonicStateHangOnIvy_Update(void) {
    addiu sp, sp, -0x170
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x120
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x12C(sp)
    daddu a0, s0, zero
    jal func_0016E880
    addiu a1, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x11C(sp)
    addiu a0, sp, 0x168
    jal Message_MsgExternalTakeGetVelocity_MakeSharedPtr
    addiu a1, sp, 0x110
    lw v1, 0x168(sp)
    lw v0, 0x16C(sp)
    sw v1, 0x160(sp)
    beqz v0, L00484568
    sw v0, 0x164(sp)
    lw v1, 0x164(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00484568:
    lw v0, 0xD0(s0)
    lui a1, 0x80
    lw a3, 0x68(s1)
    addiu a1, a1, -0x19D0
    addiu a2, zero, 0x66
    addiu t0, sp, 0x160
    jal InvokeTargetByIdWithFileLine
    addiu a0, v0, 0x20
    lw s2, 0x164(sp)
    beql s2, zero, L004845D8
    lw s2, 0x16C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004845D4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004845D4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004845D4:
    lw s2, 0x16C(sp)
L004845D8:
    beql s2, zero, L00484624
    addiu a0, s1, 0xB0
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00484620
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00484620
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00484620:
    addiu a0, s1, 0xB0
L00484624:
    jal func_001F9300
    addiu a1, sp, 0x110
    mtc1 zero, $f1
    nop
    c.lt.s $f0, $f1
    bc1tl L00484644
    addiu s2, zero, 0x1
    daddu s2, zero, zero
L00484644:
    lw v0, 0xC0(s1)
    beql v0, s2, L0048465C
    addiu a0, sp, 0x120
    addiu v0, zero, 0x1
    sb v0, 0xC4(s1)
    addiu a0, sp, 0x120
L0048465C:
    jal func_001F93A0
    sw s2, 0xC0(s1)
    lui v0, 0x3F00
    mtc1 v0, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L00484958
    daddu a0, s0, zero
    lbu v0, 0xC4(s1)
    beqz v0, L00484954
    nop
    addiu a0, s1, 0xB0
    jal func_001F9300
    addiu a1, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    jal func_001F94C0
    sw v0, 0x10C(sp)
    mtc1 zero, $f0
    nop
    c.le.s $f20, $f0
    bc1t L004847FC
    nop
    bnez s2, L004847FC
    nop
    addiu a0, sp, 0xD0
    jal func_001F93C0
    addiu a1, sp, 0x110
    lwc1 $f12, -0x5B60(gp)
    addiu a0, sp, 0xC0
    jal func_0016F6D0
    addiu a1, sp, 0xD0
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x100
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0x158
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x100
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    jal Message_MsgExternalTakeAddVelocity_MakeSharedPtr
    sw v0, 0xDC(sp)
    lw v1, 0x158(sp)
    lw v0, 0x15C(sp)
    sw v1, 0x150(sp)
    beqz v0, L00484738
    sw v0, 0x154(sp)
    lw v1, 0x154(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00484738:
    lw v0, 0xD0(s0)
    lui a1, 0x80
    lw a3, 0x68(s1)
    addiu a1, a1, -0x19D0
    addiu a2, zero, 0x88
    addiu t0, sp, 0x150
    jal InvokeTargetByIdWithFileLine
    addiu a0, v0, 0x20
    lw s2, 0x154(sp)
    beql s2, zero, L004847A8
    lw s2, 0x15C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004847A4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004847A4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004847A4:
    lw s2, 0x15C(sp)
L004847A8:
    beql s2, zero, L00484948
    sb zero, 0xC4(s1)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004847F0
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004847F0
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004847F0:
    sb zero, 0xC4(s1)
    b L00484948
    nop
L004847FC:
    mtc1 zero, $f0
    nop
    c.lt.s $f20, $f0
    bc1f L00484948
    nop
    addiu v0, zero, 0x1
    bne s2, v0, L00484948
    nop
    addiu a0, sp, 0xA0
    jal func_001F93C0
    addiu a1, sp, 0x110
    lwc1 $f12, -0x5B60(gp)
    addiu a0, sp, 0x90
    jal func_0016F6D0
    addiu a1, sp, 0xA0
    addiu a0, sp, 0x80
    addiu a1, sp, 0x100
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0x148
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x100
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    jal Message_MsgExternalTakeAddVelocity_MakeSharedPtr
    sw v0, 0xAC(sp)
    lw v1, 0x148(sp)
    lw v0, 0x14C(sp)
    sw v1, 0x140(sp)
    beqz v0, L0048488C
    sw v0, 0x144(sp)
    lw v1, 0x144(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0048488C:
    lw v0, 0xD0(s0)
    lui a1, 0x80
    lw a3, 0x68(s1)
    addiu a1, a1, -0x19D0
    addiu a2, zero, 0x8E
    addiu t0, sp, 0x140
    jal InvokeTargetByIdWithFileLine
    addiu a0, v0, 0x20
    lw s2, 0x144(sp)
    beql s2, zero, L004848FC
    lw s2, 0x14C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004848F8
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L004848F8
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L004848F8:
    lw s2, 0x14C(sp)
L004848FC:
    beql s2, zero, L00484948
    sb zero, 0xC4(s1)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00484944
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00484944
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00484944:
    sb zero, 0xC4(s1)
L00484948:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
L00484954:
    daddu a0, s0, zero
L00484958:
    jal func_001E07F0
    daddu a1, s1, zero
    beql v0, zero, L00484A34
    daddu a0, s1, zero
    addiu a0, sp, 0x70
    jal func_00189010
    daddu a1, s0, zero
    addiu a0, sp, 0xF0
    jal func_0016FF70
    addiu a1, sp, 0x70
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x110
    jal func_001F9300
    sw v0, 0x7C(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x60
    jal func_0016F6D0
    addiu a1, sp, 0xF0
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x110
    jal func_000ED2F0
    addiu a2, sp, 0x60
    lui v1, 0x85
    lui v0, 0x41F0
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x50
    sw v1, 0x6C(sp)
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0xF0
    addiu a0, sp, 0xE0
    jal func_001F92E0
    addiu a1, sp, 0x50
    lui v0, 0x85
    lw a1, -0x5B64(gp)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x130
    jal func_000DCC90
    sw v0, 0x5C(sp)
    daddu a0, s0, zero
    addiu a1, sp, 0x130
    jal func_001919A0
    addiu a2, sp, 0xE0
    addiu a0, sp, 0x130
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xEC(sp)
    sw v1, 0xFC(sp)
    sw v1, 0x11C(sp)
    b L00484A4C
    sw v1, 0x12C(sp)
L00484A34:
    jal func_003910E0
    nop
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x11C(sp)
    sw v1, 0x12C(sp)
L00484A4C:
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x170
}
#pragma schedule on
/* CSonicStateHangOnIvy_Update was func_004844E0 (address 0x004844E0); evidence: analysis/naming/names.csv */
