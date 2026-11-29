/* ASM FALLBACK: C attempts did not reproduce the original (struct copy layout) */
#include "common.h"
extern "C" void func_000D6BE0(void);
extern "C" void func_000D6C10(void);
extern "C" void func_00106950(void);
extern "C" void func_00106DA0(void);
extern "C" void func_00107BB0(void);
extern "C" void func_00107C60(void);
extern "C" void func_00107CD0(void);
extern "C" void func_00107D40(void);
extern "C" void func_00107DC0(void);
extern "C" void func_00107E40(void);
extern "C" void func_001081F0(void);
extern "C" void func_001084F0(void);
#pragma schedule off
extern "C" asm void func_00106E70(void) {
    addiu sp, sp, -0x360
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a0, 0x10(a0)
    beqz a0, L00106EA0
    daddu s2, a1, zero
    jal func_000D6C10
    nop
L00106EA0:
    lw a0, 0x18(s3)
    beql a0, zero, L00106EB8
    sw zero, 0x10(s3)
    jal func_000D6C10
    nop
    sw zero, 0x10(s3)
L00106EB8:
    addiu a0, s2, 0x10
    sw zero, 0x18(s3)
    addiu a1, sp, 0x35C
    sw zero, 0xC(s3)
    jal func_00106DA0
    sw zero, 0x35C(sp)
    blez v0, L001078E4
    sw v0, 0xC(s3)
    sw zero, 0x4(s3)
    lw v0, 0x35C(sp)
    sw v0, 0x8(s3)
    lw v1, 0xC(s3)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 5
    subu v0, v0, v1
    jal func_000D6BE0
    sll a0, v0, 5
    sw v0, 0x10(s3)
    lw v0, 0xC(s3)
    jal func_000D6BE0
    sll a0, v0, 2
    sw v0, 0x18(s3)
    lw a0, 0x10(s3)
    beqz a0, L00106F2C
    nop
    lw v1, 0x18(s3)
    bnel v1, zero, L001077D4
    daddu s1, zero, zero
L00106F2C:
    beql a0, zero, L00106F44
    lw a0, 0x18(s3)
    jal func_000D6C10
    nop
    sw zero, 0x10(s3)
    lw a0, 0x18(s3)
L00106F44:
    beql a0, zero, L001078E8
    ld ra, 0x40(sp)
    jal func_000D6C10
    nop
    sw zero, 0x18(s3)
    b L001078E4
    nop
    daddu s1, zero, zero
    b L001077D4
    nop
    lw v1, 0x18(s3)
L00106F70:
    sll a0, s1, 2
    sll v0, s1, 1
    addiu a2, zero, -0x1
    addu v0, v0, s1
    addiu a1, zero, 0x2710
    addu v1, v1, a0
    sll v0, v0, 5
    sw zero, 0x0(v1)
    subu v0, v0, s1
    lw v1, 0x10(s3)
    sll s0, v0, 5
    lw a3, 0x0(s3)
    lui v0, 0x85
    addiu v0, v0, -0x51C8
    addiu a0, sp, 0x50
    addu v1, v1, s0
    sw a3, 0x0(v1)
    lw v1, 0x0(s3)
    addiu v1, v1, 0x1
    sw v1, 0x0(s3)
    lw v1, 0x10(s3)
    addu v1, v1, s0
    sw a2, 0x4(v1)
    lw v1, 0x10(s3)
    addu v1, v1, s0
    sw a2, 0x8(v1)
    lw v1, 0x10(s3)
    addu v1, v1, s0
    sw zero, 0x18(v1)
    lw v1, 0x10(s3)
    addu v1, v1, s0
    sw a1, 0x14(v1)
    sw v0, 0x5C(sp)
    sw v0, 0x74(sp)
    sw v0, 0x7C(sp)
    sw v0, 0x88(sp)
    sw v0, 0x90(sp)
    sw zero, 0x58(sp)
    sw zero, 0x70(sp)
    sw zero, 0x78(sp)
    sw zero, 0x84(sp)
    jal func_001081F0
    sw zero, 0x8C(sp)
    lw v1, 0x10(s3)
    addiu a3, sp, 0xF0
    lw v0, 0xA0(sp)
    addiu a1, zero, 0x8
    addu a0, v1, s0
    sw v0, 0x160(a0)
    lw v1, 0xA4(sp)
    addiu v0, a0, 0x160
    addiu a2, v0, 0x50
    sw v1, 0x164(a0)
    lwc1 $f1, 0xA8(sp)
    lwc1 $f0, 0xAC(sp)
    swc1 $f1, 0x168(a0)
    swc1 $f0, 0x16C(a0)
    lw v1, 0xB0(sp)
    sw v1, 0x170(a0)
    lw v1, 0xB4(sp)
    sw v1, 0x174(a0)
    lw v1, 0xB8(sp)
    sw v1, 0x178(a0)
    lwc1 $f1, 0xBC(sp)
    lwc1 $f0, 0xC0(sp)
    swc1 $f1, 0x17C(a0)
    swc1 $f0, 0x180(a0)
    lw v1, 0xC4(sp)
    sw v1, 0x184(a0)
    lwc1 $f1, 0xC8(sp)
    lwc1 $f0, 0xCC(sp)
    swc1 $f1, 0x188(a0)
    swc1 $f0, 0x18C(a0)
    lw v1, 0xD0(sp)
    sw v1, 0x190(a0)
    lw v1, 0xD4(sp)
    sw v1, 0x194(a0)
    lwc1 $f1, 0xD8(sp)
    lwc1 $f0, 0xDC(sp)
    swc1 $f1, 0x198(a0)
    swc1 $f0, 0x19C(a0)
    lwc1 $f1, 0xE0(sp)
    lwc1 $f0, 0xE4(sp)
    swc1 $f1, 0x1A0(a0)
    swc1 $f0, 0x1A4(a0)
L001070C4:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L001070C4
    addiu a2, a2, 0x8
    addiu a3, sp, 0x130
    addiu a2, v0, 0x90
    addiu a1, zero, 0x4
L001070F0:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L001070F0
    addiu a2, a2, 0x8
    lwc1 $f1, 0x150(sp)
    addiu a3, sp, 0x160
    lwc1 $f0, 0x154(sp)
    addiu a2, v0, 0xC0
    addiu a1, zero, 0x4
    swc1 $f1, 0xB0(v0)
    swc1 $f0, 0xB4(v0)
L0010712C:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L0010712C
    addiu a2, a2, 0x8
    lwc1 $f1, 0x180(sp)
    addiu a0, sp, 0x50
    lwc1 $f0, 0x184(sp)
    swc1 $f1, 0xE0(v0)
    swc1 $f0, 0xE4(v0)
    lwc1 $f1, 0x188(sp)
    lwc1 $f0, 0x18C(sp)
    swc1 $f1, 0xE8(v0)
    jal func_00107E40
    swc1 $f0, 0xEC(v0)
    lw v1, 0x10(s3)
    addiu a3, sp, 0xE0
    lw v0, 0xA0(sp)
    addiu a1, zero, 0x4
    addu a0, v1, s0
    sw v0, 0x250(a0)
    lwc1 $f0, 0xA4(sp)
    addiu v0, a0, 0x250
    addiu a2, v0, 0x40
    swc1 $f0, 0x254(a0)
    lwc1 $f0, 0xA8(sp)
    swc1 $f0, 0x258(a0)
    lwc1 $f0, 0xAC(sp)
    swc1 $f0, 0x25C(a0)
    lwc1 $f0, 0xB0(sp)
    swc1 $f0, 0x260(a0)
    lwc1 $f0, 0xB4(sp)
    swc1 $f0, 0x264(a0)
    lwc1 $f0, 0xB8(sp)
    swc1 $f0, 0x268(a0)
    lw v1, 0xBC(sp)
    sw v1, 0x26C(a0)
    lw v1, 0xC0(sp)
    sw v1, 0x270(a0)
    lw v1, 0xC4(sp)
    sw v1, 0x274(a0)
    lw v1, 0xC8(sp)
    sw v1, 0x278(a0)
    lw v1, 0xCC(sp)
    sw v1, 0x27C(a0)
    lw v1, 0xD0(sp)
    sw v1, 0x280(a0)
    lw v1, 0xD4(sp)
    sw v1, 0x284(a0)
L001071FC:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L001071FC
    addiu a2, a2, 0x8
    lw v1, 0x100(sp)
    addiu a3, sp, 0x110
    addiu a2, v0, 0x70
    addiu a1, zero, 0x4
    sw v1, 0x60(v0)
L00107230:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L00107230
    addiu a2, a2, 0x8
    addiu a3, sp, 0x130
    addiu a2, v0, 0x90
    addiu a1, zero, 0x3
L0010725C:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L0010725C
    addiu a2, a2, 0x8
    addiu a3, sp, 0x148
    addiu a2, v0, 0xA8
    addiu a1, zero, 0x3
L00107288:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L00107288
    addiu a2, a2, 0x8
    lw v1, 0x160(sp)
    addiu a0, sp, 0x50
    sw v1, 0xC0(v0)
    lwc1 $f3, 0x164(sp)
    lwc1 $f2, 0x168(sp)
    lwc1 $f1, 0x16C(sp)
    lwc1 $f0, 0x170(sp)
    swc1 $f3, 0xC4(v0)
    swc1 $f2, 0xC8(v0)
    swc1 $f1, 0xCC(v0)
    swc1 $f0, 0xD0(v0)
    lwc1 $f1, 0x174(sp)
    lwc1 $f0, 0x178(sp)
    swc1 $f1, 0xD4(v0)
    swc1 $f0, 0xD8(v0)
    lwc1 $f1, 0x17C(sp)
    lwc1 $f0, 0x180(sp)
    swc1 $f1, 0xDC(v0)
    swc1 $f0, 0xE0(v0)
    lw v1, 0x184(sp)
    sw v1, 0xE4(v0)
    lw v1, 0x188(sp)
    sw v1, 0xE8(v0)
    lw v1, 0x18C(sp)
    sw v1, 0xEC(v0)
    lw v1, 0x190(sp)
    jal func_00107DC0
    sw v1, 0xF0(v0)
    lw v1, 0x10(s3)
    addiu a0, sp, 0x50
    lw v0, 0xA0(sp)
    addu v1, v1, s0
    sw v0, 0x350(v1)
    lwc1 $f0, 0xA4(sp)
    swc1 $f0, 0x354(v1)
    lwc1 $f0, 0xA8(sp)
    swc1 $f0, 0x358(v1)
    lw v0, 0xAC(sp)
    sw v0, 0x35C(v1)
    lwc1 $f0, 0xB0(sp)
    swc1 $f0, 0x360(v1)
    lw v0, 0xB4(sp)
    sw v0, 0x364(v1)
    lwc1 $f0, 0xB8(sp)
    swc1 $f0, 0x368(v1)
    lw v0, 0xBC(sp)
    jal func_00107D40
    sw v0, 0x36C(v1)
    lw v1, 0x10(s3)
    addiu a3, sp, 0xB8
    lw v0, 0xA0(sp)
    addiu a1, zero, 0x14
    addu a0, v1, s0
    sw v0, 0x370(a0)
    lw v1, 0xA4(sp)
    addiu v0, a0, 0x370
    addiu a2, v0, 0x18
    sw v1, 0x374(a0)
    lwc1 $f3, 0xA8(sp)
    lwc1 $f2, 0xAC(sp)
    lwc1 $f1, 0xB0(sp)
    lwc1 $f0, 0xB4(sp)
    swc1 $f3, 0x378(a0)
    swc1 $f2, 0x37C(a0)
    swc1 $f1, 0x380(a0)
    swc1 $f0, 0x384(a0)
L001073B0:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L001073B0
    addiu a2, a2, 0x8
    addiu a3, sp, 0x158
    addiu a2, v0, 0xB8
    addiu a1, zero, 0x14
L001073DC:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L001073DC
    addiu a2, a2, 0x8
    addiu a3, sp, 0x1F8
    addiu a2, v0, 0x158
    addiu a1, zero, 0x14
L00107408:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L00107408
    addiu a2, a2, 0x8
    addiu a3, sp, 0x298
    addiu a2, v0, 0x1F8
    addiu a1, zero, 0x14
L00107434:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L00107434
    addiu a2, a2, 0x8
    lwc1 $f3, 0x338(sp)
    addiu a0, sp, 0x50
    lwc1 $f2, 0x33C(sp)
    lwc1 $f1, 0x340(sp)
    lwc1 $f0, 0x344(sp)
    swc1 $f3, 0x298(v0)
    swc1 $f2, 0x29C(v0)
    swc1 $f1, 0x2A0(v0)
    jal func_00107CD0
    swc1 $f0, 0x2A4(v0)
    lw v1, 0x10(s3)
    addiu a3, sp, 0xB8
    lw v0, 0xA0(sp)
    addiu a1, zero, 0x14
    addu a0, v1, s0
    sw v0, 0x618(a0)
    lw v1, 0xA4(sp)
    addiu v0, a0, 0x618
    addiu a2, v0, 0x18
    sw v1, 0x61C(a0)
    lwc1 $f3, 0xA8(sp)
    lwc1 $f2, 0xAC(sp)
    lwc1 $f1, 0xB0(sp)
    lwc1 $f0, 0xB4(sp)
    swc1 $f3, 0x620(a0)
    swc1 $f2, 0x624(a0)
    swc1 $f1, 0x628(a0)
    swc1 $f0, 0x62C(a0)
L001074C4:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L001074C4
    addiu a2, a2, 0x8
    addiu a3, sp, 0x158
    addiu a2, v0, 0xB8
    addiu a1, zero, 0x14
L001074F0:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L001074F0
    addiu a2, a2, 0x8
    addiu a3, sp, 0x1F8
    addiu a2, v0, 0x158
    addiu a1, zero, 0x14
L0010751C:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L0010751C
    addiu a2, a2, 0x8
    addiu a3, sp, 0x298
    addiu a2, v0, 0x1F8
    addiu a1, zero, 0x14
L00107548:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L00107548
    addiu a2, a2, 0x8
    lwc1 $f3, 0x338(sp)
    addiu a0, sp, 0x50
    lwc1 $f2, 0x33C(sp)
    lwc1 $f1, 0x340(sp)
    lwc1 $f0, 0x344(sp)
    swc1 $f3, 0x298(v0)
    swc1 $f2, 0x29C(v0)
    swc1 $f1, 0x2A0(v0)
    jal func_00107C60
    swc1 $f0, 0x2A4(v0)
    lw v1, 0x10(s3)
    addiu a2, sp, 0xB4
    lw v0, 0xA0(sp)
    addiu a0, zero, 0xF
    addu v1, v1, s0
    sw v0, 0x8C0(v1)
    addiu a3, v1, 0x8C0
    lw v0, 0xA4(sp)
    addiu a1, a3, 0x14
    sw v0, 0x8C4(v1)
    lwc1 $f2, 0xA8(sp)
    lwc1 $f1, 0xAC(sp)
    lwc1 $f0, 0xB0(sp)
    swc1 $f2, 0x8C8(v1)
    swc1 $f1, 0x8CC(v1)
    swc1 $f0, 0x8D0(v1)
L001075D0:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    addiu a2, a2, 0x8
    sw v0, 0x4(a1)
    bgtz a0, L001075D0
    addiu a1, a1, 0x8
    addiu a2, sp, 0x12C
    addiu a1, a3, 0x8C
    addiu a0, zero, 0xF
L001075FC:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    addiu a2, a2, 0x8
    sw v0, 0x4(a1)
    bgtz a0, L001075FC
    addiu a1, a1, 0x8
    addiu a2, sp, 0x1A4
    addiu a1, a3, 0x104
    addiu a0, zero, 0xF
L00107628:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    addiu a2, a2, 0x8
    sw v0, 0x4(a1)
    bgtz a0, L00107628
    addiu a1, a1, 0x8
    lwc1 $f2, 0x21C(sp)
    addiu a0, sp, 0x50
    lwc1 $f1, 0x220(sp)
    lwc1 $f0, 0x224(sp)
    swc1 $f2, 0x17C(a3)
    swc1 $f1, 0x180(a3)
    jal func_00107BB0
    swc1 $f0, 0x184(a3)
    lw v1, 0x10(s3)
    addiu a3, sp, 0xC0
    lw v0, 0xA0(sp)
    addiu a1, zero, 0x14
    addu a0, v1, s0
    sw v0, 0xA50(a0)
    lw v1, 0xA4(sp)
    addiu v0, a0, 0xA50
    addiu a2, v0, 0x20
    sw v1, 0xA54(a0)
    lwc1 $f3, 0xB0(sp)
    lwc1 $f2, 0xB4(sp)
    lwc1 $f1, 0xB8(sp)
    lwc1 $f0, 0xBC(sp)
    swc1 $f3, 0xA60(a0)
    swc1 $f2, 0xA64(a0)
    swc1 $f1, 0xA68(a0)
    swc1 $f0, 0xA6C(a0)
L001076B0:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L001076B0
    addiu a2, a2, 0x8
    addiu a3, sp, 0x160
    addiu a2, v0, 0xC0
    addiu a1, zero, 0x14
L001076DC:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L001076DC
    addiu a2, a2, 0x8
    addiu a3, sp, 0x200
    addiu a2, v0, 0x160
    addiu a1, zero, 0x5
L00107708:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L00107708
    addiu a2, a2, 0x8
    lw a0, 0x228(sp)
    lui v1, 0x85
    addiu v1, v1, -0x51C8
    sw a0, 0x188(v0)
    lwc1 $f0, 0x22C(sp)
    swc1 $f0, 0x18C(v0)
    lw v0, 0x10(s3)
    addu v0, v0, s0
    sw zero, 0xBDC(v0)
    lw a0, 0x8C(sp)
    beqz a0, L00107760
    sw v1, 0x90(sp)
    jal func_001084F0
    nop
L00107760:
    lw a0, 0x84(sp)
    lui v0, 0x85
    addiu v0, v0, -0x51C8
    beqz a0, L0010777C
    sw v0, 0x88(sp)
    jal func_001084F0
    nop
L0010777C:
    lw a0, 0x78(sp)
    lui v0, 0x85
    addiu v0, v0, -0x51C8
    beqz a0, L00107798
    sw v0, 0x7C(sp)
    jal func_001084F0
    nop
L00107798:
    lw a0, 0x70(sp)
    lui v0, 0x85
    addiu v0, v0, -0x51C8
    beqz a0, L001077B4
    sw v0, 0x74(sp)
    jal func_001084F0
    nop
L001077B4:
    lw a0, 0x58(sp)
    lui v0, 0x85
    addiu v0, v0, -0x51C8
    beqz a0, L001077D0
    sw v0, 0x5C(sp)
    jal func_001084F0
    nop
L001077D0:
    addiu s1, s1, 0x1
L001077D4:
    lw v0, 0xC(s3)
    slt v0, s1, v0
    bnel v0, zero, L00106F70
    lw v1, 0x18(s3)
    lw v0, 0x10(s3)
    addiu a1, s2, 0x10
    daddu a0, s3, zero
    addiu a2, sp, 0x358
    daddu a3, zero, zero
    jal func_00106950
    sw v0, 0x358(sp)
    b L001078D4
    daddu s1, zero, zero
    sll v1, s1, 1
L0010780C:
    lw a0, 0x10(s3)
    addu a1, v1, s1
    sll a1, a1, 5
    addiu v1, zero, -0x1
    subu a1, a1, s1
    sll s0, a1, 5
    addu a0, a0, s0
    lw a0, 0x4(a0)
    beql a0, v1, L001078D4
    addiu s1, s1, 0x1
    lw a1, -0x51F0(gp)
    lw v1, 0x4(a1)
    sltu at, a0, v1
    beql at, zero, L00107860
    daddu s2, zero, zero
    lw v1, 0x8(a1)
    sll a0, a0, 2
    addu v1, v1, a0
    b L00107860
    lw s2, 0x0(v1)
    daddu s2, zero, zero
L00107860:
    beqz s2, L001078D0
    nop
    lw t9, 0x24(s2)
    lw t9, 0x30(t9)
    jalr ra, t9
    daddu a0, s2, zero
    beql v0, zero, L00107894
    lw t9, 0x24(s2)
    lw v1, 0x1C(s3)
    ori v1, v1, 0x20
    b L001078D0
    sw v1, 0x1C(s3)
    lw t9, 0x24(s2)
L00107894:
    lw t9, 0x2C(t9)
    jalr ra, t9
    daddu a0, s2, zero
    beqz v0, L001078D0
    nop
    lw v1, 0x10(s3)
    addu v1, v1, s0
    lw v1, 0x278(v1)
    addiu v1, v1, -0x3
    sltiu at, v1, 0x2
    beqz at, L001078D0
    nop
    lw v1, 0x1C(s3)
    ori v1, v1, 0x10
    sw v1, 0x1C(s3)
L001078D0:
    addiu s1, s1, 0x1
L001078D4:
    lw v1, 0xC(s3)
    slt v1, s1, v1
    bnel v1, zero, L0010780C
    sll v1, s1, 1
L001078E4:
    ld ra, 0x40(sp)
L001078E8:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x360
}
#pragma schedule on

