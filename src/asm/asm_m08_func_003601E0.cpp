/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00163F10(void);
extern "C" void func_00164070(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0016E760(void);
extern "C" void func_001761D0(void);
extern "C" void func_00182E50(void);
extern "C" void func_00183250(void);
extern "C" void func_001835D0(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856E0(void);
extern "C" void func_00185C20(void);
extern "C" void func_001871F0(void);
extern "C" void func_001F9300(void);
extern "C" void func_00360EB0(void);
#pragma schedule off
extern "C" asm void func_003601E0(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    jal func_00360EB0
    daddu a0, s1, zero
    jal func_00182E50
    daddu a0, s0, zero
    beql v0, zero, L003603F8
    lbu v0, 0x78(s1)
    jal func_001871F0
    daddu a0, s0, zero
    jal func_00185C20
    daddu a0, s0, zero
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    lw t9, 0xAC(t9)
    jalr ra, t9
    addiu a1, zero, 0x3
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0xF
    beql v0, zero, L00360284
    lw t9, 0x0(s1)
    lui a1, 0x7F
    addiu a0, sp, 0x98
    jal func_000DCC90
    addiu a1, a1, -0x5308
    lw t9, 0x0(s0)
    daddu a0, s0, zero
    lw t9, 0x94(t9)
    jalr ra, t9
    addiu a1, sp, 0x98
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    lw t9, 0x0(s1)
L00360284:
    lw t9, 0x38(t9)
    jalr ra, t9
    daddu a0, s1, zero
    bnel v0, zero, L0036050C
    ld ra, 0x30(sp)
    lbu v0, 0x78(s1)
    beql v0, zero, L003602D4
    lbu v0, 0x79(s1)
    lw a1, -0x6474(gp)
    jal func_000DCC90
    addiu a0, sp, 0x88
    daddu a0, s0, zero
    jal func_0016E760
    addiu a1, sp, 0x88
    addiu a0, sp, 0x88
    jal func_000D2760
    addiu a1, zero, -0x1
    b L003603EC
    nop
    lbu v0, 0x79(s1)
L003602D4:
    beql v0, zero, L003602F4
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_0016E2C0
    addiu a1, zero, 0x91
    b L003602FC
    nop
    daddu a0, s0, zero
L003602F4:
    jal func_0016E2C0
    addiu a1, zero, 0x8D
L003602FC:
    lui a1, 0x7F
    addiu a0, sp, 0x78
    jal func_000DCC90
    addiu a1, a1, -0x52F0
    addiu a0, s1, 0x28
    jal func_001761D0
    addiu a1, sp, 0x78
    addiu s0, v0, 0xC
    jal func_000D6BD0
    addiu a0, zero, 0x8
    beql v0, zero, L00360350
    lw a0, 0x0(s0)
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5310
    addiu v1, v1, -0x4340
    sw a0, 0x0(v0)
    sw v1, 0x0(v0)
    lbu v1, -0x6470(gp)
    sb v1, 0x4(v0)
    lw a0, 0x0(s0)
L00360350:
    beqz a0, L00360368
    sw v0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L00360368:
    addiu a0, sp, 0x78
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a1, -0x6478(gp)
    jal func_000DCC90
    addiu a0, sp, 0x68
    daddu a1, s1, zero
    addiu a0, sp, 0x60
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x68
    lw s0, 0x64(sp)
    beql s0, zero, L003603E4
    addiu a0, sp, 0x68
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003603E0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L003603E0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L003603E0:
    addiu a0, sp, 0x68
L003603E4:
    jal func_000D2760
    addiu a1, zero, -0x1
L003603EC:
    b L00360508
    nop
    lbu v0, 0x78(s1)
L003603F8:
    bnel v0, zero, L003604F8
    lw t9, 0x0(s0)
    lwc1 $f1, 0x68(s1)
    lwc1 $f0, 0x74(s1)
    c.lt.s $f1, $f0
    bc1tl L00360430
    addiu a0, sp, 0x50
    daddu a0, s0, zero
    jal func_001856E0
    addiu a1, zero, 0x1
    daddu a0, s0, zero
    jal func_001856E0
    addiu a1, zero, 0x2
    addiu a0, sp, 0x50
L00360430:
    jal func_00183250
    daddu a1, s0, zero
    addiu a0, sp, 0x40
    jal func_001835D0
    daddu a1, s0, zero
    addiu a0, sp, 0x50
    jal func_001F9300
    addiu a1, sp, 0x40
    lui v0, 0x85
    addiu a1, sp, 0xA8
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0xA4
    sw v0, 0x4C(sp)
    mov.s $f20, $f0
    sw v0, 0x5C(sp)
    lw a0, 0x114(s0)
    jal func_00167510
    addiu a3, zero, 0x1C
    beql v0, zero, L00360498
    lwc1 $f0, -0x4BC8(gp)
    jal func_00167660
    lw a0, 0xA8(sp)
    lwc1 $f1, 0xA4(sp)
    b L00360498
    mul.s $f0, $f1, $f0
    lwc1 $f0, -0x4BC8(gp)
L00360498:
    c.lt.s $f20, $f0
    bc1f L00360508
    nop
    daddu a0, s0, zero
    jal func_001856E0
    addiu a1, zero, 0x1
    daddu a0, s0, zero
    jal func_001856E0
    addiu a1, zero, 0x2
    lbu v0, 0x79(s1)
    beql v0, zero, L003604E0
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_0016E2C0
    addiu a1, zero, 0x90
    b L003604EC
    addiu v1, zero, 0x1
    daddu a0, s0, zero
L003604E0:
    jal func_0016E2C0
    addiu a1, zero, 0x8C
    addiu v1, zero, 0x1
L003604EC:
    b L00360508
    sb v1, 0x78(s1)
    lw t9, 0x0(s0)
L003604F8:
    daddu a1, s1, zero
    lw t9, 0x58(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00360508:
    ld ra, 0x30(sp)
L0036050C:
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

