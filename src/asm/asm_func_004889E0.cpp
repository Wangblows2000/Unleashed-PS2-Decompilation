/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_004889E0(void) {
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
    addiu v1, zero, 0x3
    beql s0, v1, L00488D94
    addiu a0, zero, 0xDE
    addiu v1, zero, 0x2
    beql s0, v1, L00488C58
    addiu a0, zero, 0xDF
    addiu v1, zero, 0x1
    beql s0, v1, L00488B1C
    addiu a0, zero, 0xDD
    beql s0, zero, L00488A3C
    lw a0, 0x2C0(s2)
    b L00488F68
    nop
L00488A3C:
    b L00488A60
    daddu a1, zero, zero
L00488A44:
    addu v1, s2, v1
    addiu s1, v1, 0x2C0
    lw v1, 0x2C0(v1)
    bnel a0, v1, L00488A60
    addiu a1, a1, 0x1
    b L00488A6C
    nop
L00488A60:
    blezl a1, L00488A44
    sll v1, a1, 3
    daddu s1, zero, zero
L00488A6C:
    beqz s1, L00488F68
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L00488B10
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L00488ADC
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L00488ACC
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
    addiu a2, a2, -0x7EF0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00488ACC:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L00488ADC:
    beqz a0, L00488B0C
    nop
    lbu v1, 0x0(a0)
    beqz v1, L00488B0C
    nop
    lw a0, 0x4(a0)
    beqz a0, L00488B0C
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L00488B0C:
    addiu v1, zero, -0x1
L00488B10:
    sw v1, 0x4(s1)
    b L00488F68
    sw v1, 0x0(s1)
L00488B1C:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beqz s0, L00488F68
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00488B88
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x2C0
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00488C20
    lbu t1, 0x8(s0)
    b L00488F68
    nop
L00488B88:
    dsrl32 v1, v1, 31
    beql v1, zero, L00488C10
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00488BDC
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x2C0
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
    b L00488F68
    nop
L00488BDC:
    addiu a0, s2, 0x2C0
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
    b L00488F68
    nop
L00488C10:
    dsrl32 v1, v1, 31
    beqz v1, L00488F68
    nop
    lbu t1, 0x8(s0)
L00488C20:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x2C0
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00488F68
    nop
L00488C58:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beqz s0, L00488F68
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00488CC4
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x2C0
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00488D5C
    lbu t1, 0x8(s0)
    b L00488F68
    nop
L00488CC4:
    dsrl32 v1, v1, 31
    beql v1, zero, L00488D4C
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00488D18
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x2C0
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
    b L00488F68
    nop
L00488D18:
    addiu a0, s2, 0x2C0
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
    b L00488F68
    nop
L00488D4C:
    dsrl32 v1, v1, 31
    beqz v1, L00488F68
    nop
    lbu t1, 0x8(s0)
L00488D5C:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x2C0
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00488F68
    nop
L00488D94:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beql s0, zero, L00488E38
    daddu v1, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beql v1, zero, L00488DF4
    lw a0, 0x4(s0)
    lw a0, 0x0(s0)
    b L00488DE0
    daddu a1, zero, zero
L00488DC4:
    addu v1, s2, v1
    addiu a2, v1, 0x2C0
    lw v1, 0x2C0(v1)
    bnel a0, v1, L00488DE0
    addiu a1, a1, 0x1
    b L00488DEC
    nop
L00488DE0:
    blezl a1, L00488DC4
    sll v1, a1, 3
    daddu a2, zero, zero
L00488DEC:
    b L00488E24
    nop
L00488DF4:
    b L00488E18
    daddu a1, zero, zero
L00488DFC:
    addu v1, s2, v1
    addiu a2, v1, 0x2C0
    lw v1, 0x2C0(v1)
    bnel a0, v1, L00488E18
    addiu a1, a1, 0x1
    b L00488E24
    nop
L00488E18:
    blezl a1, L00488DFC
    sll v1, a1, 3
    daddu a2, zero, zero
L00488E24:
    beqz a2, L00488E34
    nop
    b L00488E38
    addiu v1, zero, 0x1
L00488E34:
    daddu v1, zero, zero
L00488E38:
    bnez v1, L00488F68
    nop
    beqz s0, L00488F68
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00488EA0
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x2C0
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00488F38
    lbu t1, 0x8(s0)
    b L00488F68
    nop
L00488EA0:
    dsrl32 v1, v1, 31
    beql v1, zero, L00488F28
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00488EF4
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x2C0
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
    b L00488F68
    nop
L00488EF4:
    addiu a0, s2, 0x2C0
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
    b L00488F68
    nop
L00488F28:
    dsrl32 v1, v1, 31
    beqz v1, L00488F68
    nop
    lbu t1, 0x8(s0)
L00488F38:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x2C0
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L00488F68:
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

