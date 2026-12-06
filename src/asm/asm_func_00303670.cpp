/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00164070(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_002A9E70(void);
extern "C" void Message_MsgGetCameraTargetPosition_MakeSharedPtr(void);
extern "C" void Message_MsgGetFrontDirection_MakeSharedPtr(void);
#pragma schedule off
extern "C" asm void func_00303670(void) {
    addiu sp, sp, -0x160
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a2, zero
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    daddu s1, a1, zero
    jal func_00164070
    sq s0, 0x0(sp)
    lw s0, 0x344(v0)
    daddu s3, v0, zero
    addiu a0, sp, 0x130
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x158
    jal Message_MsgGetCameraTargetPosition_MakeSharedPtr
    addiu a1, sp, 0x130
    lw v1, 0x158(sp)
    lw v0, 0x15C(sp)
    sw v1, 0x150(sp)
    beqz v0, L003036EC
    sw v0, 0x154(sp)
    lw v1, 0x154(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003036EC:
    lui a1, 0x7D
    addiu a0, s3, 0x20
    addiu a1, a1, 0x2280
    addiu a2, zero, 0x588
    daddu a3, s0, zero
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x150
    lw s4, 0x154(sp)
    beql s4, zero, L00303758
    lw s4, 0x15C(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00303754
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L00303754
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00303754:
    lw s4, 0x15C(sp)
L00303758:
    beqz s4, L003037A0
    nop
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L003037A0
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L003037A0
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L003037A0:
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x12C(sp)
    addiu a0, sp, 0x148
    jal Message_MsgGetFrontDirection_MakeSharedPtr
    addiu a1, sp, 0x120
    lw v1, 0x148(sp)
    lw v0, 0x14C(sp)
    sw v1, 0x140(sp)
    beqz v0, L003037E4
    sw v0, 0x144(sp)
    lw v1, 0x144(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L003037E4:
    lui a1, 0x7D
    addiu a0, s3, 0x20
    daddu a3, s0, zero
    addiu a1, a1, 0x2280
    addiu a2, zero, 0x58C
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x140
    lw s0, 0x144(sp)
    beql s0, zero, L00303850
    lw s0, 0x14C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0030384C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0030384C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0030384C:
    lw s0, 0x14C(sp)
L00303850:
    beql s0, zero, L0030389C
    sw zero, 0xA0(s2)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00303898
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00303898
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00303898:
    sw zero, 0xA0(s2)
L0030389C:
    lui v0, 0x3F80
    sw v0, 0xA4(s2)
    addiu a0, s2, 0xB0
    jal func_001F94C0
    sw zero, 0xA8(s2)
    lwc1 $f0, 0x134(sp)
    addiu a0, s2, 0xD0
    swc1 $f0, 0xC0(s2)
    sw zero, 0xC4(s2)
    sb zero, 0xE0(s2)
    jal func_001F94C0
    sw zero, 0xE4(s2)
    addiu a0, sp, 0xF0
    addiu a1, s2, 0x90
    jal func_000DB420
    addiu a2, sp, 0x130
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    sb zero, 0xE8(s2)
    lwc1 $f12, -0x6638(gp)
    jal func_0016F6D0
    addiu a1, sp, 0x120
    addiu a0, sp, 0xD0
    addiu a1, s2, 0x90
    jal func_000ED2F0
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xC0
    sw v0, 0xCC(sp)
    lwc1 $f12, -0x6674(gp)
    lui v0, 0x3F80
    sw zero, 0xC0(sp)
    sw v0, 0xC4(sp)
    jal func_0016F6D0
    sw zero, 0xC8(sp)
    addiu a0, sp, 0x110
    addiu a1, sp, 0xD0
    jal func_000ED300
    addiu a2, sp, 0xB0
    lui v0, 0x85
    daddu a1, s1, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xA0
    sw v0, 0xBC(sp)
    addiu a2, sp, 0x110
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    jal func_000DB420
    sw v0, 0xEC(sp)
    lwc1 $f1, -0x6674(gp)
    lui v1, 0x85
    lwc1 $f0, -0x6670(gp)
    addiu v1, v1, -0x5D40
    lui v0, 0x3F80
    sw v1, 0xAC(sp)
    sw v1, 0x9C(sp)
    addiu a0, sp, 0x80
    sub.s $f12, $f1, $f0
    sw v0, 0x94(sp)
    addiu a1, sp, 0x90
    sw zero, 0x90(sp)
    jal func_0016F6D0
    sw zero, 0x98(sp)
    addiu a0, sp, 0x100
    addiu a1, s2, 0x90
    jal func_000ED300
    addiu a2, sp, 0x80
    lui v0, 0x85
    daddu a1, s5, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x70
    sw v0, 0x8C(sp)
    addiu a2, sp, 0x100
    jal func_000DB420
    sw v0, 0x9C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    jal func_002A9E70
    lw a0, 0x80(s2)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x10C(sp)
    sw v1, 0x11C(sp)
    sw v1, 0x12C(sp)
    sw v1, 0x13C(sp)
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x160
}
#pragma schedule on

