/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00517490(void);
extern "C" void func_00517A20(void);
extern "C" void func_00517B50(void);
extern "C" void func_00517C80(void);
#pragma schedule off
extern "C" asm void func_0051B2A0(void) {
    addiu sp, sp, -0x70
    daddu t0, zero, zero
    cvt.w.s $f0, $f12
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    daddu s1, a3, zero
    sq s0, 0x10(sp)
    daddu a3, a1, zero
    sltiu at, a3, 0x2
    mfc1 v0, $f0
    nop
    dsll32 v0, v0, 16
    swc1 $f20, 0x0(sp)
    bnez at, L0051B330
    dsra32 v0, v0, 16
    dsll32 a2, v0, 16
    dsra32 a2, a2, 16
    addu v0, t0, a3
L0051B2F0:
    srl v1, v0, 1
    sll v0, v1, 3
    addu v0, a0, v0
    lh v0, 0x0(v0)
    slt v0, a2, v0
    bnez v0, L0051B318
    nop
    b L0051B320
    daddu t0, v1, zero
    nop
L0051B318:
    daddu a3, v1, zero
    nop
L0051B320:
    subu v0, a3, t0
    sltiu at, v0, 0x2
    beql at, zero, L0051B2F0
    addu v0, t0, a3
L0051B330:
    addiu v0, a1, -0x1
    sll v1, t0, 3
    slt v0, t0, v0
    bnez v0, L0051B39C
    addu a1, a0, v1
    lh a3, 0x6(a1)
    addiu v0, zero, 0x400
    lh a2, 0x4(a1)
    beq s1, v0, L0051B37C
    lh a1, 0x2(a1)
    addiu v0, zero, 0x100
    beql s1, v0, L0051B36C
    daddu a0, s2, zero
    b L0051B38C
    daddu a0, s2, zero
L0051B36C:
    jal func_00517B50
    nop
    b L0051B394
    nop
L0051B37C:
    jal func_00517C80
    daddu a0, s2, zero
    b L0051B394
    nop
L0051B38C:
    jal func_00517A20
    nop
L0051B394:
    b L0051B48C
    ld ra, 0x40(sp)
L0051B39C:
    lh a0, 0x0(a1)
    addiu s0, a1, 0x8
    lh v1, 0x8(a1)
    addiu v0, zero, 0x400
    lh a3, 0x6(a1)
    mtc1 a0, $f0
    lh a2, 0x4(a1)
    cvt.s.w $f0, $f0
    subu v1, v1, a0
    lh a1, 0x2(a1)
    mtc1 v1, $f1
    nop
    cvt.s.w $f1, $f1
    sub.s $f0, $f12, $f0
    div.s $f20, $f0, $f1
    nop
    nop
    beq s1, v0, L0051B40C
    nop
    addiu v0, zero, 0x100
    beql s1, v0, L0051B3FC
    addiu a0, sp, 0x60
    b L0051B41C
    addiu a0, sp, 0x60
L0051B3FC:
    jal func_00517B50
    nop
    b L0051B428
    lh a3, 0x6(s0)
L0051B40C:
    jal func_00517C80
    addiu a0, sp, 0x60
    b L0051B424
    nop
L0051B41C:
    jal func_00517A20
    nop
L0051B424:
    lh a3, 0x6(s0)
L0051B428:
    addiu v0, zero, 0x400
    lh a1, 0x2(s0)
    beq s1, v0, L0051B45C
    lh a2, 0x4(s0)
    addiu v0, zero, 0x100
    beql s1, v0, L0051B44C
    addiu a0, sp, 0x50
    b L0051B46C
    addiu a0, sp, 0x50
L0051B44C:
    jal func_00517B50
    nop
    b L0051B478
    daddu a0, s2, zero
L0051B45C:
    jal func_00517C80
    addiu a0, sp, 0x50
    b L0051B474
    nop
L0051B46C:
    jal func_00517A20
    nop
L0051B474:
    daddu a0, s2, zero
L0051B478:
    addiu a1, sp, 0x60
    mov.s $f12, $f20
    jal func_00517490
    addiu a2, sp, 0x50
    ld ra, 0x40(sp)
L0051B48C:
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

