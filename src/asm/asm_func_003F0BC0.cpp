/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001ED970(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_003A9AF0(void);
extern "C" void func_003F09F0(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_003F0BC0(void) {
    addiu sp, sp, -0x50
    addiu v0, zero, -0x1
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    sw v0, 0x48(sp)
    daddu s0, zero, zero
    b L003F0E58
    sw v0, 0x4C(sp)
L003F0BF0:
    sll v1, s0, 3
    addiu v0, v0, 0x54E0
    daddu a2, s2, zero
    addu v0, v0, v1
    lw a0, 0x0(v0)
    lw a1, 0x4(v0)
    jal func_003F09F0
    daddu a3, s1, zero
    beql v0, zero, L003F0E58
    addiu s0, s0, 0x1
    jal func_001ED970
    lw a0, -0x5028(gp)
    jal func_003A9AF0
    daddu a0, v0, zero
    jal func_00693480
    addiu a0, zero, 0x16
    daddu s0, v0, zero
    beql s0, zero, L003F0D70
    lw v1, 0x48(sp)
    lbu a0, 0x8(s0)
    andi v0, a0, 0x1
    beql v0, zero, L003F0C98
    dsll32 v0, a0, 30
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x0(s0)
    dsll32 v0, a0, 26
    lui a3, 0x7C
    lwc1 $f12, 0xC(s0)
    dsrl32 a1, v1, 31
    addiu a0, sp, 0x48
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, a3, 0x2DD0
    lbu v0, 0x8(s0)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnel v0, zero, L003F0D38
    lbu t1, 0x8(s0)
    b L003F0D6C
    nop
L003F0C98:
    dsrl32 v0, v0, 31
    beql v0, zero, L003F0D28
    dsll32 v0, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L003F0CF0
    dsll32 v0, a0, 27
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lui a3, 0x7C
    addiu a1, v1, 0x4
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    addiu a0, sp, 0x48
    jal func_00327F90
    addiu a3, a3, 0x2DD0
    b L003F0D6C
    nop
L003F0CF0:
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lui a3, 0x7C
    addiu a1, v1, 0x2
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    addiu a0, sp, 0x48
    jal func_00327F90
    addiu a3, a3, 0x2DD0
    b L003F0D6C
    nop
L003F0D28:
    dsrl32 v0, v0, 31
    beqz v0, L003F0D6C
    nop
    lbu t1, 0x8(s0)
L003F0D38:
    lui a3, 0x7C
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    addiu a0, sp, 0x48
    addiu a3, a3, 0x2DD0
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L003F0D6C:
    lw v1, 0x48(sp)
L003F0D70:
    b L003F0D94
    daddu a0, zero, zero
L003F0D78:
    addu v0, v0, sp
    addiu s1, v0, 0x48
    lw v0, 0x0(s1)
    bnel v1, v0, L003F0D94
    addiu a0, a0, 0x1
    b L003F0DA0
    nop
L003F0D94:
    blezl a0, L003F0D78
    sll v0, a0, 3
    daddu s1, zero, zero
L003F0DA0:
    beql s1, zero, L003F0F48
    addiu v0, zero, 0x1
    lw s0, 0x4(s1)
    addiu v0, zero, -0x1
    beql s0, v0, L003F0E44
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L003F0E10
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L003F0E00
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
    addiu a2, a2, 0x1520
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L003F0E00:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L003F0E10:
    beqz v1, L003F0E40
    nop
    lbu v0, 0x0(v1)
    beqz v0, L003F0E40
    nop
    lw a0, 0x4(v1)
    beqz a0, L003F0E40
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L003F0E40:
    addiu v0, zero, -0x1
L003F0E44:
    sw v0, 0x4(s1)
    sw v0, 0x0(s1)
    addiu v0, zero, 0x1
    b L003F0F48
    nop
L003F0E58:
    slti v0, s0, 0x19
    bnel v0, zero, L003F0BF0
    lui v0, 0x7F
    lw v1, 0x48(sp)
    b L003F0E8C
    daddu a0, zero, zero
L003F0E70:
    addu v0, v0, sp
    addiu s1, v0, 0x48
    lw v0, 0x0(s1)
    bnel v1, v0, L003F0E8C
    addiu a0, a0, 0x1
    b L003F0E98
    nop
L003F0E8C:
    blezl a0, L003F0E70
    sll v0, a0, 3
    daddu s1, zero, zero
L003F0E98:
    beql s1, zero, L003F0F48
    addiu v0, zero, 0x1
    lw s0, 0x4(s1)
    addiu v0, zero, -0x1
    beql s0, v0, L003F0F3C
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L003F0F08
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L003F0EF8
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
    addiu a2, a2, 0x1520
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L003F0EF8:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L003F0F08:
    beqz v1, L003F0F38
    nop
    lbu v0, 0x0(v1)
    beqz v0, L003F0F38
    nop
    lw a0, 0x4(v1)
    beqz a0, L003F0F38
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L003F0F38:
    addiu v0, zero, -0x1
L003F0F3C:
    sw v0, 0x4(s1)
    sw v0, 0x0(s1)
    addiu v0, zero, 0x1
L003F0F48:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

