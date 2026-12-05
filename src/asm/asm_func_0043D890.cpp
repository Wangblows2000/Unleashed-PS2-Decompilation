/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_00170A40(void);
#pragma schedule off
extern "C" asm void func_0043D890(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_00170A40
    sq s0, 0x0(sp)
    lw s0, 0x4AC(v0)
    addiu a1, sp, 0xBC
    addiu a2, sp, 0xB8
    addiu a3, zero, 0x80
    jal func_00167510
    daddu a0, s0, zero
    beql v0, zero, L0043D8D8
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0xBC(sp)
    lwc1 $f1, 0xB8(sp)
    mul.s $f0, $f1, $f0
L0043D8D8:
    swc1 $f0, -0x5E9C(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xB4
    addiu a2, sp, 0xB0
    jal func_00167510
    addiu a3, zero, 0x81
    beql v0, zero, L0043D908
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0xB4(sp)
    lwc1 $f1, 0xB0(sp)
    mul.s $f0, $f1, $f0
L0043D908:
    swc1 $f0, -0x5E98(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xAC
    addiu a2, sp, 0xA8
    jal func_00167510
    addiu a3, zero, 0x82
    beql v0, zero, L0043D938
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0xAC(sp)
    lwc1 $f1, 0xA8(sp)
    mul.s $f0, $f1, $f0
L0043D938:
    swc1 $f0, -0x5E94(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xA4
    addiu a2, sp, 0xA0
    jal func_00167510
    addiu a3, zero, 0x83
    beql v0, zero, L0043D968
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0xA4(sp)
    lwc1 $f1, 0xA0(sp)
    mul.s $f0, $f1, $f0
L0043D968:
    swc1 $f0, -0x5E90(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x9C
    addiu a2, sp, 0x98
    jal func_00167510
    addiu a3, zero, 0x84
    beql v0, zero, L0043D998
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x9C(sp)
    lwc1 $f1, 0x98(sp)
    mul.s $f0, $f1, $f0
L0043D998:
    swc1 $f0, -0x5E8C(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x94
    addiu a2, sp, 0x90
    jal func_00167510
    addiu a3, zero, 0x85
    beql v0, zero, L0043D9C8
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x94(sp)
    lwc1 $f1, 0x90(sp)
    mul.s $f0, $f1, $f0
L0043D9C8:
    swc1 $f0, -0x5E88(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x8C
    addiu a2, sp, 0x88
    jal func_00167510
    addiu a3, zero, 0x86
    beql v0, zero, L0043D9F8
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x8C(sp)
    lwc1 $f1, 0x88(sp)
    mul.s $f0, $f1, $f0
L0043D9F8:
    swc1 $f0, -0x5E84(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x84
    addiu a2, sp, 0x80
    jal func_00167510
    addiu a3, zero, 0x87
    beql v0, zero, L0043DA28
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x84(sp)
    lwc1 $f1, 0x80(sp)
    mul.s $f0, $f1, $f0
L0043DA28:
    swc1 $f0, -0x5E80(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x7C
    addiu a2, sp, 0x78
    jal func_00167510
    addiu a3, zero, 0x88
    beql v0, zero, L0043DA58
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x7C(sp)
    lwc1 $f1, 0x78(sp)
    mul.s $f0, $f1, $f0
L0043DA58:
    swc1 $f0, -0x5E7C(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x74
    addiu a2, sp, 0x70
    jal func_00167510
    addiu a3, zero, 0x89
    beql v0, zero, L0043DA88
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x74(sp)
    lwc1 $f1, 0x70(sp)
    mul.s $f0, $f1, $f0
L0043DA88:
    swc1 $f0, -0x5E78(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x6C
    addiu a2, sp, 0x68
    jal func_00167510
    addiu a3, zero, 0x8A
    beql v0, zero, L0043DAB8
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x6C(sp)
    lwc1 $f1, 0x68(sp)
    mul.s $f0, $f1, $f0
L0043DAB8:
    swc1 $f0, -0x5E74(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x64
    addiu a2, sp, 0x60
    jal func_00167510
    addiu a3, zero, 0x8B
    beql v0, zero, L0043DAE8
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x64(sp)
    lwc1 $f1, 0x60(sp)
    mul.s $f0, $f1, $f0
L0043DAE8:
    swc1 $f0, -0x5E70(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x5C
    addiu a2, sp, 0x58
    jal func_00167510
    addiu a3, zero, 0x8C
    beql v0, zero, L0043DB18
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x5C(sp)
    lwc1 $f1, 0x58(sp)
    mul.s $f0, $f1, $f0
L0043DB18:
    swc1 $f0, -0x5E6C(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x54
    addiu a2, sp, 0x50
    jal func_00167510
    addiu a3, zero, 0x8D
    beql v0, zero, L0043DB48
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x54(sp)
    lwc1 $f1, 0x50(sp)
    mul.s $f0, $f1, $f0
L0043DB48:
    swc1 $f0, -0x5E68(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x4C
    addiu a2, sp, 0x48
    jal func_00167510
    addiu a3, zero, 0x8E
    beql v0, zero, L0043DB78
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x4C(sp)
    lwc1 $f1, 0x48(sp)
    mul.s $f0, $f1, $f0
L0043DB78:
    swc1 $f0, -0x5E60(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x44
    addiu a2, sp, 0x40
    jal func_00167510
    addiu a3, zero, 0x8F
    beql v0, zero, L0043DBA8
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x44(sp)
    lwc1 $f1, 0x40(sp)
    mul.s $f0, $f1, $f0
L0043DBA8:
    swc1 $f0, -0x5E64(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0x3C
    addiu a2, sp, 0x38
    jal func_00167510
    addiu a3, zero, 0x90
    beql v0, zero, L0043DBD8
    lwc1 $f0, -0x48B4(gp)
    jal func_00167660
    lw a0, 0x3C(sp)
    lwc1 $f1, 0x38(sp)
    mul.s $f0, $f1, $f0
L0043DBD8:
    swc1 $f0, -0x5E5C(gp)
    daddu a0, s1, zero
    sb zero, 0xC1(s1)
    lw t9, 0x0(s1)
    lw t9, 0x34(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

