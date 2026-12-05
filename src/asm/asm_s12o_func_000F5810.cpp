/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000F60E0(void);
extern "C" void func_000F68F0(void);
extern "C" void func_00161D50(void);
extern "C" void func_001620C0(void);
extern "C" void func_00164710(void);
extern "C" void func_001688A0(void);
extern "C" void func_001F9EC0(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001FA0B0(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_00517E30(void);
#pragma schedule off
extern "C" asm void func_000F5810(void) {
    addiu sp, sp, -0xD0
    addiu v0, zero, -0x1
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f0, 0xD8(a0)
    mov.s $f20, $f12
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f20
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    sw v1, 0xD8(a0)
    lw v1, 0x1E8(a0)
    beq v1, v0, L000F5900
    daddu s1, a0, zero
    sw v1, 0x1E4(s1)
    sw v0, 0x1E8(s1)
    lui v1, 0x75
    lw v0, 0xA8(s1)
    addiu v1, v1, 0x4A10
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    sw v0, 0xA8(s1)
    lw a1, 0x1E4(s1)
    sll v0, v0, 2
    sll a1, a1, 3
    addu v1, v1, a1
    addu v0, v0, v1
    lw a1, 0x0(v0)
    jal func_000DCC90
    addiu a0, sp, 0xB8
    lwc1 $f12, 0x1EC(s1)
    addiu a0, sp, 0xB0
    addiu a1, s1, 0x4C
    jal func_001620C0
    addiu a2, sp, 0xB8
    lw s0, 0xB4(sp)
    beql s0, zero, L000F58F8
    addiu a0, sp, 0xB8
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L000F58F4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L000F58F4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L000F58F4:
    addiu a0, sp, 0xB8
L000F58F8:
    jal func_000D2760
    addiu a1, zero, -0x1
L000F5900:
    sw zero, 0x198(s1)
    addiu a0, s1, 0x4C
    sw zero, 0x194(s1)
    sw zero, 0x190(s1)
    sw zero, 0x1A4(s1)
    sw zero, 0x1A0(s1)
    sw zero, 0x19C(s1)
    sw zero, 0x1B0(s1)
    sw zero, 0x1AC(s1)
    sw zero, 0x1A8(s1)
    lw v0, 0x170(s1)
    sw v0, 0x1B4(s1)
    sw zero, 0x1D4(s1)
    sw zero, 0x1D8(s1)
    sw zero, 0x1D0(s1)
    sw zero, 0x1C4(s1)
    sw zero, 0x1C8(s1)
    sw zero, 0x1DC(s1)
    jal func_00164710
    sw zero, 0x1E0(s1)
    bnel v0, zero, L000F598C
    lwc1 $f2, 0x14C(s1)
    sw zero, 0xC8(sp)
    addiu a0, s1, 0x4C
    swc1 $f20, 0xC8(sp)
    sw zero, 0xCC(sp)
    lw v0, 0xD8(s1)
    addiu a1, sp, 0xC8
    jal func_00161D50
    sw v0, 0xCC(sp)
    ld a1, 0xC8(sp)
    jal func_001688A0
    addiu a0, s1, 0xE0
    b L000F5A14
    lwc1 $f1, 0x190(s1)
L000F598C:
    lwc1 $f1, 0x150(s1)
    lwc1 $f0, 0x154(s1)
    swc1 $f2, 0x190(s1)
    swc1 $f1, 0x194(s1)
    swc1 $f0, 0x198(s1)
    lwc1 $f2, 0x158(s1)
    lwc1 $f1, 0x15C(s1)
    lwc1 $f0, 0x160(s1)
    swc1 $f2, 0x19C(s1)
    swc1 $f1, 0x1A0(s1)
    swc1 $f0, 0x1A4(s1)
    lwc1 $f2, 0x164(s1)
    lwc1 $f1, 0x168(s1)
    lwc1 $f0, 0x16C(s1)
    swc1 $f2, 0x1A8(s1)
    swc1 $f1, 0x1AC(s1)
    swc1 $f0, 0x1B0(s1)
    lw v0, 0x170(s1)
    sw v0, 0x1B4(s1)
    lwc1 $f2, 0x174(s1)
    lwc1 $f1, 0x178(s1)
    lwc1 $f0, 0x17C(s1)
    swc1 $f2, 0x1B8(s1)
    swc1 $f1, 0x1BC(s1)
    swc1 $f0, 0x1C0(s1)
    lwc1 $f2, 0x180(s1)
    lwc1 $f1, 0x184(s1)
    lwc1 $f0, 0x188(s1)
    swc1 $f2, 0x1C4(s1)
    swc1 $f1, 0x1C8(s1)
    swc1 $f0, 0x1CC(s1)
    lwc1 $f0, 0x18C(s1)
    swc1 $f0, 0x1D0(s1)
    lwc1 $f1, 0x190(s1)
L000F5A14:
    addiu v0, zero, 0x1
    lwc1 $f0, 0x1D4(s1)
    div.s $f0, $f1, $f0
    swc1 $f0, 0x190(s1)
    lwc1 $f1, 0x194(s1)
    lwc1 $f0, 0x1D4(s1)
    div.s $f0, $f1, $f0
    swc1 $f0, 0x194(s1)
    lwc1 $f1, 0x198(s1)
    lwc1 $f0, 0x1D4(s1)
    div.s $f0, $f1, $f0
    swc1 $f0, 0x198(s1)
    lwc1 $f1, 0x19C(s1)
    lwc1 $f0, 0x1D4(s1)
    div.s $f0, $f1, $f0
    swc1 $f0, 0x19C(s1)
    lwc1 $f1, 0x1A0(s1)
    lwc1 $f0, 0x1D4(s1)
    div.s $f0, $f1, $f0
    swc1 $f0, 0x1A0(s1)
    lwc1 $f1, 0x1A4(s1)
    lwc1 $f0, 0x1D4(s1)
    div.s $f0, $f1, $f0
    swc1 $f0, 0x1A4(s1)
    lwc1 $f1, 0x1A8(s1)
    lwc1 $f0, 0x1D4(s1)
    div.s $f0, $f1, $f0
    swc1 $f0, 0x1A8(s1)
    lwc1 $f1, 0x1AC(s1)
    lwc1 $f0, 0x1D4(s1)
    div.s $f0, $f1, $f0
    swc1 $f0, 0x1AC(s1)
    lwc1 $f1, 0x1B0(s1)
    lwc1 $f0, 0x1D4(s1)
    div.s $f0, $f1, $f0
    nop
    swc1 $f0, 0x1B0(s1)
    lw v1, 0x1F0(s1)
    bnel v1, v0, L000F5B78
    lw v1, 0x1F0(s1)
    lw v0, 0x1D8(s1)
    slti v0, v0, 0x2
    bnez v0, L000F5B74
    nop
    lui a1, 0x7C
    addiu a0, sp, 0x70
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x1A8
    jal func_00517E30
    sw v0, 0x5C(sp)
    addiu a0, sp, 0x70
    jal func_001FA0B0
    addiu a1, sp, 0x50
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    lw a1, 0x1C8(s1)
    jal func_001F9F50
    addiu a0, sp, 0x70
    lw a1, 0x1C4(s1)
    jal func_001F9EC0
    addiu a0, sp, 0x70
    lwc1 $f0, 0x1D0(s1)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x60
    addiu a1, sp, 0x70
    addiu a2, sp, 0x40
    neg.s $f0, $f0
    sw v0, 0x4C(sp)
    swc1 $f0, 0x48(sp)
    sw zero, 0x40(sp)
    jal func_001FA590
    sw zero, 0x44(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f0, 0x60(sp)
    sw v0, 0x4C(sp)
    swc1 $f0, 0x190(s1)
    lwc1 $f0, 0x64(sp)
    swc1 $f0, 0x194(s1)
    lwc1 $f0, 0x68(sp)
    swc1 $f0, 0x198(s1)
    sw v0, 0x6C(sp)
L000F5B74:
    lw v1, 0x1F0(s1)
L000F5B78:
    addiu v0, zero, 0x1
    bnel v1, v0, L000F5B9C
    lwc1 $f1, 0x1E0(s1)
    lw v0, 0x1D8(s1)
    slti at, v0, 0x2
    beqz at, L000F5B98
    nop
    sw zero, 0x1F0(s1)
L000F5B98:
    lwc1 $f1, 0x1E0(s1)
L000F5B9C:
    lui v0, 0x3F80
    mtc1 v0, $f0
    mtc1 zero, $f3
    sub.s $f0, $f0, $f1
    c.le.s $f3, $f0
    bc1tl L000F5BB8
    mov.s $f3, $f0
L000F5BB8:
    lwc1 $f2, -0x757C(gp)
    daddu a0, s1, zero
    lwc1 $f0, -0x7ED4(gp)
    addiu a1, s1, 0x190
    lwc1 $f1, 0x1DC(s1)
    cvt.s.w $f2, $f2
    mul.s $f2, $f0, $f2
    mtc1 zero, $f0
    nop
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x1DC(s1)
    lwc1 $f1, 0x1E0(s1)
    lwc1 $f0, -0x7ED0(gp)
    add.s $f1, $f1, $f3
    swc1 $f1, 0x1E0(s1)
    lwc1 $f2, 0x1DC(s1)
    lwc1 $f1, 0x1E0(s1)
    div.s $f1, $f2, $f1
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    jal func_000F68F0
    sw v0, 0x1B4(s1)
    lwc1 $f2, 0x190(s1)
    daddu a0, s1, zero
    lwc1 $f1, 0x194(s1)
    lwc1 $f0, 0x198(s1)
    swc1 $f2, 0x14C(s1)
    swc1 $f1, 0x150(s1)
    swc1 $f0, 0x154(s1)
    lwc1 $f2, 0x19C(s1)
    lwc1 $f1, 0x1A0(s1)
    lwc1 $f0, 0x1A4(s1)
    swc1 $f2, 0x158(s1)
    swc1 $f1, 0x15C(s1)
    swc1 $f0, 0x160(s1)
    lwc1 $f2, 0x1A8(s1)
    lwc1 $f1, 0x1AC(s1)
    lwc1 $f0, 0x1B0(s1)
    swc1 $f2, 0x164(s1)
    swc1 $f1, 0x168(s1)
    swc1 $f0, 0x16C(s1)
    lw v0, 0x1B4(s1)
    sw v0, 0x170(s1)
    lwc1 $f2, 0x1B8(s1)
    lwc1 $f1, 0x1BC(s1)
    lwc1 $f0, 0x1C0(s1)
    swc1 $f2, 0x174(s1)
    swc1 $f1, 0x178(s1)
    swc1 $f0, 0x17C(s1)
    lwc1 $f2, 0x1C4(s1)
    lwc1 $f1, 0x1C8(s1)
    lwc1 $f0, 0x1CC(s1)
    swc1 $f2, 0x180(s1)
    swc1 $f1, 0x184(s1)
    swc1 $f0, 0x188(s1)
    lwc1 $f0, 0x1D0(s1)
    jal func_000F60E0
    swc1 $f0, 0x18C(s1)
    ld ra, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

