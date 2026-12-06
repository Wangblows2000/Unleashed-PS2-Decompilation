/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001ED750(void);
extern "C" void func_001F8BE0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F9C80(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001F9E80(void);
extern "C" void func_001FA0A0(void);
extern "C" void func_001FA0B0(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF780(void);
extern "C" void Message_MsgActionChain_MakeSharedPtr(void);
extern "C" void func_003D6660(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void GimSonicDashCircle_SendSpringImpulse(void) {
    addiu sp, sp, -0x160
    daddu a1, zero, zero
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    lw a0, -0x5028(gp)
    jal func_001ED750
    daddu a2, zero, zero
    daddu s1, v0, zero
    addiu a0, sp, 0x110
    jal func_001F9D00
    addiu a1, s2, 0xC0
    addiu a0, sp, 0xA0
    jal func_001F9C80
    addiu a1, s2, 0xC0
    addiu a0, sp, 0x90
    jal func_001F93C0
    addiu a1, sp, 0xA0
    addiu a0, sp, 0x80
    jal func_0016FF70
    addiu a1, sp, 0x90
    lwc1 $f12, 0x1A0(s2)
    addiu a0, sp, 0x100
    jal func_0016F6D0
    addiu a1, sp, 0x80
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x8C(sp)
    sw v1, 0x9C(sp)
    sw v1, 0xAC(sp)
    lwc1 $f0, 0x1A4(s2)
    swc1 $f0, 0x158(sp)
    lwc1 $f1, 0x1A8(s2)
    lwc1 $f0, 0x1A0(s2)
    div.s $f0, $f1, $f0
    swc1 $f0, 0x154(sp)
    lw v1, 0x1AC(s2)
    sltu v1, zero, v1
    sw zero, 0x150(sp)
    sb v1, 0x15F(sp)
    lw v1, 0x19C(s2)
    bnel v1, v0, L003D60A4
    addiu v0, sp, 0x150
    addiu v0, zero, 0x4
    sw v0, 0x150(sp)
    addiu v0, sp, 0x150
L003D60A4:
    lui t2, 0x7F
    lui t3, 0x7F
    addiu a0, sp, 0x140
    sd v0, 0x0(sp)
    addiu a1, sp, 0x110
    addiu a2, sp, 0x100
    addiu a3, sp, 0x158
    addiu t0, sp, 0x154
    addiu t1, sp, 0x15F
    addiu t2, t2, 0x3468
    jal func_003D6660
    addiu t3, t3, 0x3470
    lw v1, 0x140(sp)
    lw v0, 0x144(sp)
    sw v1, 0x138(sp)
    beqz v0, L003D60F8
    sw v0, 0x13C(sp)
    lw v1, 0x13C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003D60F8:
    lui a1, 0x7F
    addiu a0, s2, 0x20
    addiu a1, a1, 0x3480
    addiu a2, zero, 0x10D
    daddu a3, s1, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x138
    lw s0, 0x13C(sp)
    beql s0, zero, L003D6164
    lw s0, 0x144(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003D6160
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003D6160
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003D6160:
    lw s0, 0x144(sp)
L003D6164:
    beqz s0, L003D61AC
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003D61AC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003D61AC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003D61AC:
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x100
    sw v0, 0x6C(sp)
    lui v0, 0x3F80
    sw zero, 0x60(sp)
    sw v0, 0x64(sp)
    jal func_001F93C0
    sw zero, 0x68(sp)
    addiu a0, sp, 0x70
    addiu a1, sp, 0x60
    jal func_001F8BE0
    addiu a2, sp, 0x50
    lwc1 $f0, 0x70(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xC0
    lwc1 $f2, 0x74(sp)
    sw v0, 0x5C(sp)
    swc1 $f0, 0xB0(sp)
    sw v0, 0x6C(sp)
    lwc1 $f1, 0x78(sp)
    lwc1 $f0, 0x7C(sp)
    swc1 $f2, 0xB4(sp)
    swc1 $f1, 0xB8(sp)
    jal func_001FA0A0
    swc1 $f0, 0xBC(sp)
    addiu a0, sp, 0xC0
    jal func_001FA0B0
    addiu a1, sp, 0x110
    addiu a0, sp, 0xC0
    jal func_001F9E80
    addiu a1, sp, 0xB0
    lw a1, 0x19C(s2)
    lui v1, 0x7F
    addiu v1, v1, 0x3420
    lw v0, -0x4D3C(gp)
    sll a0, a1, 3
    subu a0, a0, a1
    sll a0, a0, 2
    addu v1, v1, a0
    bnez v0, L003D62A4
    lw s0, 0x0(v1)
    lb v0, -0x5284(gp)
    bnez v0, L003D6298
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x13E0
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L003D6298:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
L003D62A4:
    lw a0, -0x4D3C(gp)
    daddu a1, s0, zero
    addiu a2, sp, 0xC0
    daddu a3, zero, zero
    jal func_002AF780
    addiu t0, zero, 0x1
    addiu v0, zero, 0x2
    addiu a0, sp, 0x130
    sw v0, 0x14C(sp)
    addiu a1, s2, 0x194
    addiu a2, s2, 0x198
    jal Message_MsgActionChain_MakeSharedPtr
    addiu a3, sp, 0x14C
    lw v1, 0x130(sp)
    lw v0, 0x134(sp)
    sw v1, 0x128(sp)
    beqz v0, L003D62FC
    sw v0, 0x12C(sp)
    lw v1, 0x12C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003D62FC:
    lui a1, 0x7F
    addiu a0, s2, 0x20
    daddu a3, s1, zero
    addiu a1, a1, 0x3480
    addiu a2, zero, 0x11F
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x128
    lw s0, 0x12C(sp)
    beql s0, zero, L003D6368
    lw s0, 0x134(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003D6364
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003D6364
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003D6364:
    lw s0, 0x134(sp)
L003D6368:
    beqz s0, L003D63B0
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003D63B0
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003D63B0
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003D63B0:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x10C(sp)
    sw v1, 0x11C(sp)
    ld ra, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x160
}
#pragma schedule on
/* GimSonicDashCircle_SendSpringImpulse was func_003D5FE0 (address 0x003D5FE0); evidence: analysis/naming/names.csv */
