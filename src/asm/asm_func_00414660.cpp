/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA490(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_002C50D0(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
#pragma schedule off
extern "C" asm void func_00414660(void) {
    addiu sp, sp, -0xE0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    addiu a0, sp, 0x50
    daddu s0, a1, zero
    jal func_001FA490
    addiu a1, s2, 0x240
    addiu a0, sp, 0x40
    jal func_001F9D00
    addiu a1, s2, 0x240
    lw a2, 0x1A0(s2)
    lui v0, 0x7F
    addiu v0, v0, 0x75C0
    addiu a0, sp, 0x50
    lwc1 $f0, 0x44(sp)
    addiu a1, sp, 0x40
    sll v1, a2, 2
    addu v1, v1, a2
    sll v1, v1, 2
    addu v0, v0, v1
    lwc1 $f1, 0x0(v0)
    add.s $f0, $f0, $f1
    jal func_001F9D70
    swc1 $f0, 0x44(sp)
    addiu a0, sp, 0x90
    jal func_001FA490
    addiu a1, sp, 0x50
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x90
    jal func_001F9D00
    sw v0, 0x4C(sp)
    addiu v1, zero, 0x2
    beql s0, v1, L00414934
    addiu a0, zero, 0x51
    addiu v1, zero, 0x1
    beql s0, v1, L004147F8
    addiu a0, zero, 0x50
    beql s0, zero, L00414718
    lw a0, 0x294(s2)
    b L00414BE8
    nop
L00414718:
    b L0041473C
    daddu a1, zero, zero
L00414720:
    addu v1, s2, v1
    addiu s1, v1, 0x294
    lw v1, 0x294(v1)
    bnel a0, v1, L0041473C
    addiu a1, a1, 0x1
    b L00414748
    nop
L0041473C:
    blezl a1, L00414720
    sll v1, a1, 3
    daddu s1, zero, zero
L00414748:
    beqz s1, L00414BE8
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L004147EC
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L004147B8
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L004147A8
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
    addiu a2, a2, 0x2130
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L004147A8:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L004147B8:
    beqz a0, L004147E8
    nop
    lbu v1, 0x0(a0)
    beqz v1, L004147E8
    nop
    lw a0, 0x4(a0)
    beqz a0, L004147E8
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L004147E8:
    addiu v1, zero, -0x1
L004147EC:
    sw v1, 0x4(s1)
    b L00414BE8
    sw v1, 0x0(s1)
L004147F8:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beqz s0, L00414BE8
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00414864
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x294
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0xD0
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L004148FC
    lbu t1, 0x8(s0)
    b L00414BE8
    nop
L00414864:
    dsrl32 v1, v1, 31
    beql v1, zero, L004148EC
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L004148B8
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x294
    dsrl32 v1, v0, 31
    addiu a3, sp, 0xD0
    dsll32 v0, a2, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00414BE8
    nop
L004148B8:
    addiu a0, s2, 0x294
    dsrl32 v1, v0, 31
    addiu a3, sp, 0xD0
    dsll32 v0, a2, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00414BE8
    nop
L004148EC:
    dsrl32 v1, v1, 31
    beqz v1, L00414BE8
    nop
    lbu t1, 0x8(s0)
L004148FC:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x294
    addiu a3, sp, 0xD0
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00414BE8
    nop
L00414934:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beql s0, zero, L004149D8
    daddu v1, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beql v1, zero, L00414994
    lw a0, 0x4(s0)
    lw a0, 0x0(s0)
    b L00414980
    daddu a1, zero, zero
L00414964:
    addu v1, s2, v1
    addiu a2, v1, 0x294
    lw v1, 0x294(v1)
    bnel a0, v1, L00414980
    addiu a1, a1, 0x1
    b L0041498C
    nop
L00414980:
    blezl a1, L00414964
    sll v1, a1, 3
    daddu a2, zero, zero
L0041498C:
    b L004149C4
    nop
L00414994:
    b L004149B8
    daddu a1, zero, zero
L0041499C:
    addu v1, s2, v1
    addiu a2, v1, 0x294
    lw v1, 0x294(v1)
    bnel a0, v1, L004149B8
    addiu a1, a1, 0x1
    b L004149C4
    nop
L004149B8:
    blezl a1, L0041499C
    sll v1, a1, 3
    daddu a2, zero, zero
L004149C4:
    beqz a2, L004149D4
    nop
    b L004149D8
    addiu v1, zero, 0x1
L004149D4:
    daddu v1, zero, zero
L004149D8:
    beqz v1, L00414AC0
    nop
    beqz s0, L00414A2C
    daddu a2, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beqz v1, L00414A2C
    nop
    lw a0, 0x0(s0)
    b L00414A20
    daddu a1, zero, zero
L00414A04:
    addu v1, s2, v1
    addiu a2, v1, 0x294
    lw v1, 0x294(v1)
    bnel a0, v1, L00414A20
    addiu a1, a1, 0x1
    b L00414A2C
    nop
L00414A20:
    blezl a1, L00414A04
    sll v1, a1, 3
    daddu a2, zero, zero
L00414A2C:
    beqz a2, L00414BE8
    nop
    lw v1, -0x4D0C(gp)
    bnez v1, L00414A88
    lw s0, 0x4(a2)
    lb v1, -0x5344(gp)
    bnez v1, L00414A7C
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
    addiu a2, a2, 0x2130
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00414A7C:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
L00414A88:
    lw a0, -0x4D0C(gp)
    beqz a0, L00414BE8
    nop
    lbu v1, 0x0(a0)
    beqz v1, L00414BE8
    nop
    lw a0, 0x4(a0)
    beqz a0, L00414BE8
    nop
    daddu a1, s0, zero
    jal func_002C50D0
    addiu a2, sp, 0xD0
    b L00414BE8
    nop
L00414AC0:
    beqz s0, L00414BE8
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L00414B20
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x294
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0xD0
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00414BB8
    lbu t1, 0x8(s0)
    b L00414BE8
    nop
L00414B20:
    dsrl32 v1, v1, 31
    beql v1, zero, L00414BA8
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L00414B74
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x294
    dsrl32 v1, v0, 31
    addiu a3, sp, 0xD0
    dsll32 v0, a2, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00414BE8
    nop
L00414B74:
    addiu a0, s2, 0x294
    dsrl32 v1, v0, 31
    addiu a3, sp, 0xD0
    dsll32 v0, a2, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x4(s0)
    lwc1 $f12, 0xC(s0)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L00414BE8
    nop
L00414BA8:
    dsrl32 v1, v1, 31
    beqz v1, L00414BE8
    nop
    lbu t1, 0x8(s0)
L00414BB8:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x294
    addiu a3, sp, 0xD0
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L00414BE8:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xDC(sp)
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

