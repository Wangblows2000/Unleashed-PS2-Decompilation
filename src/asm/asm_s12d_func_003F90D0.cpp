/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9510(void);
#pragma schedule off
extern "C" asm void func_003F90D0(void) {
    addiu sp, sp, -0x2A0
    sd ra, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, a0, zero
    sq s3, 0x40(sp)
    daddu s4, a1, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    sq s0, 0x10(sp)
    daddu s1, a3, zero
    swc1 $f20, 0x0(sp)
    lw v0, 0x0(a0)
    andi v0, v0, 0x3F
    addiu a0, sp, 0x270
    sll v0, v0, 6
    addu s3, s5, v0
    addiu s0, s3, 0x50
    jal func_000DB420
    daddu a1, s0, zero
    lui v0, 0x85
    daddu a1, s4, zero
    addiu v0, v0, -0x5D40
    daddu a2, s2, zero
    addiu a0, sp, 0x260
    jal func_000ED2F0
    sw v0, 0x27C(sp)
    addiu a0, sp, 0x250
    addiu a1, s3, 0x40
    jal func_000DB420
    addiu a2, sp, 0x260
    lui v0, 0x85
    addiu s2, s3, 0x40
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x240
    sw v0, 0x25C(sp)
    daddu a1, s2, zero
    jal func_001F93C0
    sw v0, 0x26C(sp)
    daddu a1, s2, zero
    addiu a0, sp, 0x230
    jal func_000DB420
    addiu a2, sp, 0x240
    lui v0, 0x85
    daddu a1, s0, zero
    addiu v0, v0, -0x5D40
    daddu a2, s1, zero
    addiu a0, sp, 0x220
    sw v0, 0x23C(sp)
    jal func_000ED2F0
    sw v0, 0x24C(sp)
    addiu s0, s3, 0x70
    addiu a0, sp, 0x210
    daddu a1, s0, zero
    jal func_000DB420
    addiu a2, sp, 0x220
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0x21C(sp)
    jal func_001F93C0
    sw v0, 0x22C(sp)
    daddu a1, s0, zero
    addiu a0, sp, 0x1F0
    jal func_000DB420
    addiu a2, sp, 0x200
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x1FC(sp)
    sw v1, 0x20C(sp)
    lw a0, 0x0(s5)
    slti v1, a0, 0x8
    bnel v1, zero, L003F949C
    ld ra, 0x80(sp)
    addiu v0, a0, -0x8
    addiu s4, zero, 0x1
    andi v0, v0, 0x3F
    sll v0, v0, 6
    addu s1, s5, v0
    mtc1 zero, $f20
L003F921C:
    lui v0, 0x3E00
    lw v1, 0x0(s5)
    mtc1 v0, $f0
    addiu a0, sp, 0x290
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x29C(sp)
    add.s $f20, $f20, $f0
    subu v0, v1, s4
    jal func_001F94C0
    andi s0, v0, 0x3F
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x28C(sp)
    addiu a0, sp, 0x1E0
    addiu a1, s3, 0x50
    addiu a2, s1, 0x50
    jal func_001F9510
    mov.s $f12, $f20
    sll v0, s0, 6
    addiu a0, sp, 0x1D0
    addu s0, s5, v0
    addiu a2, sp, 0x1E0
    addiu s6, s0, 0x50
    jal func_000DB420
    daddu a1, s6, zero
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x50
    sw v0, 0x1DC(sp)
    addiu a2, s3, 0x40
    jal func_000ED300
    sw v0, 0x1EC(sp)
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x290
    jal func_000DB420
    addiu a2, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x50
    sw v0, 0x1BC(sp)
    addiu a2, s1, 0x40
    jal func_000ED300
    sw v0, 0x1CC(sp)
    addiu a0, sp, 0x190
    addiu a1, sp, 0x280
    jal func_000DB420
    addiu a2, sp, 0x1A0
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x290
    sw v0, 0x19C(sp)
    addiu a2, sp, 0x280
    sw v0, 0x1AC(sp)
    jal func_001F9510
    mov.s $f12, $f20
    addiu a0, sp, 0x170
    addiu a1, s0, 0x40
    jal func_000DB420
    addiu a2, sp, 0x180
    lui v0, 0x85
    addiu s2, s0, 0x40
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x160
    sw v0, 0x17C(sp)
    daddu a1, s2, zero
    sw v0, 0x18C(sp)
    jal func_000ED2F0
    daddu a2, s6, zero
    addiu a0, sp, 0x150
    daddu a1, s2, zero
    jal func_000DB420
    addiu a2, sp, 0x160
    lui v0, 0x85
    addiu a0, sp, 0x140
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    sw v0, 0x15C(sp)
    jal func_001F93C0
    sw v0, 0x16C(sp)
    daddu a1, s2, zero
    addiu a0, sp, 0x130
    jal func_000DB420
    addiu a2, sp, 0x140
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x50
    sw v0, 0x13C(sp)
    addiu a2, s3, 0x70
    jal func_000ED300
    sw v0, 0x14C(sp)
    addiu a0, sp, 0x110
    addiu a1, sp, 0x290
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x50
    sw v0, 0x11C(sp)
    addiu a2, s1, 0x70
    jal func_000ED300
    sw v0, 0x12C(sp)
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x280
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x290
    sw v0, 0xFC(sp)
    addiu a2, sp, 0x280
    sw v0, 0x10C(sp)
    jal func_001F9510
    mov.s $f12, $f20
    addiu a0, sp, 0xD0
    addiu a1, s0, 0x70
    jal func_000DB420
    addiu a2, sp, 0xE0
    lui v0, 0x85
    addiu s0, s0, 0x70
    addiu v0, v0, -0x5D40
    daddu a2, s6, zero
    addiu a0, sp, 0xC0
    sw v0, 0xDC(sp)
    daddu a1, s0, zero
    jal func_000ED2F0
    sw v0, 0xEC(sp)
    addiu a0, sp, 0xB0
    daddu a1, s0, zero
    jal func_000DB420
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    sw v0, 0xBC(sp)
    jal func_001F93C0
    sw v0, 0xCC(sp)
    daddu a1, s0, zero
    addiu a0, sp, 0x90
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui a0, 0x85
    addiu s4, s4, 0x1
    addiu a0, a0, -0x5D40
    slti v1, s4, 0x8
    sw a0, 0x9C(sp)
    sw a0, 0xAC(sp)
    sw a0, 0x28C(sp)
    bnez v1, L003F921C
    sw a0, 0x29C(sp)
    ld ra, 0x80(sp)
L003F949C:
    lwc1 $f20, 0x0(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x2A0
}
#pragma schedule on

