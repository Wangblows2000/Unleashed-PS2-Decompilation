/* ASM FALLBACK: C not attempted to completion: 3984-byte function beyond per-size attempt budget */
#include "common.h"
extern "C" void func_001F93C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F9760(void);
extern "C" void func_0053A030(void);
extern "C" void func_00984890(void);
extern "C" void func_00984AF0(void);
extern "C" void func_00984C20(void);
extern "C" void func_00984C30(void);
extern "C" void func_00984E10(void);
extern "C" void func_00985F60(void);
extern "C" void func_00987DA0(void);
extern "C" void func_00995100(void);
extern "C" void func_00995800(void);
#pragma schedule off
extern "C" asm void func_00995D00(void) {
    addiu sp, sp, -0x460
    lui v0, 0x9A
    sd ra, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    daddu s0, a0, zero
    swc1 $f20, 0x0(sp)
    lwc1 $f2, -0x26F0(v0)
    mov.s $f21, $f12
    lui v0, 0x9A
    lwc1 $f1, -0x26EC(v0)
    swc1 $f2, 0x450(sp)
    lui v0, 0x9A
    lwc1 $f0, -0x26E8(v0)
    swc1 $f1, 0x454(sp)
    jal func_00984AF0
    swc1 $f0, 0x458(sp)
    lw v0, 0x1044(s0)
    bltz v0, L00995D5C
    mov.s $f20, $f0
    mtc1 v0, $f0
    b L00995D78
    cvt.s.w $f0, $f0
L00995D5C:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00995D78:
    add.s $f1, $f0, $f21
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L00995DA8
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L00995DC0
    sw v1, 0x1044(s0)
    sub.s $f0, $f1, $f0
L00995DA8:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    sw v1, 0x1044(s0)
L00995DC0:
    lw v0, 0x1104(s0)
    beql v0, zero, L00995DFC
    lw v1, 0x11F0(s0)
    addiu v1, zero, 0x1
    lui v0, 0x4561
    sw v1, 0x1224(s0)
    daddu a0, s0, zero
    sw v0, 0x1244(s0)
    addiu a1, zero, 0x5
    addiu a2, zero, 0x9
    jal func_00987DA0
    sw zero, 0x1104(s0)
    b L00996C7C
    ld ra, 0x20(sp)
    lw v1, 0x11F0(s0)
L00995DFC:
    lw v0, 0x1044(s0)
    sll v1, v1, 2
    addu v1, v1, sp
    bltz v0, L00995E1C
    lwc1 $f1, 0x450(v1)
    mtc1 v0, $f0
    b L00995E38
    cvt.s.w $f0, $f0
L00995E1C:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00995E38:
    c.le.s $f0, $f1
    bc1tl L00995E5C
    lui v0, 0x4170
    daddu a0, s0, zero
    jal func_00995800
    mov.s $f12, $f21
    bnez v0, L00996C78
    nop
    lui v0, 0x4170
L00995E5C:
    mtc1 v0, $f0
    nop
    c.le.s $f20, $f0
    bc1tl L00996248
    daddu a0, s0, zero
    addiu v1, sp, 0x280
    beqz v1, L00995E98
    addiu v0, zero, 0x120
L00995E7C:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L00995E7C
    nop
L00995E98:
    lui v0, 0x9A
    lui v1, 0x9A
    lwc1 $f0, -0x2938(v0)
    ld a0, -0x2940(v1)
    lui v0, 0x9A
    sd a0, 0x280(sp)
    lwc1 $f2, -0x2930(v0)
    lui v1, 0x9A
    swc1 $f0, 0x288(sp)
    daddu a0, s0, zero
    lwc1 $f1, -0x292C(v1)
    lui v0, 0x9A
    lwc1 $f0, -0x2928(v0)
    swc1 $f2, 0x28C(sp)
    lui v1, 0x9A
    swc1 $f1, 0x290(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2920(v0)
    swc1 $f0, 0x294(sp)
    lui v0, 0x9A
    lwc1 $f0, -0x291C(v0)
    swc1 $f1, 0x298(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2918(v0)
    swc1 $f0, 0x29C(sp)
    lwc1 $f0, -0x2910(v1)
    swc1 $f1, 0x2A0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x290C(v0)
    swc1 $f0, 0x2A4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2908(v1)
    swc1 $f1, 0x2A8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2900(v0)
    swc1 $f0, 0x2AC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28FC(v1)
    swc1 $f1, 0x2B0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28F8(v0)
    swc1 $f0, 0x2B4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28F0(v1)
    swc1 $f1, 0x2B8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28EC(v0)
    swc1 $f0, 0x2BC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28E8(v1)
    swc1 $f1, 0x2C0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28E0(v0)
    swc1 $f0, 0x2C4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28DC(v1)
    swc1 $f1, 0x2C8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28D8(v0)
    swc1 $f0, 0x2CC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28D0(v1)
    swc1 $f1, 0x2D0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28CC(v0)
    swc1 $f0, 0x2D4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28C8(v1)
    swc1 $f1, 0x2D8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28C0(v0)
    swc1 $f0, 0x2DC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28BC(v1)
    swc1 $f1, 0x2E0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28B8(v0)
    swc1 $f0, 0x2E4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28B0(v1)
    swc1 $f1, 0x2E8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28AC(v0)
    swc1 $f0, 0x2EC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28A8(v1)
    swc1 $f1, 0x2F0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28A0(v0)
    swc1 $f0, 0x2F4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x289C(v1)
    swc1 $f1, 0x2F8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2898(v0)
    swc1 $f0, 0x2FC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2890(v1)
    swc1 $f1, 0x300(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x288C(v0)
    swc1 $f0, 0x304(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2888(v1)
    swc1 $f1, 0x308(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2880(v0)
    swc1 $f0, 0x30C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x287C(v1)
    swc1 $f1, 0x310(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2878(v0)
    swc1 $f0, 0x314(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2870(v1)
    swc1 $f1, 0x318(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x286C(v0)
    swc1 $f0, 0x31C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2868(v1)
    swc1 $f1, 0x320(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2860(v0)
    swc1 $f0, 0x324(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x285C(v1)
    swc1 $f1, 0x328(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2858(v0)
    swc1 $f0, 0x32C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2850(v1)
    swc1 $f1, 0x330(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x284C(v0)
    swc1 $f0, 0x334(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2848(v1)
    swc1 $f1, 0x338(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2840(v0)
    swc1 $f0, 0x33C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x283C(v1)
    swc1 $f1, 0x340(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2838(v0)
    swc1 $f0, 0x344(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2830(v1)
    swc1 $f1, 0x348(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x282C(v0)
    swc1 $f0, 0x34C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2828(v1)
    swc1 $f1, 0x350(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2820(v0)
    swc1 $f0, 0x354(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x281C(v1)
    swc1 $f1, 0x358(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2818(v0)
    swc1 $f0, 0x35C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2810(v1)
    swc1 $f1, 0x360(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x280C(v0)
    swc1 $f0, 0x364(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2808(v1)
    swc1 $f1, 0x368(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2800(v0)
    swc1 $f0, 0x36C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27FC(v1)
    swc1 $f1, 0x370(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27F8(v0)
    swc1 $f0, 0x374(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27F0(v1)
    swc1 $f1, 0x378(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27EC(v0)
    swc1 $f0, 0x37C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27E8(v1)
    swc1 $f1, 0x380(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27E0(v0)
    swc1 $f0, 0x384(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27DC(v1)
    swc1 $f1, 0x388(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27D8(v0)
    swc1 $f0, 0x38C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27D0(v1)
    swc1 $f1, 0x390(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27CC(v0)
    swc1 $f0, 0x394(sp)
    lui v0, 0x9A
    lwc1 $f0, -0x27C8(v0)
    swc1 $f1, 0x398(sp)
    swc1 $f0, 0x39C(sp)
    lw v1, 0xCE0(s0)
    sll v0, v1, 1
    sw v1, 0xCE4(s0)
    addu v0, v0, v1
    sll v0, v0, 3
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x28C
    addiu v0, zero, 0x1
    daddu a0, s0, zero
    sw v0, 0xCE0(s0)
    sw zero, 0x99C(s0)
    lw v1, 0xCE0(s0)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 3
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x280
    b L00996C78
    nop
    daddu a0, s0, zero
L00996248:
    jal func_00984E10
    nop
    lw a0, 0x9B0(s0)
    addiu v1, zero, 0x2
    beql a0, v1, L00996C70
    daddu a0, s0, zero
    addiu v1, zero, 0x3
    beq a0, v1, L00996770
    nop
    beql a0, zero, L0099628C
    lw v1, 0x594(s0)
    addiu v1, zero, 0x1
    beq a0, v1, L00996288
    nop
    b L00996C78
    nop
L00996288:
    lw v1, 0x594(s0)
L0099628C:
    lui v0, 0x4040
    mtc1 v0, $f0
    lwc1 $f1, 0x110(v1)
    c.lt.s $f1, $f0
    bc1tl L00996348
    lui v0, 0x4130
    lui v0, 0x4120
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1f L00996344
    nop
    bnel a0, zero, L00996320
    lui v0, 0x40A0
    addiu a0, sp, 0x420
    addiu a1, s0, 0xD50
    jal func_00984890
    addiu a2, s0, 0xD90
    lui v0, 0x87
    addiu a0, sp, 0x410
    addiu v0, v0, -0x390
    addiu a1, s0, 0xD50
    jal func_001F93C0
    sw v0, 0x42C(sp)
    addiu a0, sp, 0x400
    addiu a1, s0, 0xD50
    jal func_00984890
    addiu a2, sp, 0x410
    lui v1, 0x87
    lui v0, 0x41F0
    addiu v1, v1, -0x390
    addiu a0, s0, 0xD50
    mtc1 v0, $f12
    sw v1, 0x40C(sp)
    jal func_001F94D0
    sw v1, 0x41C(sp)
    lui v0, 0x40A0
L00996320:
    lui v1, 0x41A0
    mtc1 v0, $f12
    lui v0, 0x4120
    mtc1 v1, $f13
    mtc1 v0, $f14
    jal func_00984C30
    daddu a0, s0, zero
    b L00996388
    lw t9, 0x1C(s0)
L00996344:
    lui v0, 0x4130
L00996348:
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1t L00996384
    nop
    bnez a0, L00996384
    nop
    lui a2, 0x7C
    addiu a0, sp, 0x270
    addiu a1, s0, 0xD50
    jal func_00984890
    addiu a2, a2, 0x2DD0
    lui v0, 0x87
    addiu v0, v0, -0x390
    sw v0, 0x27C(sp)
L00996384:
    lw t9, 0x1C(s0)
L00996388:
    lw t9, 0x78(t9)
    jalr ra, t9
    daddu a0, s0, zero
    beqz v0, L00996C78
    nop
    addiu v1, sp, 0x150
    beqz v1, L009963C4
    addiu v0, zero, 0x120
L009963A8:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L009963A8
    nop
L009963C4:
    lui v0, 0x9A
    lui v1, 0x9A
    lwc1 $f0, -0x2938(v0)
    ld a0, -0x2940(v1)
    lui v0, 0x9A
    sd a0, 0x150(sp)
    lwc1 $f2, -0x2930(v0)
    lui v1, 0x9A
    swc1 $f0, 0x158(sp)
    daddu a0, s0, zero
    lwc1 $f1, -0x292C(v1)
    lui v0, 0x9A
    lwc1 $f0, -0x2928(v0)
    swc1 $f2, 0x15C(sp)
    lui v1, 0x9A
    swc1 $f1, 0x160(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2920(v0)
    swc1 $f0, 0x164(sp)
    lui v0, 0x9A
    lwc1 $f0, -0x291C(v0)
    swc1 $f1, 0x168(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2918(v0)
    swc1 $f0, 0x16C(sp)
    lwc1 $f0, -0x2910(v1)
    swc1 $f1, 0x170(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x290C(v0)
    swc1 $f0, 0x174(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2908(v1)
    swc1 $f1, 0x178(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2900(v0)
    swc1 $f0, 0x17C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28FC(v1)
    swc1 $f1, 0x180(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28F8(v0)
    swc1 $f0, 0x184(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28F0(v1)
    swc1 $f1, 0x188(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28EC(v0)
    swc1 $f0, 0x18C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28E8(v1)
    swc1 $f1, 0x190(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28E0(v0)
    swc1 $f0, 0x194(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28DC(v1)
    swc1 $f1, 0x198(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28D8(v0)
    swc1 $f0, 0x19C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28D0(v1)
    swc1 $f1, 0x1A0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28CC(v0)
    swc1 $f0, 0x1A4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28C8(v1)
    swc1 $f1, 0x1A8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28C0(v0)
    swc1 $f0, 0x1AC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28BC(v1)
    swc1 $f1, 0x1B0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28B8(v0)
    swc1 $f0, 0x1B4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28B0(v1)
    swc1 $f1, 0x1B8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28AC(v0)
    swc1 $f0, 0x1BC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28A8(v1)
    swc1 $f1, 0x1C0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28A0(v0)
    swc1 $f0, 0x1C4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x289C(v1)
    swc1 $f1, 0x1C8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2898(v0)
    swc1 $f0, 0x1CC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2890(v1)
    swc1 $f1, 0x1D0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x288C(v0)
    swc1 $f0, 0x1D4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2888(v1)
    swc1 $f1, 0x1D8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2880(v0)
    swc1 $f0, 0x1DC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x287C(v1)
    swc1 $f1, 0x1E0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2878(v0)
    swc1 $f0, 0x1E4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2870(v1)
    swc1 $f1, 0x1E8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x286C(v0)
    swc1 $f0, 0x1EC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2868(v1)
    swc1 $f1, 0x1F0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2860(v0)
    swc1 $f0, 0x1F4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x285C(v1)
    swc1 $f1, 0x1F8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2858(v0)
    swc1 $f0, 0x1FC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2850(v1)
    swc1 $f1, 0x200(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x284C(v0)
    swc1 $f0, 0x204(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2848(v1)
    swc1 $f1, 0x208(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2840(v0)
    swc1 $f0, 0x20C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x283C(v1)
    swc1 $f1, 0x210(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2838(v0)
    swc1 $f0, 0x214(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2830(v1)
    swc1 $f1, 0x218(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x282C(v0)
    swc1 $f0, 0x21C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2828(v1)
    swc1 $f1, 0x220(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2820(v0)
    swc1 $f0, 0x224(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x281C(v1)
    swc1 $f1, 0x228(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2818(v0)
    swc1 $f0, 0x22C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2810(v1)
    swc1 $f1, 0x230(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x280C(v0)
    swc1 $f0, 0x234(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2808(v1)
    swc1 $f1, 0x238(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2800(v0)
    swc1 $f0, 0x23C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27FC(v1)
    swc1 $f1, 0x240(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27F8(v0)
    swc1 $f0, 0x244(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27F0(v1)
    swc1 $f1, 0x248(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27EC(v0)
    swc1 $f0, 0x24C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27E8(v1)
    swc1 $f1, 0x250(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27E0(v0)
    swc1 $f0, 0x254(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27DC(v1)
    swc1 $f1, 0x258(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27D8(v0)
    swc1 $f0, 0x25C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27D0(v1)
    swc1 $f1, 0x260(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27CC(v0)
    swc1 $f0, 0x264(sp)
    lui v0, 0x9A
    lwc1 $f0, -0x27C8(v0)
    swc1 $f1, 0x268(sp)
    swc1 $f0, 0x26C(sp)
    lw v1, 0xCE0(s0)
    sll v0, v1, 1
    sw v1, 0xCE4(s0)
    addu v0, v0, v1
    sll v0, v0, 3
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x15C
    addiu v0, zero, 0x2
    daddu a0, s0, zero
    sw v0, 0xCE0(s0)
    sw zero, 0x99C(s0)
    lw v1, 0xCE0(s0)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 3
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x150
    b L00996C78
    nop
L00996770:
    lui v0, 0x87
    addiu a0, sp, 0x440
    addiu v0, v0, -0x390
    addiu a1, s0, 0x1190
    jal func_001F9760
    sw v0, 0x44C(sp)
    jal func_00984AF0
    daddu a0, s0, zero
    mov.s $f20, $f0
    jal func_00984E10
    daddu a0, s0, zero
    addiu a0, sp, 0x430
    addiu a1, sp, 0x440
    jal func_00984C20
    addiu a2, s0, 0x520
    addiu a0, sp, 0x3F0
    jal func_001F93C0
    addiu a1, sp, 0x430
    addiu a0, sp, 0x3E0
    addiu a1, sp, 0x430
    jal func_00984890
    addiu a2, sp, 0x3F0
    lui v1, 0x87
    lui v0, 0x4020
    addiu v1, v1, -0x390
    addiu a0, sp, 0x430
    mtc1 v0, $f12
    sw v1, 0x3EC(sp)
    jal func_001F94D0
    sw v1, 0x3FC(sp)
    lwc1 $f21, 0xD54(s0)
    addiu a0, sp, 0x3D0
    addiu a1, s0, 0xD70
    jal func_00985F60
    addiu a2, sp, 0x430
    addiu a0, sp, 0x3C0
    addiu a1, s0, 0xD50
    jal func_00984890
    addiu a2, sp, 0x3D0
    lui v0, 0x87
    addiu a0, sp, 0x3B0
    addiu v0, v0, -0x390
    addiu a1, s0, 0xD50
    sw v0, 0x3CC(sp)
    sw v0, 0x3DC(sp)
    jal func_001F93C0
    swc1 $f21, 0xD54(s0)
    addiu a0, sp, 0x3A0
    addiu a1, s0, 0xD50
    jal func_00984890
    addiu a2, sp, 0x3B0
    lui v0, 0x87
    addiu v0, v0, -0x390
    sw v0, 0x3AC(sp)
    sw v0, 0x3BC(sp)
    lwc1 $f12, 0xD60(s0)
    jal func_001F94D0
    addiu a0, s0, 0xD50
    lwc1 $f12, -0x7A08(gp)
    lui v1, 0x4080
    lui v0, 0x4120
    mtc1 v1, $f13
    mtc1 v0, $f14
    jal func_00984C30
    daddu a0, s0, zero
    lui v1, 0x4248
    mtc1 v1, $f0
    nop
    c.lt.s $f20, $f0
    bc1f L00996C58
    nop
    addiu v1, sp, 0x30
    beqz v1, L009968B4
    addiu v0, zero, 0x120
L00996898:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L00996898
    nop
L009968B4:
    lui v0, 0x9A
    lui v1, 0x9A
    lwc1 $f0, -0x2938(v0)
    ld a0, -0x2940(v1)
    lui v0, 0x9A
    sd a0, 0x30(sp)
    lwc1 $f2, -0x2930(v0)
    lui v1, 0x9A
    swc1 $f0, 0x38(sp)
    daddu a0, s0, zero
    lwc1 $f1, -0x292C(v1)
    lui v0, 0x9A
    lwc1 $f0, -0x2928(v0)
    swc1 $f2, 0x3C(sp)
    lui v1, 0x9A
    swc1 $f1, 0x40(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2920(v0)
    swc1 $f0, 0x44(sp)
    lui v0, 0x9A
    lwc1 $f0, -0x291C(v0)
    swc1 $f1, 0x48(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2918(v0)
    swc1 $f0, 0x4C(sp)
    lwc1 $f0, -0x2910(v1)
    swc1 $f1, 0x50(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x290C(v0)
    swc1 $f0, 0x54(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2908(v1)
    swc1 $f1, 0x58(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2900(v0)
    swc1 $f0, 0x5C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28FC(v1)
    swc1 $f1, 0x60(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28F8(v0)
    swc1 $f0, 0x64(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28F0(v1)
    swc1 $f1, 0x68(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28EC(v0)
    swc1 $f0, 0x6C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28E8(v1)
    swc1 $f1, 0x70(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28E0(v0)
    swc1 $f0, 0x74(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28DC(v1)
    swc1 $f1, 0x78(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28D8(v0)
    swc1 $f0, 0x7C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28D0(v1)
    swc1 $f1, 0x80(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28CC(v0)
    swc1 $f0, 0x84(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28C8(v1)
    swc1 $f1, 0x88(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28C0(v0)
    swc1 $f0, 0x8C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28BC(v1)
    swc1 $f1, 0x90(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28B8(v0)
    swc1 $f0, 0x94(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28B0(v1)
    swc1 $f1, 0x98(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28AC(v0)
    swc1 $f0, 0x9C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x28A8(v1)
    swc1 $f1, 0xA0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x28A0(v0)
    swc1 $f0, 0xA4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x289C(v1)
    swc1 $f1, 0xA8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2898(v0)
    swc1 $f0, 0xAC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2890(v1)
    swc1 $f1, 0xB0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x288C(v0)
    swc1 $f0, 0xB4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2888(v1)
    swc1 $f1, 0xB8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2880(v0)
    swc1 $f0, 0xBC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x287C(v1)
    swc1 $f1, 0xC0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2878(v0)
    swc1 $f0, 0xC4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2870(v1)
    swc1 $f1, 0xC8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x286C(v0)
    swc1 $f0, 0xCC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2868(v1)
    swc1 $f1, 0xD0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2860(v0)
    swc1 $f0, 0xD4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x285C(v1)
    swc1 $f1, 0xD8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2858(v0)
    swc1 $f0, 0xDC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2850(v1)
    swc1 $f1, 0xE0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x284C(v0)
    swc1 $f0, 0xE4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2848(v1)
    swc1 $f1, 0xE8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2840(v0)
    swc1 $f0, 0xEC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x283C(v1)
    swc1 $f1, 0xF0(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2838(v0)
    swc1 $f0, 0xF4(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2830(v1)
    swc1 $f1, 0xF8(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x282C(v0)
    swc1 $f0, 0xFC(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2828(v1)
    swc1 $f1, 0x100(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2820(v0)
    swc1 $f0, 0x104(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x281C(v1)
    swc1 $f1, 0x108(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2818(v0)
    swc1 $f0, 0x10C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2810(v1)
    swc1 $f1, 0x110(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x280C(v0)
    swc1 $f0, 0x114(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x2808(v1)
    swc1 $f1, 0x118(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x2800(v0)
    swc1 $f0, 0x11C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27FC(v1)
    swc1 $f1, 0x120(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27F8(v0)
    swc1 $f0, 0x124(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27F0(v1)
    swc1 $f1, 0x128(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27EC(v0)
    swc1 $f0, 0x12C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27E8(v1)
    swc1 $f1, 0x130(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27E0(v0)
    swc1 $f0, 0x134(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27DC(v1)
    swc1 $f1, 0x138(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27D8(v0)
    swc1 $f0, 0x13C(sp)
    lui v1, 0x9A
    lwc1 $f0, -0x27D0(v1)
    swc1 $f1, 0x140(sp)
    lui v0, 0x9A
    lwc1 $f1, -0x27CC(v0)
    swc1 $f0, 0x144(sp)
    lui v0, 0x9A
    lwc1 $f0, -0x27C8(v0)
    swc1 $f1, 0x148(sp)
    swc1 $f0, 0x14C(sp)
    lw v1, 0xCE0(s0)
    sll v0, v1, 1
    sw v1, 0xCE4(s0)
    addu v0, v0, v1
    sll v0, v0, 3
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x3C
    addiu v0, zero, 0x2
    daddu a0, s0, zero
    sw v0, 0xCE0(s0)
    sw zero, 0x99C(s0)
    lw v1, 0xCE0(s0)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 3
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x30
L00996C58:
    lui v1, 0x87
    addiu v1, v1, -0x390
    sw v1, 0x43C(sp)
    b L00996C78
    sw v1, 0x44C(sp)
    daddu a0, s0, zero
L00996C70:
    jal func_00995100
    mov.s $f12, $f21
L00996C78:
    ld ra, 0x20(sp)
L00996C7C:
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x460
}
#pragma schedule on

