/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_003D6DE0(void) {
    addiu sp, sp, -0x50
    sll v0, a1, 1
    sd ra, 0x30(sp)
    addiu v1, zero, -0x1
    sq s2, 0x20(sp)
    addu v0, v0, a1
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    sw v1, 0x48(sp)
    sw v1, 0x4C(sp)
    sll v1, v0, 3
    lui v0, 0x7F
    addiu v0, v0, 0x3514
    addu v0, v0, v1
    lw a0, 0x0(v0)
    jal func_00693480
    daddu s1, a2, zero
    lwc1 $f1, 0xB0(s2)
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f1
    bc1f L003D7058
    daddu s0, v0, zero
    lwc1 $f0, -0x777C(gp)
    beqz s0, L003D6F6C
    swc1 $f0, 0xB0(s2)
    lbu a0, 0x8(s0)
    andi v0, a0, 0x1
    beql v0, zero, L003D6EA4
    dsll32 v0, a0, 30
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
    daddu a3, s1, zero
    lbu v0, 0x8(s0)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnel v0, zero, L003D6F3C
    lbu t1, 0x8(s0)
    b L003D6F70
    lw v1, 0x48(sp)
L003D6EA4:
    dsrl32 v0, v0, 31
    beql v0, zero, L003D6F2C
    dsll32 v0, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L003D6EF8
    dsll32 v0, a0, 28
    dsll32 v0, a0, 28
    lw a2, 0x4(s0)
    dsrl32 v1, v0, 31
    daddu a3, s1, zero
    dsll32 v0, a0, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a0, 26
    lwc1 $f12, 0xC(s0)
    addiu a0, sp, 0x48
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L003D6F6C
    nop
L003D6EF8:
    lw a2, 0x4(s0)
    dsrl32 v1, v0, 31
    daddu a3, s1, zero
    dsll32 v0, a0, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a0, 26
    lwc1 $f12, 0xC(s0)
    addiu a0, sp, 0x48
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L003D6F6C
    nop
L003D6F2C:
    dsrl32 v0, v0, 31
    beqz v0, L003D6F6C
    nop
    lbu t1, 0x8(s0)
L003D6F3C:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    daddu a3, s1, zero
    addiu a0, sp, 0x48
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L003D6F6C:
    lw v1, 0x48(sp)
L003D6F70:
    b L003D6F94
    daddu a0, zero, zero
L003D6F78:
    addu v0, v0, sp
    addiu s1, v0, 0x48
    lw v0, 0x0(s1)
    bnel v1, v0, L003D6F94
    addiu a0, a0, 0x1
    b L003D6FA0
    nop
L003D6F94:
    blezl a0, L003D6F78
    sll v0, a0, 3
    daddu s1, zero, zero
L003D6FA0:
    beql s1, zero, L003D713C
    addiu v0, zero, 0x1
    lw s0, 0x4(s1)
    addiu v0, zero, -0x1
    beql s0, v0, L003D7044
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L003D7010
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L003D7000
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
    addiu a2, a2, 0x1410
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L003D7000:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L003D7010:
    beqz v1, L003D7040
    nop
    lbu v0, 0x0(v1)
    beqz v0, L003D7040
    nop
    lw a0, 0x4(v1)
    beqz a0, L003D7040
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L003D7040:
    addiu v0, zero, -0x1
L003D7044:
    sw v0, 0x4(s1)
    sw v0, 0x0(s1)
    addiu v0, zero, 0x1
    b L003D713C
    nop
L003D7058:
    lw v1, 0x48(sp)
    b L003D7080
    daddu a0, zero, zero
L003D7064:
    addu v0, v0, sp
    addiu s1, v0, 0x48
    lw v0, 0x0(s1)
    bnel v1, v0, L003D7080
    addiu a0, a0, 0x1
    b L003D708C
    nop
L003D7080:
    blezl a0, L003D7064
    sll v0, a0, 3
    daddu s1, zero, zero
L003D708C:
    beql s1, zero, L003D713C
    daddu v0, zero, zero
    lw s0, 0x4(s1)
    addiu v0, zero, -0x1
    beql s0, v0, L003D7130
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L003D70FC
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L003D70EC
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
    addiu a2, a2, 0x1410
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L003D70EC:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L003D70FC:
    beqz v1, L003D712C
    nop
    lbu v0, 0x0(v1)
    beqz v0, L003D712C
    nop
    lw a0, 0x4(v1)
    beqz a0, L003D712C
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L003D712C:
    addiu v0, zero, -0x1
L003D7130:
    sw v0, 0x4(s1)
    sw v0, 0x0(s1)
    daddu v0, zero, zero
L003D713C:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

