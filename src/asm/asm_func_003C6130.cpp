/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_003C6130(void) {
    addiu sp, sp, -0x50
    daddu v0, a0, zero
    sd ra, 0x20(sp)
    addiu a0, sp, 0x30
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a1, zero
    jal func_001F9D00
    addiu a1, v0, 0xC0
    addiu a0, zero, -0x1
    addiu v1, zero, 0x1
    sw a0, 0x48(sp)
    beq s0, v1, L003C62B4
    sw a0, 0x4C(sp)
    beql s0, zero, L003C6178
    addiu a0, zero, 0x90
    b L003C63EC
    lw a0, 0x48(sp)
L003C6178:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beqz s0, L003C63E8
    nop
    lbu a0, 0x8(s0)
    andi v1, a0, 0x1
    beql v1, zero, L003C61E4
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
    bnel v1, zero, L003C627C
    lbu t1, 0x8(s0)
    b L003C63E8
    nop
L003C61E4:
    dsrl32 v1, v1, 31
    beql v1, zero, L003C626C
    dsll32 v1, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L003C6238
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
    b L003C63E8
    nop
L003C6238:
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
    b L003C63E8
    nop
L003C626C:
    dsrl32 v1, v1, 31
    beqz v1, L003C63E8
    nop
    lbu t1, 0x8(s0)
L003C627C:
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
    b L003C63E8
    nop
L003C62B4:
    jal func_00693480
    addiu a0, zero, 0x91
    daddu s0, v0, zero
    beqz s0, L003C63E8
    nop
    lbu a0, 0x8(s0)
    andi v1, a0, 0x1
    beql v1, zero, L003C6320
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
    bnel v1, zero, L003C63B8
    lbu t1, 0x8(s0)
    b L003C63E8
    nop
L003C6320:
    dsrl32 v1, v1, 31
    beql v1, zero, L003C63A8
    dsll32 v1, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L003C6374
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
    b L003C63E8
    nop
L003C6374:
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
    b L003C63E8
    nop
L003C63A8:
    dsrl32 v1, v1, 31
    beqz v1, L003C63E8
    nop
    lbu t1, 0x8(s0)
L003C63B8:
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
L003C63E8:
    lw a0, 0x48(sp)
L003C63EC:
    b L003C6410
    daddu a1, zero, zero
L003C63F4:
    addu v1, v1, sp
    addiu s1, v1, 0x48
    lw v1, 0x0(s1)
    bnel a0, v1, L003C6410
    addiu a1, a1, 0x1
    b L003C641C
    nop
L003C6410:
    blezl a1, L003C63F4
    sll v1, a1, 3
    daddu s1, zero, zero
L003C641C:
    beqz s1, L003C64C8
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L003C64C0
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L003C648C
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L003C647C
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
    addiu a2, a2, 0x1110
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L003C647C:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L003C648C:
    beqz a0, L003C64BC
    nop
    lbu v1, 0x0(a0)
    beqz v1, L003C64BC
    nop
    lw a0, 0x4(a0)
    beqz a0, L003C64BC
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L003C64BC:
    addiu v1, zero, -0x1
L003C64C0:
    sw v1, 0x4(s1)
    sw v1, 0x0(s1)
L003C64C8:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x3C(sp)
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

