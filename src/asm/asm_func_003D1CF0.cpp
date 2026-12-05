/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_003D1CF0(void) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    addiu a0, sp, 0x40
    daddu s0, a1, zero
    jal func_001F9D00
    addiu a1, s2, 0xC0
    addiu v1, zero, 0x2
    beql s0, v1, L003D1F5C
    addiu a0, zero, 0x59
    addiu v1, zero, 0x1
    beql s0, v1, L003D1E20
    addiu a0, zero, 0x58
    beql s0, zero, L003D1D40
    lw a0, 0x21C(s2)
    b L003D2090
    nop
L003D1D40:
    b L003D1D64
    daddu a1, zero, zero
L003D1D48:
    addu v1, s2, v1
    addiu s1, v1, 0x21C
    lw v1, 0x21C(v1)
    bnel a0, v1, L003D1D64
    addiu a1, a1, 0x1
    b L003D1D70
    nop
L003D1D64:
    blezl a1, L003D1D48
    sll v1, a1, 3
    daddu s1, zero, zero
L003D1D70:
    beqz s1, L003D2090
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L003D1E14
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L003D1DE0
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L003D1DD0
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
    addiu a2, a2, 0x12C0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L003D1DD0:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L003D1DE0:
    beqz a0, L003D1E10
    nop
    lbu v1, 0x0(a0)
    beqz v1, L003D1E10
    nop
    lw a0, 0x4(a0)
    beqz a0, L003D1E10
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L003D1E10:
    addiu v1, zero, -0x1
L003D1E14:
    sw v1, 0x4(s1)
    b L003D2090
    sw v1, 0x0(s1)
L003D1E20:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beqz s0, L003D2090
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L003D1E8C
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x21C
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L003D1F24
    lbu t1, 0x8(s0)
    b L003D2090
    nop
L003D1E8C:
    dsrl32 v1, v1, 31
    beql v1, zero, L003D1F14
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L003D1EE0
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x21C
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x40
    dsll32 v0, a2, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L003D2090
    nop
L003D1EE0:
    addiu a0, s2, 0x21C
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x40
    dsll32 v0, a2, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L003D2090
    nop
L003D1F14:
    dsrl32 v1, v1, 31
    beqz v1, L003D2090
    nop
    lbu t1, 0x8(s0)
L003D1F24:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x21C
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L003D2090
    nop
L003D1F5C:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beqz s0, L003D2090
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L003D1FC8
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x21C
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L003D2060
    lbu t1, 0x8(s0)
    b L003D2090
    nop
L003D1FC8:
    dsrl32 v1, v1, 31
    beql v1, zero, L003D2050
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L003D201C
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x21C
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x40
    dsll32 v0, a2, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L003D2090
    nop
L003D201C:
    addiu a0, s2, 0x21C
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x40
    dsll32 v0, a2, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L003D2090
    nop
L003D2050:
    dsrl32 v1, v1, 31
    beqz v1, L003D2090
    nop
    lbu t1, 0x8(s0)
L003D2060:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x21C
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L003D2090:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

