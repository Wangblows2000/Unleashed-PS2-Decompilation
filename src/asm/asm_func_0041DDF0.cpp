/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_006934A0(void);
extern "C" void func_006934B0(void);
#pragma schedule off
extern "C" asm void func_0041DDF0(void) {
    addiu sp, sp, -0x60
    addiu v0, zero, -0x1
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw v0, 0x58(sp)
    sw v0, 0x5C(sp)
    lw v0, 0x1A0(a0)
    bnel v0, zero, L0041DF68
    addiu a1, a0, 0xC0
    addiu a1, a0, 0xC0
    jal func_001F9D00
    addiu a0, sp, 0x40
    jal func_006934A0
    nop
    daddu s0, v0, zero
    beqz s0, L0041DF58
    nop
    lbu a0, 0x8(s0)
    andi v1, a0, 0x1
    beql v1, zero, L0041DE90
    dsll32 v1, a0, 30
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x0(s0)
    dsll32 v0, a0, 26
    dsrl32 a1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a0, sp, 0x58
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L0041DF28
    lbu t1, 0x8(s0)
    b L0041DF58
    nop
L0041DE90:
    dsrl32 v1, v1, 31
    beql v1, zero, L0041DF18
    dsll32 v1, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L0041DEE4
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
    addiu a0, sp, 0x58
    jal func_00327F90
    addiu a3, sp, 0x40
    b L0041DF58
    nop
L0041DEE4:
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a1, v1, 0x2
    dsrl32 t1, v0, 31
    addiu a0, sp, 0x58
    jal func_00327F90
    addiu a3, sp, 0x40
    b L0041DF58
    nop
L0041DF18:
    dsrl32 v1, v1, 31
    beqz v1, L0041DF58
    nop
    lbu t1, 0x8(s0)
L0041DF28:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, sp, 0x58
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L0041DF58:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0041E0B0
    sw v1, 0x4C(sp)
L0041DF68:
    jal func_001F9D00
    addiu a0, sp, 0x30
    jal func_006934B0
    nop
    daddu s0, v0, zero
    beqz s0, L0041E0A4
    nop
    lbu a0, 0x8(s0)
    andi v1, a0, 0x1
    beql v1, zero, L0041DFDC
    dsll32 v1, a0, 30
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x0(s0)
    dsll32 v0, a0, 26
    dsrl32 a1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a0, sp, 0x58
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x30
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L0041E074
    lbu t1, 0x8(s0)
    b L0041E0A4
    nop
L0041DFDC:
    dsrl32 v1, v1, 31
    beql v1, zero, L0041E064
    dsll32 v1, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L0041E030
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
    addiu a0, sp, 0x58
    jal func_00327F90
    addiu a3, sp, 0x30
    b L0041E0A4
    nop
L0041E030:
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a1, v1, 0x2
    dsrl32 t1, v0, 31
    addiu a0, sp, 0x58
    jal func_00327F90
    addiu a3, sp, 0x30
    b L0041E0A4
    nop
L0041E064:
    dsrl32 v1, v1, 31
    beqz v1, L0041E0A4
    nop
    lbu t1, 0x8(s0)
L0041E074:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, sp, 0x58
    addiu a3, sp, 0x30
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L0041E0A4:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x3C(sp)
L0041E0B0:
    lw a0, 0x58(sp)
    b L0041E0D8
    daddu a1, zero, zero
L0041E0BC:
    addu v1, v1, sp
    addiu s1, v1, 0x58
    lw v1, 0x0(s1)
    bnel a0, v1, L0041E0D8
    addiu a1, a1, 0x1
    b L0041E0E4
    nop
L0041E0D8:
    blezl a1, L0041E0BC
    sll v1, a1, 3
    daddu s1, zero, zero
L0041E0E4:
    beql s1, zero, L0041E194
    ld ra, 0x20(sp)
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L0041E188
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L0041E154
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L0041E144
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
    addiu a2, a2, 0x22C0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L0041E144:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L0041E154:
    beqz a0, L0041E184
    nop
    lbu v1, 0x0(a0)
    beqz v1, L0041E184
    nop
    lw a0, 0x4(a0)
    beqz a0, L0041E184
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0041E184:
    addiu v1, zero, -0x1
L0041E188:
    sw v1, 0x4(s1)
    sw v1, 0x0(s1)
    ld ra, 0x20(sp)
L0041E194:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

