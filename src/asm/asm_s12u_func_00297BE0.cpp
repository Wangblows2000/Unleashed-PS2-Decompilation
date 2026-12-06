/* ASM FALLBACK: 1 C attempt did not reproduce the original */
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
extern "C" void func_00296DC0(void);
extern "C" void func_00297310(void);
extern "C" void func_00297800(void);
extern "C" void func_00298250(void);
extern "C" void func_00298790(void);
extern "C" void func_00298A60(void);
extern "C" void func_00299490(void);
extern "C" void func_00299D20(void);
#pragma schedule off
extern "C" asm void func_00297BE0(void) {
    addiu sp, sp, -0x110
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v1, 0x450(a0)
    daddu s0, a0, zero
    addiu a0, zero, 0x1
    bnel v1, a0, L00297C08
    lbu v1, 0x22C(s0)
    b L00297C44
    addiu a0, zero, 0x6
L00297C08:
    bnel v1, a0, L00297C18
    lbu v1, 0x1C0(s0)
    b L00297C44
    addiu a0, zero, 0x5
L00297C18:
    bnel v1, a0, L00297C28
    lbu v1, 0x155(s0)
    b L00297C44
    addiu a0, zero, 0x4
L00297C28:
    bnel v1, a0, L00297C38
    lbu v1, 0x154(s0)
    b L00297C44
    addiu a0, zero, 0x3
L00297C38:
    bne v1, a0, L00297C44
    nop
    addiu a0, zero, 0x2
L00297C44:
    lw v1, 0x2C(s0)
    beql v1, a0, L002980EC
    ld ra, 0x10(sp)
    addiu v0, zero, 0x6
    bne a0, v0, L00297C6C
    sw a0, 0x2C(s0)
    jal func_00299D20
    daddu a0, s0, zero
    b L002980E8
    nop
L00297C6C:
    addiu v0, zero, 0x5
    bnel a0, v0, L00297C88
    addiu v0, zero, 0x4
    jal func_00299490
    daddu a0, s0, zero
    b L002980E8
    nop
L00297C88:
    bnel a0, v0, L00297CA0
    addiu v0, zero, 0x3
    jal func_00298A60
    daddu a0, s0, zero
    b L002980E8
    nop
L00297CA0:
    bnel a0, v0, L00297CB8
    addiu v1, zero, 0x2
    jal func_00298790
    daddu a0, s0, zero
    b L002980E8
    nop
L00297CB8:
    bnel a0, v1, L00297CD0
    lw v0, 0x90(s0)
    jal func_00298250
    daddu a0, s0, zero
    b L002980E8
    nop
L00297CD0:
    addiu t0, zero, 0x1
    bnel v0, t0, L00297D64
    sw v0, 0x30(s0)
    sw v0, 0x30(s0)
    lw v0, 0x94(s0)
    sw v0, 0x34(s0)
    lw v0, 0x98(s0)
    sw v0, 0x38(s0)
    lw v0, 0x9C(s0)
    bne a1, t0, L00297D1C
    sw v0, 0x3C(s0)
    lw a1, 0x34(s0)
    lwc1 $f12, -0x6B58(gp)
    lw a2, 0x38(s0)
    lw a3, 0x3C(s0)
    jal func_00297310
    daddu a0, s0, zero
    b L002980E8
    nop
L00297D1C:
    bnel a1, v1, L00297D48
    lw a1, 0x34(s0)
    lw a1, 0x34(s0)
    lwc1 $f12, 0x220(s0)
    lw a2, 0x38(s0)
    lw a3, 0x3C(s0)
    lw t0, 0x224(s0)
    jal func_00297310
    daddu a0, s0, zero
    b L002980E8
    nop
L00297D48:
    daddu a0, s0, zero
    lw a2, 0x38(s0)
    lw a3, 0x3C(s0)
    jal func_00296DC0
    daddu t0, zero, zero
    b L002980E8
    nop
L00297D64:
    addiu a3, s0, 0xB0
    lw v1, 0xA4(s0)
    addiu v0, zero, -0x1
    addiu a2, s0, 0x50
    addiu a0, zero, 0x8
    sw v1, 0x34(s0)
    sw v0, 0x38(s0)
    lw v0, 0xA0(s0)
    sw v0, 0x3C(s0)
    lw v0, 0xA0(s0)
    sw v0, 0x40(s0)
    lw v0, 0xA4(s0)
    sw v0, 0x44(s0)
L00297D98:
    lw v1, 0x0(a3)
    addiu a0, a0, -0x1
    lw v0, 0x4(a3)
    sw v1, 0x0(a2)
    addiu a3, a3, 0x8
    sw v0, 0x4(a2)
    bgtz a0, L00297D98
    addiu a2, a2, 0x8
    addiu v0, zero, 0x1
    bnel a1, v0, L00297ED0
    addiu v0, zero, 0x2
    lw v0, 0x40(s0)
    addiu a0, sp, 0xD0
    addiu a1, s0, 0x50
    sw v0, 0xC0(sp)
    lw v0, 0x44(s0)
    jal func_00266910
    sw v0, 0xC4(sp)
    addiu a0, sp, 0xD0
    jal func_00266900
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_002668F0
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal CVector_Construct29
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_00266860
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_002667F0
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_00266760
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_002666F0
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_002666B0
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_00266650
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_00266640
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_00266620
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_00266610
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_002665B0
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_00266560
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_002664F0
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_00266480
    addiu a1, s0, 0x50
    addiu a0, sp, 0xD0
    jal func_00266450
    addiu a1, s0, 0x50
    lwc1 $f12, -0x6B58(gp)
    daddu a0, s0, zero
    addiu a1, sp, 0xC0
    jal func_00297800
    addiu a2, zero, 0x1
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L002980E8
    sw v1, 0xEC(sp)
L00297ED0:
    bnel a1, v0, L00297FE4
    lw v0, 0x40(s0)
    lw v0, 0x40(s0)
    addiu a0, sp, 0x80
    addiu a1, s0, 0x50
    sw v0, 0x70(sp)
    lw v0, 0x44(s0)
    jal func_00266910
    sw v0, 0x74(sp)
    addiu a0, sp, 0x80
    jal func_00266900
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_002668F0
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal CVector_Construct29
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_00266860
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_002667F0
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_00266760
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_002666F0
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_002666B0
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_00266650
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_00266640
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_00266620
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_00266610
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_002665B0
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_00266560
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_002664F0
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_00266480
    addiu a1, s0, 0x50
    addiu a0, sp, 0x80
    jal func_00266450
    addiu a1, s0, 0x50
    lwc1 $f12, 0x220(s0)
    lw a2, 0x224(s0)
    daddu a0, s0, zero
    jal func_00297800
    addiu a1, sp, 0x70
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L002980E8
    sw v1, 0x9C(sp)
L00297FE4:
    addiu a0, sp, 0x30
    addiu a1, s0, 0x50
    sw v0, 0x20(sp)
    lw v0, 0x44(s0)
    jal func_00266910
    sw v0, 0x24(sp)
    addiu a0, sp, 0x30
    jal func_00266900
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_002668F0
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal CVector_Construct29
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_00266860
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_002667F0
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_00266760
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_002666F0
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_002666B0
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_00266650
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_00266640
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_00266620
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_00266610
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_002665B0
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_00266560
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_002664F0
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_00266480
    addiu a1, s0, 0x50
    addiu a0, sp, 0x30
    jal func_00266450
    addiu a1, s0, 0x50
    daddu a0, s0, zero
    addiu a1, sp, 0x20
    mtc1 zero, $f12
    jal func_00297800
    daddu a2, zero, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
L002980E8:
    ld ra, 0x10(sp)
L002980EC:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

