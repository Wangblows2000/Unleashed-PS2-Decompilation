/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_00431C50(void) {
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
    addiu v1, zero, 0x3
    sw a0, 0x48(sp)
    beq s0, v1, L00431F28
    sw a0, 0x4C(sp)
    addiu v1, zero, 0x2
    beql s0, v1, L00431DEC
    addiu a0, zero, 0x55
    addiu v1, zero, 0x1
    beql s0, v1, L00431CB0
    addiu a0, zero, 0x54
    beql s0, zero, L00432060
    lw a0, 0x48(sp)
    b L0043205C
    nop
L00431CB0:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beqz s0, L0043205C
    nop
    lbu a0, 0x8(s0)
    andi v1, a0, 0x1
    beql v1, zero, L00431D1C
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
    bnel v1, zero, L00431DB4
    lbu t1, 0x8(s0)
    b L0043205C
    nop
L00431D1C:
    dsrl32 v1, v1, 31
    beql v1, zero, L00431DA4
    dsll32 v1, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00431D70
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
    b L0043205C
    nop
L00431D70:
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
    b L0043205C
    nop
L00431DA4:
    dsrl32 v1, v1, 31
    beqz v1, L0043205C
    nop
    lbu t1, 0x8(s0)
L00431DB4:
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
    b L0043205C
    nop
L00431DEC:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beqz s0, L0043205C
    nop
    lbu a0, 0x8(s0)
    andi v1, a0, 0x1
    beql v1, zero, L00431E58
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
    bnel v1, zero, L00431EF0
    lbu t1, 0x8(s0)
    b L0043205C
    nop
L00431E58:
    dsrl32 v1, v1, 31
    beql v1, zero, L00431EE0
    dsll32 v1, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00431EAC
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
    b L0043205C
    nop
L00431EAC:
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
    b L0043205C
    nop
L00431EE0:
    dsrl32 v1, v1, 31
    beqz v1, L0043205C
    nop
    lbu t1, 0x8(s0)
L00431EF0:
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
    b L0043205C
    nop
L00431F28:
    jal func_00693480
    addiu a0, zero, 0x56
    daddu s0, v0, zero
    beqz s0, L0043205C
    nop
    lbu a0, 0x8(s0)
    andi v1, a0, 0x1
    beql v1, zero, L00431F94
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
    bnel v1, zero, L0043202C
    lbu t1, 0x8(s0)
    b L0043205C
    nop
L00431F94:
    dsrl32 v1, v1, 31
    beql v1, zero, L0043201C
    dsll32 v1, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00431FE8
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
    b L0043205C
    nop
L00431FE8:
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
    b L0043205C
    nop
L0043201C:
    dsrl32 v1, v1, 31
    beqz v1, L0043205C
    nop
    lbu t1, 0x8(s0)
L0043202C:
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
L0043205C:
    lw a0, 0x48(sp)
L00432060:
    b L00432084
    daddu a1, zero, zero
L00432068:
    addu v1, v1, sp
    addiu s1, v1, 0x48
    lw v1, 0x0(s1)
    bnel a0, v1, L00432084
    addiu a1, a1, 0x1
    b L00432090
    nop
L00432084:
    blezl a1, L00432068
    sll v1, a1, 3
    daddu s1, zero, zero
L00432090:
    beqz s1, L0043213C
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L00432134
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L00432100
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L004320F0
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
    addiu a2, a2, 0x7950
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L004320F0:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L00432100:
    beqz a0, L00432130
    nop
    lbu v1, 0x0(a0)
    beqz v1, L00432130
    nop
    lw a0, 0x4(a0)
    beqz a0, L00432130
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L00432130:
    addiu v1, zero, -0x1
L00432134:
    sw v1, 0x4(s1)
    sw v1, 0x0(s1)
L0043213C:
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

