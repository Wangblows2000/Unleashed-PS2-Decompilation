/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693480(void);
extern "C" void func_006934E0(void);
extern "C" void func_00693520(void);
#pragma schedule off
extern "C" asm void func_003F2110(void) {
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
    beql s0, v1, L003F24C4
    addiu a0, zero, 0x8
    addiu v1, zero, 0x2
    beq s0, v1, L003F2388
    nop
    addiu v1, zero, 0x1
    beq s0, v1, L003F224C
    nop
    beql s0, zero, L003F216C
    lw a0, 0x250(s2)
    b L003F2698
    nop
L003F216C:
    b L003F2190
    daddu a1, zero, zero
L003F2174:
    addu v1, s2, v1
    addiu s1, v1, 0x250
    lw v1, 0x250(v1)
    bnel a0, v1, L003F2190
    addiu a1, a1, 0x1
    b L003F219C
    nop
L003F2190:
    blezl a1, L003F2174
    sll v1, a1, 3
    daddu s1, zero, zero
L003F219C:
    beqz s1, L003F2698
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L003F2240
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L003F220C
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L003F21FC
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
    addiu a2, a2, 0x1550
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L003F21FC:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L003F220C:
    beqz a0, L003F223C
    nop
    lbu v1, 0x0(a0)
    beqz v1, L003F223C
    nop
    lw a0, 0x4(a0)
    beqz a0, L003F223C
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L003F223C:
    addiu v1, zero, -0x1
L003F2240:
    sw v1, 0x4(s1)
    b L003F2698
    sw v1, 0x0(s1)
L003F224C:
    jal func_006934E0
    nop
    daddu s0, v0, zero
    beqz s0, L003F2698
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L003F22B8
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x250
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L003F2350
    lbu t1, 0x8(s0)
    b L003F2698
    nop
L003F22B8:
    dsrl32 v1, v1, 31
    beql v1, zero, L003F2340
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L003F230C
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x250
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
    b L003F2698
    nop
L003F230C:
    addiu a0, s2, 0x250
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
    b L003F2698
    nop
L003F2340:
    dsrl32 v1, v1, 31
    beqz v1, L003F2698
    nop
    lbu t1, 0x8(s0)
L003F2350:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x250
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L003F2698
    nop
L003F2388:
    jal func_00693520
    nop
    daddu s0, v0, zero
    beqz s0, L003F2698
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L003F23F4
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x250
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L003F248C
    lbu t1, 0x8(s0)
    b L003F2698
    nop
L003F23F4:
    dsrl32 v1, v1, 31
    beql v1, zero, L003F247C
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L003F2448
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x250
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
    b L003F2698
    nop
L003F2448:
    addiu a0, s2, 0x250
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
    b L003F2698
    nop
L003F247C:
    dsrl32 v1, v1, 31
    beqz v1, L003F2698
    nop
    lbu t1, 0x8(s0)
L003F248C:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x250
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
    b L003F2698
    nop
L003F24C4:
    jal func_00693480
    nop
    daddu s0, v0, zero
    beql s0, zero, L003F2568
    daddu v1, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beql v1, zero, L003F2524
    lw a0, 0x4(s0)
    lw a0, 0x0(s0)
    b L003F2510
    daddu a1, zero, zero
L003F24F4:
    addu v1, s2, v1
    addiu a2, v1, 0x250
    lw v1, 0x250(v1)
    bnel a0, v1, L003F2510
    addiu a1, a1, 0x1
    b L003F251C
    nop
L003F2510:
    blezl a1, L003F24F4
    sll v1, a1, 3
    daddu a2, zero, zero
L003F251C:
    b L003F2554
    nop
L003F2524:
    b L003F2548
    daddu a1, zero, zero
L003F252C:
    addu v1, s2, v1
    addiu a2, v1, 0x250
    lw v1, 0x250(v1)
    bnel a0, v1, L003F2548
    addiu a1, a1, 0x1
    b L003F2554
    nop
L003F2548:
    blezl a1, L003F252C
    sll v1, a1, 3
    daddu a2, zero, zero
L003F2554:
    beqz a2, L003F2564
    nop
    b L003F2568
    addiu v1, zero, 0x1
L003F2564:
    daddu v1, zero, zero
L003F2568:
    bnez v1, L003F2698
    nop
    beqz s0, L003F2698
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L003F25D0
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x250
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L003F2668
    lbu t1, 0x8(s0)
    b L003F2698
    nop
L003F25D0:
    dsrl32 v1, v1, 31
    beql v1, zero, L003F2658
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L003F2624
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x250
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
    b L003F2698
    nop
L003F2624:
    addiu a0, s2, 0x250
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
    b L003F2698
    nop
L003F2658:
    dsrl32 v1, v1, 31
    beqz v1, L003F2698
    nop
    lbu t1, 0x8(s0)
L003F2668:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x250
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L003F2698:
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

