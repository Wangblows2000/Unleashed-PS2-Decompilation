/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D7590(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_000F01E0(void);
extern "C" void func_000F6AF0(void);
extern "C" void func_00164070(void);
extern "C" void func_00164410(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001EDAF0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9EC0(void);
extern "C" void func_001F9F50(void);
extern "C" void func_001F9F90(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA590(void);
extern "C" void func_001FA620(void);
extern "C" void func_00238480(void);
extern "C" void func_002384D0(void);
extern "C" void func_00238B10(void);
extern "C" void func_00266320(void);
extern "C" void func_0027E7D0(void);
extern "C" void func_0027E7F0(void);
extern "C" void func_002DC5F0(void);
extern "C" void func_00517E30(void);
extern "C" void func_005182E0(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_002DC990(void) {
    addiu sp, sp, -0x330
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0x300
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x30C(sp)
    lw v0, -0x5028(gp)
    addiu a0, sp, 0x200
    addiu a1, sp, 0x300
    jal func_000DB420
    addiu a2, v0, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x2B0
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    jal func_00266320
    sw v0, 0x20C(sp)
    lw v1, 0x2B4(sp)
    addiu v0, zero, 0x12
    bne v1, v0, L002DCA70
    daddu a1, zero, zero
    lw v0, 0x2C0(sp)
    sw v0, 0x5C(s1)
    lwc1 $f2, 0x2C4(sp)
    lwc1 $f1, 0x2C8(sp)
    lwc1 $f0, 0x2CC(sp)
    swc1 $f2, 0x60(s1)
    swc1 $f1, 0x64(s1)
    swc1 $f0, 0x68(s1)
    lwc1 $f2, 0x2D0(sp)
    lwc1 $f1, 0x2D4(sp)
    lwc1 $f0, 0x2D8(sp)
    swc1 $f2, 0x6C(s1)
    swc1 $f1, 0x70(s1)
    swc1 $f0, 0x74(s1)
    lwc1 $f0, 0x2DC(sp)
    swc1 $f0, 0x78(s1)
    lwc1 $f0, 0x2E0(sp)
    swc1 $f0, 0x7C(s1)
    lwc1 $f2, 0x2E4(sp)
    lwc1 $f1, 0x2E8(sp)
    lwc1 $f0, 0x2EC(sp)
    swc1 $f2, 0x80(s1)
    swc1 $f1, 0x84(s1)
    swc1 $f0, 0x88(s1)
    b L002DCAF8
    lw a1, 0x2B0(sp)
L002DCA70:
    lui v0, 0x41F0
    lui a0, 0x40A0
    lui v1, 0x4120
    sw v0, 0x1D4(sp)
    sw zero, 0x1D8(sp)
    addiu v0, zero, -0x1
    sw zero, 0x1DC(sp)
    sw a0, 0x1E0(sp)
    sw v1, 0x1E4(sp)
    sw zero, 0x1E8(sp)
    sw zero, 0x1F4(sp)
    sw zero, 0x1F8(sp)
    sw zero, 0x1FC(sp)
    lwc1 $f2, 0x1D4(sp)
    sw v0, 0x5C(s1)
    lwc1 $f1, 0x1D8(sp)
    lwc1 $f0, 0x1DC(sp)
    swc1 $f2, 0x60(s1)
    swc1 $f1, 0x64(s1)
    swc1 $f0, 0x68(s1)
    lwc1 $f2, 0x1E0(sp)
    lwc1 $f1, 0x1E4(sp)
    lwc1 $f0, 0x1E8(sp)
    swc1 $f2, 0x6C(s1)
    swc1 $f1, 0x70(s1)
    swc1 $f0, 0x74(s1)
    sw a0, 0x78(s1)
    lwc1 $f2, 0x1F4(sp)
    sw v1, 0x7C(s1)
    lwc1 $f1, 0x1F8(sp)
    lwc1 $f0, 0x1FC(sp)
    swc1 $f2, 0x80(s1)
    swc1 $f1, 0x84(s1)
    swc1 $f0, 0x88(s1)
L002DCAF8:
    jal func_000F01E0
    lw a0, -0x5288(gp)
    daddu a1, v0, zero
    jal func_005182E0
    addiu a0, sp, 0x270
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x270
    sw v0, 0x26C(sp)
    addiu a2, sp, 0x260
    lui v0, 0x3F80
    sw zero, 0x260(sp)
    sw v0, 0x268(sp)
    jal func_001FA620
    sw zero, 0x264(sp)
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x32C
    sw v0, 0x1BC(sp)
    addiu a2, sp, 0x328
    jal func_000D7590
    sw v0, 0x1CC(sp)
    lwc1 $f1, 0x32C(sp)
    lui v0, 0x3BB4
    mtc1 v0, $f3
    lui v0, 0x85
    cvt.s.w $f1, $f1
    addiu v0, v0, -0x5D40
    lwc1 $f0, 0x60(s1)
    mtc1 zero, $f2
    nop
    adda.s $f2, $f0
    madd.s $f0, $f3, $f1
    swc1 $f0, 0x60(s1)
    lwc1 $f0, 0x64(s1)
    lwc1 $f1, 0x328(sp)
    adda.s $f2, $f0
    cvt.s.w $f0, $f1
    madd.s $f0, $f3, $f0
    swc1 $f0, 0x64(s1)
    sw v0, 0x26C(sp)
    lw a2, 0x5C(s1)
    bltzl a2, L002DCC98
    lw v0, 0x8C(s1)
    lw a1, -0x5028(gp)
    jal func_001EDAF0
    addiu a0, sp, 0x320
    lw v0, 0x320(sp)
    sw v0, 0x8C(s1)
    lw s2, 0x324(sp)
    lw v0, 0x90(s1)
    beql s2, v0, L002DCC4C
    lw s2, 0x324(sp)
    beql s2, zero, L002DCBFC
    lw s3, 0x90(s1)
    ld v0, 0x0(s2)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s2)
    lw s3, 0x90(s1)
L002DCBFC:
    beql s3, zero, L002DCC48
    sw s2, 0x90(s1)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002DCC44
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002DCC44
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002DCC44:
    sw s2, 0x90(s1)
L002DCC48:
    lw s2, 0x324(sp)
L002DCC4C:
    beqz s2, L002DCC94
    nop
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002DCC94
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002DCC94
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002DCC94:
    lw v0, 0x8C(s1)
L002DCC98:
    beql v0, zero, L002DCCA8
    sb zero, 0x94(s1)
    addiu v0, zero, 0x1
    sb v0, 0x94(s1)
L002DCCA8:
    addiu a0, sp, 0x1A0
    addiu a1, s1, 0xE0
    jal func_000DB420
    addiu a2, sp, 0x300
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x190
    sw v1, 0x1AC(sp)
    mtc1 v0, $f0
    lwc1 $f1, 0xE4(s1)
    addiu a1, s1, 0xE0
    add.s $f0, $f1, $f0
    swc1 $f0, 0xE4(s1)
    jal func_001F9760
    sw v1, 0x19C(sp)
    lwc1 $f2, 0x78(s1)
    lui v0, 0x4000
    lwc1 $f1, 0x7C(s1)
    addiu a0, sp, 0x180
    mtc1 v0, $f0
    addiu a1, sp, 0x190
    lwc1 $f12, 0x60(s1)
    add.s $f1, $f2, $f1
    div.s $f14, $f1, $f0
    lwc1 $f13, 0x64(s1)
    nop
    nop
    jal func_002DC5F0
    nop
    addiu a0, sp, 0x170
    addiu a1, s1, 0xA0
    jal func_000DB420
    addiu a2, sp, 0x180
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    sw v1, 0x19C(sp)
    lbu v1, 0x94(s1)
    bnel v1, v0, L002DCD8C
    addiu a0, sp, 0x160
    lw a0, 0x8C(s1)
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_00238B10
    addiu a1, s1, 0xA0
    swc1 $f0, 0x98(s1)
    lwc1 $f12, 0x98(s1)
    jal func_002384D0
    lw a0, 0x8C(s1)
    lw a0, 0x8C(s1)
    jal func_00238480
    addiu a1, s1, 0xB0
    b L002DCDA8
    addiu a0, sp, 0x150
L002DCD8C:
    addiu a1, s1, 0xB0
    jal func_000DB420
    addiu a2, s1, 0xA0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x16C(sp)
    addiu a0, sp, 0x150
L002DCDA8:
    addiu a1, s1, 0xC0
    jal func_000DB420
    addiu a2, s1, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xE0
    sw v0, 0x15C(sp)
    jal func_000ED2F0
    addiu a2, s1, 0xC0
    lwc1 $f13, 0x258(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x250(sp)
    lui a1, 0x7C
    addiu a0, sp, 0x210
    mov.s $f20, $f0
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    addiu a0, sp, 0x210
    jal func_001F9F90
    mov.s $f12, $f20
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x84(s1)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9F50
    addiu a0, sp, 0x210
    lwc1 $f1, -0x7ED8(gp)
    lwc1 $f0, 0x80(s1)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    jal func_001F9EC0
    addiu a0, sp, 0x210
    neg.s $f12, $f20
    jal func_001F9F90
    addiu a0, sp, 0x210
    addiu a0, sp, 0x140
    addiu a1, sp, 0x210
    jal func_001FA590
    addiu a2, sp, 0x250
    addiu a0, sp, 0x130
    addiu a1, sp, 0x250
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0xC0
    sw v0, 0x13C(sp)
    addiu a2, sp, 0x250
    jal func_000ED300
    sw v0, 0x14C(sp)
    addiu a0, sp, 0x110
    addiu a1, s1, 0xE0
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    sw v0, 0x104(sp)
    sw v1, 0x11C(sp)
    addiu a0, sp, 0xF0
    sw v1, 0x12C(sp)
    addiu a1, s1, 0xD0
    sw v1, 0x25C(sp)
    addiu a2, sp, 0x100
    sw v1, 0x10C(sp)
    sw zero, 0x100(sp)
    jal func_000DB420
    sw zero, 0x108(sp)
    lui v0, 0x85
    addiu a0, sp, 0x318
    addiu v0, v0, -0x5D40
    daddu a1, s1, zero
    sw v0, 0xFC(sp)
    jal func_00164410
    sw v0, 0x10C(sp)
    lw v0, 0x318(sp)
    lw s3, 0x31C(sp)
    xor s2, v0, zero
    beqz s3, L002DCF38
    sltiu s2, s2, 0x1
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002DCF38
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002DCF38
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002DCF38:
    beql s2, zero, L002DD044
    addiu a1, s1, 0xF0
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
    addiu a1, s1, 0xC0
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
    addiu a1, s1, 0xE0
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
    addiu a1, s1, 0xF0
L002DD044:
    addiu a0, sp, 0x60
    jal func_000DB420
    addiu a2, sp, 0x300
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x6C(sp)
    sw v1, 0x2DC(sp)
    sw v1, 0x30C(sp)
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x330
}
#pragma schedule on

