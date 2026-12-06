/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00266450(void);
extern "C" void func_00266480(void);
extern "C" void func_002664F0(void);
extern "C" void func_00266560(void);
extern "C" void func_002665B0(void);
extern "C" void func_00266610(void);
extern "C" void func_00266620(void);
extern "C" void func_00266640(void);
extern "C" void func_00266650(void);
extern "C" void func_002666B0(void);
extern "C" void func_002666F0(void);
extern "C" void func_00266760(void);
extern "C" void func_002667F0(void);
extern "C" void func_00266860(void);
extern "C" void CVector_Construct29(void);
extern "C" void func_002668F0(void);
extern "C" void func_00266900(void);
extern "C" void func_00266910(void);
extern "C" void func_00296BA0(void);
extern "C" void func_00296C50(void);
extern "C" void func_00296DC0(void);
extern "C" void func_00297800(void);
extern "C" void func_00298110(void);
extern "C" void func_00298520(void);
extern "C" void func_002989F0(void);
extern "C" void func_00298F70(void);
extern "C" void func_0038A820(void);
extern "C" void func_003BA2E0(void);
extern "C" void func_0041F640(void);
extern "C" void func_0067EA78(void);
#pragma schedule off
extern "C" asm void func_002966B0(void) {
    addiu sp, sp, -0x120
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    daddu s5, a0, zero
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v1, 0x20(a0)
    beqz v1, L00296B74
    mov.s $f21, $f12
    jal func_002989F0
    nop
    daddu a0, s5, zero
    jal func_00298F70
    mov.s $f12, $f21
    lw t9, 0x1C(s5)
    daddu a0, s5, zero
    lw t9, 0x18(t9)
    jalr ra, t9
    mov.s $f12, $f21
    daddu a0, s5, zero
    jal func_00298110
    mov.s $f12, $f21
    daddu a0, s5, zero
    jal func_00298520
    mov.s $f12, $f21
    lw a0, 0x20(s5)
    addiu v1, zero, 0x1
    lw a0, 0x348(a0)
    slt a0, a0, zero
    xori a0, a0, 0x1
    bnel a0, v1, L002967B4
    lw s0, 0xF0(s5)
    lw v1, 0x28(s5)
    xori v1, v1, 0x1
    sltiu v1, v1, 0x1
    beql v1, zero, L00296768
    andi v1, v1, 0xFF
    jal func_0038A820
    daddu a0, zero, zero
    sltu v1, zero, v0
    andi v1, v1, 0xFF
L00296768:
    bnel v1, zero, L002967A8
    lw v1, 0x20(s5)
    addiu v0, zero, 0x1
    sw v0, 0xF0(s5)
    lw v0, 0x20(s5)
    lw a1, 0x348(v0)
    jal func_00296BA0
    daddu a0, s5, zero
    sw v0, 0xF4(s5)
    lw v1, 0x20(s5)
    lw v1, 0x34C(v1)
    sw v1, 0xF8(s5)
    lw v1, 0x20(s5)
    lw v1, 0x350(v1)
    sw v1, 0xFC(s5)
    lw v1, 0x20(s5)
L002967A8:
    addiu a0, zero, -0x1
    sw a0, 0x348(v1)
    lw s0, 0xF0(s5)
L002967B4:
    beql s0, zero, L00296B44
    lw v1, 0x28(s5)
    lw s4, 0xF4(s5)
    addiu a0, sp, 0xE0
    lw s3, 0xF8(s5)
    addiu a1, s5, 0x110
    lw s2, 0xFC(s5)
    lw v0, 0x100(s5)
    sw v0, 0xD0(sp)
    lw v0, 0x104(s5)
    jal func_00266910
    sw v0, 0xD4(sp)
    addiu a0, sp, 0xE0
    jal func_00266900
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_002668F0
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal CVector_Construct29
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_00266860
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_002667F0
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_00266760
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_002666F0
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_002666B0
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_00266650
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_00266640
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_00266620
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_00266610
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_002665B0
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_00266560
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_002664F0
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_00266480
    addiu a1, s5, 0x110
    addiu a0, sp, 0xE0
    jal func_00266450
    addiu a1, s5, 0x110
    lwc1 $f20, 0x150(s5)
    addiu v1, zero, 0x1
    bne s0, v1, L002969DC
    sw zero, 0xF0(s5)
    andi s1, v1, 0xFF
    addiu v1, zero, -0x1
    bnel s4, v1, L002968D8
    lw a1, 0x34(s5)
    daddu s1, zero, zero
    lw a1, 0x34(s5)
L002968D8:
    bnel a1, s4, L002968F4
    andi a0, s1, 0xFF
    lw v1, 0x38(s5)
    bne v1, s3, L002968F0
    nop
    daddu s1, zero, zero
L002968F0:
    andi a0, s1, 0xFF
L002968F4:
    addiu v1, zero, 0x1
    bnel a0, v1, L00296998
    andi v1, s1, 0xFF
    bne a1, s4, L00296994
    nop
    lw a1, 0x34(s5)
    jal func_00296C50
    daddu a0, s5, zero
    sll v1, v0, 1
    addu v1, v1, v0
    sll v1, v1, 2
    addu v1, v1, s5
    lw a1, 0x4BC(v1)
    beqz a1, L00296994
    nop
    lw a0, 0x38(s5)
    bltz a0, L00296994
    nop
    lw v1, 0x4B4(v1)
    slt at, a0, v1
    beqz at, L00296994
    nop
    bltz s3, L00296994
    nop
    slt at, s3, v1
    beqz at, L00296994
    nop
    sll v1, a0, 2
    sll v0, s3, 2
    addu v1, v1, a0
    addu v0, v0, s3
    sll v1, v1, 4
    sll v0, v0, 4
    addu a0, a1, v1
    addiu a2, zero, 0x50
    jal func_0067EA78
    addu a1, a1, v0
    bnez v0, L00296994
    nop
    daddu s1, zero, zero
L00296994:
    andi v1, s1, 0xFF
L00296998:
    addiu t0, zero, 0x1
    bne v1, t0, L00296B34
    nop
    sw s0, 0x90(s5)
    sw s4, 0x94(s5)
    sw s3, 0x98(s5)
    sw s2, 0x9C(s5)
    lw v1, 0x2C(s5)
    bne v1, t0, L00296B34
    nop
    daddu a1, s4, zero
    daddu a2, s3, zero
    daddu a3, s2, zero
    jal func_00296DC0
    daddu a0, s5, zero
    b L00296B34
    nop
L002969DC:
    sw s0, 0x90(s5)
    addiu a3, sp, 0xE0
    lw v1, 0xD0(sp)
    addiu a2, s5, 0xB0
    addiu a1, zero, 0x8
    sw v1, 0xA0(s5)
    lw v1, 0xD4(sp)
    sw v1, 0xA4(s5)
L002969FC:
    lw a0, 0x0(a3)
    addiu a1, a1, -0x1
    lw v1, 0x4(a3)
    sw a0, 0x0(a2)
    addiu a3, a3, 0x8
    sw v1, 0x4(a2)
    bgtz a1, L002969FC
    addiu a2, a2, 0x8
    lw a0, 0x2C(s5)
    addiu v1, zero, 0x1
    bne a0, v1, L00296B34
    nop
    lw v1, 0xD0(sp)
    addiu a0, sp, 0x90
    lw v0, 0xD4(sp)
    addiu a1, sp, 0xE0
    sw v1, 0x80(sp)
    jal func_00266910
    sw v0, 0x84(sp)
    addiu a0, sp, 0x90
    jal func_00266900
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_002668F0
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal CVector_Construct29
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_00266860
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_002667F0
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_00266760
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_002666F0
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_002666B0
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_00266650
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_00266640
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_00266620
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_00266610
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_002665B0
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_00266560
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_002664F0
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_00266480
    addiu a1, sp, 0xE0
    addiu a0, sp, 0x90
    jal func_00266450
    addiu a1, sp, 0xE0
    mov.s $f12, $f20
    daddu a0, s5, zero
    addiu a1, sp, 0x80
    jal func_00297800
    daddu a2, zero, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xAC(sp)
L00296B34:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xFC(sp)
    lw v1, 0x28(s5)
L00296B44:
    bnel v1, zero, L00296B5C
    lw a0, 0x28(s5)
    addiu a0, s5, 0x670
    jal func_0041F640
    mov.s $f12, $f21
    lw a0, 0x28(s5)
L00296B5C:
    addiu v1, zero, 0x1
    bnel a0, v1, L00296B78
    ld ra, 0x70(sp)
    addiu a0, s5, 0x620
    jal func_003BA2E0
    mov.s $f12, $f21
L00296B74:
    ld ra, 0x70(sp)
L00296B78:
    lwc1 $f21, 0x4(sp)
    lq s5, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

