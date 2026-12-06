/* ASM FALLBACK: 4 C attempts did not reproduce the original (best 185/256 words) */
#include "common.h"
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00168CE0(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F9760(void);
extern "C" void Message_MsgGetHorzVelocity_MakeSharedPtr(void);
extern "C" void Message_MsgGetMaxSpeed_MakeSharedPtr(void);
extern "C" void Message_MsgChaosEnergyLevel_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void CSonicFovAnimPlugin_vfunc00(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    sw zero, 0x14(a0)
    daddu a0, zero, zero
L003CC76C:
    sll v0, a0, 3
    addu v1, s1, v0
    addiu a0, a0, 0x1
    sw zero, 0x1C(v1)
    slti v0, a0, 0x7
    bnez v0, L003CC76C
    sw zero, 0x20(v1)
    jal func_00168CE0
    daddu a0, s1, zero
    lw s0, 0x344(v0)
    daddu s2, v0, zero
    jal Message_MsgGetHorzVelocity_MakeSharedPtr
    addiu a0, sp, 0xA0
    lw v1, 0xA0(sp)
    lw v0, 0xA4(sp)
    sw v1, 0x90(sp)
    beqz v0, L003CC7C4
    sw v0, 0x94(sp)
    lw v1, 0x94(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003CC7C4:
    lui a1, 0x7F
    addiu a0, s2, 0x20
    addiu a1, a1, 0x2A90
    addiu a2, zero, 0xBC
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x90
    lw s3, 0x94(sp)
    beql s3, zero, L003CC830
    lw v0, 0xA0(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CC82C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CC82C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003CC82C:
    lw v0, 0xA0(sp)
L003CC830:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x60
    sw v1, 0x6C(sp)
    jal func_001F9760
    addiu a1, v0, 0x10
    jal func_001F93A0
    addiu a0, sp, 0x60
    lw s3, 0xA4(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mov.s $f21, $f0
    beqz s3, L003CC8A8
    sw v0, 0x6C(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CC8A8
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CC8A8
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003CC8A8:
    jal Message_MsgGetMaxSpeed_MakeSharedPtr
    addiu a0, sp, 0x98
    lw v1, 0x98(sp)
    lw v0, 0x9C(sp)
    sw v1, 0x88(sp)
    beqz v0, L003CC8D4
    sw v0, 0x8C(sp)
    lw v1, 0x8C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003CC8D4:
    lui a1, 0x7F
    addiu a0, s2, 0x20
    addiu a1, a1, 0x2A90
    addiu a2, zero, 0xC6
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x88
    lw s3, 0x8C(sp)
    beql s3, zero, L003CC940
    lw v0, 0x98(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CC93C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CC93C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003CC93C:
    lw v0, 0x98(sp)
L003CC940:
    lw s3, 0x9C(sp)
    beqz s3, L003CC98C
    lwc1 $f20, 0x14(v0)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CC98C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L003CC98C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L003CC98C:
    c.le.s $f20, $f21
    bc1fl L003CC9A0
    addiu a0, sp, 0x80
    mov.s $f20, $f21
    addiu a0, sp, 0x80
L003CC9A0:
    jal Message_MsgChaosEnergyLevel_MakeSharedPtr
    addiu a1, sp, 0xAC
    lw v1, 0x80(sp)
    lw v0, 0x84(sp)
    sw v1, 0x78(sp)
    beqz v0, L003CC9CC
    sw v0, 0x7C(sp)
    lw v1, 0x7C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003CC9CC:
    lui a1, 0x7F
    addiu a0, s2, 0x20
    daddu a3, s0, zero
    addiu a1, a1, 0x2A90
    addiu a2, zero, 0xCE
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x78
    lw s0, 0x7C(sp)
    beql s0, zero, L003CCA38
    lw s0, 0x84(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003CCA34
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003CCA34
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003CCA34:
    lw s0, 0x84(sp)
L003CCA38:
    beqz s0, L003CCA80
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003CCA80
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L003CCA80
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003CCA80:
    mtc1 zero, $f3
    nop
    c.le.s $f20, $f3
    bc1f L003CCA9C
    nop
    b L003CCAE0
    lw a1, 0xAC(sp)
L003CCA9C:
    nop
    nop
    div.s $f1, $f21, $f20
    lui v1, 0x3F80
    mtc1 v1, $f0
    nop
    c.lt.s $f0, $f1
    bc1fl L003CCAC0
    mov.s $f0, $f1
L003CCAC0:
    mtc1 zero, $f3
    nop
    c.le.s $f3, $f0
    bc1tl L003CCADC
    mov.s $f3, $f0
    b L003CCADC
    nop
L003CCADC:
    lw a1, 0xAC(sp)
L003CCAE0:
    lui a0, 0x76
    lui v1, 0x76
    addiu a0, a0, 0x1DA0
    addiu v1, v1, 0x1DB0
    sll a1, a1, 2
    addu a0, a0, a1
    addu v1, v1, a1
    lwc1 $f2, 0x0(a0)
    lwc1 $f1, 0x0(v1)
    mtc1 zero, $f0
    nop
    adda.s $f0, $f2
    sub.s $f0, $f1, $f2
    madd.s $f0, $f3, $f0
    swc1 $f0, 0x18(s1)
    ld ra, 0x50(sp)
    lwc1 $f21, 0x4(sp)
    lq s3, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on
/* CSonicFovAnimPlugin_vfunc00 was func_003CC740 (address 0x003CC740); evidence: analysis/naming/names.csv */
