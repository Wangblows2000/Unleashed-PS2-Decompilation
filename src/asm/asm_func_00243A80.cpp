/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_0010C250(void);
#pragma schedule off
extern "C" asm void CEvilSonic_BuildMessageTable(void) {
    addiu sp, sp, -0x470
    addiu a0, zero, 0x18
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lui s1, 0x7B
    daddu s0, a1, zero
    jal func_000D6BD0
    addiu s1, s1, -0x66C8
    beql v0, zero, L00243AFC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2528(a0)
    lwc1 $f0, -0x2520(v1)
    sd a1, 0x388(sp)
    lui a0, 0x85
    swc1 $f0, 0x390(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1290
    lwc1 $f2, 0x388(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x38C(sp)
    lwc1 $f0, 0x390(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00243AFC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x2FE8
    beql v0, zero, L00243B74
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2518(a0)
    lwc1 $f0, -0x2510(v1)
    sd a1, 0x378(sp)
    lui a0, 0x85
    swc1 $f0, 0x380(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1280
    lwc1 $f2, 0x378(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x37C(sp)
    lwc1 $f0, 0x380(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00243B74:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x27A8
    beql v0, zero, L00243BF0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2508(a0)
    lwc1 $f0, -0x2500(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x368(sp)
    lui a0, 0x85
    swc1 $f0, 0x370(sp)
    addiu a0, a0, 0x1270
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
L00243BF0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7458
    beql v0, zero, L00243C6C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x24F8(a0)
    lwc1 $f0, -0x24F0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x358(sp)
    lui a0, 0x85
    swc1 $f0, 0x360(sp)
    addiu a0, a0, 0x1260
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
L00243C6C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x2768
    beql v0, zero, L00243CE8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x24E8(a0)
    lwc1 $f0, -0x24E0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x348(sp)
    lui a0, 0x85
    swc1 $f0, 0x350(sp)
    addiu a0, a0, 0x1250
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
L00243CE8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7418
    beql v0, zero, L00243D64
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x24D8(a0)
    lwc1 $f0, -0x24D0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x338(sp)
    lui a0, 0x85
    swc1 $f0, 0x340(sp)
    addiu a0, a0, 0x1240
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
L00243D64:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x2728
    beql v0, zero, L00243DE0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x24C8(a0)
    lwc1 $f0, -0x24C0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x328(sp)
    lui a0, 0x85
    swc1 $f0, 0x330(sp)
    addiu a0, a0, 0x1230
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
L00243DE0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7938
    beql v0, zero, L00243E58
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x24B8(a0)
    lwc1 $f0, -0x24B0(v1)
    sd a1, 0x318(sp)
    lui a0, 0x85
    swc1 $f0, 0x320(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1220
    lwc1 $f2, 0x318(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x31C(sp)
    lwc1 $f0, 0x320(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00243E58:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xFF8
    beql v0, zero, L00243ED4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x24A8(a0)
    lwc1 $f0, -0x24A0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x308(sp)
    lui a0, 0x85
    swc1 $f0, 0x310(sp)
    addiu a0, a0, 0x1210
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
L00243ED4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x11F8
    beql v0, zero, L00243F50
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2498(a0)
    lwc1 $f0, -0x2490(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x2F8(sp)
    lui a0, 0x85
    swc1 $f0, 0x300(sp)
    addiu a0, a0, 0x1200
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
L00243F50:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7978
    beql v0, zero, L00243FCC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2488(a0)
    lwc1 $f0, -0x2480(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x2E8(sp)
    lui a0, 0x85
    swc1 $f0, 0x2F0(sp)
    addiu a0, a0, 0x11F0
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
L00243FCC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x79B8
    beql v0, zero, L00244048
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2478(a0)
    lwc1 $f0, -0x2470(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x2D8(sp)
    lui a0, 0x85
    swc1 $f0, 0x2E0(sp)
    addiu a0, a0, 0x11E0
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
L00244048:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x73F8
    beql v0, zero, L002440C4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2468(a0)
    lwc1 $f0, -0x2460(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x2C8(sp)
    lui a0, 0x85
    swc1 $f0, 0x2D0(sp)
    addiu a0, a0, 0x11D0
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
L002440C4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7BC8
    beql v0, zero, L0024413C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2458(a0)
    lwc1 $f0, -0x2450(v1)
    sd a1, 0x2B8(sp)
    lui a0, 0x85
    swc1 $f0, 0x2C0(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x11C0
    lwc1 $f2, 0x2B8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x2BC(sp)
    lwc1 $f0, 0x2C0(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L0024413C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x79F8
    beql v0, zero, L002441B4
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2448(a0)
    lwc1 $f0, -0x2440(v1)
    sd a1, 0x2A8(sp)
    lui a0, 0x85
    swc1 $f0, 0x2B0(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x11B0
    lwc1 $f2, 0x2A8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x2AC(sp)
    lwc1 $f0, 0x2B0(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L002441B4:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x74B8
    beql v0, zero, L00244230
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2438(a0)
    lwc1 $f0, -0x2430(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x298(sp)
    lui a0, 0x85
    swc1 $f0, 0x2A0(sp)
    addiu a0, a0, 0x11A0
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
L00244230:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7A38
    beql v0, zero, L002442A8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2428(a0)
    lwc1 $f0, -0x2420(v1)
    sd a1, 0x288(sp)
    lui a0, 0x85
    swc1 $f0, 0x290(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1190
    lwc1 $f2, 0x288(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x28C(sp)
    lwc1 $f0, 0x290(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L002442A8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x71F8
    beql v0, zero, L00244324
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2418(a0)
    lwc1 $f0, -0x2410(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x278(sp)
    lui a0, 0x85
    swc1 $f0, 0x280(sp)
    addiu a0, a0, 0x1180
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
L00244324:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x71B8
    beql v0, zero, L002443A0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2408(a0)
    lwc1 $f0, -0x2400(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x268(sp)
    lui a0, 0x85
    swc1 $f0, 0x270(sp)
    addiu a0, a0, 0x1170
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
L002443A0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7A78
    beql v0, zero, L00244418
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x23F8(a0)
    lwc1 $f0, -0x23F0(v1)
    sd a1, 0x258(sp)
    lui a0, 0x85
    swc1 $f0, 0x260(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1160
    lwc1 $f2, 0x258(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x25C(sp)
    lwc1 $f0, 0x260(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00244418:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x73B8
    beql v0, zero, L00244494
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x23E8(a0)
    lwc1 $f0, -0x23E0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x248(sp)
    lui a0, 0x85
    swc1 $f0, 0x250(sp)
    addiu a0, a0, 0x1150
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
L00244494:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7AB8
    beql v0, zero, L0024450C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x23D8(a0)
    lwc1 $f0, -0x23D0(v1)
    sd a1, 0x238(sp)
    lui a0, 0x85
    swc1 $f0, 0x240(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1140
    lwc1 $f2, 0x238(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x23C(sp)
    lwc1 $f0, 0x240(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L0024450C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7AF8
    beql v0, zero, L00244584
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x23C8(a0)
    lwc1 $f0, -0x23C0(v1)
    sd a1, 0x228(sp)
    lui a0, 0x85
    swc1 $f0, 0x230(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1130
    lwc1 $f2, 0x228(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x22C(sp)
    lwc1 $f0, 0x230(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00244584:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7B08
    beql v0, zero, L002445FC
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x23B8(a0)
    lwc1 $f0, -0x23B0(v1)
    sd a1, 0x218(sp)
    lui a0, 0x85
    swc1 $f0, 0x220(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1120
    lwc1 $f2, 0x218(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x21C(sp)
    lwc1 $f0, 0x220(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L002445FC:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x73A8
    beql v0, zero, L00244674
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x23A8(a0)
    lwc1 $f0, -0x23A0(v1)
    sd a1, 0x208(sp)
    lui a0, 0x85
    swc1 $f0, 0x210(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1110
    lwc1 $f2, 0x208(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x20C(sp)
    lwc1 $f0, 0x210(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00244674:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x77E8
    beql v0, zero, L002446F0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2398(a0)
    lwc1 $f0, -0x2390(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1F8(sp)
    lui a0, 0x85
    swc1 $f0, 0x200(sp)
    addiu a0, a0, 0x1100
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
L002446F0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x78A8
    beql v0, zero, L00244768
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2388(a0)
    lwc1 $f0, -0x2380(v1)
    sd a1, 0x1E8(sp)
    lui a0, 0x85
    swc1 $f0, 0x1F0(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x10F0
    lwc1 $f2, 0x1E8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x1EC(sp)
    lwc1 $f0, 0x1F0(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00244768:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7668
    beql v0, zero, L002447E0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2378(a0)
    lwc1 $f0, -0x2370(v1)
    sd a1, 0x1D8(sp)
    lui a0, 0x85
    swc1 $f0, 0x1E0(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x10E0
    lwc1 $f2, 0x1D8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x1DC(sp)
    lwc1 $f0, 0x1E0(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L002447E0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6328
    beql v0, zero, L0024485C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2368(a0)
    lwc1 $f0, -0x2360(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1C8(sp)
    lui a0, 0x85
    swc1 $f0, 0x1D0(sp)
    addiu a0, a0, 0x10D0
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
L0024485C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7A
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x77E8
    beql v0, zero, L002448D8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2358(a0)
    lwc1 $f0, -0x2350(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1B8(sp)
    lui a0, 0x85
    swc1 $f0, 0x1C0(sp)
    addiu a0, a0, 0x1100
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
L002448D8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x2648
    beql v0, zero, L00244954
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2348(a0)
    lwc1 $f0, -0x2340(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x1A8(sp)
    lui a0, 0x85
    swc1 $f0, 0x1B0(sp)
    addiu a0, a0, 0x10C0
    lwc1 $f2, 0x1A8(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x1AC(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x1B0(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00244954:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7B38
    beql v0, zero, L002449D0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2338(a0)
    lwc1 $f0, -0x2330(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x198(sp)
    lui a0, 0x85
    swc1 $f0, 0x1A0(sp)
    addiu a0, a0, 0x10B0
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
L002449D0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7B78
    beql v0, zero, L00244A4C
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2328(a0)
    lwc1 $f0, -0x2320(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x188(sp)
    lui a0, 0x85
    swc1 $f0, 0x190(sp)
    addiu a0, a0, 0x10A0
    lwc1 $f2, 0x188(sp)
    sw a1, 0x0(v0)
    lwc1 $f1, 0x18C(sp)
    sw a0, 0x0(v0)
    lwc1 $f0, 0x190(sp)
    addiu v1, zero, 0x1
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb v1, 0x10(v0)
    dsll32 a1, s1, 0
L00244A4C:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7BB8
    beql v0, zero, L00244AC8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2318(a0)
    lwc1 $f0, -0x2310(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x178(sp)
    lui a0, 0x85
    swc1 $f0, 0x180(sp)
    addiu a0, a0, 0x1090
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
L00244AC8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7BF8
    beql v0, zero, L00244B44
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x2308(a0)
    lwc1 $f0, -0x2300(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x168(sp)
    lui a0, 0x85
    swc1 $f0, 0x170(sp)
    addiu a0, a0, 0x1080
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
L00244B44:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7C38
    beql v0, zero, L00244BC0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a2, -0x22F8(a0)
    lwc1 $f0, -0x22F0(v1)
    lui a1, 0x85
    addiu a1, a1, -0x56D0
    sd a2, 0x158(sp)
    lui a0, 0x85
    swc1 $f0, 0x160(sp)
    addiu a0, a0, 0x1070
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
L00244BC0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7C78
    beql v0, zero, L00244C38
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x22E8(a0)
    lwc1 $f0, -0x22E0(v1)
    sd a1, 0x148(sp)
    lui a0, 0x85
    swc1 $f0, 0x150(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1060
    lwc1 $f2, 0x148(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x14C(sp)
    lwc1 $f0, 0x150(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00244C38:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7CB8
    beql v0, zero, L00244CB0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x22D8(a0)
    lwc1 $f0, -0x22D0(v1)
    sd a1, 0x138(sp)
    lui a0, 0x85
    swc1 $f0, 0x140(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1050
    lwc1 $f2, 0x138(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x13C(sp)
    lwc1 $f0, 0x140(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00244CB0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6C08
    beql v0, zero, L00244D28
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x22C8(a0)
    lwc1 $f0, -0x22C0(v1)
    sd a1, 0x128(sp)
    lui a0, 0x85
    swc1 $f0, 0x130(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1040
    lwc1 $f2, 0x128(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x12C(sp)
    lwc1 $f0, 0x130(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00244D28:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7F68
    beql v0, zero, L00244DA0
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x22B8(a0)
    lwc1 $f0, -0x22B0(v1)
    sd a1, 0x118(sp)
    lui a0, 0x85
    swc1 $f0, 0x120(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1030
    lwc1 $f2, 0x118(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x11C(sp)
    lwc1 $f0, 0x120(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00244DA0:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7F28
    beql v0, zero, L00244E18
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x22A8(a0)
    lwc1 $f0, -0x22A0(v1)
    sd a1, 0x108(sp)
    lui a0, 0x85
    swc1 $f0, 0x110(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1020
    lwc1 $f2, 0x108(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x10C(sp)
    lwc1 $f0, 0x110(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00244E18:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7C08
    beql v0, zero, L00244E90
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2298(a0)
    lwc1 $f0, -0x2290(v1)
    sd a1, 0xF8(sp)
    lui a0, 0x85
    swc1 $f0, 0x100(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1010
    lwc1 $f2, 0xF8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0xFC(sp)
    lwc1 $f0, 0x100(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00244E90:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7CF8
    beql v0, zero, L00244F08
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2288(a0)
    lwc1 $f0, -0x2280(v1)
    sd a1, 0xE8(sp)
    lui a0, 0x85
    swc1 $f0, 0xF0(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0x1000
    lwc1 $f2, 0xE8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0xEC(sp)
    lwc1 $f0, 0xF0(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00244F08:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7D38
    beql v0, zero, L00244F80
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2278(a0)
    lwc1 $f0, -0x2270(v1)
    sd a1, 0xD8(sp)
    lui a0, 0x85
    swc1 $f0, 0xE0(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0xFF0
    lwc1 $f2, 0xD8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0xDC(sp)
    lwc1 $f0, 0xE0(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00244F80:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7D78
    beql v0, zero, L00244FF8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2268(a0)
    lwc1 $f0, -0x2260(v1)
    sd a1, 0xC8(sp)
    lui a0, 0x85
    swc1 $f0, 0xD0(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0xFE0
    lwc1 $f2, 0xC8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0xCC(sp)
    lwc1 $f0, 0xD0(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00244FF8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7DB8
    beql v0, zero, L00245070
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2258(a0)
    lwc1 $f0, -0x2250(v1)
    sd a1, 0xB8(sp)
    lui a0, 0x85
    swc1 $f0, 0xC0(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0xFD0
    lwc1 $f2, 0xB8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0xBC(sp)
    lwc1 $f0, 0xC0(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00245070:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x7238
    beql v0, zero, L002450E8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2248(a0)
    lwc1 $f0, -0x2240(v1)
    sd a1, 0xA8(sp)
    lui a0, 0x85
    swc1 $f0, 0xB0(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0xFC0
    lwc1 $f2, 0xA8(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0xAC(sp)
    lwc1 $f0, 0xB0(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L002450E8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x69A8
    beql v0, zero, L00245160
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2238(a0)
    lwc1 $f0, -0x2230(v1)
    sd a1, 0x98(sp)
    lui a0, 0x85
    swc1 $f0, 0xA0(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0xFB0
    lwc1 $f2, 0x98(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x9C(sp)
    lwc1 $f0, 0xA0(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00245160:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x2608
    beql v0, zero, L002451D8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2228(a0)
    lwc1 $f0, -0x2220(v1)
    sd a1, 0x88(sp)
    lui a0, 0x85
    swc1 $f0, 0x90(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0xFA0
    lwc1 $f2, 0x88(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x8C(sp)
    lwc1 $f0, 0x90(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L002451D8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0xA38
    beql v0, zero, L00245250
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2218(a0)
    lwc1 $f0, -0x2210(v1)
    sd a1, 0x78(sp)
    lui a0, 0x85
    swc1 $f0, 0x80(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0xF90
    lwc1 $f2, 0x78(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x7C(sp)
    lwc1 $f0, 0x80(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00245250:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7DF8
    beql v0, zero, L002452C8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x2208(a0)
    lwc1 $f0, -0x2200(v1)
    sd a1, 0x68(sp)
    lui a0, 0x85
    swc1 $f0, 0x70(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0xF80
    lwc1 $f2, 0x68(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x6C(sp)
    lwc1 $f0, 0x70(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L002452C8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, 0x7E48
    beql v0, zero, L00245340
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x21F8(a0)
    lwc1 $f0, -0x21F0(v1)
    sd a1, 0x58(sp)
    lui a0, 0x85
    swc1 $f0, 0x60(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0xF70
    lwc1 $f2, 0x58(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x5C(sp)
    lwc1 $f0, 0x60(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00245340:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7C
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x6A68
    beql v0, zero, L002453B8
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x21E8(a0)
    lwc1 $f0, -0x21E0(v1)
    sd a1, 0x48(sp)
    lui a0, 0x85
    swc1 $f0, 0x50(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0xF60
    lwc1 $f2, 0x48(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x4C(sp)
    lwc1 $f0, 0x50(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L002453B8:
    daddu a2, v0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a0, s0, zero
    lui s1, 0x7B
    addiu a0, zero, 0x18
    jal func_000D6BD0
    addiu s1, s1, -0x9A8
    beql v0, zero, L00245430
    dsll32 a1, s1, 0
    lui a0, 0x76
    lui v1, 0x76
    ld a1, -0x21D8(a0)
    lwc1 $f0, -0x21D0(v1)
    sd a1, 0x38(sp)
    lui a0, 0x85
    swc1 $f0, 0x40(sp)
    addiu a0, a0, -0x56D0
    lui v1, 0x85
    sw a0, 0x0(v0)
    addiu v1, v1, 0xF50
    lwc1 $f2, 0x38(sp)
    sw v1, 0x0(v0)
    lwc1 $f1, 0x3C(sp)
    lwc1 $f0, 0x40(sp)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    sb zero, 0x10(v0)
    dsll32 a1, s1, 0
L00245430:
    daddu a0, s0, zero
    dsra32 a1, a1, 0
    jal func_0010C250
    daddu a2, v0, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x470
}
#pragma schedule on
/* CEvilSonic_BuildMessageTable was func_00243A80 (address 0x00243A80); evidence: analysis/naming/names.csv */
