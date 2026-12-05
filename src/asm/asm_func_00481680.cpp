/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000E52E0(void);
extern "C" void func_000E5920(void);
extern "C" void func_000E65B0(void);
extern "C" void func_000E77B0(void);
extern "C" void func_000E7FA0(void);
extern "C" void func_000E7FB0(void);
extern "C" void func_000FD0C0(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FE1A0(void);
extern "C" void func_0010CF00(void);
extern "C" void func_0010D8D0(void);
extern "C" void func_001ED970(void);
extern "C" void func_002C0660(void);
extern "C" void func_002C07B0(void);
extern "C" void func_002C1FC0(void);
extern "C" void func_00364F90(void);
extern "C" void func_00364FA0(void);
extern "C" void func_00365180(void);
extern "C" void func_00365270(void);
extern "C" void func_00368620(void);
extern "C" void func_0036A800(void);
extern "C" void func_0036F780(void);
extern "C" void func_0036F790(void);
extern "C" void func_0040E580(void);
extern "C" void func_0040E610(void);
extern "C" void func_00481300(void);
extern "C" void func_004815F0(void);
extern "C" void func_0050A290(void);
extern "C" void func_005142E0(void);
#pragma schedule off
extern "C" asm void func_00481680(void) {
    addiu sp, sp, -0x50
    addiu v0, zero, 0x2
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x40(a0)
    beq v1, v0, L0048182C
    daddu s0, a0, zero
    addiu v0, zero, 0x1
    beq v1, v0, L00481798
    nop
    beql v1, zero, L004816B8
    addiu a0, gp, -0x5364
    b L004819D8
    daddu v0, zero, zero
L004816B8:
    jal func_000E65B0
    nop
    daddu a0, v0, zero
    jal func_002C0660
    addiu a1, zero, 0x14
    bnel v0, zero, L0048172C
    daddu a0, s0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_0036F790
    daddu a1, zero, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00368620
    addiu a1, zero, 0x6
    jal func_00364F90
    nop
    jal func_00365180
    daddu a0, v0, zero
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    jal func_002C07B0
    daddu a0, v0, zero
    b L004819D8
    addiu v0, zero, 0x2
L0048172C:
    jal func_00481300
    nop
    jal func_000E5920
    nop
    jal func_000E52E0
    daddu a0, v0, zero
    lw a0, 0x3C(s0)
    lw t9, 0x10(a0)
    lw t9, 0x18(t9)
    jalr ra, t9
    nop
    addiu v0, zero, 0x1
    addiu a0, s0, 0x54
    sw v0, 0x44(s0)
    addiu a1, zero, 0x1273
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_000FD460
    sw zero, 0x80(s0)
    jal func_0040E580
    nop
    daddu a0, v0, zero
    jal func_0040E610
    daddu a1, zero, zero
    b L004819D4
    nop
L00481798:
    jal func_000E77B0
    nop
    jal func_001ED970
    daddu a0, v0, zero
    beqz v0, L004819D4
    nop
    jal func_005142E0
    daddu a0, v0, zero
    beqz v0, L004819D4
    nop
    jal func_000FD610
    addiu a0, s0, 0x54
    beqz v0, L004819D4
    nop
    addiu a0, sp, 0x20
    jal func_000FE1A0
    addiu a1, s0, 0x54
    daddu a0, s0, zero
    jal func_004815F0
    addiu a1, sp, 0x20
    addiu a0, sp, 0x20
    jal func_000FD0C0
    addiu a1, zero, -0x1
    jal func_000FD190
    addiu a0, s0, 0x54
    jal func_000E77B0
    nop
    jal func_001ED970
    daddu a0, v0, zero
    beql v0, zero, L00481824
    addiu v0, zero, 0x2
    daddu a0, v0, zero
    jal func_0050A290
    daddu a1, zero, zero
    addiu v0, zero, 0x2
L00481824:
    b L004819D4
    sw v0, 0x44(s0)
L0048182C:
    jal func_00364F90
    nop
    jal func_0036F780
    daddu a0, v0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    addiu a1, zero, 0x5
    jal func_00365270
    addiu a2, zero, 0x1
    andi v0, v0, 0xFF
    beqz v0, L00481928
    nop
    jal func_00364F90
    nop
    jal func_00364FA0
    daddu a0, v0, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_0036F790
    daddu a1, zero, zero
    jal func_00364F90
    nop
    daddu a0, v0, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_0036A800
    daddu a3, zero, zero
    andi a0, v0, 0xFFFF
    addiu v0, zero, 0x1
    beq a0, v0, L004818BC
    nop
    slti at, a0, 0x8
    bnez at, L004818D8
    nop
L004818BC:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00368620
    addiu a1, zero, 0x6
    b L004818F0
    nop
L004818D8:
    jal func_0010CF00
    nop
    lui a0, 0x88
    daddu a1, v0, zero
    jal func_0010D8D0
    addiu a0, a0, -0x850
L004818F0:
    jal func_00364F90
    nop
    jal func_00365180
    daddu a0, v0, zero
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    addiu a1, zero, 0x9
    jal func_002C1FC0
    daddu a2, zero, zero
    b L004819D8
    addiu v0, zero, 0x2
L00481928:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    addiu a1, zero, 0x5
    jal func_00365270
    addiu a2, zero, 0x3
    andi v0, v0, 0xFF
    beqz v0, L00481978
    nop
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00368620
    addiu a1, zero, 0x9
    jal func_00364F90
    nop
    jal func_00365180
    daddu a0, v0, zero
    b L004819D8
    addiu v0, zero, 0x2
L00481978:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    addiu a1, zero, 0x5
    jal func_00365270
    addiu a2, zero, 0x3A
    andi v0, v0, 0xFF
    beqz v0, L004819D4
    nop
    jal func_00364F90
    nop
    jal func_00365180
    daddu a0, v0, zero
    jal func_000E7FB0
    nop
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    addiu a1, zero, 0x9
    jal func_002C1FC0
    daddu a2, zero, zero
    b L004819D8
    addiu v0, zero, 0x7
L004819D4:
    daddu v0, zero, zero
L004819D8:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

