/* ASM FALLBACK: C reproduces code but MW assigns the four column temporaries stack slots in reverse order */
#include "common.h"
extern "C" void func_001F1770(void);
extern "C" void func_001F17A0(void);
extern "C" void func_001F17B0(void);
extern "C" void func_001F17E0(void);
extern "C" void func_001F17F0(void);
extern "C" void func_001F1800(void);
extern "C" void func_001F1810(void);
extern "C" void func_001F1830(void);
extern "C" void func_001F1840(void);
#pragma schedule off
extern "C" asm void func_001F1450(void) {
    addiu sp, sp, -0x120
    lui v0, 0x3F80
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw zero, 0xA0(sp)
    daddu s0, a0, zero
    sw zero, 0xA4(sp)
    addiu a0, sp, 0xE0
    sw zero, 0xA8(sp)
    sw v0, 0xAC(sp)
    lwc1 $f3, 0x38(a1)
    lwc1 $f2, 0x28(a1)
    lwc1 $f1, 0x18(a1)
    lwc1 $f0, 0x8(a1)
    swc1 $f0, 0xB0(sp)
    swc1 $f1, 0xB4(sp)
    swc1 $f2, 0xB8(sp)
    swc1 $f3, 0xBC(sp)
    lwc1 $f3, 0x34(a1)
    lwc1 $f2, 0x24(a1)
    lwc1 $f1, 0x14(a1)
    lwc1 $f0, 0x4(a1)
    swc1 $f0, 0xC0(sp)
    swc1 $f1, 0xC4(sp)
    swc1 $f2, 0xC8(sp)
    swc1 $f3, 0xCC(sp)
    lwc1 $f3, 0x30(a1)
    lwc1 $f2, 0x20(a1)
    lwc1 $f1, 0x10(a1)
    lwc1 $f0, 0x0(a1)
    swc1 $f0, 0xD0(sp)
    daddu a1, zero, zero
    swc1 $f1, 0xD4(sp)
    swc1 $f2, 0xD8(sp)
    jal func_001F1840
    swc1 $f3, 0xDC(sp)
    daddu s4, v0, zero
    addiu a0, sp, 0xD0
    jal func_001F1830
    daddu a1, zero, zero
    daddu s3, v0, zero
    addiu a0, sp, 0xC0
    jal func_001F1830
    daddu a1, zero, zero
    daddu s2, v0, zero
    addiu a0, sp, 0xB0
    jal func_001F1830
    daddu a1, zero, zero
    daddu s1, v0, zero
    addiu a0, sp, 0xA0
    jal func_001F1830
    daddu a1, zero, zero
    lwc1 $f12, 0x0(s3)
    lwc1 $f13, 0x0(s2)
    lwc1 $f14, 0x0(s1)
    lwc1 $f15, 0x0(v0)
    jal func_001F1810
    daddu a0, s4, zero
    addiu a0, sp, 0xE0
    jal func_001F1840
    addiu a1, zero, 0x1
    daddu s4, v0, zero
    addiu a0, sp, 0xD0
    jal func_001F1830
    addiu a1, zero, 0x1
    daddu s3, v0, zero
    addiu a0, sp, 0xC0
    jal func_001F1830
    addiu a1, zero, 0x1
    daddu s2, v0, zero
    addiu a0, sp, 0xB0
    jal func_001F1830
    addiu a1, zero, 0x1
    daddu s1, v0, zero
    addiu a0, sp, 0xA0
    jal func_001F1830
    addiu a1, zero, 0x1
    lwc1 $f12, 0x0(s3)
    lwc1 $f13, 0x0(s2)
    lwc1 $f14, 0x0(s1)
    lwc1 $f15, 0x0(v0)
    jal func_001F1810
    daddu a0, s4, zero
    addiu a0, sp, 0xE0
    jal func_001F1840
    addiu a1, zero, 0x2
    daddu s4, v0, zero
    addiu a0, sp, 0xD0
    jal func_001F1830
    addiu a1, zero, 0x2
    daddu s3, v0, zero
    addiu a0, sp, 0xC0
    jal func_001F1830
    addiu a1, zero, 0x2
    daddu s2, v0, zero
    addiu a0, sp, 0xB0
    jal func_001F1830
    addiu a1, zero, 0x2
    daddu s1, v0, zero
    addiu a0, sp, 0xA0
    jal func_001F1830
    addiu a1, zero, 0x2
    lwc1 $f12, 0x0(s3)
    lwc1 $f13, 0x0(s2)
    lwc1 $f14, 0x0(s1)
    lwc1 $f15, 0x0(v0)
    jal func_001F1810
    daddu a0, s4, zero
    addiu a0, sp, 0xE0
    jal func_001F1840
    addiu a1, zero, 0x3
    daddu s4, v0, zero
    addiu a0, sp, 0xD0
    jal func_001F1830
    addiu a1, zero, 0x3
    daddu s3, v0, zero
    addiu a0, sp, 0xC0
    jal func_001F1830
    addiu a1, zero, 0x3
    daddu s2, v0, zero
    addiu a0, sp, 0xB0
    jal func_001F1830
    addiu a1, zero, 0x3
    daddu s1, v0, zero
    addiu a0, sp, 0xA0
    jal func_001F1830
    addiu a1, zero, 0x3
    lwc1 $f12, 0x0(s3)
    lwc1 $f13, 0x0(s2)
    lwc1 $f14, 0x0(s1)
    lwc1 $f15, 0x0(v0)
    jal func_001F1810
    daddu a0, s4, zero
    jal func_001F1800
    daddu a0, s0, zero
    jal func_001F17F0
    addiu a0, s0, 0x30
    addiu a0, sp, 0xE0
    jal func_001F17E0
    daddu a1, zero, zero
    daddu a1, v0, zero
    jal func_001F17B0
    addiu a0, sp, 0x90
    addiu a0, sp, 0xE0
    jal func_001F17E0
    addiu a1, zero, 0x1
    daddu a1, v0, zero
    jal func_001F17B0
    addiu a0, sp, 0x80
    addiu a0, sp, 0xE0
    jal func_001F17E0
    addiu a1, zero, 0x2
    daddu a1, v0, zero
    jal func_001F17B0
    addiu a0, sp, 0x70
    addiu a0, sp, 0xE0
    jal func_001F17E0
    addiu a1, zero, 0x3
    daddu a1, v0, zero
    jal func_001F17B0
    addiu a0, sp, 0x60
    daddu a0, s0, zero
    jal func_001F17A0
    daddu a1, zero, zero
    daddu a0, v0, zero
    jal func_001F1770
    addiu a1, sp, 0x90
    daddu a0, s0, zero
    jal func_001F17A0
    addiu a1, zero, 0x1
    daddu a0, v0, zero
    jal func_001F1770
    addiu a1, sp, 0x80
    daddu a0, s0, zero
    jal func_001F17A0
    addiu a1, zero, 0x2
    daddu a0, v0, zero
    jal func_001F1770
    addiu a1, sp, 0x70
    daddu a0, s0, zero
    jal func_001F17A0
    addiu a1, zero, 0x3
    daddu a0, v0, zero
    jal func_001F1770
    addiu a1, sp, 0x60
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

