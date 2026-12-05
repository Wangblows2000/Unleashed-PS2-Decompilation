/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_00480650(void) {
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
    beql s0, v1, L00480A04
    addiu a0, zero, 0xDB
    addiu v1, zero, 0x2
    beql s0, v1, L004808C8
    addiu a0, zero, 0xDC
    addiu v1, zero, 0x1
    beql s0, v1, L0048078C
    addiu a0, zero, 0xDA
    beql s0, zero, L004806AC
    lw a0, 0x2A0(s2)
    b L00480BD8
    nop
L004806AC:
    b L004806D0
    daddu a1, zero, zero
L004806B4:
    addu v1, s2, v1
    addiu s1, v1, 0x2A0
    lw v1, 0x2A0(v1)
    bnel a0, v1, L004806D0
    addiu a1, a1, 0x1
    b L004806DC
    nop
L004806D0:
    blezl a1, L004806B4
    sll v1, a1, 3
    daddu s1, zero, zero
L004806DC:
    beqz s1, L00480BD8
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L00480780
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L0048074C
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L0048073C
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
    addiu a2, a2, -0x7F80
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L0048073C:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L0048074C:
    beqz a0, L0048077C
    nop
    lbu v1, 0x0(a0)
    beqz v1, L0048077C
    nop
    lw a0, 0x4(a0)
    beqz a0, L0048077C
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0048077C:
    addiu v1, zero, -0x1
L00480780:
    sw v1, 0x4(s1)
    b L00480BD8
    sw v1, 0x0(s1)
L0048078C:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beqz s0, L00480BD8
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L004807F8
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x2A0
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00480890
    lbu t1, 0x8(s0)
    b L00480BD8
    nop
L004807F8:
    dsrl32 v1, v1, 31
    beql v1, zero, L00480880
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L0048084C
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x2A0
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
    b L00480BD8
    nop
L0048084C:
    addiu a0, s2, 0x2A0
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
    b L00480BD8
    nop
L00480880:
    dsrl32 v1, v1, 31
    beqz v1, L00480BD8
    nop
    lbu t1, 0x8(s0)
L00480890:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x2A0
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00480BD8
    nop
L004808C8:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beqz s0, L00480BD8
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00480934
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x2A0
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L004809CC
    lbu t1, 0x8(s0)
    b L00480BD8
    nop
L00480934:
    dsrl32 v1, v1, 31
    beql v1, zero, L004809BC
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00480988
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x2A0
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
    b L00480BD8
    nop
L00480988:
    addiu a0, s2, 0x2A0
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
    b L00480BD8
    nop
L004809BC:
    dsrl32 v1, v1, 31
    beqz v1, L00480BD8
    nop
    lbu t1, 0x8(s0)
L004809CC:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x2A0
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00480BD8
    nop
L00480A04:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beql s0, zero, L00480AA8
    daddu v1, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beql v1, zero, L00480A64
    lw a0, 0x4(s0)
    lw a0, 0x0(s0)
    b L00480A50
    daddu a1, zero, zero
L00480A34:
    addu v1, s2, v1
    addiu a2, v1, 0x2A0
    lw v1, 0x2A0(v1)
    bnel a0, v1, L00480A50
    addiu a1, a1, 0x1
    b L00480A5C
    nop
L00480A50:
    blezl a1, L00480A34
    sll v1, a1, 3
    daddu a2, zero, zero
L00480A5C:
    b L00480A94
    nop
L00480A64:
    b L00480A88
    daddu a1, zero, zero
L00480A6C:
    addu v1, s2, v1
    addiu a2, v1, 0x2A0
    lw v1, 0x2A0(v1)
    bnel a0, v1, L00480A88
    addiu a1, a1, 0x1
    b L00480A94
    nop
L00480A88:
    blezl a1, L00480A6C
    sll v1, a1, 3
    daddu a2, zero, zero
L00480A94:
    beqz a2, L00480AA4
    nop
    b L00480AA8
    addiu v1, zero, 0x1
L00480AA4:
    daddu v1, zero, zero
L00480AA8:
    bnez v1, L00480BD8
    nop
    beqz s0, L00480BD8
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00480B10
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x2A0
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00480BA8
    lbu t1, 0x8(s0)
    b L00480BD8
    nop
L00480B10:
    dsrl32 v1, v1, 31
    beql v1, zero, L00480B98
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00480B64
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x2A0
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
    b L00480BD8
    nop
L00480B64:
    addiu a0, s2, 0x2A0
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
    b L00480BD8
    nop
L00480B98:
    dsrl32 v1, v1, 31
    beqz v1, L00480BD8
    nop
    lbu t1, 0x8(s0)
L00480BA8:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x2A0
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L00480BD8:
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

