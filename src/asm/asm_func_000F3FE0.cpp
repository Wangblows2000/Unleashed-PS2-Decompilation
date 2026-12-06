/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_0010C250(void);
#pragma schedule off
extern "C" asm void TObjCamera_BuildMessageTable(void) {
    addiu sp, sp, -0x110
    addiu a0, zero, 0x18
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lui s1, 0x7A
    daddu s0, a1, zero
    jal func_000D6BD0
    addiu s1, s1, 0x7C78
    beql v0, zero, L000F4060
    dsll32 a1, s1, 0
    lui a0, 0x75
    lui v1, 0x75
    ld a2, 0x4AC0(a0)
    lwc1 $f0, 0x4AC8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xD8(sp)
    lui a0, 0x85
    swc1 $f0, 0xE0(sp)
    addiu a0, a0, -0x56E0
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
L000F4060:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7CC8
    beql v0, zero, L000F40DC
    dsll32 a1, s1, 0
    lui a0, 0x75
    lui v1, 0x75
    ld a2, 0x4AD0(a0)
    lwc1 $f0, 0x4AD8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xC8(sp)
    lui a0, 0x85
    swc1 $f0, 0xD0(sp)
    addiu a0, a0, -0x56F0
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
L000F40DC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7D08
    beql v0, zero, L000F4158
    dsll32 a1, s1, 0
    lui a0, 0x75
    lui v1, 0x75
    ld a2, 0x4AE0(a0)
    lwc1 $f0, 0x4AE8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xB8(sp)
    lui a0, 0x85
    swc1 $f0, 0xC0(sp)
    addiu a0, a0, -0x5700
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
L000F4158:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7D48
    beql v0, zero, L000F41D4
    dsll32 a1, s1, 0
    lui a0, 0x75
    lui v1, 0x75
    ld a2, 0x4AF0(a0)
    lwc1 $f0, 0x4AF8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xA8(sp)
    lui a0, 0x85
    swc1 $f0, 0xB0(sp)
    addiu a0, a0, -0x5710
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
L000F41D4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7D88
    beql v0, zero, L000F4250
    dsll32 a1, s1, 0
    lui a0, 0x75
    lui v1, 0x75
    ld a2, 0x4B00(a0)
    lwc1 $f0, 0x4B08(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x98(sp)
    lui a0, 0x85
    swc1 $f0, 0xA0(sp)
    addiu a0, a0, -0x5720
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
L000F4250:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7DC8
    beql v0, zero, L000F42CC
    dsll32 a1, s1, 0
    lui a0, 0x75
    lui v1, 0x75
    ld a2, 0x4B10(a0)
    lwc1 $f0, 0x4B18(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x88(sp)
    lui a0, 0x85
    swc1 $f0, 0x90(sp)
    addiu a0, a0, -0x5730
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
L000F42CC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7E18
    beql v0, zero, L000F4348
    dsll32 a1, s1, 0
    lui a0, 0x75
    lui v1, 0x75
    ld a2, 0x4B20(a0)
    lwc1 $f0, 0x4B28(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x78(sp)
    lui a0, 0x85
    swc1 $f0, 0x80(sp)
    addiu a0, a0, -0x5740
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
L000F4348:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7E68
    beql v0, zero, L000F43C4
    dsll32 a1, s1, 0
    lui a0, 0x75
    lui v1, 0x75
    ld a2, 0x4B30(a0)
    lwc1 $f0, 0x4B38(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x68(sp)
    lui a0, 0x85
    swc1 $f0, 0x70(sp)
    addiu a0, a0, -0x5750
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
L000F43C4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7EA8
    beql v0, zero, L000F4440
    dsll32 a1, s1, 0
    lui a0, 0x75
    lui v1, 0x75
    ld a2, 0x4B40(a0)
    lwc1 $f0, 0x4B48(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x58(sp)
    lui a0, 0x85
    swc1 $f0, 0x60(sp)
    addiu a0, a0, -0x5760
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
L000F4440:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7458
    beql v0, zero, L000F44BC
    dsll32 a1, s1, 0
    lui a0, 0x75
    lui v1, 0x75
    ld a2, 0x4B50(a0)
    lwc1 $f0, 0x4B58(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x48(sp)
    lui a0, 0x85
    swc1 $f0, 0x50(sp)
    addiu a0, a0, -0x5770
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
L000F44BC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7EE8
    beql v0, zero, L000F4538
    dsll32 a1, s1, 0
    lui a0, 0x75
    lui v1, 0x75
    ld a2, 0x4B60(a0)
    lwc1 $f0, 0x4B68(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x38(sp)
    lui a0, 0x85
    swc1 $f0, 0x40(sp)
    addiu a0, a0, -0x5780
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
L000F4538:
    daddu a0, s0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a2, v0, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on
/* TObjCamera_BuildMessageTable was func_000F3FE0 (address 0x000F3FE0); evidence: analysis/naming/names.csv */
