/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D9530(void);
extern "C" void func_000DA3B0(void);
extern "C" void func_001ED7D0(void);
extern "C" void func_0051EE30(void);
extern "C" void func_00525660(void);
extern "C" void func_005256E0(void);
extern "C" void func_00525710(void);
extern "C" void func_00525760(void);
extern "C" void func_00525A30(void);
extern "C" void func_00525EC0(void);
extern "C" void func_00527EB0(void);
extern "C" void func_00528130(void);
#pragma schedule off
extern "C" asm void func_003CBEF0(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v1, 0xBFC(a0)
    beqz v1, L003CC088
    daddu s0, a0, zero
    lui v1, 0x88
    addiu a0, zero, 0x2E
    lw v1, -0x850(v1)
    bnel v1, a0, L003CC08C
    ld ra, 0x20(sp)
    lui v1, 0x88
    lw v1, -0x844(v1)
    beql v1, zero, L003CBF3C
    lw a0, -0x5028(gp)
    b L003CC088
    nop
    lw a0, -0x5028(gp)
L003CBF3C:
    daddu a1, zero, zero
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003CBF64
    addiu a0, s0, 0xD40
    jal func_000D9530
    addiu a0, s0, 0xD58
    b L003CBF70
    lw a1, -0x6160(gp)
    addiu a0, s0, 0xD40
L003CBF64:
    jal func_000D9530
    nop
    lw a1, -0x6160(gp)
L003CBF70:
    jal func_0051EE30
    daddu a0, zero, zero
    slt v1, v0, zero
    xori v1, v1, 0x1
    beqz v1, L003CC088
    nop
    jal func_00525660
    addiu a0, zero, 0x1
    daddu a0, zero, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_00525710
    daddu a3, zero, zero
    jal func_00528130
    addiu a0, zero, 0x1
    jal func_00527EB0
    daddu a0, zero, zero
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    lw s1, -0x6160(gp)
    jal func_001ED7D0
    daddu a2, zero, zero
    bnel v0, zero, L003CBFF0
    addiu a0, s0, 0xD40
    jal func_000DA3B0
    addiu a0, s0, 0xD58
    daddu a0, v0, zero
    jal func_005256E0
    daddu a1, s1, zero
    b L003CC008
    addiu a0, zero, 0x2
    addiu a0, s0, 0xD40
L003CBFF0:
    jal func_000DA3B0
    nop
    daddu a0, v0, zero
    jal func_005256E0
    daddu a1, s1, zero
    addiu a0, zero, 0x2
L003CC008:
    jal func_00525760
    addiu a1, zero, 0x1
    lui v0, 0xBF80
    addiu a0, zero, 0x1
    mtc1 v0, $f12
    addiu a1, s0, 0x1090
    jal func_00525A30
    addiu a2, zero, 0x4
    lui v0, 0xBF80
    addiu a0, zero, 0x1
    mtc1 v0, $f12
    addiu a1, s0, 0x1130
    jal func_00525A30
    addiu a2, zero, 0x4
    lwc1 $f1, 0x12C0(s0)
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1t L003CC070
    nop
    lui v0, 0xBF80
    addiu a1, s0, 0x1220
    mtc1 v0, $f12
    addiu a0, zero, 0x1
    jal func_00525A30
    addiu a2, zero, 0x4
L003CC070:
    jal func_00525EC0
    nop
    jal func_00528130
    addiu a0, zero, 0x2
    jal func_00527EB0
    addiu a0, zero, 0x1
L003CC088:
    ld ra, 0x20(sp)
L003CC08C:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

