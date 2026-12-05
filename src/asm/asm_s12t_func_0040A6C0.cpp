/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693560(void);
extern "C" void func_006935F0(void);
#pragma schedule off
extern "C" asm void func_0040A6C0(void) {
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
    beq s0, v1, L0040A9CC
    nop
    addiu v1, zero, 0x1
    beq s0, v1, L0040A7F0
    nop
    beql s0, zero, L0040A710
    lw a0, 0x218(s2)
    b L0040ABA0
    nop
L0040A710:
    b L0040A734
    daddu a1, zero, zero
L0040A718:
    addu v1, s2, v1
    addiu s1, v1, 0x218
    lw v1, 0x218(v1)
    bnel a0, v1, L0040A734
    addiu a1, a1, 0x1
    b L0040A740
    nop
L0040A734:
    blezl a1, L0040A718
    sll v1, a1, 3
    daddu s1, zero, zero
L0040A740:
    beqz s1, L0040ABA0
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L0040A7E4
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L0040A7B0
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L0040A7A0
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
    addiu a2, a2, 0x2000
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L0040A7A0:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L0040A7B0:
    beqz a0, L0040A7E0
    nop
    lbu v1, 0x0(a0)
    beqz v1, L0040A7E0
    nop
    lw a0, 0x4(a0)
    beqz a0, L0040A7E0
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0040A7E0:
    addiu v1, zero, -0x1
L0040A7E4:
    sw v1, 0x4(s1)
    b L0040ABA0
    sw v1, 0x0(s1)
L0040A7F0:
    jal func_00693560
    nop
    daddu s0, v0, zero
    beql s0, zero, L0040A894
    daddu v1, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beql v1, zero, L0040A850
    lw a0, 0x4(s0)
    lw a0, 0x0(s0)
    b L0040A83C
    daddu a1, zero, zero
L0040A820:
    addu v1, s2, v1
    addiu a2, v1, 0x218
    lw v1, 0x218(v1)
    bnel a0, v1, L0040A83C
    addiu a1, a1, 0x1
    b L0040A848
    nop
L0040A83C:
    blezl a1, L0040A820
    sll v1, a1, 3
    daddu a2, zero, zero
L0040A848:
    b L0040A880
    nop
L0040A850:
    b L0040A874
    daddu a1, zero, zero
L0040A858:
    addu v1, s2, v1
    addiu a2, v1, 0x218
    lw v1, 0x218(v1)
    bnel a0, v1, L0040A874
    addiu a1, a1, 0x1
    b L0040A880
    nop
L0040A874:
    blezl a1, L0040A858
    sll v1, a1, 3
    daddu a2, zero, zero
L0040A880:
    beqz a2, L0040A890
    nop
    b L0040A894
    addiu v1, zero, 0x1
L0040A890:
    daddu v1, zero, zero
L0040A894:
    bnez v1, L0040ABA0
    nop
    beqz s0, L0040ABA0
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L0040A8FC
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x218
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L0040A994
    lbu t1, 0x8(s0)
    b L0040ABA0
    nop
L0040A8FC:
    dsrl32 v1, v1, 31
    beql v1, zero, L0040A984
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L0040A950
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x218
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
    b L0040ABA0
    nop
L0040A950:
    addiu a0, s2, 0x218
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
    b L0040ABA0
    nop
L0040A984:
    dsrl32 v1, v1, 31
    beqz v1, L0040ABA0
    nop
    lbu t1, 0x8(s0)
L0040A994:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x218
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L0040ABA0
    nop
L0040A9CC:
    jal func_006935F0
    nop
    daddu s0, v0, zero
    beql s0, zero, L0040AA70
    daddu v1, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beql v1, zero, L0040AA2C
    lw a0, 0x4(s0)
    lw a0, 0x0(s0)
    b L0040AA18
    daddu a1, zero, zero
L0040A9FC:
    addu v1, s2, v1
    addiu a2, v1, 0x218
    lw v1, 0x218(v1)
    bnel a0, v1, L0040AA18
    addiu a1, a1, 0x1
    b L0040AA24
    nop
L0040AA18:
    blezl a1, L0040A9FC
    sll v1, a1, 3
    daddu a2, zero, zero
L0040AA24:
    b L0040AA5C
    nop
L0040AA2C:
    b L0040AA50
    daddu a1, zero, zero
L0040AA34:
    addu v1, s2, v1
    addiu a2, v1, 0x218
    lw v1, 0x218(v1)
    bnel a0, v1, L0040AA50
    addiu a1, a1, 0x1
    b L0040AA5C
    nop
L0040AA50:
    blezl a1, L0040AA34
    sll v1, a1, 3
    daddu a2, zero, zero
L0040AA5C:
    beqz a2, L0040AA6C
    nop
    b L0040AA70
    addiu v1, zero, 0x1
L0040AA6C:
    daddu v1, zero, zero
L0040AA70:
    bnez v1, L0040ABA0
    nop
    beqz s0, L0040ABA0
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L0040AAD8
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x218
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L0040AB70
    lbu t1, 0x8(s0)
    b L0040ABA0
    nop
L0040AAD8:
    dsrl32 v1, v1, 31
    beql v1, zero, L0040AB60
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L0040AB2C
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x218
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
    b L0040ABA0
    nop
L0040AB2C:
    addiu a0, s2, 0x218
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
    b L0040ABA0
    nop
L0040AB60:
    dsrl32 v1, v1, 31
    beqz v1, L0040ABA0
    nop
    lbu t1, 0x8(s0)
L0040AB70:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x218
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L0040ABA0:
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

