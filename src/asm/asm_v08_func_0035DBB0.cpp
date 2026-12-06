/* ASM FALLBACK: large function (over 1500 bytes); no C attempt made in this session, asm used under the fallback policy */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_0010BB70(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void Message_MsgGetPosition_MakeSharedPtr(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F96E0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA620(void);
extern "C" void func_001FD0F0(void);
extern "C" void func_001FE260(void);
extern "C" void func_00201C00(void);
extern "C" void func_0035E360(void);
extern "C" void func_005189C0(void);
extern "C" void func_0059AC00(void);
#pragma schedule off
extern "C" asm void func_0035DBB0(void) {
    addiu sp, sp, -0x1D0
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    daddu s6, a3, zero
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    addiu a0, sp, 0x180
    swc1 $f22, 0x8(sp)
    daddu s0, a2, zero
    swc1 $f21, 0x4(sp)
    jal func_00109CA0
    swc1 $f20, 0x0(sp)
    jal func_00109CA0
    addiu a0, sp, 0x170
    jal func_0035E360
    daddu a0, s3, zero
    lwc1 $f1, 0x10(s3)
    lw v0, 0x24(s3)
    lwc1 $f0, 0xC(s3)
    sw zero, 0x20(v0)
    swc1 $f1, 0x24(v0)
    sw zero, 0x28(v0)
    sw zero, 0x2C(v0)
    lw v0, 0x24(s3)
    sw zero, 0x30(v0)
    swc1 $f0, 0x34(v0)
    sw zero, 0x38(v0)
    sw zero, 0x3C(v0)
    lwc1 $f12, 0x8(s3)
    jal func_0059AC00
    lw a0, 0x24(s3)
    lw a0, 0x28(s3)
    jal func_001FE260
    daddu a1, s0, zero
    lw a0, 0x28(s3)
    addiu a1, sp, 0x180
    jal func_001FD0F0
    daddu a2, zero, zero
    lw v0, 0x180(sp)
    beql v0, zero, L0035E144
    lw v0, 0x178(sp)
    lwc1 $f12, 0x4(s3)
    mtc1 zero, $f0
    nop
    c.le.s $f12, $f0
    bc1tl L0035DCA8
    lw v0, 0x18(s3)
    jal func_0059AC00
    lw a0, 0x24(s3)
    lw a0, 0x28(s3)
    addiu a1, sp, 0x170
    jal func_001FD0F0
    daddu a2, zero, zero
    lw v0, 0x18(s3)
L0035DCA8:
    lui v1, 0x42C8
    mtc1 v1, $f21
    bgez v0, L0035DCC0
    sra a0, v0, 1
    addiu v0, v0, 0x1
    sra a0, v0, 1
L0035DCC0:
    jal func_005189C0
    nop
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    jal func_001F94C0
    sw v0, 0x15C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x14C(sp)
    lui a2, 0x88
    addiu a0, sp, 0x130
    daddu a1, s0, zero
    jal func_001FA620
    addiu a2, a2, 0xF30
    daddu a1, s0, zero
    jal func_001F9D00
    addiu a0, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x11C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x10C(sp)
    addiu a0, sp, 0x168
    jal Message_MsgGetPosition_MakeSharedPtr
    addiu a1, sp, 0x150
    lw s4, 0x188(sp)
    daddu s0, zero, zero
    b L0035DF90
    addiu fp, sp, 0x184
L0035DD58:
    dsra32 v0, v0, 0
    jal func_00201C00
    lw a0, 0x8(v0)
    daddu s1, v0, zero
    jal func_0010BB70
    daddu a0, s1, zero
    beql s6, v0, L0035DF88
    dsll32 v0, s4, 0
    lw v1, 0x168(sp)
    lw v0, 0x16C(sp)
    sw v1, 0x160(sp)
    beqz v0, L0035DD9C
    sw v0, 0x164(sp)
    lw v1, 0x164(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0035DD9C:
    jal func_0010BB70
    daddu a0, s1, zero
    lui a1, 0x7F
    daddu a3, v0, zero
    daddu a0, s2, zero
    addiu a1, a1, -0x6110
    addiu a2, zero, 0x81
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x160
    lw s5, 0x164(sp)
    beql s5, zero, L0035DE10
    addiu a0, sp, 0xF0
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L0035DE0C
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L0035DE0C
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L0035DE0C:
    addiu a0, sp, 0xF0
L0035DE10:
    addiu a1, sp, 0x150
    jal func_000ED2F0
    addiu a2, sp, 0x120
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x140
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    sw v0, 0xEC(sp)
    jal Vec3_Normalize
    sw v0, 0xFC(sp)
    addiu a0, sp, 0x140
    jal func_001F96E0
    addiu a1, sp, 0x130
    c.lt.s $f0, $f20
    bc1t L0035DF84
    nop
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    sub.s $f22, $f1, $f0
    c.lt.s $f22, $f21
    bc1f L0035DF84
    nop
    lw s5, 0x178(sp)
    b L0035DEB0
    addiu s7, sp, 0x174
L0035DE84:
    dsra32 v0, v0, 0
    jal func_00201C00
    lw a0, 0x8(v0)
    bnel s1, v0, L0035DEA8
    dsll32 v0, s5, 0
    lui v0, 0x4120
    mtc1 v0, $f0
    b L0035DEC8
    add.s $f22, $f22, $f0
L0035DEA8:
    dsra32 v0, v0, 0
    lw s5, 0x4(v0)
L0035DEB0:
    dsll32 v1, s5, 0
    dsll32 v0, s7, 0
    dsra32 v1, v1, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L0035DE84
    dsll32 v0, s5, 0
L0035DEC8:
    lw v1, 0x0(s3)
    addiu v0, zero, 0x1
    bne v1, v0, L0035DF54
    nop
    jal func_0010BB70
    daddu a0, s1, zero
    b L0035DF14
    daddu a0, zero, zero
L0035DEE8:
    addu v1, s3, v1
    lw v1, 0x40(v1)
    bnel v1, v0, L0035DF14
    addiu a0, a0, 0x1
    addiu v0, zero, 0x8
    subu v0, v0, a0
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    b L0035DF20
    add.s $f22, $f22, $f0
L0035DF14:
    slti v1, a0, 0x8
    bnel v1, zero, L0035DEE8
    sll v1, a0, 2
L0035DF20:
    c.lt.s $f22, $f21
    bc1f L0035DF84
    nop
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x110
    addiu a2, sp, 0x150
    daddu s0, s1, zero
    jal func_000DB420
    mov.s $f21, $f22
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0035DF84
    sw v0, 0xDC(sp)
L0035DF54:
    c.lt.s $f22, $f21
    bc1f L0035DF84
    nop
    addiu a0, sp, 0xC0
    addiu a1, sp, 0x110
    addiu a2, sp, 0x150
    daddu s0, s1, zero
    jal func_000DB420
    mov.s $f21, $f22
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
L0035DF84:
    dsll32 v0, s4, 0
L0035DF88:
    dsra32 v0, v0, 0
    lw s4, 0x4(v0)
L0035DF90:
    dsll32 v1, s4, 0
    dsll32 v0, fp, 0
    dsra32 v1, v1, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L0035DD58
    dsll32 v0, s4, 0
    beql s0, zero, L0035E0D8
    lw s0, 0x16C(sp)
    addiu a0, sp, 0xB0
    addiu a1, s3, 0x30
    addiu a2, sp, 0x110
    jal func_000DB420
    sw s0, 0x20(s3)
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0xBC(sp)
    lw v1, 0x0(s3)
    bnel v1, v0, L0035E010
    lw a0, 0x20(s3)
    addiu a0, zero, 0x7
L0035DFE4:
    sll v0, a0, 2
    addu v1, s3, v0
    addiu a0, a0, -0x1
    lw v0, 0x3C(v1)
    sw v0, 0x40(v1)
    bgtz a0, L0035DFE4
    nop
    jal func_0010BB70
    lw a0, 0x20(s3)
    b L0035E01C
    sw v0, 0x40(s3)
L0035E010:
    jal func_0010BB70
    nop
    sw v0, 0x40(s3)
L0035E01C:
    lw s0, 0x16C(sp)
    beql s0, zero, L0035E06C
    addiu v0, sp, 0x174
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0035E068
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0035E068
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0035E068:
    addiu v0, sp, 0x174
L0035E06C:
    lui v1, 0x85
    sw v0, 0x1B4(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0x178(sp)
    addiu a0, sp, 0x1BC
    sw v1, 0x10C(sp)
    addiu a1, sp, 0x170
    sw v1, 0x11C(sp)
    addiu a2, sp, 0x1B8
    sw v1, 0x12C(sp)
    addiu a3, sp, 0x1B4
    sw v1, 0x13C(sp)
    sw v1, 0x14C(sp)
    sw v1, 0x15C(sp)
    jal func_00109B10
    sw v0, 0x1B8(sp)
    lw v0, 0x188(sp)
    addiu v1, sp, 0x184
    sw v1, 0x1A8(sp)
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x180
    addiu a2, sp, 0x1AC
    sw v0, 0x1AC(sp)
    jal func_00109B10
    addiu a3, sp, 0x1A8
    b L0035E18C
    addiu v0, zero, 0x1
L0035E0D8:
    beqz s0, L0035E120
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0035E120
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0035E120
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0035E120:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
    lw v0, 0x178(sp)
L0035E144:
    addiu v1, sp, 0x174
    sw v1, 0x19C(sp)
    addiu a0, sp, 0x1A4
    addiu a1, sp, 0x170
    addiu a2, sp, 0x1A0
    sw v0, 0x1A0(sp)
    jal func_00109B10
    addiu a3, sp, 0x19C
    lw v0, 0x188(sp)
    addiu v1, sp, 0x184
    sw v1, 0x190(sp)
    addiu a0, sp, 0x198
    addiu a1, sp, 0x180
    addiu a2, sp, 0x194
    sw v0, 0x194(sp)
    jal func_00109B10
    addiu a3, sp, 0x190
    daddu v0, zero, zero
L0035E18C:
    ld ra, 0xA0(sp)
    lwc1 $f22, 0x8(sp)
    lq fp, 0x90(sp)
    lwc1 $f21, 0x4(sp)
    lq s7, 0x80(sp)
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1D0
}
#pragma schedule on

