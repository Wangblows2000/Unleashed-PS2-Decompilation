/* ASM FALLBACK: 8 C attempts did not reproduce the original (two prologue instructions stay swapped) */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693E30(void);
extern "C" void func_00693E40(void);
extern "C" void func_00693E50(void);
extern "C" void func_00693E90(void);
extern "C" void func_00693EA0(void);
extern "C" void func_00693F10(void);
extern "C" void func_00693F60(void);
extern "C" void func_00693F70(void);
#pragma schedule off
extern "C" asm void func_004D0B40(void) {
    addiu sp, sp, -0x60
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    daddu s1, a1, zero
    addiu a0, sp, 0x40
    addiu a1, s2, 0xC0
    jal func_001F9D00
    sq s0, 0x0(sp)
    addiu v1, zero, -0x1
    addiu a2, zero, 0x2
    sw v1, 0x58(sp)
    daddu s0, zero, zero
    beq s1, a2, L004D0D34
    sw v1, 0x5C(sp)
    addiu a1, zero, 0x1
    beql s1, a1, L004D0B9C
    lw a0, 0x1A0(s2)
    beql s1, zero, L004D0ED0
    lw a0, 0x58(sp)
    b L004D0ECC
    nop
L004D0B9C:
    addiu v1, zero, 0x3
    beq a0, v1, L004D0BF8
    nop
    beq a0, a2, L004D0BE8
    nop
    beq a0, a1, L004D0BD8
    nop
    beqz a0, L004D0BC8
    nop
    b L004D0C04
    nop
L004D0BC8:
    jal func_00693E30
    nop
    b L004D0C04
    daddu s0, v0, zero
L004D0BD8:
    jal func_00693E50
    nop
    b L004D0C04
    daddu s0, v0, zero
L004D0BE8:
    jal func_00693EA0
    nop
    b L004D0C04
    daddu s0, v0, zero
L004D0BF8:
    jal func_00693F60
    nop
    daddu s0, v0, zero
L004D0C04:
    beqz s0, L004D0ECC
    nop
    lbu a0, 0x8(s0)
    andi v1, a0, 0x1
    beql v1, zero, L004D0C64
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
    bnel v1, zero, L004D0CFC
    lbu t1, 0x8(s0)
    b L004D0ECC
    nop
L004D0C64:
    dsrl32 v1, v1, 31
    beql v1, zero, L004D0CEC
    dsll32 v1, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L004D0CB8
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
    b L004D0ECC
    nop
L004D0CB8:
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
    b L004D0ECC
    nop
L004D0CEC:
    dsrl32 v1, v1, 31
    beqz v1, L004D0ECC
    nop
    lbu t1, 0x8(s0)
L004D0CFC:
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
    b L004D0ECC
    nop
L004D0D34:
    lw a0, 0x1A0(s2)
    addiu v1, zero, 0x3
    beq a0, v1, L004D0D98
    nop
    beq a0, a2, L004D0D88
    nop
    addiu v1, zero, 0x1
    beq a0, v1, L004D0D78
    nop
    beqz a0, L004D0D68
    nop
    b L004D0DA4
    nop
L004D0D68:
    jal func_00693E40
    nop
    b L004D0DA4
    daddu s0, v0, zero
L004D0D78:
    jal func_00693E90
    nop
    b L004D0DA4
    daddu s0, v0, zero
L004D0D88:
    jal func_00693F10
    nop
    b L004D0DA4
    daddu s0, v0, zero
L004D0D98:
    jal func_00693F70
    nop
    daddu s0, v0, zero
L004D0DA4:
    beqz s0, L004D0ECC
    nop
    lbu a0, 0x8(s0)
    andi v1, a0, 0x1
    beql v1, zero, L004D0E04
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
    bnel v1, zero, L004D0E9C
    lbu t1, 0x8(s0)
    b L004D0ECC
    nop
L004D0E04:
    dsrl32 v1, v1, 31
    beql v1, zero, L004D0E8C
    dsll32 v1, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L004D0E58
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
    b L004D0ECC
    nop
L004D0E58:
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
    b L004D0ECC
    nop
L004D0E8C:
    dsrl32 v1, v1, 31
    beqz v1, L004D0ECC
    nop
    lbu t1, 0x8(s0)
L004D0E9C:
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
L004D0ECC:
    lw a0, 0x58(sp)
L004D0ED0:
    b L004D0EF4
    daddu a1, zero, zero
L004D0ED8:
    addu v1, v1, sp
    addiu s1, v1, 0x58
    lw v1, 0x0(s1)
    bnel a0, v1, L004D0EF4
    addiu a1, a1, 0x1
    b L004D0F00
    nop
L004D0EF4:
    blezl a1, L004D0ED8
    sll v1, a1, 3
    daddu s1, zero, zero
L004D0F00:
    beqz s1, L004D0FAC
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L004D0FA4
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L004D0F70
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L004D0F60
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7900
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L004D0F60:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L004D0F70:
    beqz a0, L004D0FA0
    nop
    lbu v1, 0x0(a0)
    beqz v1, L004D0FA0
    nop
    lw a0, 0x4(a0)
    beqz a0, L004D0FA0
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L004D0FA0:
    addiu v1, zero, -0x1
L004D0FA4:
    sw v1, 0x4(s1)
    sw v1, 0x0(s1)
L004D0FAC:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

