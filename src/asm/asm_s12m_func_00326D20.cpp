/* ASM FALLBACK: 3 C attempts did not reproduce the original (stack slot layout and parameter register allocation) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_0010BB70(void);
extern "C" void func_0010BD30(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00192810(void);
extern "C" void func_00193B70(void);
extern "C" void func_00193BA0(void);
extern "C" void func_001ECFA0(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001F9CF0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FE690(void);
extern "C" void Bitset128_ConstructWithBit(void);
extern "C" void func_001FEE70(void);
extern "C" void func_00201C00(void);
extern "C" void func_00201FE0(void);
extern "C" void func_002021D0(void);
extern "C" void func_002A5FC0(void);
extern "C" void func_00328620(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_00326D20(void) {
    addiu sp, sp, -0x1B0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    daddu s0, a1, zero
    jal func_001FE690
    addiu a0, sp, 0x100
    daddu s3, v0, zero
    addiu a0, sp, 0xF0
    jal Bitset128_ConstructWithBit
    addiu a1, zero, 0xF
    daddu a0, s3, zero
    jal func_001FEE70
    daddu a1, v0, zero
    lw a0, -0x5028(gp)
    jal func_001ECFA0
    daddu s3, v0, zero
    lw a2, 0x1FC(s2)
    daddu a1, v0, zero
    daddu a3, s3, zero
    jal func_00201FE0
    addiu a0, sp, 0x198
    addiu a0, sp, 0x170
    jal func_001F9D00
    addiu a1, s2, 0xC0
    addiu a0, sp, 0xE0
    jal func_001F9CF0
    addiu a1, s2, 0xC0
    lwc1 $f12, 0x0(s0)
    addiu a0, sp, 0xD0
    jal func_0016F6D0
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x160
    addiu a1, sp, 0x170
    jal func_000ED300
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    jal func_001F94C0
    sw v0, 0x13C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x14C(sp)
    addiu a0, sp, 0xC0
    daddu a1, s1, zero
    jal func_000DB420
    addiu a2, sp, 0x170
    lui v0, 0x85
    addiu a0, sp, 0x198
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x130
    sw v0, 0xCC(sp)
    addiu a2, sp, 0x170
    addiu a3, sp, 0x160
    jal func_002021D0
    addiu t0, zero, 0x1
    beql v0, zero, L00327124
    lw s0, 0x19C(sp)
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x140
    jal func_000ED2F0
    addiu a2, sp, 0x170
    jal func_001F93A0
    addiu a0, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    lwc1 $f1, 0x0(s0)
    c.lt.s $f1, $f0
    bc1fl L00326EC0
    swc1 $f0, 0x0(s0)
    lw s0, 0x19C(sp)
    sw v0, 0x14C(sp)
    sw v0, 0x13C(sp)
    sw v0, 0x16C(sp)
    beqz s0, L00326EB8
    sw v0, 0x17C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00326EB8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00326EB8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00326EB8:
    b L00327184
    daddu v0, zero, zero
L00326EC0:
    addiu a0, sp, 0xA0
    daddu a1, s1, zero
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    lw a0, 0x150(sp)
    addiu v0, v0, -0x5D40
    jal func_00201C00
    sw v0, 0xAC(sp)
    jal func_0010BB70
    daddu a0, v0, zero
    daddu s0, v0, zero
    daddu a1, s1, zero
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x12C(sp)
    addiu a0, sp, 0x90
    jal func_001F9CF0
    addiu a1, s2, 0xC0
    addiu a0, sp, 0x80
    jal func_001F93C0
    addiu a1, sp, 0x90
    lui v0, 0x4040
    addiu a0, sp, 0x110
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x80
    lui v0, 0x85
    lw s1, -0x4D5C(gp)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x70
    sw v0, 0x8C(sp)
    jal func_00193BA0
    sw v0, 0x9C(sp)
    dsll32 s1, s1, 0
    addiu a0, sp, 0x50
    jal func_00193BA0
    dsra32 s1, s1, 0
    jal func_00193B70
    addiu a0, sp, 0x50
    dsll32 v0, s1, 0
    dsra32 v0, v0, 0
    sltiu v0, v0, 0x80
    bnel v0, zero, L00326FA0
    dsll32 a1, s1, 0
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F90
    jal func_0067B560
    nop
    dsll32 a1, s1, 0
L00326FA0:
    addiu a0, sp, 0x50
    dsra32 a1, a1, 0
    jal func_00192810
    addiu a2, zero, 0x1
    lq v0, 0x50(sp)
    addiu a0, sp, 0x70
    jal func_002A5FC0
    sq v0, 0x70(sp)
    sw v0, 0x1AC(sp)
    addiu a0, sp, 0x190
    addiu a1, sp, 0x1AC
    addiu a2, sp, 0x120
    jal func_00328620
    addiu a3, sp, 0x110
    lw v1, 0x190(sp)
    lw v0, 0x194(sp)
    sw v1, 0x188(sp)
    beqz v0, L00326FFC
    sw v0, 0x18C(sp)
    lw v1, 0x18C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00326FFC:
    lui a1, 0x7D
    addiu a0, s2, 0x20
    daddu a3, s0, zero
    addiu a1, a1, 0x4680
    mtc1 zero, $f12
    addiu a2, zero, 0x3B1
    jal func_0010BD30
    addiu t0, sp, 0x188
    lw s0, 0x18C(sp)
    beql s0, zero, L0032706C
    lw s0, 0x194(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00327068
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00327068
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00327068:
    lw s0, 0x194(sp)
L0032706C:
    beql s0, zero, L003270B8
    lw s0, 0x19C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003270B4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003270B4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003270B4:
    lw s0, 0x19C(sp)
L003270B8:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    sw v0, 0x14C(sp)
    sw v0, 0x13C(sp)
    sw v0, 0x16C(sp)
    beqz s0, L0032711C
    sw v0, 0x17C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032711C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0032711C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0032711C:
    b L00327184
    addiu v0, zero, 0x1
L00327124:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x14C(sp)
    sw v0, 0x13C(sp)
    sw v0, 0x16C(sp)
    beqz s0, L00327180
    sw v0, 0x17C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00327180
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00327180
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00327180:
    daddu v0, zero, zero
L00327184:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1B0
}
#pragma schedule on

