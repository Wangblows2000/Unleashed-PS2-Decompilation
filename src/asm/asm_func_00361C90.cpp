/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D7590(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F28E0(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_00164070(void);
extern "C" void func_00164410(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001EDAF0(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9EC0(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001FA0B0(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_00238420(void);
extern "C" void func_00238480(void);
extern "C" void func_002384D0(void);
extern "C" void func_00238560(void);
extern "C" void func_002385B0(void);
extern "C" void func_00238B10(void);
extern "C" void func_00266320(void);
extern "C" void func_0027E7D0(void);
extern "C" void func_0027E7F0(void);
extern "C" void func_00517E30(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_00361C90(void) {
    addiu sp, sp, -0x390
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x360
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x36C(sp)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x270
    addiu a1, sp, 0x360
    jal func_000DB420
    addiu a2, v0, 0xD0
    lwc1 $f1, 0x364(sp)
    lui v0, 0x85
    lwc1 $f0, -0x6424(gp)
    addiu v0, v0, -0x5D40
    sw v0, 0x27C(sp)
    addiu a0, sp, 0x310
    daddu a1, s0, zero
    add.s $f0, $f1, $f0
    jal func_00266320
    swc1 $f0, 0x364(sp)
    lw v1, 0x314(sp)
    addiu v0, zero, 0x14
    bnel v1, v0, L00361D44
    addiu v0, zero, -0x1
    lw v0, 0x320(sp)
    sw v0, 0x5C(s1)
    lwc1 $f0, 0x324(sp)
    swc1 $f0, 0x60(s1)
    lwc1 $f0, 0x328(sp)
    swc1 $f0, 0x64(s1)
    lwc1 $f0, 0x32C(sp)
    swc1 $f0, 0x68(s1)
    lwc1 $f0, 0x330(sp)
    b L00361D60
    swc1 $f0, 0x6C(s1)
L00361D44:
    lui v1, 0x40A0
    sw v0, 0x5C(s1)
    sw zero, 0x60(s1)
    lui v0, 0x3F80
    sw v1, 0x64(s1)
    sw zero, 0x68(s1)
    sw v0, 0x6C(s1)
L00361D60:
    lw a2, 0x5C(s1)
    bltzl a2, L00361E44
    lw v0, 0x70(s1)
    lw a1, -0x5028(gp)
    jal func_001EDAF0
    addiu a0, sp, 0x380
    lw v0, 0x380(sp)
    sw v0, 0x70(s1)
    lw s2, 0x384(sp)
    lw v0, 0x74(s1)
    beql s2, v0, L00361DF8
    lw s2, 0x384(sp)
    beql s2, zero, L00361DA8
    lw s3, 0x74(s1)
    ld v0, 0x0(s2)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s2)
    lw s3, 0x74(s1)
L00361DA8:
    beql s3, zero, L00361DF4
    sw s2, 0x74(s1)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00361DF0
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00361DF0
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00361DF0:
    sw s2, 0x74(s1)
L00361DF4:
    lw s2, 0x384(sp)
L00361DF8:
    beqz s2, L00361E40
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00361E40
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00361E40
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00361E40:
    lw v0, 0x70(s1)
L00361E44:
    beql v0, zero, L00361E54
    sb zero, 0x78(s1)
    addiu v0, zero, 0x1
    sb v0, 0x78(s1)
L00361E54:
    lui v0, 0x85
    sw zero, 0x7C(s1)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x250
    sw v0, 0x26C(sp)
    addiu a1, s1, 0x80
    addiu a2, sp, 0x260
    sw zero, 0x260(sp)
    sw zero, 0x264(sp)
    jal func_000DB420
    sw zero, 0x268(sp)
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x90
    sw v0, 0x25C(sp)
    addiu a2, sp, 0x240
    sw v0, 0x26C(sp)
    sw v0, 0x24C(sp)
    sw zero, 0x240(sp)
    sw zero, 0x244(sp)
    jal func_000DB420
    sw zero, 0x248(sp)
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x23C(sp)
    sw v1, 0x24C(sp)
    sw zero, 0xA0(s1)
    lbu v1, 0x78(s1)
    bne v1, v0, L00362128
    nop
    lw a0, 0x70(s1)
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_00238B10
    addiu a1, sp, 0x360
    swc1 $f0, 0x7C(s1)
    lwc1 $f12, 0x7C(s1)
    jal func_002384D0
    lw a0, 0x70(s1)
    lw a0, 0x70(s1)
    jal func_00238480
    addiu a1, s1, 0x80
    lwc1 $f1, 0x7C(s1)
    lw a0, 0x70(s1)
    lwc1 $f0, 0x64(s1)
    addiu a1, s1, 0x90
    jal func_00238560
    add.s $f12, $f1, $f0
    addiu a0, sp, 0x300
    addiu a1, s1, 0x90
    jal func_000ED2F0
    addiu a2, s1, 0x80
    lwc1 $f13, 0x308(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x300(sp)
    lwc1 $f2, -0x7ED0(gp)
    lui v0, 0x3BB4
    mtc1 v0, $f1
    daddu s2, zero, zero
    lui v0, 0x85
    mul.s $f0, $f2, $f0
    addiu v0, v0, -0x5D40
    cvt.w.s $f0, $f0
    cvt.s.w $f0, $f0
    mul.s $f0, $f1, $f0
    swc1 $f0, 0xA0(s1)
    sw v0, 0x30C(sp)
L00361F68:
    addiu a0, sp, 0x2F0
    addiu a1, sp, 0x360
    jal func_000ED2F0
    addiu a2, s1, 0x80
    lwc1 $f1, 0xA0(s1)
    lwc1 $f0, -0x7ED8(gp)
    neg.s $f1, $f1
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001FA2C0
    addiu a0, sp, 0x1F0
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x1F0
    jal func_001FA590
    addiu a2, sp, 0x2F0
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x2F0
    jal func_000DB420
    addiu a2, sp, 0x1E0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1DC(sp)
    lwc1 $f0, 0x2F8(sp)
    sw v0, 0x1EC(sp)
    lwc1 $f1, 0x68(s1)
    c.lt.s $f0, $f1
    bc1fl L00361FE4
    lwc1 $f1, 0x6C(s1)
    swc1 $f1, 0x2F8(sp)
    lwc1 $f1, 0x6C(s1)
L00361FE4:
    lwc1 $f0, 0x2F8(sp)
    c.lt.s $f1, $f0
    bc1fl L00361FFC
    lwc1 $f1, -0x7ED8(gp)
    swc1 $f1, 0x2F8(sp)
    lwc1 $f1, -0x7ED8(gp)
L00361FFC:
    lwc1 $f0, 0xA0(s1)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001FA2C0
    addiu a0, sp, 0x190
    addiu a0, sp, 0x180
    addiu a1, sp, 0x190
    jal func_001FA590
    addiu a2, sp, 0x2F0
    addiu a0, sp, 0x170
    addiu a1, sp, 0x2F0
    jal func_000DB420
    addiu a2, sp, 0x180
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x360
    sw v0, 0x17C(sp)
    addiu a2, sp, 0x2F0
    jal func_000ED2F0
    sw v0, 0x18C(sp)
    addiu a0, sp, 0x150
    addiu a1, s1, 0x80
    jal func_000DB420
    addiu a2, sp, 0x160
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x15C(sp)
    sw v0, 0x16C(sp)
    lwc1 $f12, 0x7C(s1)
    jal func_002384D0
    lw a0, 0x70(s1)
    lw a0, 0x70(s1)
    lui v0, 0x3F80
    mtc1 v0, $f12
    addiu a1, s1, 0x80
    jal func_002385B0
    daddu a2, zero, zero
    jal func_00238420
    lw a0, 0x70(s1)
    swc1 $f0, 0x7C(s1)
    lw a0, 0x70(s1)
    jal func_00238480
    addiu a1, s1, 0x80
    lui v0, 0x85
    addiu a1, s1, 0x90
    addiu v0, v0, -0x5D40
    sw v0, 0x2FC(sp)
    lwc1 $f1, 0x7C(s1)
    lw a0, 0x70(s1)
    lwc1 $f0, 0x64(s1)
    jal func_00238560
    add.s $f12, $f1, $f0
    addiu a0, sp, 0x2E0
    addiu a1, s1, 0x90
    jal func_000ED2F0
    addiu a2, s1, 0x80
    lwc1 $f13, 0x2E8(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x2E0(sp)
    lwc1 $f2, -0x7ED0(gp)
    lui v0, 0x3BB4
    lui v1, 0x85
    addiu s2, s2, 0x1
    mtc1 v0, $f1
    addiu v1, v1, -0x5D40
    mul.s $f0, $f2, $f0
    slti v0, s2, 0xA
    cvt.w.s $f0, $f0
    cvt.s.w $f0, $f0
    mul.s $f0, $f1, $f0
    swc1 $f0, 0xA0(s1)
    bnez v0, L00361F68
    sw v1, 0x2EC(sp)
L00362128:
    lui v0, 0x85
    addiu a0, sp, 0x2D0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x80
    jal func_001F9760
    sw v0, 0x2DC(sp)
    addiu a0, sp, 0x140
    addiu a1, sp, 0x360
    jal func_000ED2F0
    addiu a2, sp, 0x2D0
    addiu a0, sp, 0x140
    addiu a1, sp, 0x38C
    jal func_000D7590
    addiu a2, sp, 0x388
    lwc1 $f2, 0x38C(sp)
    lui v0, 0x3BB4
    lwc1 $f1, 0x388(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    cvt.s.w $f2, $f2
    sw v1, 0x14C(sp)
    mtc1 v0, $f3
    cvt.s.w $f1, $f1
    lwc1 $f0, 0x60(s1)
    mul.s $f2, $f3, $f2
    mul.s $f20, $f3, $f1
    sub.s $f12, $f2, $f0
    jal func_000F28E0
    swc1 $f0, 0xA4(s1)
    lwc1 $f2, -0x6450(gp)
    c.lt.s $f2, $f0
    bc1fl L003621C4
    neg.s $f1, $f2
    sub.s $f0, $f0, $f2
    lwc1 $f1, 0x60(s1)
    jal func_000F28E0
    add.s $f12, $f1, $f0
    b L003621E4
    swc1 $f0, 0xA4(s1)
L003621C4:
    c.lt.s $f0, $f1
    bc1fl L003621E8
    lwc1 $f0, 0xA0(s1)
    add.s $f0, $f0, $f2
    lwc1 $f1, 0x60(s1)
    jal func_000F28E0
    add.s $f12, $f1, $f0
    swc1 $f0, 0xA4(s1)
L003621E4:
    lwc1 $f0, 0xA0(s1)
L003621E8:
    sub.s $f12, $f20, $f0
    jal func_000F28E0
    swc1 $f0, 0xA8(s1)
    lwc1 $f2, -0x644C(gp)
    c.lt.s $f2, $f0
    bc1fl L0036221C
    neg.s $f1, $f2
    sub.s $f0, $f0, $f2
    lwc1 $f1, 0xA0(s1)
    jal func_000F28E0
    add.s $f12, $f1, $f0
    b L0036223C
    swc1 $f0, 0xA8(s1)
L0036221C:
    c.lt.s $f0, $f1
    bc1f L0036223C
    nop
    add.s $f0, $f0, $f2
    lwc1 $f1, 0xA0(s1)
    jal func_000F28E0
    add.s $f12, $f1, $f0
    swc1 $f0, 0xA8(s1)
L0036223C:
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x280
    sw v0, 0x2CC(sp)
    addiu a1, a1, 0x2DE0
    lui v0, 0x3F80
    sw zero, 0x2C0(sp)
    sw v0, 0x2C8(sp)
    jal func_001FA490
    sw zero, 0x2C4(sp)
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x2D0
    jal func_00517E30
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x280
    jal func_001FA0B0
    addiu a1, sp, 0x130
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x13C(sp)
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0xA8(s1)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x280
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0xA4(s1)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9EC0
    addiu a0, sp, 0x280
    addiu a0, sp, 0x120
    addiu a1, sp, 0x2D0
    jal func_000ED2F0
    addiu a2, sp, 0x360
    jal func_001F93A0
    addiu a0, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x280
    swc1 $f0, 0x118(sp)
    sw v0, 0x12C(sp)
    sw v0, 0x11C(sp)
    addiu a2, sp, 0x110
    sw zero, 0x110(sp)
    jal func_001FA590
    sw zero, 0x114(sp)
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x2C0
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0x378
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0xFC(sp)
    sw v0, 0x10C(sp)
    jal func_00164410
    sw v0, 0x11C(sp)
    lw v0, 0x378(sp)
    lw s3, 0x37C(sp)
    xor s2, v0, zero
    beqz s3, L00362398
    sltiu s2, s2, 0x1
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00362398
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L00362398
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00362398:
    beql s2, zero, L003624A4
    addiu a1, s1, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x14C
    jal func_00517E30
    sw v0, 0xEC(sp)
    jal func_000F6AF0
    daddu a0, s1, zero
    lui v0, 0x3F80
    addiu a0, sp, 0xD0
    mtc1 v0, $f1
    addiu a1, sp, 0xE0
    jal func_0016F6D0
    sub.s $f12, $f1, $f0
    jal func_000F6AF0
    daddu a0, s1, zero
    mov.s $f12, $f0
    addiu a0, sp, 0xC0
    jal func_0016F6D0
    addiu a1, sp, 0x2D0
    addiu a0, sp, 0xB0
    addiu a1, sp, 0xD0
    jal func_000ED300
    addiu a2, sp, 0xC0
    daddu a0, s0, zero
    jal func_0027E7F0
    addiu a1, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x164
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    jal func_00517E30
    sw v0, 0xAC(sp)
    jal func_000F6AF0
    daddu a0, s1, zero
    lui v0, 0x3F80
    addiu a0, sp, 0x90
    mtc1 v0, $f1
    addiu a1, sp, 0xA0
    jal func_0016F6D0
    sub.s $f12, $f1, $f0
    jal func_000F6AF0
    daddu a0, s1, zero
    mov.s $f12, $f0
    addiu a0, sp, 0x80
    jal func_0016F6D0
    addiu a1, sp, 0x2C0
    addiu a0, sp, 0x70
    addiu a1, sp, 0x90
    jal func_000ED300
    addiu a2, sp, 0x80
    daddu a0, s0, zero
    jal func_0027E7D0
    addiu a1, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    addiu a1, s1, 0xB0
L003624A4:
    addiu a0, sp, 0x60
    jal func_000DB420
    addiu a2, sp, 0x360
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x6C(sp)
    sw v1, 0x2CC(sp)
    sw v1, 0x2DC(sp)
    sw v1, 0x33C(sp)
    sw v1, 0x36C(sp)
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x390
}
#pragma schedule on

