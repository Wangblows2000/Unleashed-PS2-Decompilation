/* ASM FALLBACK: C attempt matched except reload of the 0.8f literal in the clamp store (6 attempts) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_00164070(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001F8BE0(void);
extern "C" void func_001F92E0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9510(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001F9E80(void);
extern "C" void func_001FA490(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C50D0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004A6A40(void) {
    addiu sp, sp, -0x100
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    jal func_00164070
    sq s0, 0x0(sp)
    daddu s0, v0, zero
    addiu a0, sp, 0xF0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xFC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xEC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xDC(sp)
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xCC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xF0
    sw v0, 0xBC(sp)
    lui v0, 0x3F80
    sw zero, 0xB0(sp)
    sw v0, 0xB4(sp)
    lw v0, -0x5028(gp)
    sw zero, 0xB8(sp)
    jal func_000DB420
    addiu a2, v0, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xF0
    sw v0, 0x9C(sp)
    jal func_000ED2F0
    addiu a2, s0, 0x520
    addiu a0, sp, 0x70
    addiu a1, sp, 0xE0
    jal func_000DB420
    addiu a2, sp, 0x80
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    jal Vec3_Normalize
    sw v0, 0x8C(sp)
    lwc1 f2, 0xA10(s0)
    lwc1 f1, 0xB30(s0)
    lwc1 f0, -0x791C(gp)
    add.s f1, f1, f2
    c.le.s f1, f0
    bc1t @L004A6B40
    swc1 f1, 0xB30(s0)
    lwc1 f0, -0x791C(gp)
    swc1 f0, 0xB30(s0)
@L004A6B40:
    lwc1 f12, 0xB30(s0)
    addiu a0, sp, 0x60
    addiu a1, s0, 0xAA0
    jal func_001F9510
    addiu a2, sp, 0xE0
    addiu a0, sp, 0x50
    addiu a1, sp, 0xD0
    jal func_000DB420
    addiu a2, sp, 0x60
    lwc1 f0, 0xD0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x40
    lwc1 f1, 0xD4(sp)
    sw v0, 0x5C(sp)
    neg.s f0, f0
    sw v0, 0x6C(sp)
    swc1 f0, 0xC0(sp)
    addiu a1, sp, 0xB0
    lwc1 f0, 0xD8(sp)
    addiu a2, sp, 0xC0
    neg.s f1, f1
    swc1 f1, 0xC4(sp)
    neg.s f0, f0
    jal func_001F8BE0
    swc1 f0, 0xC8(sp)
    lwc1 f0, 0x48(sp)
    lui a1, 0x7C
    lwc1 f2, 0x40(sp)
    addiu a0, s0, 0xAF0
    lwc1 f1, 0x44(sp)
    addiu a1, a1, 0x2DE0
    swc1 f0, 0xA8(sp)
    lwc1 f0, 0x4C(sp)
    swc1 f2, 0xA0(sp)
    swc1 f1, 0xA4(sp)
    jal func_001FA490
    swc1 f0, 0xAC(sp)
    addiu a0, s0, 0xAF0
    jal func_001F9D70
    addiu a1, s0, 0x520
    addiu a0, s0, 0xAF0
    jal func_001F9E80
    addiu a1, sp, 0xA0
    lwc1 f12, 0xA08(s0)
    addiu a0, sp, 0x30
    jal func_0016F6D0
    addiu a1, sp, 0xD0
    addiu a0, s0, 0x520
    jal func_001F92E0
    addiu a1, sp, 0x30
    lui a0, 0x85
    lw v1, -0x4D0C(gp)
    addiu a0, a0, -0x5D40
    sw a0, 0x3C(sp)
    bnez v1, @L004A6C6C
    lw s1, 0xB38(s0)
    lb v1, -0x5344(gp)
    bnez v1, @L004A6C60
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7CC0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
@L004A6C60:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
@L004A6C6C:
    lw a0, -0x4D0C(gp)
    beqz a0, @L004A6C9C
    nop
    lbu v1, 0x0(a0)
    beqz v1, @L004A6C9C
    nop
    lw a0, 0x4(a0)
    beqz a0, @L004A6C9C
    nop
    daddu a1, s1, zero
    jal func_002C50D0
    addiu a2, s0, 0x520
@L004A6C9C:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xBC(sp)
    sw v1, 0xCC(sp)
    sw v1, 0xDC(sp)
    sw v1, 0xEC(sp)
    sw v1, 0xFC(sp)
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
