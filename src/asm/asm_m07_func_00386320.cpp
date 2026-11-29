/* ASM FALLBACK: C attempts did not reproduce the original (dead branch-likely copies in state compare chain, beqz+nop vs beql) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00164070(void);
extern "C" void func_00164090(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA490(void);
extern "C" void func_00278A50(void);
extern "C" void func_00278B40(void);
extern "C" void func_0037E400(void);
extern "C" void func_0037F060(void);
extern "C" void func_0037F170(void);
extern "C" void func_0037F920(void);
extern "C" void func_00380660(void);
extern "C" void func_0039CCB0(void);
#pragma schedule off
extern "C" asm void func_00386320(void) {
    addiu sp, sp, -0x100
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    daddu s0, v0, zero
    daddu a0, s2, zero
    jal func_00164090
    daddu s1, zero, zero
    lwc1 $f1, 0x0(v0)
    lui v1, 0x4270
    mtc1 v1, $f2
    lwc1 $f0, 0x5C(s2)
    div.s $f1, $f1, $f2
    add.s $f0, $f0, $f1
    swc1 $f0, 0x5C(s2)
    lw v1, 0x60(s2)
    slti at, v1, 0x3
    beql at, zero, L003863B8
    lw a0, 0x60(s2)
    jal func_00380660
    daddu a0, s0, zero
    beqz v0, L003863B4
    nop
    lw a0, 0xCA4(s0)
    addiu v1, zero, 0x6
    beql a0, v1, L003865F0
    ld ra, 0x30(sp)
    addiu v1, zero, 0x4
    beq a0, v1, L003865EC
    nop
    jal func_0037F920
    daddu a0, s0, zero
    b L003865EC
    nop
L003863B4:
    lw a0, 0x60(s2)
L003863B8:
    addiu v1, zero, 0x1
    bnel a0, v1, L003864AC
    addiu v1, zero, 0x2
    jal func_0037F170
    daddu a0, s0, zero
    beql v0, zero, L00386580
    lw a0, 0xCA4(s0)
    addiu s1, zero, 0x1
    lui v0, 0x3F80
    daddu a0, s0, zero
    addiu a1, zero, 0x3
    mtc1 v0, $f12
    daddu a2, s1, zero
    daddu a3, zero, zero
    jal func_0037F060
    sw zero, 0xA24(s0)
    lw t9, 0x1C(s0)
    lw t9, 0x68(t9)
    jalr ra, t9
    daddu a0, s0, zero
    daddu a1, v0, zero
    jal func_001FA490
    addiu a0, sp, 0x80
    lw a0, 0x594(s0)
    daddu a1, s1, zero
    addiu a2, sp, 0xC0
    jal func_0039CCB0
    addiu a3, sp, 0x80
    beqz v0, L0038657C
    nop
    addiu a0, sp, 0x60
    jal func_001F9D00
    addiu a1, sp, 0xC0
    addiu a0, sp, 0x70
    addiu a1, s0, 0x520
    jal func_000ED2F0
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    addiu a1, s0, 0x520
    sw v0, 0x6C(sp)
    jal func_000ED300
    addiu a2, sp, 0x70
    daddu a0, s0, zero
    jal func_00278B40
    addiu a1, sp, 0x50
    lui v0, 0x85
    lui a2, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x40
    sw v0, 0x5C(sp)
    addiu a1, s0, 0xA80
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    b L0038657C
    sw v1, 0x7C(sp)
    addiu v1, zero, 0x2
L003864AC:
    bnel a0, v1, L00386520
    addiu v1, zero, 0x3
    jal func_0037F170
    daddu a0, s0, zero
    bnel v0, zero, L003864D4
    lw a0, 0xCA4(s0)
    lw v1, 0xA18(s0)
    beqz v1, L0038657C
    nop
    lw a0, 0xCA4(s0)
L003864D4:
    addiu v1, zero, 0x6
    beql a0, v1, L003864F0
    lw v1, 0xA18(s0)
    addiu v1, zero, 0x4
    bnel a0, v1, L003864FC
    daddu a0, s0, zero
    lw v1, 0xA18(s0)
L003864F0:
    beqz v1, L003865EC
    nop
    daddu a0, s0, zero
L003864FC:
    jal func_0037F920
    sw zero, 0xA24(s0)
    lui a1, 0x7F
    daddu a0, s0, zero
    jal func_0037E400
    addiu a1, a1, -0x2538
    b L003865EC
    nop
    addiu v1, zero, 0x3
L00386520:
    bnel a0, v1, L00386560
    addiu v1, zero, 0x4
    lw v1, 0xA18(s0)
    beqz v1, L0038657C
    nop
    lui v0, 0x3F80
    daddu a0, s0, zero
    mtc1 v0, $f12
    addiu a1, zero, 0x5
    daddu a2, zero, zero
    jal func_0037F060
    daddu a3, zero, zero
    addiu v1, zero, 0x4
    b L0038657C
    sw v1, 0x60(s2)
    addiu v1, zero, 0x4
L00386560:
    bne a0, v1, L0038657C
    nop
    jal func_0037F170
    daddu a0, s0, zero
    beqz v0, L0038657C
    nop
    addiu s1, zero, 0x1
L0038657C:
    lw a0, 0xCA4(s0)
L00386580:
    addiu v1, zero, 0x4
    bne a0, v1, L003865A0
    nop
    lwc1 $f1, 0x5C(s2)
    lwc1 $f0, -0x79A4(gp)
    c.le.s $f1, $f0
    bc1t L003865EC
    nop
L003865A0:
    beqz s1, L003865EC
    nop
    jal func_00278A50
    daddu a0, s0, zero
    beqz v0, L003865D4
    nop
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x2550
    jal func_0037E400
    sw zero, 0xA24(s0)
    b L003865EC
    sw zero, 0xA14(s0)
L003865D4:
    lui a1, 0x7F
    daddu a0, s0, zero
    addiu a1, a1, -0x2510
    jal func_0037E400
    sw zero, 0xA24(s0)
    sw zero, 0xA14(s0)
L003865EC:
    ld ra, 0x30(sp)
L003865F0:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x100
}
#pragma schedule on

