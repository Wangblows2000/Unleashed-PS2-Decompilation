/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_0010C250(void);
#pragma schedule off
extern "C" asm void CSuperSonic_BuildMessageTable(void) {
    addiu sp, sp, -0x1B0
    addiu a0, zero, 0x18
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lui s1, 0x7C
    daddu s0, a1, zero
    jal func_000D6BD0
    addiu s1, s1, -0x7BC8
    beql v0, zero, L004999E0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x68B0(a0)
    lwc1 $f0, 0x68B8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x158(sp)
    lui a0, 0x86
    swc1 $f0, 0x160(sp)
    addiu a0, a0, -0x4D90
    lwc1 $f2, 0x158(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x15C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x160(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L004999E0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7F
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x12C8
    beql v0, zero, L00499A5C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x68C0(a0)
    lwc1 $f0, 0x68C8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x148(sp)
    lui a0, 0x86
    swc1 $f0, 0x150(sp)
    addiu a0, a0, -0x4DA0
    lwc1 $f2, 0x148(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x14C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x150(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00499A5C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7F
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x1308
    beql v0, zero, L00499AD8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x68D0(a0)
    lwc1 $f0, 0x68D8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x138(sp)
    lui a0, 0x86
    swc1 $f0, 0x140(sp)
    addiu a0, a0, -0x4DB0
    lwc1 $f2, 0x138(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x13C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x140(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00499AD8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7F
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x1278
    beql v0, zero, L00499B54
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x68E0(a0)
    lwc1 $f0, 0x68E8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x128(sp)
    lui a0, 0x86
    swc1 $f0, 0x130(sp)
    addiu a0, a0, -0x4DC0
    lwc1 $f2, 0x128(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x12C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x130(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00499B54:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x988
    beql v0, zero, L00499BD0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x68F0(a0)
    lwc1 $f0, 0x68F8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x118(sp)
    lui a0, 0x86
    swc1 $f0, 0x120(sp)
    addiu a0, a0, -0x4DD0
    lwc1 $f2, 0x118(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x11C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x120(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00499BD0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x9C8
    beql v0, zero, L00499C4C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x6900(a0)
    lwc1 $f0, 0x6908(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x108(sp)
    lui a0, 0x86
    swc1 $f0, 0x110(sp)
    addiu a0, a0, -0x4DE0
    lwc1 $f2, 0x108(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x10C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x110(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00499C4C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0xA08
    beql v0, zero, L00499CC8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x6910(a0)
    lwc1 $f0, 0x6918(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xF8(sp)
    lui a0, 0x86
    swc1 $f0, 0x100(sp)
    addiu a0, a0, -0x4DF0
    lwc1 $f2, 0xF8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0xFC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x100(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00499CC8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0xA58
    beql v0, zero, L00499D44
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x6920(a0)
    lwc1 $f0, 0x6928(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xE8(sp)
    lui a0, 0x86
    swc1 $f0, 0xF0(sp)
    addiu a0, a0, -0x4E00
    lwc1 $f2, 0xE8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0xEC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0xF0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00499D44:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0xA98
    beql v0, zero, L00499DC0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x6930(a0)
    lwc1 $f0, 0x6938(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xD8(sp)
    lui a0, 0x86
    swc1 $f0, 0xE0(sp)
    addiu a0, a0, -0x4E10
    lwc1 $f2, 0xD8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0xDC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0xE0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00499DC0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0xAD8
    beql v0, zero, L00499E3C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x6940(a0)
    lwc1 $f0, 0x6948(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xC8(sp)
    lui a0, 0x86
    swc1 $f0, 0xD0(sp)
    addiu a0, a0, -0x4E20
    lwc1 $f2, 0xC8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0xCC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0xD0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00499E3C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0xB18
    beql v0, zero, L00499EB8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x6950(a0)
    lwc1 $f0, 0x6958(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xB8(sp)
    lui a0, 0x86
    swc1 $f0, 0xC0(sp)
    addiu a0, a0, -0x4E30
    lwc1 $f2, 0xB8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0xBC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0xC0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00499EB8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0xB68
    beql v0, zero, L00499F34
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x6960(a0)
    lwc1 $f0, 0x6968(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xA8(sp)
    lui a0, 0x86
    swc1 $f0, 0xB0(sp)
    addiu a0, a0, -0x4E40
    lwc1 $f2, 0xA8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0xAC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0xB0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00499F34:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0xBA8
    beql v0, zero, L00499FB0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x6970(a0)
    lwc1 $f0, 0x6978(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x98(sp)
    lui a0, 0x86
    swc1 $f0, 0xA0(sp)
    addiu a0, a0, -0x4E50
    lwc1 $f2, 0x98(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x9C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0xA0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00499FB0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0xBE8
    beql v0, zero, L0049A02C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x6980(a0)
    lwc1 $f0, 0x6988(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x88(sp)
    lui a0, 0x86
    swc1 $f0, 0x90(sp)
    addiu a0, a0, -0x4E60
    lwc1 $f2, 0x88(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x8C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x90(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L0049A02C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0xC28
    beql v0, zero, L0049A0A8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x6990(a0)
    lwc1 $f0, 0x6998(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x78(sp)
    lui a0, 0x86
    swc1 $f0, 0x80(sp)
    addiu a0, a0, -0x4E70
    lwc1 $f2, 0x78(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x7C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x80(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L0049A0A8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0xC68
    beql v0, zero, L0049A124
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x69A0(a0)
    lwc1 $f0, 0x69A8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x68(sp)
    lui a0, 0x86
    swc1 $f0, 0x70(sp)
    addiu a0, a0, -0x4E80
    lwc1 $f2, 0x68(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x6C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x70(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L0049A124:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0xCA8
    beql v0, zero, L0049A1A0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x69B0(a0)
    lwc1 $f0, 0x69B8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x58(sp)
    lui a0, 0x86
    swc1 $f0, 0x60(sp)
    addiu a0, a0, -0x4E90
    lwc1 $f2, 0x58(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x5C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x60(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L0049A1A0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0xCE8
    beql v0, zero, L0049A21C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x69C0(a0)
    lwc1 $f0, 0x69C8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x48(sp)
    lui a0, 0x86
    swc1 $f0, 0x50(sp)
    addiu a0, a0, -0x4EA0
    lwc1 $f2, 0x48(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x4C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x50(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L0049A21C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x80
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0xD28
    beql v0, zero, L0049A298
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x69D0(a0)
    lwc1 $f0, 0x69D8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x38(sp)
    lui a0, 0x86
    swc1 $f0, 0x40(sp)
    addiu a0, a0, -0x4EB0
    lwc1 $f2, 0x38(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x3C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x40(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L0049A298:
    daddu a0, s0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a2, v0, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x1B0
}
#pragma schedule on
/* CSuperSonic_BuildMessageTable was func_00499960 (address 0x00499960); evidence: analysis/naming/names.csv */
