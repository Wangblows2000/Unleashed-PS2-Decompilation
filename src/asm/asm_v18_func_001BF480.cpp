/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016C040(void);
extern "C" void func_0017ADB0(void);
extern "C" void func_001C57E0(void);
extern "C" void func_001CA450(void);
extern "C" void func_001CA580(void);
extern "C" void func_001CA640(void);
extern "C" void func_001DC4E0(void);
extern "C" void func_001FC2E0(void);
extern "C" void func_00552A30(void);
extern "C" void hkpCapsuleShape_Construct(void);
#pragma schedule off
extern "C" asm void func_001BF480(void) {
    addiu sp, sp, -0x150
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_0017ADB0
    sq s0, 0x0(sp)
    jal func_001C57E0
    daddu a0, s1, zero
    daddu s0, v0, zero
    jal func_0016C040
    daddu a0, s1, zero
    jal func_001CA450
    daddu a0, s1, zero
    lw a0, 0x394(s1)
    beql a0, zero, L001BF50C
    lw a0, 0x398(s1)
    lhu v0, 0x4(a0)
    beql v0, zero, L001BF508
    sw zero, 0x394(s1)
    lh v0, 0x6(a0)
    addiu v0, v0, -0x1
    sh v0, 0x6(a0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L001BF504
    nop
    beqz a0, L001BF504
    nop
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001BF504:
    sw zero, 0x394(s1)
L001BF508:
    lw a0, 0x398(s1)
L001BF50C:
    beql a0, zero, L001BF55C
    lw a0, 0x39C(s1)
    lhu v0, 0x4(a0)
    beql v0, zero, L001BF558
    sw zero, 0x398(s1)
    lh v0, 0x6(a0)
    addiu v0, v0, -0x1
    sh v0, 0x6(a0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L001BF554
    nop
    beqz a0, L001BF554
    nop
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001BF554:
    sw zero, 0x398(s1)
L001BF558:
    lw a0, 0x39C(s1)
L001BF55C:
    beql a0, zero, L001BF5AC
    lw a0, 0x3A0(s1)
    lhu v0, 0x4(a0)
    beql v0, zero, L001BF5A8
    sw zero, 0x39C(s1)
    lh v0, 0x6(a0)
    addiu v0, v0, -0x1
    sh v0, 0x6(a0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L001BF5A4
    nop
    beqz a0, L001BF5A4
    nop
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001BF5A4:
    sw zero, 0x39C(s1)
L001BF5A8:
    lw a0, 0x3A0(s1)
L001BF5AC:
    beql a0, zero, L001BF5FC
    lw a0, -0x5018(gp)
    lhu v0, 0x4(a0)
    beql v0, zero, L001BF5F8
    sw zero, 0x3A0(s1)
    lh v0, 0x6(a0)
    addiu v0, v0, -0x1
    sh v0, 0x6(a0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L001BF5F4
    nop
    beqz a0, L001BF5F4
    nop
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001BF5F4:
    sw zero, 0x3A0(s1)
L001BF5F8:
    lw a0, -0x5018(gp)
L001BF5FC:
    addiu a1, zero, 0x40
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x40
    daddu s2, v0, zero
    beqz s2, L001BF6B0
    sh v1, 0x4(v0)
    lwc1 $f0, -0x7D4C(gp)
    sw zero, 0xA0(sp)
    sw zero, 0xA8(sp)
    addiu a1, sp, 0x14C
    sw zero, 0xAC(sp)
    addiu a2, sp, 0x148
    swc1 $f0, 0xA4(sp)
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0x60
    beql v0, zero, L001BF658
    lwc1 $f0, -0x506C(gp)
    jal func_00167660
    lw a0, 0x14C(sp)
    lwc1 $f1, 0x148(sp)
    mul.s $f0, $f1, $f0
L001BF658:
    swc1 $f0, 0xB4(sp)
    sw zero, 0xB0(sp)
    sw zero, 0xB8(sp)
    addiu a1, sp, 0x144
    sw zero, 0xBC(sp)
    addiu a2, sp, 0x140
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0x5F
    beql v0, zero, L001BF694
    lwc1 $f1, -0x506C(gp)
    jal func_00167660
    lw a0, 0x144(sp)
    lwc1 $f1, 0x140(sp)
    mul.s $f1, $f1, $f0
L001BF694:
    lwc1 $f0, -0x7DA4(gp)
    daddu a0, s2, zero
    addiu a1, sp, 0xA0
    addiu a2, sp, 0xB0
    jal hkpCapsuleShape_Construct
    add.s $f12, $f0, $f1
    daddu s2, v0, zero
L001BF6B0:
    sw s2, 0x394(s1)
    addiu a1, zero, 0x40
    lw a0, -0x5018(gp)
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x40
    daddu s2, v0, zero
    beqz s2, L001BF76C
    sh v1, 0x4(v0)
    lwc1 $f0, -0x7D4C(gp)
    sw zero, 0x80(sp)
    sw zero, 0x88(sp)
    addiu a1, sp, 0x13C
    sw zero, 0x8C(sp)
    addiu a2, sp, 0x138
    swc1 $f0, 0x84(sp)
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0x61
    beql v0, zero, L001BF714
    lwc1 $f0, -0x506C(gp)
    jal func_00167660
    lw a0, 0x13C(sp)
    lwc1 $f1, 0x138(sp)
    mul.s $f0, $f1, $f0
L001BF714:
    swc1 $f0, 0x94(sp)
    sw zero, 0x90(sp)
    sw zero, 0x98(sp)
    addiu a1, sp, 0x134
    sw zero, 0x9C(sp)
    addiu a2, sp, 0x130
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0x5F
    beql v0, zero, L001BF750
    lwc1 $f1, -0x506C(gp)
    jal func_00167660
    lw a0, 0x134(sp)
    lwc1 $f1, 0x130(sp)
    mul.s $f1, $f1, $f0
L001BF750:
    lwc1 $f0, -0x7DA4(gp)
    daddu a0, s2, zero
    addiu a1, sp, 0x80
    addiu a2, sp, 0x90
    jal hkpCapsuleShape_Construct
    add.s $f12, $f0, $f1
    daddu s2, v0, zero
L001BF76C:
    sw s2, 0x398(s1)
    addiu a1, zero, 0x40
    lw a0, -0x5018(gp)
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x40
    daddu s2, v0, zero
    beqz s2, L001BF828
    sh v1, 0x4(v0)
    lwc1 $f0, -0x7D4C(gp)
    sw zero, 0x60(sp)
    sw zero, 0x68(sp)
    addiu a1, sp, 0x12C
    sw zero, 0x6C(sp)
    addiu a2, sp, 0x128
    swc1 $f0, 0x64(sp)
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0x60
    beql v0, zero, L001BF7D0
    lwc1 $f0, -0x506C(gp)
    jal func_00167660
    lw a0, 0x12C(sp)
    lwc1 $f1, 0x128(sp)
    mul.s $f0, $f1, $f0
L001BF7D0:
    swc1 $f0, 0x74(sp)
    sw zero, 0x70(sp)
    sw zero, 0x78(sp)
    addiu a1, sp, 0x124
    sw zero, 0x7C(sp)
    addiu a2, sp, 0x120
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0x5F
    beql v0, zero, L001BF80C
    lwc1 $f1, -0x506C(gp)
    jal func_00167660
    lw a0, 0x124(sp)
    lwc1 $f1, 0x120(sp)
    mul.s $f1, $f1, $f0
L001BF80C:
    lwc1 $f0, -0x7DA4(gp)
    daddu a0, s2, zero
    addiu a1, sp, 0x60
    addiu a2, sp, 0x70
    jal hkpCapsuleShape_Construct
    add.s $f12, $f0, $f1
    daddu s2, v0, zero
L001BF828:
    sw s2, 0x39C(s1)
    addiu a1, zero, 0x40
    lw a0, -0x5018(gp)
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x40
    daddu a0, v0, zero
    beqz a0, L001BF888
    sh v1, 0x4(v0)
    lwc1 $f0, -0x7D4C(gp)
    lui v0, 0x3F80
    lwc1 $f12, -0x7EC0(gp)
    sw v0, 0x54(sp)
    addiu a1, sp, 0x40
    addiu a2, sp, 0x50
    swc1 $f0, 0x44(sp)
    sw zero, 0x50(sp)
    sw zero, 0x58(sp)
    sw zero, 0x5C(sp)
    sw zero, 0x40(sp)
    sw zero, 0x48(sp)
    jal hkpCapsuleShape_Construct
    sw zero, 0x4C(sp)
    daddu a0, v0, zero
L001BF888:
    sw a0, 0x3A0(s1)
    lui a1, 0x7C
    addiu a1, a1, -0x67F0
    addiu a0, sp, 0x110
    jal func_000DCC90
    sw zero, 0x3A4(s1)
    lw a1, 0x3A4(s1)
    lui t1, 0x7C
    lw a3, 0x394(s1)
    daddu a0, s1, zero
    lw t0, -0x4FAC(gp)
    addiu a2, sp, 0x110
    addiu t1, t1, 0x2DE0
    jal func_001CA580
    addiu t2, zero, 0x1
    addiu a0, sp, 0x110
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a2, 0x3A4(s1)
    addiu a0, sp, 0x108
    jal func_001CA640
    daddu a1, s1, zero
    lw a0, 0x108(sp)
    jal func_001FC2E0
    addiu a1, zero, 0x6
    lw s0, 0x10C(sp)
    beql s0, zero, L001BF93C
    addiu v0, zero, 0x1
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BF938
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BF938
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001BF938:
    addiu v0, zero, 0x1
L001BF93C:
    lui a1, 0x7C
    addiu a0, sp, 0xF8
    sw v0, 0x3A8(s1)
    jal func_000DCC90
    addiu a1, a1, -0x67F0
    lw a1, 0x3A8(s1)
    lui t1, 0x7C
    lw a3, 0x398(s1)
    daddu a0, s1, zero
    lw t0, -0x4FAC(gp)
    addiu a2, sp, 0xF8
    addiu t1, t1, 0x2DE0
    jal func_001CA580
    addiu t2, zero, 0x1
    addiu a0, sp, 0xF8
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a2, 0x3A8(s1)
    addiu a0, sp, 0xF0
    jal func_001CA640
    daddu a1, s1, zero
    lw a0, 0xF0(sp)
    jal func_001FC2E0
    addiu a1, zero, 0x6
    lw s0, 0xF4(sp)
    beql s0, zero, L001BF9EC
    addiu v0, zero, 0x2
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BF9E8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BF9E8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001BF9E8:
    addiu v0, zero, 0x2
L001BF9EC:
    lui a1, 0x7C
    addiu a0, sp, 0xE0
    sw v0, 0x3AC(s1)
    jal func_000DCC90
    addiu a1, a1, -0x67F0
    lw a1, 0x3AC(s1)
    lui t1, 0x7C
    lw a3, 0x39C(s1)
    daddu a0, s1, zero
    lw t0, -0x4FAC(gp)
    addiu a2, sp, 0xE0
    addiu t1, t1, 0x2DE0
    jal func_001CA580
    addiu t2, zero, 0x1
    addiu a0, sp, 0xE0
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a2, 0x3AC(s1)
    addiu a0, sp, 0xD8
    jal func_001CA640
    daddu a1, s1, zero
    lw a0, 0xD8(sp)
    jal func_001FC2E0
    addiu a1, zero, 0x6
    lw s0, 0xDC(sp)
    beql s0, zero, L001BFA9C
    addiu v0, zero, 0x3
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BFA98
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BFA98
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001BFA98:
    addiu v0, zero, 0x3
L001BFA9C:
    lui a1, 0x7C
    addiu a0, sp, 0xC8
    sw v0, 0x3B0(s1)
    jal func_000DCC90
    addiu a1, a1, -0x67E8
    lw a1, 0x3B0(s1)
    lui t1, 0x7C
    lw a3, 0x3A0(s1)
    daddu a0, s1, zero
    lw t0, -0x4FA8(gp)
    addiu a2, sp, 0xC8
    addiu t1, t1, 0x2DE0
    jal func_001CA580
    addiu t2, zero, 0x1
    addiu a0, sp, 0xC8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xC0
    daddu a1, s1, zero
    jal func_001CA640
    addiu a2, zero, 0x3
    lw a0, 0xC0(sp)
    jal func_001FC2E0
    addiu a1, zero, 0x6
    lw s0, 0xC4(sp)
    beql s0, zero, L001BFB4C
    daddu a0, s1, zero
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BFB48
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BFB48
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001BFB48:
    daddu a0, s1, zero
L001BFB4C:
    jal func_001C57E0
    nop
    daddu a0, v0, zero
    jal func_001DC4E0
    daddu a1, zero, zero
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on

