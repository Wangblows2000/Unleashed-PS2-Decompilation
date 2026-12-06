/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_0010C250(void);
#pragma schedule off
extern "C" asm void CPlayerSpeed_BuildMessageTable(void) {
    addiu sp, sp, -0x310
    addiu a0, zero, 0x18
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lui s1, 0x7B
    daddu s0, a1, zero
    jal func_000D6BD0
    addiu s1, s1, -0x11F8
    beql v0, zero, L00178C60
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5250(a0)
    lwc1 $f0, -0x5248(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x270(sp)
    lui a0, 0x85
    swc1 $f0, 0x278(sp)
    addiu a0, a0, -0x3E40
    lwc1 $f2, 0x270(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x274(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x278(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00178C60:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x11B8
    beql v0, zero, L00178CDC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5240(a0)
    lwc1 $f0, -0x5238(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x260(sp)
    lui a0, 0x85
    swc1 $f0, 0x268(sp)
    addiu a0, a0, -0x3E50
    lwc1 $f2, 0x260(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x264(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x268(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00178CDC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x66C8
    beql v0, zero, L00178D58
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5230(a0)
    lwc1 $f0, -0x5228(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x250(sp)
    lui a0, 0x85
    swc1 $f0, 0x258(sp)
    addiu a0, a0, -0x3E60
    lwc1 $f2, 0x250(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x254(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x258(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00178D58:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x1178
    beql v0, zero, L00178DD4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5220(a0)
    lwc1 $f0, -0x5218(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x240(sp)
    lui a0, 0x85
    swc1 $f0, 0x248(sp)
    addiu a0, a0, -0x3E70
    lwc1 $f2, 0x240(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x244(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x248(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00178DD4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x1138
    beql v0, zero, L00178E50
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5210(a0)
    lwc1 $f0, -0x5208(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x230(sp)
    lui a0, 0x85
    swc1 $f0, 0x238(sp)
    addiu a0, a0, -0x3E80
    lwc1 $f2, 0x230(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x234(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x238(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00178E50:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x10F8
    beql v0, zero, L00178ECC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5200(a0)
    lwc1 $f0, -0x51F8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x220(sp)
    lui a0, 0x85
    swc1 $f0, 0x228(sp)
    addiu a0, a0, -0x3E90
    lwc1 $f2, 0x220(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x224(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x228(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00178ECC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x10B8
    beql v0, zero, L00178F48
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x51F0(a0)
    lwc1 $f0, -0x51E8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x210(sp)
    lui a0, 0x85
    swc1 $f0, 0x218(sp)
    addiu a0, a0, -0x3EA0
    lwc1 $f2, 0x210(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x214(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x218(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00178F48:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x1078
    beql v0, zero, L00178FC4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x51E0(a0)
    lwc1 $f0, -0x51D8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x200(sp)
    lui a0, 0x85
    swc1 $f0, 0x208(sp)
    addiu a0, a0, -0x3EB0
    lwc1 $f2, 0x200(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x204(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x208(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00178FC4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x1038
    beql v0, zero, L00179040
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x51D0(a0)
    lwc1 $f0, -0x51C8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1F0(sp)
    lui a0, 0x85
    swc1 $f0, 0x1F8(sp)
    addiu a0, a0, -0x3EC0
    lwc1 $f2, 0x1F0(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x1F4(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x1F8(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179040:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xFF8
    beql v0, zero, L001790BC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x51C0(a0)
    lwc1 $f0, -0x51B8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1E0(sp)
    lui a0, 0x85
    swc1 $f0, 0x1E8(sp)
    addiu a0, a0, -0x3ED0
    lwc1 $f2, 0x1E0(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x1E4(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x1E8(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001790BC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xFB8
    beql v0, zero, L00179138
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x51B0(a0)
    lwc1 $f0, -0x51A8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1D0(sp)
    lui a0, 0x85
    swc1 $f0, 0x1D8(sp)
    addiu a0, a0, -0x3EE0
    lwc1 $f2, 0x1D0(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x1D4(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x1D8(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179138:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xF78
    beql v0, zero, L001791B4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x51A0(a0)
    lwc1 $f0, -0x5198(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1C0(sp)
    lui a0, 0x85
    swc1 $f0, 0x1C8(sp)
    addiu a0, a0, -0x3EF0
    lwc1 $f2, 0x1C0(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x1C4(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x1C8(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001791B4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xF28
    beql v0, zero, L00179230
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5190(a0)
    lwc1 $f0, -0x5188(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1B0(sp)
    lui a0, 0x85
    swc1 $f0, 0x1B8(sp)
    addiu a0, a0, -0x3F00
    lwc1 $f2, 0x1B0(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x1B4(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x1B8(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179230:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xED8
    beql v0, zero, L001792AC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5180(a0)
    lwc1 $f0, -0x5178(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1A0(sp)
    lui a0, 0x85
    swc1 $f0, 0x1A8(sp)
    addiu a0, a0, -0x3F10
    lwc1 $f2, 0x1A0(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x1A4(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x1A8(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001792AC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xE98
    beql v0, zero, L00179328
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5170(a0)
    lwc1 $f0, -0x5168(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x190(sp)
    lui a0, 0x85
    swc1 $f0, 0x198(sp)
    addiu a0, a0, -0x3F20
    lwc1 $f2, 0x190(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x194(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x198(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179328:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xE58
    beql v0, zero, L001793A4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5160(a0)
    lwc1 $f0, -0x5158(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x180(sp)
    lui a0, 0x85
    swc1 $f0, 0x188(sp)
    addiu a0, a0, -0x3F30
    lwc1 $f2, 0x180(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x184(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x188(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001793A4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xE18
    beql v0, zero, L00179420
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5150(a0)
    lwc1 $f0, -0x5148(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x170(sp)
    lui a0, 0x85
    swc1 $f0, 0x178(sp)
    addiu a0, a0, -0x3F40
    lwc1 $f2, 0x170(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x174(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x178(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179420:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xDD8
    beql v0, zero, L0017949C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5140(a0)
    lwc1 $f0, -0x5138(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x160(sp)
    lui a0, 0x85
    swc1 $f0, 0x168(sp)
    addiu a0, a0, -0x3F50
    lwc1 $f2, 0x160(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x164(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x168(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L0017949C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6328
    beql v0, zero, L00179518
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5130(a0)
    lwc1 $f0, -0x5128(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x150(sp)
    lui a0, 0x85
    swc1 $f0, 0x158(sp)
    addiu a0, a0, -0x3F60
    lwc1 $f2, 0x150(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x154(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x158(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179518:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x73A8
    beql v0, zero, L00179590
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x5120(a0)
    lwc1 $f0, -0x5118(v1)
    sd a1, 0x140(sp)
    lui a0, 0x85
    swc1 $f0, 0x148(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, -0x3F70
    lwc1 $f2, 0x140(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x144(sp)
    lwc1 $f0, 0x148(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00179590:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xD98
    beql v0, zero, L0017960C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5110(a0)
    lwc1 $f0, -0x5108(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x130(sp)
    lui a0, 0x85
    swc1 $f0, 0x138(sp)
    addiu a0, a0, -0x3F80
    lwc1 $f2, 0x130(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x134(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x138(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L0017960C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xD48
    beql v0, zero, L00179688
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5100(a0)
    lwc1 $f0, -0x50F8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x120(sp)
    lui a0, 0x85
    swc1 $f0, 0x128(sp)
    addiu a0, a0, -0x3F90
    lwc1 $f2, 0x120(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x124(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x128(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179688:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xCF8
    beql v0, zero, L00179704
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x50F0(a0)
    lwc1 $f0, -0x50E8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x110(sp)
    lui a0, 0x85
    swc1 $f0, 0x118(sp)
    addiu a0, a0, -0x3FA0
    lwc1 $f2, 0x110(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x114(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x118(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179704:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xCA8
    beql v0, zero, L00179780
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x50E0(a0)
    lwc1 $f0, -0x50D8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x100(sp)
    lui a0, 0x85
    swc1 $f0, 0x108(sp)
    addiu a0, a0, -0x3FB0
    lwc1 $f2, 0x100(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x104(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x108(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179780:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xC68
    beql v0, zero, L001797FC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x50D0(a0)
    lwc1 $f0, -0x50C8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xF0(sp)
    lui a0, 0x85
    swc1 $f0, 0xF8(sp)
    addiu a0, a0, -0x3FC0
    lwc1 $f2, 0xF0(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0xF4(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0xF8(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001797FC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xC18
    beql v0, zero, L00179878
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x50C0(a0)
    lwc1 $f0, -0x50B8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xE0(sp)
    lui a0, 0x85
    swc1 $f0, 0xE8(sp)
    addiu a0, a0, -0x3FD0
    lwc1 $f2, 0xE0(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0xE4(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0xE8(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179878:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xBC8
    beql v0, zero, L001798F4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x50B0(a0)
    lwc1 $f0, -0x50A8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xD0(sp)
    lui a0, 0x85
    swc1 $f0, 0xD8(sp)
    addiu a0, a0, -0x3FE0
    lwc1 $f2, 0xD0(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0xD4(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0xD8(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001798F4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7458
    beql v0, zero, L00179970
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x50A0(a0)
    lwc1 $f0, -0x5098(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xC0(sp)
    lui a0, 0x85
    swc1 $f0, 0xC8(sp)
    addiu a0, a0, -0x3FF0
    lwc1 $f2, 0xC0(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0xC4(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0xC8(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179970:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7418
    beql v0, zero, L001799EC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5090(a0)
    lwc1 $f0, -0x5088(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xB0(sp)
    lui a0, 0x85
    swc1 $f0, 0xB8(sp)
    addiu a0, a0, -0x4000
    lwc1 $f2, 0xB0(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0xB4(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0xB8(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001799EC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xB88
    beql v0, zero, L00179A68
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5080(a0)
    lwc1 $f0, -0x5078(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xA0(sp)
    lui a0, 0x85
    swc1 $f0, 0xA8(sp)
    addiu a0, a0, -0x4010
    lwc1 $f2, 0xA0(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0xA4(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0xA8(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179A68:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xB48
    beql v0, zero, L00179AE4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5070(a0)
    lwc1 $f0, -0x5068(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x90(sp)
    lui a0, 0x85
    swc1 $f0, 0x98(sp)
    addiu a0, a0, -0x4020
    lwc1 $f2, 0x90(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x94(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x98(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179AE4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xB08
    beql v0, zero, L00179B60
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5060(a0)
    lwc1 $f0, -0x5058(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x80(sp)
    lui a0, 0x85
    swc1 $f0, 0x88(sp)
    addiu a0, a0, -0x4030
    lwc1 $f2, 0x80(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x84(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x88(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179B60:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xAB8
    beql v0, zero, L00179BDC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5050(a0)
    lwc1 $f0, -0x5048(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x70(sp)
    lui a0, 0x85
    swc1 $f0, 0x78(sp)
    addiu a0, a0, -0x4040
    lwc1 $f2, 0x70(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x74(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x78(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179BDC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xA78
    beql v0, zero, L00179C58
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5040(a0)
    lwc1 $f0, -0x5038(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x60(sp)
    lui a0, 0x85
    swc1 $f0, 0x68(sp)
    addiu a0, a0, -0x4050
    lwc1 $f2, 0x60(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x64(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x68(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179C58:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xA38
    beql v0, zero, L00179CD4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5030(a0)
    lwc1 $f0, -0x5028(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x50(sp)
    lui a0, 0x85
    swc1 $f0, 0x58(sp)
    addiu a0, a0, -0x4060
    lwc1 $f2, 0x50(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x54(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x58(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179CD4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x9E8
    beql v0, zero, L00179D50
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5020(a0)
    lwc1 $f0, -0x5018(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x40(sp)
    lui a0, 0x85
    swc1 $f0, 0x48(sp)
    addiu a0, a0, -0x4070
    lwc1 $f2, 0x40(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x44(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x48(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179D50:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x9A8
    beql v0, zero, L00179DCC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x5010(a0)
    lwc1 $f0, -0x5008(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x30(sp)
    lui a0, 0x85
    swc1 $f0, 0x38(sp)
    addiu a0, a0, -0x4080
    lwc1 $f2, 0x30(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x34(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x38(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00179DCC:
    daddu a0, s0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a2, v0, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x310
}
#pragma schedule on
/* CPlayerSpeed_BuildMessageTable was func_00178BE0 (address 0x00178BE0); evidence: analysis/naming/names.csv */
