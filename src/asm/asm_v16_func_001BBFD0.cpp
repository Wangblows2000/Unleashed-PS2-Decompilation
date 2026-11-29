/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00163F10(void);
extern "C" void func_00164070(void);
extern "C" void func_00164080(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016E260(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001761D0(void);
extern "C" void func_00182E50(void);
extern "C" void func_00183250(void);
extern "C" void func_001842C0(void);
extern "C" void func_00185DC0(void);
extern "C" void func_00189010(void);
extern "C" void func_00189070(void);
extern "C" void func_001DBE00(void);
extern "C" void func_001E6A50(void);
extern "C" void func_001F9300(void);
#pragma schedule off
extern "C" asm void func_001BBFD0(void) {
    addiu sp, sp, -0xE0
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    jal func_00182E50
    daddu a0, s0, zero
    beql v0, zero, L001BC0C0
    daddu a0, s0, zero
    addiu a0, sp, 0x80
    jal func_001842C0
    daddu a1, s0, zero
    lwc1 $f1, 0x84(sp)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1t L001BC028
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L001BC028:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz v1, L001BC0BC
    sw v0, 0x8C(sp)
    lw a1, -0x6FBC(gp)
    jal func_000DCC90
    addiu a0, sp, 0xC8
    daddu a1, s1, zero
    addiu a0, sp, 0xC0
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0xC8
    lw s0, 0xC4(sp)
    beql s0, zero, L001BC0AC
    addiu a0, sp, 0xC8
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BC0A8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BC0A8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001BC0A8:
    addiu a0, sp, 0xC8
L001BC0AC:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L001BC2F4
    ld ra, 0x30(sp)
L001BC0BC:
    daddu a0, s0, zero
L001BC0C0:
    jal func_0016E260
    nop
    beql v0, zero, L001BC1C8
    addiu a0, sp, 0x70
    lui a1, 0x7B
    addiu a0, sp, 0xB0
    jal func_000DCC90
    addiu a1, a1, 0x7D50
    addiu a0, s1, 0x28
    jal func_001761D0
    addiu a1, sp, 0xB0
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L001BC124
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x3B60
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    lwc1 $f0, -0x6FB8(gp)
    swc1 $f0, 0x4(v0)
    lw a0, 0x0(s0)
L001BC124:
    beqz a0, L001BC13C
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L001BC13C:
    addiu a0, sp, 0xB0
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a1, -0x6FC0(gp)
    jal func_000DCC90
    addiu a0, sp, 0xA0
    daddu a1, s1, zero
    addiu a0, sp, 0x98
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0xA0
    lw s0, 0x9C(sp)
    beql s0, zero, L001BC1B8
    addiu a0, sp, 0xA0
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BC1B4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BC1B4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001BC1B4:
    addiu a0, sp, 0xA0
L001BC1B8:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L001BC2F0
    nop
L001BC1C8:
    jal func_00189010
    daddu a1, s0, zero
    addiu a0, sp, 0x60
    jal func_00183250
    daddu a1, s0, zero
    addiu a0, sp, 0x70
    jal func_001F9300
    addiu a1, sp, 0x60
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1f L001BC200
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L001BC200:
    andi v1, v0, 0xFF
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    beqz v1, L001BC254
    sw v0, 0x7C(sp)
    addiu a0, sp, 0x50
    jal func_00189010
    daddu a1, s0, zero
    lui v0, 0x41C8
    addiu a0, sp, 0x40
    mtc1 v0, $f12
    jal func_0016F6D0
    addiu a1, sp, 0x50
    daddu a0, s0, zero
    jal func_00189070
    addiu a1, sp, 0x40
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4C(sp)
    sw v0, 0x5C(sp)
L001BC254:
    jal func_00164080
    daddu a0, s1, zero
    lwc1 $f1, -0x7CEC(gp)
    c.le.s $f0, $f1
    bc1tl L001BC278
    lw a0, 0x114(s0)
    jal func_00185DC0
    daddu a0, s0, zero
    lw a0, 0x114(s0)
L001BC278:
    addiu a1, sp, 0xD8
    addiu a2, sp, 0xD4
    jal func_00167510
    addiu a3, zero, 0xD8
    beql v0, zero, L001BC2A0
    lwc1 $f20, -0x5078(gp)
    jal func_00167660
    lw a0, 0xD8(sp)
    lwc1 $f1, 0xD4(sp)
    mul.s $f20, $f1, $f0
L001BC2A0:
    jal func_00164080
    daddu a0, s1, zero
    c.le.s $f0, $f20
    bc1t L001BC2F0
    nop
    jal func_001E6A50
    daddu a0, s0, zero
    beql v0, zero, L001BC2E0
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    jal func_001DBE00
    daddu a1, s1, zero
    beqz v0, L001BC2F0
    nop
    b L001BC2F0
    nop
L001BC2E0:
    daddu a1, s1, zero
    lw t9, 0x58(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001BC2F0:
    ld ra, 0x30(sp)
L001BC2F4:
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

