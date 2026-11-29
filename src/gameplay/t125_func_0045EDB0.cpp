/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_003D82B0(void);
extern "C" void func_003D82C0(void);
extern "C" void func_003D82F0(void);
extern "C" void func_003D83D0(void);
extern "C" void func_003D84C0(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693D30(void);
extern "C" void func_00693DB0(void);
extern "C" asm void func_0045EDB0(void) {
    addiu sp, sp, -0x50
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    daddu s0, a1, zero
    jal func_003D82B0
    addiu a0, s1, 0x224
    mtc1 zero, $f12
    jal func_003D83D0
    addiu a0, s1, 0x224
    addiu a0, s1, 0x224
    jal func_003D82C0
    daddu a1, zero, zero
    addiu a0, s1, 0x224
    jal func_003D82F0
    daddu a1, zero, zero
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_003D84C0
    addiu a0, s1, 0x224
    addiu v0, zero, -0x1
    sw v0, 0x48(sp)
    bnez s0, L_0045EE24
    sw v0, 0x4C(sp)
    jal func_00693D30
    nop
    b L_0045EE30
    daddu s0, v0, zero
L_0045EE24:
    jal func_00693DB0
    nop
    daddu s0, v0, zero
L_0045EE30:
    addiu a1, s1, 0xC0
    jal func_001F9D00
    addiu a0, sp, 0x30
    beqz s0, L_0045EF64
    nop
    lbu a0, 0x8(s0)
    andi v1, a0, 0x1
    beql v1, zero, L_0045EE9C
    dsll32 v1, a0, 30
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x0(s0)
    dsll32 v0, a0, 26
    dsrl32 a1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a0, sp, 0x48
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x30
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L_0045EF34
    lbu t1, 0x8(s0)
    b L_0045EF64
    nop
L_0045EE9C:
    dsrl32 v1, v1, 31
    beql v1, zero, L_0045EF24
    dsll32 v1, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L_0045EEF0
    dsll32 v0, a0, 27
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a1, v1, 0x4
    dsrl32 t1, v0, 31
    addiu a0, sp, 0x48
    jal func_00327F90
    addiu a3, sp, 0x30
    b L_0045EF64
    nop
L_0045EEF0:
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a1, v1, 0x2
    dsrl32 t1, v0, 31
    addiu a0, sp, 0x48
    jal func_00327F90
    addiu a3, sp, 0x30
    b L_0045EF64
    nop
L_0045EF24:
    dsrl32 v1, v1, 31
    beqz v1, L_0045EF64
    nop
    lbu t1, 0x8(s0)
L_0045EF34:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, sp, 0x48
    addiu a3, sp, 0x30
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L_0045EF64:
    lui v1, 0x85
    lw a0, 0x48(sp)
    addiu v1, v1, -0x5D40
    daddu a1, zero, zero
    b L_0045EF98
    sw v1, 0x3C(sp)
L_0045EF7C:
    addu v1, v1, sp
    addiu s1, v1, 0x48
    lw v1, 0x0(s1)
    bnel a0, v1, L_0045EF98
    addiu a1, a1, 0x1
    b L_0045EFA4
    nop
L_0045EF98:
    blezl a1, L_0045EF7C
    sll v1, a1, 3
    daddu s1, zero, zero
L_0045EFA4:
    beql s1, zero, L_0045F054
    ld ra, 0x20(sp)
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L_0045F048
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L_0045F014
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L_0045F004
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x7D40
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L_0045F004:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L_0045F014:
    beqz a0, L_0045F044
    nop
    lbu v1, 0x0(a0)
    beqz v1, L_0045F044
    nop
    lw a0, 0x4(a0)
    beqz a0, L_0045F044
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L_0045F044:
    addiu v1, zero, -0x1
L_0045F048:
    sw v1, 0x4(s1)
    sw v1, 0x0(s1)
    ld ra, 0x20(sp)
L_0045F054:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
