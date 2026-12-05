/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001F94F0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_003D8780(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693700(void);
#pragma schedule off
extern "C" asm void func_0040C1C0(void) {
    addiu sp, sp, -0x70
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    jal func_003D8780
    addiu a0, s0, 0x258
    beql v0, zero, L0040C41C
    lw a0, 0x328(s0)
    jal func_00693700
    nop
    lwc1 $f0, 0x0(v0)
    lwc1 $f2, 0x4(v0)
    lwc1 $f1, 0x8(v0)
    swc1 $f0, 0x60(sp)
    lwc1 $f0, 0xC(v0)
    swc1 $f2, 0x64(sp)
    swc1 $f1, 0x68(sp)
    swc1 $f0, 0x6C(sp)
    lbu v1, 0x68(sp)
    andi v1, v1, 0x1
    beql v1, zero, L0040C258
    lw a0, 0x64(sp)
    lw a0, 0x60(sp)
    b L0040C244
    daddu a1, zero, zero
L0040C228:
    addu v1, s0, v1
    addiu a2, v1, 0x328
    lw v1, 0x328(v1)
    bnel a0, v1, L0040C244
    addiu a1, a1, 0x1
    b L0040C250
    nop
L0040C244:
    blezl a1, L0040C228
    sll v1, a1, 3
    daddu a2, zero, zero
L0040C250:
    b L0040C288
    nop
L0040C258:
    b L0040C27C
    daddu a1, zero, zero
L0040C260:
    addu v1, s0, v1
    addiu a2, v1, 0x328
    lw v1, 0x328(v1)
    bnel a0, v1, L0040C27C
    addiu a1, a1, 0x1
    b L0040C288
    nop
L0040C27C:
    blezl a1, L0040C260
    sll v1, a1, 3
    daddu a2, zero, zero
L0040C288:
    beql a2, zero, L0040C294
    daddu v1, zero, zero
    addiu v1, zero, 0x1
L0040C294:
    bnel v1, zero, L0040C4FC
    ld ra, 0x20(sp)
    addiu a0, sp, 0x50
    jal func_001F9D00
    addiu a1, s0, 0x290
    addiu a0, sp, 0x40
    jal func_001F9D00
    addiu a1, s0, 0xC0
    addiu a0, sp, 0x50
    jal func_001F94F0
    addiu a1, sp, 0x40
    lui v1, 0x4120
    lui v0, 0x85
    mtc1 v1, $f1
    addiu v0, v0, -0x5D40
    mul.s $f0, $f1, $f0
    sw v0, 0x4C(sp)
    sw v0, 0x5C(sp)
    addiu a0, sp, 0x30
    addiu a1, s0, 0x290
    jal func_001F9D00
    swc1 $f0, 0x6C(sp)
    lbu a2, 0x68(sp)
    andi v1, a2, 0x1
    beql v1, zero, L0040C344
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s0, 0x328
    lw a2, 0x60(sp)
    lwc1 $f12, 0x6C(sp)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x30
    lbu v1, 0x68(sp)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L0040C3DC
    lbu t1, 0x68(sp)
    b L0040C40C
    nop
L0040C344:
    dsrl32 v1, v1, 31
    beql v1, zero, L0040C3CC
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L0040C398
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s0, 0x328
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x30
    dsll32 v0, a2, 27
    addiu a1, v1, 0x4
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x64(sp)
    lwc1 $f12, 0x6C(sp)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L0040C40C
    nop
L0040C398:
    addiu a0, s0, 0x328
    dsrl32 v1, v0, 31
    addiu a3, sp, 0x30
    dsll32 v0, a2, 27
    addiu a1, v1, 0x2
    dsrl32 t0, v0, 31
    dsll32 v0, a2, 26
    lw a2, 0x64(sp)
    lwc1 $f12, 0x6C(sp)
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L0040C40C
    nop
L0040C3CC:
    dsrl32 v1, v1, 31
    beqz v1, L0040C40C
    nop
    lbu t1, 0x68(sp)
L0040C3DC:
    lwc1 $f12, 0x6C(sp)
    lw a2, 0x64(sp)
    addiu a0, s0, 0x328
    addiu a3, sp, 0x30
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L0040C40C:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0040C4F8
    sw v1, 0x3C(sp)
L0040C41C:
    b L0040C440
    daddu a1, zero, zero
L0040C424:
    addu v1, s0, v1
    addiu s1, v1, 0x328
    lw v1, 0x328(v1)
    bnel a0, v1, L0040C440
    addiu a1, a1, 0x1
    b L0040C44C
    nop
L0040C440:
    blezl a1, L0040C424
    sll v1, a1, 3
    daddu s1, zero, zero
L0040C44C:
    beqz s1, L0040C4F8
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L0040C4F0
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L0040C4BC
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L0040C4AC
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
    addiu a2, a2, 0x2020
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L0040C4AC:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L0040C4BC:
    beqz a0, L0040C4EC
    nop
    lbu v1, 0x0(a0)
    beqz v1, L0040C4EC
    nop
    lw a0, 0x4(a0)
    beqz a0, L0040C4EC
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0040C4EC:
    addiu v1, zero, -0x1
L0040C4F0:
    sw v1, 0x4(s1)
    sw v1, 0x0(s1)
L0040C4F8:
    ld ra, 0x20(sp)
L0040C4FC:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

