/* ASM FALLBACK: 1 C attempt did not reproduce the original (same shape as 0x00464920, 4 attempts failed there) */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00359560(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_00359650(void) {
    addiu sp, sp, -0x90
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    addiu a0, sp, 0x40
    daddu s0, a1, zero
    jal func_00359560
    daddu a1, s2, zero
    addiu a0, sp, 0x80
    jal func_001F9D00
    addiu a1, sp, 0x40
    addiu v1, zero, 0x2
    beql s0, v1, L003598E0
    lw a0, 0x1A0(s2)
    addiu v1, zero, 0x1
    beql s0, v1, L0035978C
    lw a0, 0x1A0(s2)
    beql s0, zero, L003596AC
    lw a0, 0x200(s2)
    b L00359A2C
    nop
L003596AC:
    b L003596D0
    daddu a1, zero, zero
L003596B4:
    addu v1, s2, v1
    addiu s1, v1, 0x200
    lw v1, 0x200(v1)
    bnel a0, v1, L003596D0
    addiu a1, a1, 0x1
    b L003596DC
    nop
L003596D0:
    blezl a1, L003596B4
    sll v1, a1, 3
    daddu s1, zero, zero
L003596DC:
    beqz s1, L00359A2C
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L00359780
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L0035974C
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L0035973C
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
    addiu a2, a2, 0x6B10
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L0035973C:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L0035974C:
    beqz a0, L0035977C
    nop
    lbu v1, 0x0(a0)
    beqz v1, L0035977C
    nop
    lw a0, 0x4(a0)
    beqz a0, L0035977C
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0035977C:
    addiu v1, zero, -0x1
L00359780:
    sw v1, 0x4(s1)
    b L00359A2C
    sw v1, 0x0(s1)
L0035978C:
    lui v0, 0x7F
    addiu v0, v0, -0x65FC
    sll v1, a0, 3
    subu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    jal func_00693480
    lw a0, 0x0(v0)
    daddu s0, v0, zero
    beqz s0, L00359A2C
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00359810
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x200
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x80
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L003598A8
    lbu t1, 0x8(s0)
    b L00359A2C
    nop
L00359810:
    dsrl32 v1, v1, 31
    beql v1, zero, L00359898
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00359864
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x200
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x80
    dsll32 v0, a2, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00359A2C
    nop
L00359864:
    addiu a0, s2, 0x200
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x80
    dsll32 v0, a2, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00359A2C
    nop
L00359898:
    dsrl32 v1, v1, 31
    beqz v1, L00359A2C
    nop
    lbu t1, 0x8(s0)
L003598A8:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x200
    addiu a3, sp, 0x80
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00359A2C
    nop
L003598E0:
    lui v0, 0x7F
    addiu v0, v0, -0x65F8
    sll v1, a0, 3
    subu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    jal func_00693480
    lw a0, 0x0(v0)
    daddu s0, v0, zero
    beqz s0, L00359A2C
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00359964
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x200
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x80
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L003599FC
    lbu t1, 0x8(s0)
    b L00359A2C
    nop
L00359964:
    dsrl32 v1, v1, 31
    beql v1, zero, L003599EC
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L003599B8
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x200
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x80
    dsll32 v0, a2, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00359A2C
    nop
L003599B8:
    addiu a0, s2, 0x200
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x80
    dsll32 v0, a2, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00359A2C
    nop
L003599EC:
    dsrl32 v1, v1, 31
    beqz v1, L00359A2C
    nop
    lbu t1, 0x8(s0)
L003599FC:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x200
    addiu a3, sp, 0x80
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L00359A2C:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x8C(sp)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

