/* ASM FALLBACK: inlined boost-style shared_ptr release with 64-bit counters not reproduced in C */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00163F10(void);
extern "C" void func_00164070(void);
extern "C" void func_00164080(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016E010(void);
extern "C" void func_00182E50(void);
extern "C" void func_001843F0(void);
extern "C" void func_001DD0D0(void);
extern "C" void func_001DD5C0(void);
#pragma schedule off
extern "C" asm void func_0020E000(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s0, a0, zero
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    jal func_00182E50
    daddu a0, s1, zero
    beql v0, zero, L0020E14C
    lbu v0, 0x69(s0)
    lbu v0, 0x69(s0)
    beql v0, zero, L0020E0D0
    lw a1, -0x6C90(gp)
    jal func_001DD5C0
    daddu a0, s1, zero
    beqz v0, L0020E0CC
    nop
    lw a1, -0x6C8C(gp)
    jal func_000DCC90
    addiu a0, sp, 0x98
    daddu a1, s0, zero
    addiu a0, sp, 0x90
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x98
    lw s0, 0x94(sp)
    beql s0, zero, L0020E0BC
    addiu a0, sp, 0x98
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0020E0B8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0020E0B8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0020E0B8:
    addiu a0, sp, 0x98
L0020E0BC:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0020E144
    nop
L0020E0CC:
    lw a1, -0x6C90(gp)
L0020E0D0:
    jal func_000DCC90
    addiu a0, sp, 0x80
    daddu a1, s0, zero
    addiu a0, sp, 0x78
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x80
    lw s0, 0x7C(sp)
    beql s0, zero, L0020E13C
    addiu a0, sp, 0x80
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0020E138
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0020E138
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0020E138:
    addiu a0, sp, 0x80
L0020E13C:
    jal func_000D2760
    addiu a1, zero, -0x1
L0020E144:
    b L0020E300
    ld ra, 0x30(sp)
L0020E14C:
    beql v0, zero, L0020E170
    lw t9, 0x0(s1)
    daddu a0, s1, zero
    jal func_001DD0D0
    daddu a1, s0, zero
    beql v0, zero, L0020E18C
    daddu a0, s1, zero
    b L0020E2FC
    nop
L0020E170:
    daddu a0, s1, zero
    lw t9, 0x58(t9)
    jalr ra, t9
    daddu a1, s0, zero
    bnez v0, L0020E2FC
    nop
    daddu a0, s1, zero
L0020E18C:
    jal func_0016E010
    addiu a1, zero, 0x1
    beql v0, zero, L0020E1AC
    lbu v1, 0x68(s0)
    jal func_001843F0
    daddu a0, s1, zero
    sb zero, 0x68(s0)
    lbu v1, 0x68(s0)
L0020E1AC:
    beqz v1, L0020E2FC
    nop
    lw a0, 0x114(s1)
    addiu a1, sp, 0xAC
    addiu a2, sp, 0xA8
    jal func_00167510
    addiu a3, zero, 0xD
    beql v0, zero, L0020E1E0
    lwc1 $f20, -0x4EF8(gp)
    jal func_00167660
    lw a0, 0xAC(sp)
    lwc1 $f1, 0xA8(sp)
    mul.s $f20, $f1, $f0
L0020E1E0:
    jal func_00164080
    daddu a0, s0, zero
    c.le.s $f0, $f20
    bc1t L0020E2FC
    nop
    lbu v0, 0x69(s0)
    beql v0, zero, L0020E288
    lw a1, -0x6C94(gp)
    addiu v0, zero, 0x1
    sb v0, 0x6A(s0)
    lw a1, -0x6C88(gp)
    jal func_000DCC90
    addiu a0, sp, 0x68
    daddu a1, s0, zero
    addiu a0, sp, 0x60
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x68
    lw s0, 0x64(sp)
    beql s0, zero, L0020E278
    addiu a0, sp, 0x68
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0020E274
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0020E274
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0020E274:
    addiu a0, sp, 0x68
L0020E278:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0020E2FC
    nop
L0020E288:
    jal func_000DCC90
    addiu a0, sp, 0x50
    daddu a1, s0, zero
    addiu a0, sp, 0x48
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x50
    lw s0, 0x4C(sp)
    beql s0, zero, L0020E2F4
    addiu a0, sp, 0x50
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0020E2F0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0020E2F0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0020E2F0:
    addiu a0, sp, 0x50
L0020E2F4:
    jal func_000D2760
    addiu a1, zero, -0x1
L0020E2FC:
    ld ra, 0x30(sp)
L0020E300:
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

