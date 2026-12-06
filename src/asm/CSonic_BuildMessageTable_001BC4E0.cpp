/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_0010C250(void);
#pragma schedule off
extern "C" asm void CSonic_BuildMessageTable(void) {
    addiu sp, sp, -0x7A0
    addiu a0, zero, 0x18
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lui s1, 0x7C
    daddu s0, a1, zero
    jal func_000D6BD0
    addiu s1, s1, -0x7F68
    beql v0, zero, L001BC560
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x36E8(a0)
    lwc1 $f0, -0x36E0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x618(sp)
    lui a0, 0x85
    swc1 $f0, 0x620(sp)
    addiu a0, a0, -0x16D0
    lwc1 $f2, 0x618(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x61C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x620(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BC560:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7F28
    beql v0, zero, L001BC5DC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x36D8(a0)
    lwc1 $f0, -0x36D0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x608(sp)
    lui a0, 0x85
    swc1 $f0, 0x610(sp)
    addiu a0, a0, -0x16E0
    lwc1 $f2, 0x608(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x60C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x610(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BC5DC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7EE8
    beql v0, zero, L001BC654
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x36C8(a0)
    lwc1 $f0, -0x36C0(v1)
    sd a1, 0x5F8(sp)
    lui a0, 0x85
    swc1 $f0, 0x600(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, -0x16F0
    lwc1 $f2, 0x5F8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x5FC(sp)
    lwc1 $f0, 0x600(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L001BC654:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7E98
    beql v0, zero, L001BC6CC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x36B8(a0)
    lwc1 $f0, -0x36B0(v1)
    sd a1, 0x5E8(sp)
    lui a0, 0x85
    swc1 $f0, 0x5F0(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, -0x1700
    lwc1 $f2, 0x5E8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x5EC(sp)
    lwc1 $f0, 0x5F0(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L001BC6CC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7E58
    beql v0, zero, L001BC748
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x36A8(a0)
    lwc1 $f0, -0x36A0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x5D8(sp)
    lui a0, 0x85
    swc1 $f0, 0x5E0(sp)
    addiu a0, a0, -0x1710
    lwc1 $f2, 0x5D8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x5DC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x5E0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BC748:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7E18
    beql v0, zero, L001BC7C4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3698(a0)
    lwc1 $f0, -0x3690(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x5C8(sp)
    lui a0, 0x85
    swc1 $f0, 0x5D0(sp)
    addiu a0, a0, -0x1720
    lwc1 $f2, 0x5C8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x5CC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x5D0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BC7C4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7DD8
    beql v0, zero, L001BC840
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3688(a0)
    lwc1 $f0, -0x3680(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x5B8(sp)
    lui a0, 0x85
    swc1 $f0, 0x5C0(sp)
    addiu a0, a0, -0x1730
    lwc1 $f2, 0x5B8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x5BC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x5C0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BC840:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7D98
    beql v0, zero, L001BC8BC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3678(a0)
    lwc1 $f0, -0x3670(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x5A8(sp)
    lui a0, 0x85
    swc1 $f0, 0x5B0(sp)
    addiu a0, a0, -0x1740
    lwc1 $f2, 0x5A8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x5AC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x5B0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BC8BC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7D58
    beql v0, zero, L001BC938
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3668(a0)
    lwc1 $f0, -0x3660(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x598(sp)
    lui a0, 0x85
    swc1 $f0, 0x5A0(sp)
    addiu a0, a0, -0x1750
    lwc1 $f2, 0x598(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x59C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x5A0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BC938:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7D18
    beql v0, zero, L001BC9B4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3658(a0)
    lwc1 $f0, -0x3650(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x588(sp)
    lui a0, 0x85
    swc1 $f0, 0x590(sp)
    addiu a0, a0, -0x1760
    lwc1 $f2, 0x588(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x58C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x590(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BC9B4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7CD8
    beql v0, zero, L001BCA30
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3648(a0)
    lwc1 $f0, -0x3640(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x578(sp)
    lui a0, 0x85
    swc1 $f0, 0x580(sp)
    addiu a0, a0, -0x1770
    lwc1 $f2, 0x578(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x57C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x580(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BCA30:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7C98
    beql v0, zero, L001BCAAC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3638(a0)
    lwc1 $f0, -0x3630(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x568(sp)
    lui a0, 0x85
    swc1 $f0, 0x570(sp)
    addiu a0, a0, -0x1780
    lwc1 $f2, 0x568(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x56C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x570(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BCAAC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7C48
    beql v0, zero, L001BCB28
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3628(a0)
    lwc1 $f0, -0x3620(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x558(sp)
    lui a0, 0x85
    swc1 $f0, 0x560(sp)
    addiu a0, a0, -0x1790
    lwc1 $f2, 0x558(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x55C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x560(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BCB28:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7C08
    beql v0, zero, L001BCBA4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3618(a0)
    lwc1 $f0, -0x3610(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x548(sp)
    lui a0, 0x85
    swc1 $f0, 0x550(sp)
    addiu a0, a0, -0x17A0
    lwc1 $f2, 0x548(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x54C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x550(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BCBA4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7BC8
    beql v0, zero, L001BCC20
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3608(a0)
    lwc1 $f0, -0x3600(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x538(sp)
    lui a0, 0x85
    swc1 $f0, 0x540(sp)
    addiu a0, a0, -0x17B0
    lwc1 $f2, 0x538(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x53C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x540(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BCC20:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7B88
    beql v0, zero, L001BCC9C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x35F8(a0)
    lwc1 $f0, -0x35F0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x528(sp)
    lui a0, 0x85
    swc1 $f0, 0x530(sp)
    addiu a0, a0, -0x17C0
    lwc1 $f2, 0x528(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x52C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x530(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BCC9C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7B48
    beql v0, zero, L001BCD18
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x35E8(a0)
    lwc1 $f0, -0x35E0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x518(sp)
    lui a0, 0x85
    swc1 $f0, 0x520(sp)
    addiu a0, a0, -0x17D0
    lwc1 $f2, 0x518(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x51C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x520(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BCD18:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7B08
    beql v0, zero, L001BCD94
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x35D8(a0)
    lwc1 $f0, -0x35D0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x508(sp)
    lui a0, 0x85
    swc1 $f0, 0x510(sp)
    addiu a0, a0, -0x17E0
    lwc1 $f2, 0x508(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x50C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x510(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BCD94:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7AC8
    beql v0, zero, L001BCE10
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x35C8(a0)
    lwc1 $f0, -0x35C0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x4F8(sp)
    lui a0, 0x85
    swc1 $f0, 0x500(sp)
    addiu a0, a0, -0x17F0
    lwc1 $f2, 0x4F8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x4FC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x500(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BCE10:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7A88
    beql v0, zero, L001BCE88
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x35B8(a0)
    lwc1 $f0, -0x35B0(v1)
    sd a1, 0x4E8(sp)
    lui a0, 0x85
    swc1 $f0, 0x4F0(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, -0x1800
    lwc1 $f2, 0x4E8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x4EC(sp)
    lwc1 $f0, 0x4F0(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L001BCE88:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7A38
    beql v0, zero, L001BCF00
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x35A8(a0)
    lwc1 $f0, -0x35A0(v1)
    sd a1, 0x4D8(sp)
    lui a0, 0x85
    swc1 $f0, 0x4E0(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, -0x1810
    lwc1 $f2, 0x4D8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x4DC(sp)
    lwc1 $f0, 0x4E0(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L001BCF00:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x79F8
    beql v0, zero, L001BCF7C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3598(a0)
    lwc1 $f0, -0x3590(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x4C8(sp)
    lui a0, 0x85
    swc1 $f0, 0x4D0(sp)
    addiu a0, a0, -0x1820
    lwc1 $f2, 0x4C8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x4CC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x4D0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BCF7C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x79B8
    beql v0, zero, L001BCFF8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3588(a0)
    lwc1 $f0, -0x3580(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x4B8(sp)
    lui a0, 0x85
    swc1 $f0, 0x4C0(sp)
    addiu a0, a0, -0x1830
    lwc1 $f2, 0x4B8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x4BC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x4C0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BCFF8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7978
    beql v0, zero, L001BD074
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3578(a0)
    lwc1 $f0, -0x3570(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x4A8(sp)
    lui a0, 0x85
    swc1 $f0, 0x4B0(sp)
    addiu a0, a0, -0x1840
    lwc1 $f2, 0x4A8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x4AC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x4B0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD074:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x66C8
    beql v0, zero, L001BD0F0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3568(a0)
    lwc1 $f0, -0x3560(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x498(sp)
    lui a0, 0x85
    swc1 $f0, 0x4A0(sp)
    addiu a0, a0, -0x1850
    lwc1 $f2, 0x498(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x49C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x4A0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD0F0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x10B8
    beql v0, zero, L001BD16C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3558(a0)
    lwc1 $f0, -0x3550(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x488(sp)
    lui a0, 0x85
    swc1 $f0, 0x490(sp)
    addiu a0, a0, -0x1860
    lwc1 $f2, 0x488(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x48C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x490(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD16C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7938
    beql v0, zero, L001BD1E8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3548(a0)
    lwc1 $f0, -0x3540(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x478(sp)
    lui a0, 0x85
    swc1 $f0, 0x480(sp)
    addiu a0, a0, -0x1870
    lwc1 $f2, 0x478(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x47C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x480(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD1E8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x78F8
    beql v0, zero, L001BD264
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3538(a0)
    lwc1 $f0, -0x3530(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x468(sp)
    lui a0, 0x85
    swc1 $f0, 0x470(sp)
    addiu a0, a0, -0x1880
    lwc1 $f2, 0x468(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x46C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x470(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD264:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x78B8
    beql v0, zero, L001BD2E0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3528(a0)
    lwc1 $f0, -0x3520(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x458(sp)
    lui a0, 0x85
    swc1 $f0, 0x460(sp)
    addiu a0, a0, -0x1890
    lwc1 $f2, 0x458(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x45C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x460(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD2E0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6538
    beql v0, zero, L001BD35C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3518(a0)
    lwc1 $f0, -0x3510(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x448(sp)
    lui a0, 0x85
    swc1 $f0, 0x450(sp)
    addiu a0, a0, -0x18A0
    lwc1 $f2, 0x448(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x44C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x450(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD35C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7878
    beql v0, zero, L001BD3D8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3508(a0)
    lwc1 $f0, -0x3500(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x438(sp)
    lui a0, 0x85
    swc1 $f0, 0x440(sp)
    addiu a0, a0, -0x18B0
    lwc1 $f2, 0x438(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x43C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x440(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD3D8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7838
    beql v0, zero, L001BD454
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x34F8(a0)
    lwc1 $f0, -0x34F0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x428(sp)
    lui a0, 0x85
    swc1 $f0, 0x430(sp)
    addiu a0, a0, -0x18C0
    lwc1 $f2, 0x428(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x42C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x430(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD454:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x77F8
    beql v0, zero, L001BD4D0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x34E8(a0)
    lwc1 $f0, -0x34E0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x418(sp)
    lui a0, 0x85
    swc1 $f0, 0x420(sp)
    addiu a0, a0, -0x18D0
    lwc1 $f2, 0x418(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x41C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x420(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD4D0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x77B8
    beql v0, zero, L001BD54C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x34D8(a0)
    lwc1 $f0, -0x34D0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x408(sp)
    lui a0, 0x85
    swc1 $f0, 0x410(sp)
    addiu a0, a0, -0x18E0
    lwc1 $f2, 0x408(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x40C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x410(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD54C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7778
    beql v0, zero, L001BD5C8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x34C8(a0)
    lwc1 $f0, -0x34C0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x3F8(sp)
    lui a0, 0x85
    swc1 $f0, 0x400(sp)
    addiu a0, a0, -0x18F0
    lwc1 $f2, 0x3F8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x3FC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x400(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD5C8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7738
    beql v0, zero, L001BD644
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x34B8(a0)
    lwc1 $f0, -0x34B0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x3E8(sp)
    lui a0, 0x85
    swc1 $f0, 0x3F0(sp)
    addiu a0, a0, -0x1900
    lwc1 $f2, 0x3E8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x3EC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x3F0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD644:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x76E8
    beql v0, zero, L001BD6C0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x34A8(a0)
    lwc1 $f0, -0x34A0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x3D8(sp)
    lui a0, 0x85
    swc1 $f0, 0x3E0(sp)
    addiu a0, a0, -0x1910
    lwc1 $f2, 0x3D8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x3DC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x3E0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD6C0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x76A8
    beql v0, zero, L001BD73C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3498(a0)
    lwc1 $f0, -0x3490(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x3C8(sp)
    lui a0, 0x85
    swc1 $f0, 0x3D0(sp)
    addiu a0, a0, -0x1920
    lwc1 $f2, 0x3C8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x3CC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x3D0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD73C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7668
    beql v0, zero, L001BD7B8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3488(a0)
    lwc1 $f0, -0x3480(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x3B8(sp)
    lui a0, 0x85
    swc1 $f0, 0x3C0(sp)
    addiu a0, a0, -0x1930
    lwc1 $f2, 0x3B8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x3BC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x3C0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD7B8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7628
    beql v0, zero, L001BD834
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3478(a0)
    lwc1 $f0, -0x3470(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x3A8(sp)
    lui a0, 0x85
    swc1 $f0, 0x3B0(sp)
    addiu a0, a0, -0x1940
    lwc1 $f2, 0x3A8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x3AC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x3B0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD834:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x75E8
    beql v0, zero, L001BD8B0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3468(a0)
    lwc1 $f0, -0x3460(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x398(sp)
    lui a0, 0x85
    swc1 $f0, 0x3A0(sp)
    addiu a0, a0, -0x1950
    lwc1 $f2, 0x398(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x39C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x3A0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD8B0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x75A8
    beql v0, zero, L001BD92C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3458(a0)
    lwc1 $f0, -0x3450(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x388(sp)
    lui a0, 0x85
    swc1 $f0, 0x390(sp)
    addiu a0, a0, -0x1960
    lwc1 $f2, 0x388(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x38C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x390(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD92C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x73F8
    beql v0, zero, L001BD9A8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3448(a0)
    lwc1 $f0, -0x3440(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x378(sp)
    lui a0, 0x85
    swc1 $f0, 0x380(sp)
    addiu a0, a0, -0x1970
    lwc1 $f2, 0x378(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x37C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x380(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BD9A8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x2688
    beql v0, zero, L001BDA24
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3438(a0)
    lwc1 $f0, -0x3430(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x368(sp)
    lui a0, 0x85
    swc1 $f0, 0x370(sp)
    addiu a0, a0, -0x1980
    lwc1 $f2, 0x368(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x36C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x370(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BDA24:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7568
    beql v0, zero, L001BDAA0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3428(a0)
    lwc1 $f0, -0x3420(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x358(sp)
    lui a0, 0x85
    swc1 $f0, 0x360(sp)
    addiu a0, a0, -0x1990
    lwc1 $f2, 0x358(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x35C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x360(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BDAA0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x1038
    beql v0, zero, L001BDB1C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3418(a0)
    lwc1 $f0, -0x3410(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x348(sp)
    lui a0, 0x85
    swc1 $f0, 0x350(sp)
    addiu a0, a0, -0x19A0
    lwc1 $f2, 0x348(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x34C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x350(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BDB1C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7508
    beql v0, zero, L001BDB98
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3408(a0)
    lwc1 $f0, -0x3400(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x338(sp)
    lui a0, 0x85
    swc1 $f0, 0x340(sp)
    addiu a0, a0, -0x19B0
    lwc1 $f2, 0x338(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x33C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x340(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BDB98:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x74B8
    beql v0, zero, L001BDC14
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x33F8(a0)
    lwc1 $f0, -0x33F0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x328(sp)
    lui a0, 0x85
    swc1 $f0, 0x330(sp)
    addiu a0, a0, -0x19C0
    lwc1 $f2, 0x328(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x32C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x330(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BDC14:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7478
    beql v0, zero, L001BDC90
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x33E8(a0)
    lwc1 $f0, -0x33E0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x318(sp)
    lui a0, 0x85
    swc1 $f0, 0x320(sp)
    addiu a0, a0, -0x19D0
    lwc1 $f2, 0x318(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x31C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x320(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BDC90:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7438
    beql v0, zero, L001BDD0C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x33D8(a0)
    lwc1 $f0, -0x33D0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x308(sp)
    lui a0, 0x85
    swc1 $f0, 0x310(sp)
    addiu a0, a0, -0x19E0
    lwc1 $f2, 0x308(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x30C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x310(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BDD0C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x73F8
    beql v0, zero, L001BDD88
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x33C8(a0)
    lwc1 $f0, -0x33C0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x2F8(sp)
    lui a0, 0x85
    swc1 $f0, 0x300(sp)
    addiu a0, a0, -0x19F0
    lwc1 $f2, 0x2F8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x2FC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x300(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BDD88:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x73B8
    beql v0, zero, L001BDE04
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x33B8(a0)
    lwc1 $f0, -0x33B0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x2E8(sp)
    lui a0, 0x85
    swc1 $f0, 0x2F0(sp)
    addiu a0, a0, -0x1A00
    lwc1 $f2, 0x2E8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x2EC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x2F0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BDE04:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7368
    beql v0, zero, L001BDE80
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x33A8(a0)
    lwc1 $f0, -0x33A0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x2D8(sp)
    lui a0, 0x85
    swc1 $f0, 0x2E0(sp)
    addiu a0, a0, -0x1A10
    lwc1 $f2, 0x2D8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x2DC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x2E0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BDE80:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7318
    beql v0, zero, L001BDEFC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3398(a0)
    lwc1 $f0, -0x3390(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x2C8(sp)
    lui a0, 0x85
    swc1 $f0, 0x2D0(sp)
    addiu a0, a0, -0x1A20
    lwc1 $f2, 0x2C8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x2CC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x2D0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BDEFC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x72C8
    beql v0, zero, L001BDF78
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3388(a0)
    lwc1 $f0, -0x3380(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x2B8(sp)
    lui a0, 0x85
    swc1 $f0, 0x2C0(sp)
    addiu a0, a0, -0x1A30
    lwc1 $f2, 0x2B8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x2BC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x2C0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BDF78:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7278
    beql v0, zero, L001BDFF4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3378(a0)
    lwc1 $f0, -0x3370(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x2A8(sp)
    lui a0, 0x85
    swc1 $f0, 0x2B0(sp)
    addiu a0, a0, -0x1A40
    lwc1 $f2, 0x2A8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x2AC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x2B0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BDFF4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7238
    beql v0, zero, L001BE070
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3368(a0)
    lwc1 $f0, -0x3360(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x298(sp)
    lui a0, 0x85
    swc1 $f0, 0x2A0(sp)
    addiu a0, a0, -0x1A50
    lwc1 $f2, 0x298(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x29C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x2A0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE070:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x71F8
    beql v0, zero, L001BE0EC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3358(a0)
    lwc1 $f0, -0x3350(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x288(sp)
    lui a0, 0x85
    swc1 $f0, 0x290(sp)
    addiu a0, a0, -0x1A60
    lwc1 $f2, 0x288(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x28C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x290(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE0EC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x71B8
    beql v0, zero, L001BE168
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3348(a0)
    lwc1 $f0, -0x3340(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x278(sp)
    lui a0, 0x85
    swc1 $f0, 0x280(sp)
    addiu a0, a0, -0x1A70
    lwc1 $f2, 0x278(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x27C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x280(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE168:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7178
    beql v0, zero, L001BE1E4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3338(a0)
    lwc1 $f0, -0x3330(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x268(sp)
    lui a0, 0x85
    swc1 $f0, 0x270(sp)
    addiu a0, a0, -0x1A80
    lwc1 $f2, 0x268(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x26C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x270(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE1E4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7138
    beql v0, zero, L001BE260
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3328(a0)
    lwc1 $f0, -0x3320(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x258(sp)
    lui a0, 0x85
    swc1 $f0, 0x260(sp)
    addiu a0, a0, -0x1A90
    lwc1 $f2, 0x258(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x25C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x260(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE260:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x70F8
    beql v0, zero, L001BE2DC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3318(a0)
    lwc1 $f0, -0x3310(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x248(sp)
    lui a0, 0x85
    swc1 $f0, 0x250(sp)
    addiu a0, a0, -0x1AA0
    lwc1 $f2, 0x248(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x24C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x250(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE2DC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x70B8
    beql v0, zero, L001BE358
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3308(a0)
    lwc1 $f0, -0x3300(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x238(sp)
    lui a0, 0x85
    swc1 $f0, 0x240(sp)
    addiu a0, a0, -0x1AB0
    lwc1 $f2, 0x238(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x23C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x240(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE358:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7078
    beql v0, zero, L001BE3D4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x32F8(a0)
    lwc1 $f0, -0x32F0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x228(sp)
    lui a0, 0x85
    swc1 $f0, 0x230(sp)
    addiu a0, a0, -0x1AC0
    lwc1 $f2, 0x228(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x22C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x230(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE3D4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7038
    beql v0, zero, L001BE450
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x32E8(a0)
    lwc1 $f0, -0x32E0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x218(sp)
    lui a0, 0x85
    swc1 $f0, 0x220(sp)
    addiu a0, a0, -0x1AD0
    lwc1 $f2, 0x218(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x21C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x220(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE450:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6FE8
    beql v0, zero, L001BE4CC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x32D8(a0)
    lwc1 $f0, -0x32D0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x208(sp)
    lui a0, 0x85
    swc1 $f0, 0x210(sp)
    addiu a0, a0, -0x1AE0
    lwc1 $f2, 0x208(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x20C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x210(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE4CC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6F98
    beql v0, zero, L001BE548
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x32C8(a0)
    lwc1 $f0, -0x32C0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1F8(sp)
    lui a0, 0x85
    swc1 $f0, 0x200(sp)
    addiu a0, a0, -0x1AF0
    lwc1 $f2, 0x1F8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x1FC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x200(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE548:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6F58
    beql v0, zero, L001BE5C4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x32B8(a0)
    lwc1 $f0, -0x32B0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1E8(sp)
    lui a0, 0x85
    swc1 $f0, 0x1F0(sp)
    addiu a0, a0, -0x1B00
    lwc1 $f2, 0x1E8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x1EC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x1F0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE5C4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6F18
    beql v0, zero, L001BE640
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x32A8(a0)
    lwc1 $f0, -0x32A0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1D8(sp)
    lui a0, 0x85
    swc1 $f0, 0x1E0(sp)
    addiu a0, a0, -0x1B10
    lwc1 $f2, 0x1D8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x1DC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x1E0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE640:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6EC8
    beql v0, zero, L001BE6BC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3298(a0)
    lwc1 $f0, -0x3290(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1C8(sp)
    lui a0, 0x85
    swc1 $f0, 0x1D0(sp)
    addiu a0, a0, -0x1B20
    lwc1 $f2, 0x1C8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x1CC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x1D0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE6BC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6E78
    beql v0, zero, L001BE738
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3288(a0)
    lwc1 $f0, -0x3280(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1B8(sp)
    lui a0, 0x85
    swc1 $f0, 0x1C0(sp)
    addiu a0, a0, -0x1B30
    lwc1 $f2, 0x1B8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x1BC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x1C0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE738:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6E28
    beql v0, zero, L001BE7B0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x3278(a0)
    lwc1 $f0, -0x3270(v1)
    sd a1, 0x1A8(sp)
    lui a0, 0x85
    swc1 $f0, 0x1B0(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, -0x1B40
    lwc1 $f2, 0x1A8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x1AC(sp)
    lwc1 $f0, 0x1B0(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L001BE7B0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6DD8
    beql v0, zero, L001BE82C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3268(a0)
    lwc1 $f0, -0x3260(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x198(sp)
    lui a0, 0x85
    swc1 $f0, 0x1A0(sp)
    addiu a0, a0, -0x1B50
    lwc1 $f2, 0x198(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x19C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x1A0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE82C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6D88
    beql v0, zero, L001BE8A4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x3258(a0)
    lwc1 $f0, -0x3250(v1)
    sd a1, 0x188(sp)
    lui a0, 0x85
    swc1 $f0, 0x190(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, -0x1B60
    lwc1 $f2, 0x188(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x18C(sp)
    lwc1 $f0, 0x190(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L001BE8A4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6D48
    beql v0, zero, L001BE920
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3248(a0)
    lwc1 $f0, -0x3240(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x178(sp)
    lui a0, 0x85
    swc1 $f0, 0x180(sp)
    addiu a0, a0, -0x1B70
    lwc1 $f2, 0x178(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x17C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x180(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE920:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6D08
    beql v0, zero, L001BE99C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3238(a0)
    lwc1 $f0, -0x3230(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x168(sp)
    lui a0, 0x85
    swc1 $f0, 0x170(sp)
    addiu a0, a0, -0x1B80
    lwc1 $f2, 0x168(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x16C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x170(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L001BE99C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6CC8
    beql v0, zero, L001BEA18
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3228(a0)
    lwc1 $f0, -0x3220(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x158(sp)
    lui a0, 0x85
    swc1 $f0, 0x160(sp)
    addiu a0, a0, -0x1B90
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
L001BEA18:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6C88
    beql v0, zero, L001BEA94
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3218(a0)
    lwc1 $f0, -0x3210(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x148(sp)
    lui a0, 0x85
    swc1 $f0, 0x150(sp)
    addiu a0, a0, -0x1BA0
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
L001BEA94:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6C48
    beql v0, zero, L001BEB10
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3208(a0)
    lwc1 $f0, -0x3200(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x138(sp)
    lui a0, 0x85
    swc1 $f0, 0x140(sp)
    addiu a0, a0, -0x1BB0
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
L001BEB10:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6C08
    beql v0, zero, L001BEB8C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x31F8(a0)
    lwc1 $f0, -0x31F0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x128(sp)
    lui a0, 0x85
    swc1 $f0, 0x130(sp)
    addiu a0, a0, -0x1BC0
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
L001BEB8C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6BC8
    beql v0, zero, L001BEC08
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x31E8(a0)
    lwc1 $f0, -0x31E0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x118(sp)
    lui a0, 0x85
    swc1 $f0, 0x120(sp)
    addiu a0, a0, -0x1BD0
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
L001BEC08:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6B78
    beql v0, zero, L001BEC84
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x31D8(a0)
    lwc1 $f0, -0x31D0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x108(sp)
    lui a0, 0x85
    swc1 $f0, 0x110(sp)
    addiu a0, a0, -0x1BE0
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
L001BEC84:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6B28
    beql v0, zero, L001BED00
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x31C8(a0)
    lwc1 $f0, -0x31C0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xF8(sp)
    lui a0, 0x85
    swc1 $f0, 0x100(sp)
    addiu a0, a0, -0x1BF0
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
L001BED00:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6AE8
    beql v0, zero, L001BED7C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x31B8(a0)
    lwc1 $f0, -0x31B0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xE8(sp)
    lui a0, 0x85
    swc1 $f0, 0xF0(sp)
    addiu a0, a0, -0x1C00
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
L001BED7C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6AA8
    beql v0, zero, L001BEDF8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x31A8(a0)
    lwc1 $f0, -0x31A0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xD8(sp)
    lui a0, 0x85
    swc1 $f0, 0xE0(sp)
    addiu a0, a0, -0x1C10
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
L001BEDF8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6A68
    beql v0, zero, L001BEE74
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3198(a0)
    lwc1 $f0, -0x3190(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xC8(sp)
    lui a0, 0x85
    swc1 $f0, 0xD0(sp)
    addiu a0, a0, -0x1C20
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
L001BEE74:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6A28
    beql v0, zero, L001BEEF0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3188(a0)
    lwc1 $f0, -0x3180(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xB8(sp)
    lui a0, 0x85
    swc1 $f0, 0xC0(sp)
    addiu a0, a0, -0x1C30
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
L001BEEF0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x69E8
    beql v0, zero, L001BEF6C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3178(a0)
    lwc1 $f0, -0x3170(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xA8(sp)
    lui a0, 0x85
    swc1 $f0, 0xB0(sp)
    addiu a0, a0, -0x1C40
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
L001BEF6C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x69A8
    beql v0, zero, L001BEFE8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3168(a0)
    lwc1 $f0, -0x3160(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x98(sp)
    lui a0, 0x85
    swc1 $f0, 0xA0(sp)
    addiu a0, a0, -0x1C50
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
L001BEFE8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6968
    beql v0, zero, L001BF060
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x3158(a0)
    lwc1 $f0, -0x3150(v1)
    sd a1, 0x88(sp)
    lui a0, 0x85
    swc1 $f0, 0x90(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, -0x1C60
    lwc1 $f2, 0x88(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x8C(sp)
    lwc1 $f0, 0x90(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L001BF060:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6918
    beql v0, zero, L001BF0DC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3148(a0)
    lwc1 $f0, -0x3140(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x78(sp)
    lui a0, 0x85
    swc1 $f0, 0x80(sp)
    addiu a0, a0, -0x1C70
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
L001BF0DC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x68C8
    beql v0, zero, L001BF158
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3138(a0)
    lwc1 $f0, -0x3130(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x68(sp)
    lui a0, 0x85
    swc1 $f0, 0x70(sp)
    addiu a0, a0, -0x1C80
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
L001BF158:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6878
    beql v0, zero, L001BF1D4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3128(a0)
    lwc1 $f0, -0x3120(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x58(sp)
    lui a0, 0x85
    swc1 $f0, 0x60(sp)
    addiu a0, a0, -0x1C90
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
L001BF1D4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6838
    beql v0, zero, L001BF250
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3118(a0)
    lwc1 $f0, -0x3110(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x48(sp)
    lui a0, 0x85
    swc1 $f0, 0x50(sp)
    addiu a0, a0, -0x1CA0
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
L001BF250:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x67F8
    beql v0, zero, L001BF2CC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x3108(a0)
    lwc1 $f0, -0x3100(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x38(sp)
    lui a0, 0x85
    swc1 $f0, 0x40(sp)
    addiu a0, a0, -0x1CB0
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
L001BF2CC:
    daddu a0, s0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a2, v0, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x7A0
}
#pragma schedule on
/* CSonic_BuildMessageTable was func_001BC4E0 (address 0x001BC4E0); evidence: analysis/naming/names.csv */
