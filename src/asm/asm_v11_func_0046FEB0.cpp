/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_00164070(void);
extern "C" void func_0016C280(void);
extern "C" void func_0016E3B0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001835D0(void);
extern "C" void func_0018D5E0(void);
extern "C" void func_001919A0(void);
extern "C" void func_001E07A0(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F8B20(void);
extern "C" void func_001F92F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_001F9310(void);
extern "C" void func_001F93C0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA620(void);
extern "C" void Message_MsgGetExternalTakeOnInfo_MakeSharedPtr(void);
extern "C" void func_003910E0(void);
extern "C" void func_0067B488(void);
#pragma schedule off
extern "C" asm void func_0046FEB0(void) {
    addiu sp, sp, -0x320
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    jal func_0016E3B0
    daddu a0, s1, zero
    lwc1 $f1, 0x90(s2)
    c.le.s $f1, $f0
    bc1t L0046FF00
    mov.s $f20, $f0
    lw t9, 0x0(s1)
    daddu a0, s1, zero
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x11
L0046FF00:
    daddu a0, s1, zero
    daddu a1, s2, zero
    jal func_001E07A0
    swc1 $f20, 0x90(s2)
    beql v0, zero, L004704F4
    daddu a0, s2, zero
    addiu a0, sp, 0x318
    jal Message_MsgGetExternalTakeOnInfo_MakeSharedPtr
    addiu a1, sp, 0x2C0
    lw v1, 0x318(sp)
    lw v0, 0x31C(sp)
    sw v1, 0x310(sp)
    beqz v0, L0046FF48
    sw v0, 0x314(sp)
    lw v1, 0x314(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L0046FF48:
    lw s0, 0xD0(s1)
    jal func_0018D5E0
    daddu a0, s1, zero
    lui a1, 0x80
    addiu a0, s0, 0x20
    daddu a3, v0, zero
    addiu a1, a1, -0x2EB0
    addiu a2, zero, 0x89
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x310
    lw s0, 0x314(sp)
    beql s0, zero, L0046FFC0
    lw s0, 0x31C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0046FFBC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0046FFBC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0046FFBC:
    lw s0, 0x31C(sp)
L0046FFC0:
    beql s0, zero, L0047000C
    addiu a0, sp, 0x2B0
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00470008
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00470008
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00470008:
    addiu a0, sp, 0x2B0
L0047000C:
    jal func_001F9D00
    addiu a1, sp, 0x2C0
    lw a0, 0xD0(s1)
    lui a1, 0x80
    addiu a1, a1, -0x2E88
    jal func_0016C280
    addiu a2, sp, 0x270
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x260
    sw v0, 0x26C(sp)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    addiu a0, sp, 0x200
    jal func_001F9D00
    addiu a1, sp, 0x270
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x200
    jal func_000ED2F0
    addiu a2, sp, 0x2B0
    addiu a0, sp, 0x250
    jal func_001F93C0
    addiu a1, sp, 0x1F0
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x250
    sw v0, 0x1FC(sp)
    addiu a2, s2, 0x80
    jal func_001F9310
    sw v0, 0x20C(sp)
    addiu a0, sp, 0x1E0
    jal func_001835D0
    daddu a1, s1, zero
    addiu a0, sp, 0x230
    jal func_001F93C0
    addiu a1, sp, 0x1E0
    lui v0, 0x85
    addiu a0, s2, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x230
    jal func_001F9300
    sw v0, 0x1EC(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x1D0
    jal func_0016F6D0
    addiu a1, s2, 0x80
    addiu a0, sp, 0x230
    jal func_001F92F0
    addiu a1, sp, 0x1D0
    lui v0, 0x85
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    jal Vec3_Normalize
    sw v0, 0x1DC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x220
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x70
    jal func_001F9760
    sw v0, 0x22C(sp)
    addiu a0, sp, 0x1C0
    jal func_001F9D00
    addiu a1, sp, 0x270
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x1C0
    jal func_000ED2F0
    addiu a2, sp, 0x2B0
    addiu a0, sp, 0x210
    jal func_001F93C0
    addiu a1, sp, 0x1B0
    lui v0, 0x85
    addiu a0, s2, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x210
    sw v0, 0x1BC(sp)
    jal func_001F9300
    sw v0, 0x1CC(sp)
    mov.s $f12, $f0
    addiu a0, sp, 0x1A0
    jal func_0016F6D0
    addiu a1, s2, 0x80
    addiu a0, sp, 0x210
    jal func_001F92F0
    addiu a1, sp, 0x1A0
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, -0x5D40
    jal Vec3_Normalize
    sw v0, 0x1AC(sp)
    addiu a0, sp, 0x230
    jal func_001F9300
    addiu a1, sp, 0x210
    mov.s $f20, $f0
    addiu a0, sp, 0x220
    jal func_001F9300
    addiu a1, sp, 0x210
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.lt.s $f1, $f20
    mtc1 zero, $f3
    bc1fl L004701B0
    mov.s $f1, $f20
L004701B0:
    lui v0, 0xBF80
    mtc1 v0, $f12
    nop
    c.le.s $f12, $f1
    bc1tl L004701C8
    mov.s $f12, $f1
L004701C8:
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.lt.s $f1, $f0
    bc1fl L004701E0
    mov.s $f1, $f0
L004701E0:
    lui v0, 0xBF80
    mtc1 v0, $f2
    nop
    c.le.s $f2, $f1
    bc1tl L004701F8
    mov.s $f2, $f1
L004701F8:
    mtc1 zero, $f0
    nop
    c.lt.s $f12, $f0
    bc1t L0047022C
    nop
    c.lt.s $f2, $f0
    bc1t L0047022C
    nop
    jal func_0067B488
    nop
    lwc1 $f1, -0x7E3C(gp)
    b L004702F4
    mul.s $f3, $f1, $f0
L0047022C:
    mtc1 zero, $f0
    nop
    c.lt.s $f12, $f0
    bc1f L00470260
    nop
    c.lt.s $f2, $f0
    bc1t L00470260
    nop
    jal func_0067B488
    nop
    lwc1 $f1, -0x7E3C(gp)
    b L004702F4
    mul.s $f3, $f1, $f0
L00470260:
    mtc1 zero, $f0
    nop
    c.lt.s $f12, $f0
    bc1f L004702AC
    nop
    c.lt.s $f2, $f0
    bc1f L004702AC
    nop
    jal func_0067B488
    nop
    lui v0, 0x4334
    lwc1 $f3, -0x7E3C(gp)
    mtc1 v0, $f2
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    msub.s $f0, $f3, $f0
    b L004702F4
    add.s $f3, $f2, $f0
L004702AC:
    mtc1 zero, $f0
    nop
    c.lt.s $f12, $f0
    bc1tl L004702F8
    lui v0, 0x4234
    c.lt.s $f2, $f0
    bc1f L004702F4
    nop
    jal func_0067B488
    nop
    lui v0, 0x4334
    lwc1 $f3, -0x7E3C(gp)
    mtc1 v0, $f2
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    msub.s $f0, $f3, $f0
    add.s $f3, $f2, $f0
L004702F4:
    lui v0, 0x4234
L004702F8:
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f3
    bc1fl L00470428
    lwc1 $f12, -0x5BC0(gp)
    lui v0, 0x4352
    mtc1 v0, $f0
    nop
    c.le.s $f3, $f0
    bc1f L00470424
    nop
    lwc1 $f12, -0x7CE0(gp)
    addiu a0, sp, 0x150
    jal func_001F8B20
    addiu a1, s2, 0x80
    addiu a0, sp, 0x160
    jal func_001F8A30
    addiu a1, sp, 0x150
    addiu a0, sp, 0x140
    addiu a1, sp, 0x160
    jal func_001FA620
    addiu a2, sp, 0x230
    addiu a0, sp, 0x130
    addiu a1, sp, 0x250
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    addiu a2, s2, 0x80
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x120
    sw v0, 0x13C(sp)
    addiu a1, sp, 0x250
    jal func_001F9310
    sw v0, 0x14C(sp)
    addiu a0, sp, 0x110
    addiu a1, sp, 0x240
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x250
    lwc1 $f12, -0x5BC0(gp)
    sw v0, 0x11C(sp)
    jal func_0016F6D0
    sw v0, 0x12C(sp)
    lwc1 $f12, -0x7DE0(gp)
    addiu a0, sp, 0xF0
    jal func_0016F6D0
    addiu a1, sp, 0x100
    lwc1 $f12, -0x5BC0(gp)
    addiu a0, sp, 0xE0
    jal func_0016F6D0
    addiu a1, sp, 0x240
    lwc1 $f12, -0x7EFC(gp)
    addiu a0, sp, 0xD0
    jal func_0016F6D0
    addiu a1, sp, 0xE0
    addiu a0, sp, 0xC0
    addiu a1, sp, 0xF0
    jal func_000ED300
    addiu a2, sp, 0xD0
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    b L004704A4
    sw v0, 0x10C(sp)
L00470424:
    lwc1 $f12, -0x5BC0(gp)
L00470428:
    addiu a0, sp, 0xA0
    jal func_0016F6D0
    addiu a1, sp, 0x250
    lwc1 $f12, -0x7DE0(gp)
    addiu a0, sp, 0x90
    jal func_0016F6D0
    addiu a1, sp, 0xA0
    lwc1 $f12, -0x5BC0(gp)
    addiu a0, sp, 0x80
    jal func_0016F6D0
    addiu a1, sp, 0x240
    lwc1 $f12, -0x7EFC(gp)
    addiu a0, sp, 0x70
    jal func_0016F6D0
    addiu a1, sp, 0x80
    addiu a0, sp, 0x60
    addiu a1, sp, 0x90
    jal func_000ED300
    addiu a2, sp, 0x70
    addiu a0, sp, 0x50
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
L004704A4:
    lw a1, -0x5BC4(gp)
    jal func_000DCC90
    addiu a0, sp, 0x300
    daddu a0, s1, zero
    addiu a1, sp, 0x300
    jal func_001919A0
    addiu a2, sp, 0x260
    addiu a0, sp, 0x300
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x21C(sp)
    sw v1, 0x22C(sp)
    sw v1, 0x23C(sp)
    sw v1, 0x24C(sp)
    sw v1, 0x25C(sp)
    sw v1, 0x26C(sp)
    b L004704FC
    sw v1, 0x2BC(sp)
L004704F4:
    jal func_003910E0
    nop
L004704FC:
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x320
}
#pragma schedule on

