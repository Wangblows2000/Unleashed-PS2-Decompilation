/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00164070(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F94C0(void);
extern "C" void func_00266320(void);
extern "C" void Message_MsgGet2DPathPNT_MakeSharedPtr(void);
extern "C" void func_00328A90(void);
extern "C" void func_00517E30(void);
#pragma schedule off
extern "C" asm void CSonicHorizonCamera_vfunc04(void) {
    addiu sp, sp, -0x1D0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_00164070
    daddu s0, a0, zero
    lw a0, -0x5028(gp)
    daddu s2, v0, zero
    daddu a1, zero, zero
    jal func_001ED790
    daddu a2, zero, zero
    daddu s3, v0, zero
    lw s1, 0x344(s2)
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1AC(sp)
    lui v0, 0x85
    sw zero, 0x180(sp)
    addiu v0, v0, 0x2918
    sw v0, 0x18C(sp)
    addiu v0, sp, 0x1A0
    beqz s3, L00328E40
    sw v0, 0x190(sp)
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0xB4(t9)
    jalr ra, t9
    addiu a1, sp, 0x180
L00328E40:
    lw a2, 0x190(sp)
    addiu a0, sp, 0xE0
    jal func_000DB420
    addiu a1, sp, 0x1A0
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    jal func_001F94C0
    sw v0, 0x17C(sp)
    lui v0, 0x85
    sw zero, 0x150(sp)
    addiu v0, v0, 0x998
    sw v0, 0x15C(sp)
    addiu v0, sp, 0x170
    beqz s3, L00328E98
    sw v0, 0x160(sp)
    lw t9, 0x1C(s3)
    daddu a0, s3, zero
    lw t9, 0xB8(t9)
    jalr ra, t9
    addiu a1, sp, 0x150
L00328E98:
    lw a2, 0x160(sp)
    addiu a0, sp, 0xD0
    jal func_000DB420
    addiu a1, sp, 0x170
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1CC
    sw v0, 0xDC(sp)
    addiu a2, s0, 0xA0
    addiu a3, s0, 0xB0
    jal Message_MsgGet2DPathPNT_MakeSharedPtr
    addiu t0, s0, 0xC0
    lw v1, 0x1C0(sp)
    lw v0, 0x1C4(sp)
    sw v1, 0x1B8(sp)
    beqz v0, L00328EF0
    sw v0, 0x1BC(sp)
    lw v1, 0x1BC(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00328EF0:
    lui a1, 0x7D
    daddu a3, s1, zero
    addiu a0, s2, 0x20
    addiu a1, a1, 0x4820
    addiu a2, zero, 0x90
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x1B8
    lw s1, 0x1BC(sp)
    beql s1, zero, L00328F5C
    lw s1, 0x1C4(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00328F58
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00328F58
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00328F58:
    lw s1, 0x1C4(sp)
L00328F5C:
    beql s1, zero, L00328FA8
    addiu a0, s0, 0x90
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00328FA4
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00328FA4
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00328FA4:
    addiu a0, s0, 0x90
L00328FA8:
    jal func_001F94C0
    nop
    sw zero, 0xD0(s0)
    lui v0, 0x3F80
    sw v0, 0xD4(s0)
    addiu a0, sp, 0xC0
    addiu a1, s0, 0xF0
    addiu a2, sp, 0x1A0
    jal func_000DB420
    sw zero, 0xD8(s0)
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0xE0
    sw v0, 0xCC(sp)
    jal func_000DB420
    addiu a2, sp, 0x170
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x14C
    sw v0, 0xBC(sp)
    jal func_00517E30
    sw v0, 0xAC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x164
    jal func_00517E30
    sw v0, 0x9C(sp)
    addiu a0, sp, 0x140
    addiu a1, sp, 0xA0
    jal func_000ED2F0
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x140
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    jal func_00328A90
    sw zero, 0x144(sp)
    addiu a0, sp, 0x70
    addiu a1, s0, 0x80
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    daddu a1, s2, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0xF0
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    jal func_00266320
    sw zero, 0x88(s0)
    lw a0, 0xF4(sp)
    addiu v1, zero, 0xB
    bnel a0, v1, L003290CC
    lui v1, 0x4118
    lwc1 $f0, 0x100(sp)
    swc1 $f0, 0x5C(s0)
    lwc1 $f2, 0x104(sp)
    lwc1 $f1, 0x108(sp)
    lwc1 $f0, 0x10C(sp)
    swc1 $f2, 0x60(s0)
    swc1 $f1, 0x64(s0)
    swc1 $f0, 0x68(s0)
    lwc1 $f0, 0x110(sp)
    swc1 $f0, 0x6C(s0)
    lwc1 $f0, 0x114(sp)
    swc1 $f0, 0x70(s0)
    lwc1 $f0, 0x118(sp)
    b L0032910C
    swc1 $f0, 0x74(s0)
L003290CC:
    sw zero, 0x58(sp)
    sw v1, 0x54(sp)
    lwc1 $f2, -0x7EC0(gp)
    sw zero, 0x5C(sp)
    lwc1 $f1, -0x7EB0(gp)
    lwc1 $f5, 0x54(sp)
    sw zero, 0x5C(s0)
    lwc1 $f4, 0x58(sp)
    lwc1 $f3, 0x5C(sp)
    swc1 $f5, 0x60(s0)
    swc1 $f4, 0x64(s0)
    swc1 $f3, 0x68(s0)
    swc1 $f2, 0x6C(s0)
    lwc1 $f0, -0x7EF8(gp)
    swc1 $f1, 0x70(s0)
    swc1 $f0, 0x74(s0)
L0032910C:
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5D40
    addiu v1, v1, -0x59D0
    sw a0, 0x11C(sp)
    sw a0, 0x14C(sp)
    sw v1, 0x15C(sp)
    sw v1, 0x18C(sp)
    sw a0, 0x17C(sp)
    sw a0, 0x1AC(sp)
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1D0
}
#pragma schedule on
/* CSonicHorizonCamera_vfunc04 was func_00328DC0 (address 0x00328DC0); evidence: analysis/naming/names.csv */
