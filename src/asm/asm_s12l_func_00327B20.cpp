/* ASM FALLBACK: 7 C attempts did not reproduce the original (register allocation and bool materialisation differ) */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_006938A0(void);
extern "C" void func_00693920(void);
#pragma schedule off
extern "C" asm void func_00327B20(void) {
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
    beq s0, v1, L00327D8C
    nop
    addiu v1, zero, 0x1
    beq s0, v1, L00327C50
    nop
    beql s0, zero, L00327B70
    lw a0, 0x1620(s2)
    b L00327F60
    nop
L00327B70:
    b L00327B94
    daddu a1, zero, zero
L00327B78:
    addu v1, s2, v1
    addiu s1, v1, 0x1620
    lw v1, 0x1620(v1)
    bnel a0, v1, L00327B94
    addiu a1, a1, 0x1
    b L00327BA0
    nop
L00327B94:
    blezl a1, L00327B78
    sll v1, a1, 3
    daddu s1, zero, zero
L00327BA0:
    beqz s1, L00327F60
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L00327C44
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L00327C10
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L00327C00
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
    addiu a2, a2, 0x68D0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00327C00:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L00327C10:
    beqz a0, L00327C40
    nop
    lbu v1, 0x0(a0)
    beqz v1, L00327C40
    nop
    lw a0, 0x4(a0)
    beqz a0, L00327C40
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L00327C40:
    addiu v1, zero, -0x1
L00327C44:
    sw v1, 0x4(s1)
    b L00327F60
    sw v1, 0x0(s1)
L00327C50:
    jal func_00693920
    nop
    daddu s0, v0, zero
    beqz s0, L00327F60
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00327CBC
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x1620
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00327D54
    lbu t1, 0x8(s0)
    b L00327F60
    nop
L00327CBC:
    dsrl32 v1, v1, 31
    beql v1, zero, L00327D44
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00327D10
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x1620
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
    b L00327F60
    nop
L00327D10:
    addiu a0, s2, 0x1620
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
    b L00327F60
    nop
L00327D44:
    dsrl32 v1, v1, 31
    beqz v1, L00327F60
    nop
    lbu t1, 0x8(s0)
L00327D54:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x1620
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00327F60
    nop
L00327D8C:
    jal func_006938A0
    nop
    daddu s0, v0, zero
    beql s0, zero, L00327E30
    daddu v1, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beql v1, zero, L00327DEC
    lw a0, 0x4(s0)
    lw a0, 0x0(s0)
    b L00327DD8
    daddu a1, zero, zero
L00327DBC:
    addu v1, s2, v1
    addiu a2, v1, 0x1620
    lw v1, 0x1620(v1)
    bnel a0, v1, L00327DD8
    addiu a1, a1, 0x1
    b L00327DE4
    nop
L00327DD8:
    blezl a1, L00327DBC
    sll v1, a1, 3
    daddu a2, zero, zero
L00327DE4:
    b L00327E1C
    nop
L00327DEC:
    b L00327E10
    daddu a1, zero, zero
L00327DF4:
    addu v1, s2, v1
    addiu a2, v1, 0x1620
    lw v1, 0x1620(v1)
    bnel a0, v1, L00327E10
    addiu a1, a1, 0x1
    b L00327E1C
    nop
L00327E10:
    blezl a1, L00327DF4
    sll v1, a1, 3
    daddu a2, zero, zero
L00327E1C:
    beqz a2, L00327E2C
    nop
    b L00327E30
    addiu v1, zero, 0x1
L00327E2C:
    daddu v1, zero, zero
L00327E30:
    bnez v1, L00327F60
    nop
    beqz s0, L00327F60
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00327E98
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x1620
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00327F30
    lbu t1, 0x8(s0)
    b L00327F60
    nop
L00327E98:
    dsrl32 v1, v1, 31
    beql v1, zero, L00327F20
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00327EEC
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x1620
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
    b L00327F60
    nop
L00327EEC:
    addiu a0, s2, 0x1620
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
    b L00327F60
    nop
L00327F20:
    dsrl32 v1, v1, 31
    beqz v1, L00327F60
    nop
    lbu t1, 0x8(s0)
L00327F30:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x1620
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L00327F60:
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

