/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
extern "C" void func_00693C10(void);
extern "C" void func_00693CA0(void);
#pragma schedule off
extern "C" asm void func_003DB040(void) {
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
    beql s0, v1, L003DB494
    addiu a0, zero, 0xD9
    addiu v1, zero, 0x2
    beq s0, v1, L003DB2B8
    nop
    addiu v1, zero, 0x1
    beq s0, v1, L003DB17C
    nop
    beql s0, zero, L003DB09C
    lw a0, 0x278(s2)
    b L003DB668
    nop
L003DB09C:
    b L003DB0C0
    daddu a1, zero, zero
L003DB0A4:
    addu v1, s2, v1
    addiu s1, v1, 0x278
    lw v1, 0x278(v1)
    bnel a0, v1, L003DB0C0
    addiu a1, a1, 0x1
    b L003DB0CC
    nop
L003DB0C0:
    blezl a1, L003DB0A4
    sll v1, a1, 3
    daddu s1, zero, zero
L003DB0CC:
    beqz s1, L003DB668
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L003DB170
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L003DB13C
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L003DB12C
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
    addiu a2, a2, 0x1450
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L003DB12C:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L003DB13C:
    beqz a0, L003DB16C
    nop
    lbu v1, 0x0(a0)
    beqz v1, L003DB16C
    nop
    lw a0, 0x4(a0)
    beqz a0, L003DB16C
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L003DB16C:
    addiu v1, zero, -0x1
L003DB170:
    sw v1, 0x4(s1)
    b L003DB668
    sw v1, 0x0(s1)
L003DB17C:
    jal func_00693C10
    nop
    daddu s0, v0, zero
    beqz s0, L003DB668
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L003DB1E8
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x278
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L003DB280
    lbu t1, 0x8(s0)
    b L003DB668
    nop
L003DB1E8:
    dsrl32 v1, v1, 31
    beql v1, zero, L003DB270
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L003DB23C
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x278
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
    b L003DB668
    nop
L003DB23C:
    addiu a0, s2, 0x278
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
    b L003DB668
    nop
L003DB270:
    dsrl32 v1, v1, 31
    beqz v1, L003DB668
    nop
    lbu t1, 0x8(s0)
L003DB280:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x278
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L003DB668
    nop
L003DB2B8:
    jal func_00693CA0
    nop
    daddu s0, v0, zero
    beql s0, zero, L003DB35C
    daddu v1, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beql v1, zero, L003DB318
    lw a0, 0x4(s0)
    lw a0, 0x0(s0)
    b L003DB304
    daddu a1, zero, zero
L003DB2E8:
    addu v1, s2, v1
    addiu a2, v1, 0x278
    lw v1, 0x278(v1)
    bnel a0, v1, L003DB304
    addiu a1, a1, 0x1
    b L003DB310
    nop
L003DB304:
    blezl a1, L003DB2E8
    sll v1, a1, 3
    daddu a2, zero, zero
L003DB310:
    b L003DB348
    nop
L003DB318:
    b L003DB33C
    daddu a1, zero, zero
L003DB320:
    addu v1, s2, v1
    addiu a2, v1, 0x278
    lw v1, 0x278(v1)
    bnel a0, v1, L003DB33C
    addiu a1, a1, 0x1
    b L003DB348
    nop
L003DB33C:
    blezl a1, L003DB320
    sll v1, a1, 3
    daddu a2, zero, zero
L003DB348:
    beqz a2, L003DB358
    nop
    b L003DB35C
    addiu v1, zero, 0x1
L003DB358:
    daddu v1, zero, zero
L003DB35C:
    bnez v1, L003DB668
    nop
    beqz s0, L003DB668
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L003DB3C4
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x278
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L003DB45C
    lbu t1, 0x8(s0)
    b L003DB668
    nop
L003DB3C4:
    dsrl32 v1, v1, 31
    beql v1, zero, L003DB44C
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L003DB418
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x278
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
    b L003DB668
    nop
L003DB418:
    addiu a0, s2, 0x278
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
    b L003DB668
    nop
L003DB44C:
    dsrl32 v1, v1, 31
    beqz v1, L003DB668
    nop
    lbu t1, 0x8(s0)
L003DB45C:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x278
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L003DB668
    nop
L003DB494:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beql s0, zero, L003DB538
    daddu v1, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beql v1, zero, L003DB4F4
    lw a0, 0x4(s0)
    lw a0, 0x0(s0)
    b L003DB4E0
    daddu a1, zero, zero
L003DB4C4:
    addu v1, s2, v1
    addiu a2, v1, 0x278
    lw v1, 0x278(v1)
    bnel a0, v1, L003DB4E0
    addiu a1, a1, 0x1
    b L003DB4EC
    nop
L003DB4E0:
    blezl a1, L003DB4C4
    sll v1, a1, 3
    daddu a2, zero, zero
L003DB4EC:
    b L003DB524
    nop
L003DB4F4:
    b L003DB518
    daddu a1, zero, zero
L003DB4FC:
    addu v1, s2, v1
    addiu a2, v1, 0x278
    lw v1, 0x278(v1)
    bnel a0, v1, L003DB518
    addiu a1, a1, 0x1
    b L003DB524
    nop
L003DB518:
    blezl a1, L003DB4FC
    sll v1, a1, 3
    daddu a2, zero, zero
L003DB524:
    beqz a2, L003DB534
    nop
    b L003DB538
    addiu v1, zero, 0x1
L003DB534:
    daddu v1, zero, zero
L003DB538:
    bnez v1, L003DB668
    nop
    beqz s0, L003DB668
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L003DB5A0
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x278
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L003DB638
    lbu t1, 0x8(s0)
    b L003DB668
    nop
L003DB5A0:
    dsrl32 v1, v1, 31
    beql v1, zero, L003DB628
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L003DB5F4
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x278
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
    b L003DB668
    nop
L003DB5F4:
    addiu a0, s2, 0x278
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
    b L003DB668
    nop
L003DB628:
    dsrl32 v1, v1, 31
    beqz v1, L003DB668
    nop
    lbu t1, 0x8(s0)
L003DB638:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x278
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L003DB668:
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

