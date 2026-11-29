/* ASM FALLBACK: C attempt: unused 4-byte struct slot and saved-register assignment (h/bit) not reproducible after 6+ attempts */
#include "common.h"
extern "C" void func_00109540(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_0010BD30(void);
extern "C" void func_00192810(void);
extern "C" void func_00193B70(void);
extern "C" void func_00193BA0(void);
extern "C" void func_001ED750(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FD0F0(void);
extern "C" void func_002A61B0(void);
extern "C" void func_00395DC0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_00461CC0(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    sq s0, 0x0(sp)
    jal func_00109CA0
    addiu a0, sp, 0xA0
    lw a0, -0x5028(gp)
    daddu a1, zero, zero
    jal func_001ED750
    daddu a2, zero, zero
    daddu s0, v0, zero
    addiu a0, sp, 0x80
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    lw v0, -0x5028(gp)
    jal func_001F9760
    addiu a1, v0, 0xF0
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x70
    sw v0, 0x7C(sp)
    jal func_001F9760
    addiu a1, a1, 0x2DD0
    daddu a0, s1, zero
    jal func_00109540
    daddu a1, zero, zero
    daddu a0, v0, zero
    addiu a1, sp, 0xA0
    jal func_001FD0F0
    daddu a2, zero, zero
    lw v0, 0xA0(sp)
    bnel v0, zero, @L00461D90
    lw s2, -0x4D94(gp)
    addiu v0, sp, 0xA4
    lui v1, 0x85
    sw v0, 0xB8(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0xA8(sp)
    addiu a0, sp, 0xC0
    sw v1, 0x7C(sp)
    addiu a1, sp, 0xA0
    sw v1, 0x8C(sp)
    addiu a2, sp, 0xBC
    addiu a3, sp, 0xB8
    jal func_00109B10
    sw v0, 0xBC(sp)
    b @L00461F38
    ld ra, 0x30(sp)
@L00461D90:
    jal func_00193BA0
    addiu a0, sp, 0x60
    dsll32 s2, s2, 0
    addiu a0, sp, 0x40
    jal func_00193BA0
    dsra32 s2, s2, 0
    jal func_00193B70
    addiu a0, sp, 0x40
    dsll32 v0, s2, 0
    dsra32 v0, v0, 0
    sltiu v0, v0, 0x80
    bnel v0, zero, @L00461DE8
    dsll32 a1, s2, 0
    lui v0, 0x78
    lui a1, 0x7B
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x1F90
    jal func_0067B560
    nop
    dsll32 a1, s2, 0
@L00461DE8:
    addiu a0, sp, 0x40
    dsra32 a1, a1, 0
    jal func_00192810
    addiu a2, zero, 0x1
    lq v0, 0x40(sp)
    addiu a1, sp, 0x60
    lw a0, -0x4DB4(gp)
    jal func_002A61B0
    sq v0, 0x60(sp)
    sw v0, 0xCC(sp)
    addiu a0, sp, 0x98
    addiu a1, sp, 0xCC
    addiu a2, sp, 0x80
    jal func_00395DC0
    addiu a3, sp, 0x70
    lw v1, 0x98(sp)
    lw v0, 0x9C(sp)
    sw v1, 0x90(sp)
    beqz v0, @L00461E48
    sw v0, 0x94(sp)
    lw v1, 0x94(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
@L00461E48:
    lui a1, 0x80
    addiu a0, s1, 0x20
    daddu a3, s0, zero
    addiu a1, a1, -0x3D70
    mtc1 zero, f12
    addiu a2, zero, 0xB8
    jal func_0010BD30
    addiu t0, sp, 0x90
    lw s0, 0x94(sp)
    beql s0, zero, @L00461EB8
    lw s0, 0x9C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, @L00461EB4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, @L00461EB4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
@L00461EB4:
    lw s0, 0x9C(sp)
@L00461EB8:
    beql s0, zero, @L00461F04
    addiu v0, sp, 0xA4
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, @L00461F00
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, @L00461F00
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
@L00461F00:
    addiu v0, sp, 0xA4
@L00461F04:
    lui v1, 0x85
    sw v0, 0xAC(sp)
    addiu v1, v1, -0x5D40
    lw v0, 0xA8(sp)
    addiu a0, sp, 0xB4
    sw v1, 0x7C(sp)
    addiu a1, sp, 0xA0
    sw v1, 0x8C(sp)
    addiu a2, sp, 0xB0
    addiu a3, sp, 0xAC
    jal func_00109B10
    sw v0, 0xB0(sp)
    ld ra, 0x30(sp)
@L00461F38:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
