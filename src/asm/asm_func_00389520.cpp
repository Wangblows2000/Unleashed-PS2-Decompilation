/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_001DA790(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F8AC0(void);
extern "C" void func_001F8BE0(void);
extern "C" void func_001F9290(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FA490(void);
extern "C" void func_003898F0(void);
extern "C" void func_00517E30(void);
#pragma schedule off
extern "C" asm void func_00389520(void) {
    addiu sp, sp, -0x390
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    daddu fp, a3, zero
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, a0, zero
    sq s3, 0x40(sp)
    daddu s4, a1, zero
    sq s2, 0x30(sp)
    daddu s3, a2, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    mov.s $f20, $f12
    lwc1 $f12, 0x0(a1)
    lwc1 $f13, 0x0(a2)
    jal func_003898F0
    mov.s $f14, $f20
    swc1 $f0, 0x0(s5)
    daddu a0, s5, zero
    lwc1 $f12, 0x4(s4)
    lwc1 $f13, 0x4(s3)
    jal func_003898F0
    mov.s $f14, $f20
    swc1 $f0, 0x4(s5)
    daddu a0, s5, zero
    lwc1 $f12, 0x8(s4)
    lwc1 $f13, 0x8(s3)
    jal func_003898F0
    mov.s $f14, $f20
    lui v0, 0x85
    addiu a0, sp, 0x270
    swc1 $f0, 0x8(s5)
    addiu v0, v0, -0x5D40
    sw v0, 0x27C(sp)
    jal func_001F94C0
    addiu s2, s5, 0x10
    b L00389894
    daddu s1, zero, zero
L003895C8:
    daddu a0, s5, zero
    addu v0, v0, s1
    sll s0, v0, 2
    addu s6, s3, s0
    addu s7, s4, s0
    lwc1 $f12, 0x14(s7)
    lwc1 $f13, 0x14(s6)
    jal func_003898F0
    mov.s $f14, $f20
    swc1 $f0, 0x4(s2)
    daddu a0, s5, zero
    lwc1 $f12, 0x18(s7)
    lwc1 $f13, 0x18(s6)
    jal func_003898F0
    mov.s $f14, $f20
    swc1 $f0, 0x8(s2)
    daddu a0, s5, zero
    lwc1 $f12, 0x1C(s7)
    lwc1 $f13, 0x1C(s6)
    jal func_003898F0
    mov.s $f14, $f20
    swc1 $f0, 0xC(s2)
    daddu a0, s5, zero
    lwc1 $f12, 0x24(s7)
    lwc1 $f13, 0x24(s6)
    jal func_003898F0
    mov.s $f14, $f20
    addiu v1, zero, 0x1
    sllv v1, v1, s1
    and v1, fp, v1
    beqz v1, L0038988C
    swc1 $f0, 0x14(s2)
    lui v1, 0x85
    daddu v0, s7, zero
    addiu v1, v1, -0x5D40
    addiu s6, v0, 0x28
    sw v1, 0x25C(sp)
    addiu a0, sp, 0x250
    jal func_00517E30
    daddu a1, s6, zero
    addiu a0, sp, 0x260
    addiu a1, sp, 0x250
    jal func_001F8AC0
    daddu a2, zero, zero
    lwc1 $f0, 0x268(sp)
    addu v0, s3, s0
    addiu s0, v0, 0x28
    addiu a0, sp, 0x230
    lwc1 $f2, 0x260(sp)
    lui v0, 0x85
    swc1 $f0, 0x378(sp)
    addiu v0, v0, -0x5D40
    lwc1 $f1, 0x264(sp)
    daddu a1, s0, zero
    lwc1 $f0, 0x26C(sp)
    sw v0, 0x25C(sp)
    swc1 $f2, 0x370(sp)
    sw v0, 0x23C(sp)
    swc1 $f1, 0x374(sp)
    jal func_00517E30
    swc1 $f0, 0x37C(sp)
    addiu a0, sp, 0x240
    addiu a1, sp, 0x230
    jal func_001F8AC0
    daddu a2, zero, zero
    lwc1 $f1, 0x240(sp)
    lui v0, 0x85
    lwc1 $f0, 0x244(sp)
    addiu v0, v0, -0x5D40
    sw v0, 0x23C(sp)
    addiu a0, sp, 0x220
    swc1 $f1, 0x360(sp)
    addiu a1, sp, 0x370
    swc1 $f0, 0x364(sp)
    addiu a2, sp, 0x360
    lwc1 $f1, 0x248(sp)
    lwc1 $f0, 0x24C(sp)
    mov.s $f12, $f20
    swc1 $f1, 0x368(sp)
    jal func_001F9290
    swc1 $f0, 0x36C(sp)
    lwc1 $f0, 0x228(sp)
    addiu a0, sp, 0x1E0
    lwc1 $f2, 0x220(sp)
    addiu a1, sp, 0x380
    lwc1 $f1, 0x224(sp)
    swc1 $f0, 0x388(sp)
    lwc1 $f0, 0x22C(sp)
    swc1 $f2, 0x380(sp)
    swc1 $f1, 0x384(sp)
    jal func_001F8A30
    swc1 $f0, 0x38C(sp)
    addiu a0, sp, 0x300
    jal func_001FA490
    addiu a1, sp, 0x1E0
    addiu a0, sp, 0x1A0
    jal func_001F8A30
    addiu a1, sp, 0x370
    addiu a0, sp, 0x2C0
    jal func_001FA490
    addiu a1, sp, 0x1A0
    addiu a0, sp, 0x160
    jal func_001F8A30
    addiu a1, sp, 0x360
    addiu a0, sp, 0x280
    jal func_001FA490
    addiu a1, sp, 0x160
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    daddu a1, s6, zero
    jal func_00517E30
    sw v0, 0x14C(sp)
    lui v0, 0x85
    daddu a1, s0, zero
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x130
    jal func_00517E30
    sw v0, 0x13C(sp)
    addiu a0, sp, 0x150
    addiu a1, sp, 0x140
    jal func_001F8BE0
    addiu a2, sp, 0x130
    lwc1 $f0, 0x150(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lui a1, 0x7C
    lwc1 $f2, 0x154(sp)
    sw v0, 0x13C(sp)
    swc1 $f0, 0x350(sp)
    addiu a0, sp, 0x120
    lwc1 $f1, 0x158(sp)
    sw v0, 0x14C(sp)
    lwc1 $f0, 0x15C(sp)
    addiu a1, a1, 0x2DC0
    addiu a2, sp, 0x350
    mov.s $f12, $f20
    swc1 $f2, 0x354(sp)
    swc1 $f1, 0x358(sp)
    jal func_001F9290
    swc1 $f0, 0x35C(sp)
    lwc1 $f1, 0x120(sp)
    lui v0, 0x85
    lwc1 $f0, 0x124(sp)
    addiu v0, v0, -0x5D40
    daddu a1, s6, zero
    sw v0, 0xDC(sp)
    swc1 $f1, 0x340(sp)
    addiu a0, sp, 0xD0
    swc1 $f0, 0x344(sp)
    lwc1 $f1, 0x128(sp)
    lwc1 $f0, 0x12C(sp)
    swc1 $f1, 0x348(sp)
    jal func_00517E30
    swc1 $f0, 0x34C(sp)
    addiu a0, sp, 0xE0
    jal func_001F8A30
    addiu a1, sp, 0x340
    addiu a0, sp, 0xC0
    addiu a1, sp, 0xE0
    jal func_001DA790
    addiu a2, sp, 0xD0
    addiu a0, sp, 0xB0
    addiu a1, sp, 0x270
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    lwc1 $f0, 0x270(sp)
    sw v1, 0xBC(sp)
    sw v1, 0xCC(sp)
    sw v1, 0xDC(sp)
    swc1 $f0, 0x18(s2)
    lwc1 $f0, 0x274(sp)
    swc1 $f0, 0x1C(s2)
    lwc1 $f0, 0x278(sp)
    swc1 $f0, 0x20(s2)
L0038988C:
    addiu s1, s1, 0x1
    addiu s2, s2, 0x24
L00389894:
    lw v1, 0x7C(s5)
    slt v1, s1, v1
    bnel v1, zero, L003895C8
    sll v0, s1, 3
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x27C(sp)
    ld ra, 0xA0(sp)
    lwc1 $f20, 0x0(sp)
    lq fp, 0x90(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x390
}
#pragma schedule on

