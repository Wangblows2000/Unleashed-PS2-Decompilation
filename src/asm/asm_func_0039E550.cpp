/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_0010C250(void);
#pragma schedule off
extern "C" asm void CsdDisp_BuildMessageTable(void) {
    addiu sp, sp, -0x120
    addiu a0, zero, 0x18
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lui s1, 0x7C
    daddu s0, a1, zero
    jal func_000D6BD0
    addiu s1, s1, -0x7B08
    beql v0, zero, L0039E5CC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, 0x1490(a0)
    lwc1 $f0, 0x1498(v1)
    sd a1, 0xE0(sp)
    lui a0, 0x85
    swc1 $f0, 0xE8(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x6450
    lwc1 $f2, 0xE0(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0xE4(sp)
    lwc1 $f0, 0xE8(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L0039E5CC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7F
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x3B8
    beql v0, zero, L0039E644
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, 0x14A0(a0)
    lwc1 $f0, 0x14A8(v1)
    sd a1, 0xD0(sp)
    lui a0, 0x85
    swc1 $f0, 0xD8(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x6440
    lwc1 $f2, 0xD0(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0xD4(sp)
    lwc1 $f0, 0xD8(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L0039E644:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7F
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x378
    beql v0, zero, L0039E6BC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, 0x14B0(a0)
    lwc1 $f0, 0x14B8(v1)
    sd a1, 0xC0(sp)
    lui a0, 0x85
    swc1 $f0, 0xC8(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x6430
    lwc1 $f2, 0xC0(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0xC4(sp)
    lwc1 $f0, 0xC8(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L0039E6BC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6968
    beql v0, zero, L0039E734
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, 0x14C0(a0)
    lwc1 $f0, 0x14C8(v1)
    sd a1, 0xB0(sp)
    lui a0, 0x85
    swc1 $f0, 0xB8(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x6420
    lwc1 $f2, 0xB0(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0xB4(sp)
    lwc1 $f0, 0xB8(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L0039E734:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7F
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x338
    beql v0, zero, L0039E7B0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, 0x14D0(a0)
    lwc1 $f0, 0x14D8(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0xA0(sp)
    lui a0, 0x85
    swc1 $f0, 0xA8(sp)
    addiu a0, a0, 0x6410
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
L0039E7B0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7F
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x2F8
    beql v0, zero, L0039E828
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, 0x14E0(a0)
    lwc1 $f0, 0x14E8(v1)
    sd a1, 0x90(sp)
    lui a0, 0x85
    swc1 $f0, 0x98(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x6400
    lwc1 $f2, 0x90(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x94(sp)
    lwc1 $f0, 0x98(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L0039E828:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7F
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x2B8
    beql v0, zero, L0039E8A0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, 0x14F0(a0)
    lwc1 $f0, 0x14F8(v1)
    sd a1, 0x80(sp)
    lui a0, 0x85
    swc1 $f0, 0x88(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x63F0
    lwc1 $f2, 0x80(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x84(sp)
    lwc1 $f0, 0x88(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L0039E8A0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7F
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x268
    beql v0, zero, L0039E918
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, 0x1500(a0)
    lwc1 $f0, 0x1508(v1)
    sd a1, 0x70(sp)
    lui a0, 0x85
    swc1 $f0, 0x78(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x63E0
    lwc1 $f2, 0x70(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x74(sp)
    lwc1 $f0, 0x78(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L0039E918:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7F
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x218
    beql v0, zero, L0039E990
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, 0x1510(a0)
    lwc1 $f0, 0x1518(v1)
    sd a1, 0x60(sp)
    lui a0, 0x85
    swc1 $f0, 0x68(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x63D0
    lwc1 $f2, 0x60(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x64(sp)
    lwc1 $f0, 0x68(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L0039E990:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7F
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x1D8
    beql v0, zero, L0039EA08
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, 0x1520(a0)
    lwc1 $f0, 0x1528(v1)
    sd a1, 0x50(sp)
    lui a0, 0x85
    swc1 $f0, 0x58(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x63C0
    lwc1 $f2, 0x50(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x54(sp)
    lwc1 $f0, 0x58(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L0039EA08:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7F
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x198
    beql v0, zero, L0039EA80
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, 0x1530(a0)
    lwc1 $f0, 0x1538(v1)
    sd a1, 0x40(sp)
    lui a0, 0x85
    swc1 $f0, 0x48(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x63B0
    lwc1 $f2, 0x40(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x44(sp)
    lwc1 $f0, 0x48(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L0039EA80:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7F
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x158
    beql v0, zero, L0039EAF8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, 0x1540(a0)
    lwc1 $f0, 0x1548(v1)
    sd a1, 0x30(sp)
    lui a0, 0x85
    swc1 $f0, 0x38(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x63A0
    lwc1 $f2, 0x30(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x34(sp)
    lwc1 $f0, 0x38(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L0039EAF8:
    daddu a0, s0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a2, v0, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on
/* CsdDisp_BuildMessageTable was func_0039E550 (address 0x0039E550); evidence: analysis/naming/names.csv */
