/* ASM FALLBACK: 4 C attempts did not reproduce the original (callee-saved register allocation) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_001DA7A0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001FA590(void);
extern "C" void func_001FA620(void);
extern "C" void func_00227A80(void);
extern "C" void func_0022A4E0(void);
extern "C" void func_0022A800(void);
extern "C" void func_0022A8B0(void);
extern "C" void func_0022ADE0(void);
extern "C" void func_0022AE10(void);
extern "C" void func_0022AF40(void);
extern "C" void func_0022AF70(void);
extern "C" void func_0022B9F0(void);
extern "C" void func_0022BA60(void);
extern "C" void func_0022BAD0(void);
extern "C" void func_0022BB40(void);
extern "C" void Vector44_ConstructFill(void);
extern "C" void func_0022BCF0(void);
#pragma schedule off
extern "C" asm void func_0022A960(void) {
    addiu sp, sp, -0x1D0
    addiu v0, zero, 0x2C
    sd ra, 0xA0(sp)
    addiu v1, sp, 0xC0
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    daddu fp, t0, zero
    sq s6, 0x70(sp)
    daddu s7, a2, zero
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a3, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f20, 0x0(sp)
    daddu s0, a0, zero
    lw s3, 0xC(a1)
    mov.s $f20, $f12
    sw t1, 0xBC(sp)
    addiu a0, sp, 0x1C0
    sw zero, 0x1C0(sp)
    sw zero, 0x1C4(sp)
    beqz v1, L0022A9EC
    sw zero, 0x1C8(sp)
    addu a2, v1, zero
L0022A9D0:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0022A9D0
    nop
L0022A9EC:
    jal Vector44_ConstructFill
    daddu a1, s3, zero
    lw a1, 0x1C8(sp)
    jal func_00227A80
    daddu a0, s1, zero
    bnel v0, zero, L0022AA1C
    addiu v0, s3, -0x1
    addiu a0, sp, 0x1C0
    jal func_0022BCF0
    daddu a1, zero, zero
    b L0022ADAC
    ld ra, 0xA0(sp)
L0022AA1C:
    addiu a0, zero, 0xC
    sll s1, v0, 1
    jal func_000D6BD0
    sll s2, s3, 1
    beql v0, zero, L0022AA44
    daddu a1, v0, zero
    sw zero, 0x0(v0)
    sw zero, 0x4(v0)
    sw zero, 0x8(v0)
    daddu a1, v0, zero
L0022AA44:
    jal func_0022AF70
    addiu a0, sp, 0x1B8
    addiu a0, sp, 0x1B8
    jal func_0022AF40
    addiu a1, s0, 0x4
    addiu a0, sp, 0x1B8
    jal func_0022A8B0
    addiu a1, zero, -0x1
    jal func_000D6BD0
    addiu a0, zero, 0xC
    beql v0, zero, L0022AA84
    daddu a1, v0, zero
    sw zero, 0x0(v0)
    sw zero, 0x4(v0)
    sw zero, 0x8(v0)
    daddu a1, v0, zero
L0022AA84:
    jal func_0022AE10
    addiu a0, sp, 0x1B0
    addiu a0, sp, 0x1B0
    jal func_0022ADE0
    addiu a1, s0, 0xC
    addiu a0, sp, 0x1B0
    jal func_0022A800
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    sll v0, s2, 1
    addu a1, v0, s2
    jal func_0022BAD0
    addiu a2, gp, -0x6C78
    lw a0, 0xC(s0)
    sll v0, s1, 1
    addu a1, v0, s1
    jal func_0022BB40
    addiu a2, gp, -0x6C74
    addiu v0, zero, 0xC
    sw s2, 0x190(sp)
    sw v0, 0x198(sp)
    addiu v0, zero, 0x6
    sw v0, 0x1A4(sp)
    lw a0, 0x4(s0)
    jal func_0022BA60
    daddu a1, zero, zero
    sw s1, 0x19C(sp)
    sw v0, 0x194(sp)
    lw a0, 0xC(s0)
    jal func_0022B9F0
    daddu a1, zero, zero
    sw v0, 0x1A0(sp)
    daddu s2, zero, zero
    b L0022ACD0
    daddu s1, zero, zero
L0022AB10:
    lw v1, 0x1C8(sp)
    addu a0, v0, s1
    sll a1, a0, 1
    lui v0, 0x85
    addu a2, a1, s1
    addiu v0, v0, -0x5D40
    sll a3, a2, 2
    addiu a0, sp, 0x170
    addu v1, v1, a3
    addiu a1, sp, 0x140
    lwc1 $f2, 0x10(v1)
    addiu a2, sp, 0x130
    lwc1 $f1, 0xC(v1)
    lwc1 $f0, 0x8(v1)
    swc1 $f0, 0x180(sp)
    sw v0, 0x18C(sp)
    swc1 $f1, 0x184(sp)
    swc1 $f2, 0x188(sp)
    lwc1 $f2, 0x28(v1)
    lwc1 $f1, 0x24(v1)
    lwc1 $f0, 0x20(v1)
    swc1 $f0, 0x140(sp)
    sw v0, 0x14C(sp)
    swc1 $f1, 0x144(sp)
    swc1 $f2, 0x148(sp)
    lwc1 $f2, 0x1C(v1)
    lwc1 $f1, 0x18(v1)
    lwc1 $f0, 0x14(v1)
    sw v0, 0x13C(sp)
    swc1 $f0, 0x130(sp)
    swc1 $f1, 0x134(sp)
    jal func_001DA7A0
    swc1 $f2, 0x138(sp)
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    daddu a1, s4, zero
    sw v0, 0x13C(sp)
    addiu a2, sp, 0x180
    jal func_001FA590
    sw v0, 0x14C(sp)
    addiu a0, sp, 0x110
    addiu a1, sp, 0x180
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    daddu a1, s4, zero
    sw v0, 0x11C(sp)
    addiu a2, sp, 0x170
    jal func_001FA620
    sw v0, 0x12C(sp)
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x170
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    sw v0, 0xFC(sp)
    jal Vec3_Normalize
    sw v0, 0x10C(sp)
    addiu a0, sp, 0x170
    jal func_001F94D0
    mov.s $f12, $f20
    addiu a0, sp, 0x160
    addiu a1, sp, 0x180
    jal func_000ED300
    addiu a2, sp, 0x170
    lw a0, 0x4(s0)
    jal func_0022BA60
    daddu a1, s2, zero
    lwc1 $f0, 0x160(sp)
    swc1 $f0, 0x0(v0)
    lw a0, 0x4(s0)
    jal func_0022BA60
    addiu a1, s2, 0x1
    lwc1 $f0, 0x164(sp)
    swc1 $f0, 0x0(v0)
    lw a0, 0x4(s0)
    jal func_0022BA60
    addiu a1, s2, 0x2
    lwc1 $f0, 0x168(sp)
    addiu a0, sp, 0x150
    addiu a1, sp, 0x180
    addiu a2, sp, 0x170
    jal func_000ED2F0
    swc1 $f0, 0x0(v0)
    lw a0, 0x4(s0)
    jal func_0022BA60
    addiu a1, s2, 0x3
    lwc1 $f0, 0x150(sp)
    swc1 $f0, 0x0(v0)
    lw a0, 0x4(s0)
    jal func_0022BA60
    addiu a1, s2, 0x4
    lwc1 $f0, 0x154(sp)
    addiu a1, s2, 0x5
    swc1 $f0, 0x0(v0)
    lw a0, 0x4(s0)
    jal func_0022BA60
    addiu s2, s2, 0x6
    lwc1 $f0, 0x158(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    addiu s1, s1, 0x1
    swc1 $f0, 0x0(v0)
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
L0022ACD0:
    sltu v0, s1, s3
    bnel v0, zero, L0022AB10
    sll v0, s1, 2
    daddu s5, zero, zero
    b L0022AD64
    daddu s4, zero, zero
L0022ACE8:
    sll v0, s4, 1
    andi s1, v0, 0xFFFF
    jal func_0022B9F0
    daddu a1, s5, zero
    sh s1, 0x0(v0)
    lw a0, 0xC(s0)
    jal func_0022B9F0
    addiu a1, s5, 0x1
    andi s2, s1, 0xFFFF
    addiu s1, s2, 0x2
    sh s1, 0x0(v0)
    lw a0, 0xC(s0)
    jal func_0022B9F0
    addiu a1, s5, 0x2
    addiu s6, s2, 0x1
    sh s6, 0x0(v0)
    lw a0, 0xC(s0)
    jal func_0022B9F0
    addiu a1, s5, 0x3
    sh s6, 0x0(v0)
    lw a0, 0xC(s0)
    jal func_0022B9F0
    addiu a1, s5, 0x4
    sh s1, 0x0(v0)
    addiu a1, s5, 0x5
    lw a0, 0xC(s0)
    jal func_0022B9F0
    addiu s5, s5, 0x6
    addiu v1, s2, 0x3
    addiu s4, s4, 0x1
    sh v1, 0x0(v0)
L0022AD64:
    addiu v0, s3, -0x1
    sltu v0, s4, v0
    bnel v0, zero, L0022ACE8
    lw a0, 0xC(s0)
    lw a2, 0xBC(sp)
    daddu a1, fp, zero
    jal func_0022A4E0
    addiu a0, sp, 0x190
    lw t9, 0x0(s0)
    daddu a1, v0, zero
    daddu a2, s7, zero
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
    addiu a0, sp, 0x1C0
    jal func_0022BCF0
    daddu a1, zero, zero
    ld ra, 0xA0(sp)
L0022ADAC:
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
    addiu sp, sp, 0x1D0
}
#pragma schedule on

