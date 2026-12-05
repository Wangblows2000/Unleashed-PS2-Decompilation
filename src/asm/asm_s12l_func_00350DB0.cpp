/* ASM FALLBACK: 1 C attempt (twin of 0x00327B20) did not reproduce the original */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693800(void);
extern "C" void func_00693850(void);
#pragma schedule off
extern "C" asm void func_00350DB0(void) {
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
    beq s0, v1, L003510BC
    nop
    addiu v1, zero, 0x1
    beq s0, v1, L00350EE0
    nop
    beql s0, zero, L00350E00
    lw a0, 0x1A4(s2)
    b L003511F0
    nop
L00350E00:
    b L00350E24
    daddu a1, zero, zero
L00350E08:
    addu v1, s2, v1
    addiu s1, v1, 0x1A4
    lw v1, 0x1A4(v1)
    bnel a0, v1, L00350E24
    addiu a1, a1, 0x1
    b L00350E30
    nop
L00350E24:
    blezl a1, L00350E08
    sll v1, a1, 3
    daddu s1, zero, zero
L00350E30:
    beqz s1, L003511F0
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L00350ED4
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L00350EA0
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L00350E90
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x6AB0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00350E90:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L00350EA0:
    beqz a0, L00350ED0
    nop
    lbu v1, 0x0(a0)
    beqz v1, L00350ED0
    nop
    lw a0, 0x4(a0)
    beqz a0, L00350ED0
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L00350ED0:
    addiu v1, zero, -0x1
L00350ED4:
    sw v1, 0x4(s1)
    b L003511F0
    sw v1, 0x0(s1)
L00350EE0:
    jal func_00693800
    nop
    daddu s0, v0, zero
    beql s0, zero, L00350F84
    daddu v1, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beql v1, zero, L00350F40
    lw a0, 0x4(s0)
    lw a0, 0x0(s0)
    b L00350F2C
    daddu a1, zero, zero
L00350F10:
    addu v1, s2, v1
    addiu a2, v1, 0x1A4
    lw v1, 0x1A4(v1)
    bnel a0, v1, L00350F2C
    addiu a1, a1, 0x1
    b L00350F38
    nop
L00350F2C:
    blezl a1, L00350F10
    sll v1, a1, 3
    daddu a2, zero, zero
L00350F38:
    b L00350F70
    nop
L00350F40:
    b L00350F64
    daddu a1, zero, zero
L00350F48:
    addu v1, s2, v1
    addiu a2, v1, 0x1A4
    lw v1, 0x1A4(v1)
    bnel a0, v1, L00350F64
    addiu a1, a1, 0x1
    b L00350F70
    nop
L00350F64:
    blezl a1, L00350F48
    sll v1, a1, 3
    daddu a2, zero, zero
L00350F70:
    beqz a2, L00350F80
    nop
    b L00350F84
    addiu v1, zero, 0x1
L00350F80:
    daddu v1, zero, zero
L00350F84:
    bnez v1, L003511F0
    nop
    beqz s0, L003511F0
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00350FEC
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x1A4
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00351084
    lbu t1, 0x8(s0)
    b L003511F0
    nop
L00350FEC:
    dsrl32 v1, v1, 31
    beql v1, zero, L00351074
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00351040
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x1A4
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
    b L003511F0
    nop
L00351040:
    addiu a0, s2, 0x1A4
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
    b L003511F0
    nop
L00351074:
    dsrl32 v1, v1, 31
    beqz v1, L003511F0
    nop
    lbu t1, 0x8(s0)
L00351084:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x1A4
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L003511F0
    nop
L003510BC:
    jal func_00693850
    nop
    daddu s0, v0, zero
    beqz s0, L003511F0
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00351128
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x1A4
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L003511C0
    lbu t1, 0x8(s0)
    b L003511F0
    nop
L00351128:
    dsrl32 v1, v1, 31
    beql v1, zero, L003511B0
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L0035117C
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x1A4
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
    b L003511F0
    nop
L0035117C:
    addiu a0, s2, 0x1A4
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
    b L003511F0
    nop
L003511B0:
    dsrl32 v1, v1, 31
    beqz v1, L003511F0
    nop
    lbu t1, 0x8(s0)
L003511C0:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x1A4
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L003511F0:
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

