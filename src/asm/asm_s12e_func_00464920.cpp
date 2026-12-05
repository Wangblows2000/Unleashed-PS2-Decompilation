/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_002C50D0(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_00464920(void) {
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
    addiu v1, zero, 0x1
    beql s0, v1, L00464A44
    addiu a0, zero, 0x7B
    beql s0, zero, L00464964
    lw a0, 0x268(s2)
    b L00464CF8
    nop
L00464964:
    b L00464988
    daddu a1, zero, zero
L0046496C:
    addu v1, s2, v1
    addiu s1, v1, 0x268
    lw v1, 0x268(v1)
    bnel a0, v1, L00464988
    addiu a1, a1, 0x1
    b L00464994
    nop
L00464988:
    blezl a1, L0046496C
    sll v1, a1, 3
    daddu s1, zero, zero
L00464994:
    beqz s1, L00464CF8
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L00464A38
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L00464A04
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L004649F4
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
    addiu a2, a2, 0x7E00
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L004649F4:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L00464A04:
    beqz a0, L00464A34
    nop
    lbu v1, 0x0(a0)
    beqz v1, L00464A34
    nop
    lw a0, 0x4(a0)
    beqz a0, L00464A34
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L00464A34:
    addiu v1, zero, -0x1
L00464A38:
    sw v1, 0x4(s1)
    b L00464CF8
    sw v1, 0x0(s1)
L00464A44:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beql s0, zero, L00464AE8
    daddu v1, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beql v1, zero, L00464AA4
    lw a0, 0x4(s0)
    lw a0, 0x0(s0)
    b L00464A90
    daddu a1, zero, zero
L00464A74:
    addu v1, s2, v1
    addiu a2, v1, 0x268
    lw v1, 0x268(v1)
    bnel a0, v1, L00464A90
    addiu a1, a1, 0x1
    b L00464A9C
    nop
L00464A90:
    blezl a1, L00464A74
    sll v1, a1, 3
    daddu a2, zero, zero
L00464A9C:
    b L00464AD4
    nop
L00464AA4:
    b L00464AC8
    daddu a1, zero, zero
L00464AAC:
    addu v1, s2, v1
    addiu a2, v1, 0x268
    lw v1, 0x268(v1)
    bnel a0, v1, L00464AC8
    addiu a1, a1, 0x1
    b L00464AD4
    nop
L00464AC8:
    blezl a1, L00464AAC
    sll v1, a1, 3
    daddu a2, zero, zero
L00464AD4:
    beqz a2, L00464AE4
    nop
    b L00464AE8
    addiu v1, zero, 0x1
L00464AE4:
    daddu v1, zero, zero
L00464AE8:
    beqz v1, L00464BD0
    nop
    beqz s0, L00464B3C
    daddu a2, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beqz v1, L00464B3C
    nop
    lw a0, 0x0(s0)
    b L00464B30
    daddu a1, zero, zero
L00464B14:
    addu v1, s2, v1
    addiu a2, v1, 0x268
    lw v1, 0x268(v1)
    bnel a0, v1, L00464B30
    addiu a1, a1, 0x1
    b L00464B3C
    nop
L00464B30:
    blezl a1, L00464B14
    sll v1, a1, 3
    daddu a2, zero, zero
L00464B3C:
    beqz a2, L00464CF8
    nop
    lw v1, -0x4D0C(gp)
    bnez v1, L00464B98
    lw s0, 0x4(a2)
    lb v1, -0x5344(gp)
    bnez v1, L00464B8C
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
    addiu a2, a2, 0x7E00
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00464B8C:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
L00464B98:
    lw a0, -0x4D0C(gp)
    beqz a0, L00464CF8
    nop
    lbu v1, 0x0(a0)
    beqz v1, L00464CF8
    nop
    lw a0, 0x4(a0)
    beqz a0, L00464CF8
    nop
    daddu a1, s0, zero
    jal func_002C50D0
    addiu a2, sp, 0x40
    b L00464CF8
    nop
L00464BD0:
    beqz s0, L00464CF8
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00464C30
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x268
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00464CC8
    lbu t1, 0x8(s0)
    b L00464CF8
    nop
L00464C30:
    dsrl32 v1, v1, 31
    beql v1, zero, L00464CB8
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00464C84
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x268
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
    b L00464CF8
    nop
L00464C84:
    addiu a0, s2, 0x268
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
    b L00464CF8
    nop
L00464CB8:
    dsrl32 v1, v1, 31
    beqz v1, L00464CF8
    nop
    lbu t1, 0x8(s0)
L00464CC8:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x268
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L00464CF8:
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

