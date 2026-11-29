/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_006937A0(void);
extern "C" void func_006937D0(void);
#pragma schedule off
extern "C" asm void func_00401290(void) {
    addiu sp, sp, -0x50
    addiu v1, zero, -0x1
    sd ra, 0x30(sp)
    mtc1 zero, $f0
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    sw v1, 0x48(sp)
    sw v1, 0x4C(sp)
    lwc1 $f1, 0x20(a0)
    c.eq.s $f0, $f1
    bc1t L004013B8
    daddu s1, a2, zero
    lw a0, 0x48(sp)
    b L004012F8
    daddu a1, zero, zero
    sll v1, a1, 3
L004012D8:
    addu v1, v1, sp
    addiu s1, v1, 0x48
    lw v1, 0x0(s1)
    bnel a0, v1, L004012F8
    addiu a1, a1, 0x1
    b L00401304
    nop
    addiu a1, a1, 0x1
L004012F8:
    blezl a1, L004012D8
    sll v1, a1, 3
    daddu s1, zero, zero
L00401304:
    beql s1, zero, L0040175C
    ld ra, 0x30(sp)
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L004013A8
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L00401374
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L00401364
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
    addiu a2, a2, 0x1F40
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00401364:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L00401374:
    beqz a0, L004013A4
    nop
    lbu v1, 0x0(a0)
    beqz v1, L004013A4
    nop
    lw a0, 0x4(a0)
    beqz a0, L004013A4
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L004013A4:
    addiu v1, zero, -0x1
L004013A8:
    sw v1, 0x4(s1)
    sw v1, 0x0(s1)
    b L00401758
    nop
L004013B8:
    sltiu at, a1, 0x7
    beql at, zero, L0040166C
    lwc1 $f0, -0x777C(gp)
    lui a0, 0x7F
    sll v1, a1, 2
    addiu a0, a0, 0x62C0
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    jal func_006937A0
    nop
    daddu s0, v0, zero
    beqz s0, L00401668
    nop
    lbu a0, 0x8(s0)
    andi v1, a0, 0x1
    beql v1, zero, L00401450
    dsll32 v1, a0, 30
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
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L004014F0
    lbu t1, 0x8(s0)
    b L00401668
    nop
    dsll32 v1, a0, 30
L00401450:
    dsrl32 v1, v1, 31
    beql v1, zero, L004014E0
    dsll32 v1, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L004014A8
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
    b L00401668
    nop
    dsll32 v0, a0, 28
L004014A8:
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
    b L00401668
    nop
    dsll32 v1, a0, 29
L004014E0:
    dsrl32 v1, v1, 31
    beqz v1, L00401668
    nop
    lbu t1, 0x8(s0)
L004014F0:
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
    b L00401668
    nop
    jal func_006937D0
    nop
    daddu s0, v0, zero
    beqz s0, L00401668
    nop
    lbu a0, 0x8(s0)
    andi v1, a0, 0x1
    beql v1, zero, L00401598
    dsll32 v1, a0, 30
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
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00401638
    lbu t1, 0x8(s0)
    b L00401668
    nop
    dsll32 v1, a0, 30
L00401598:
    dsrl32 v1, v1, 31
    beql v1, zero, L00401628
    dsll32 v1, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L004015F0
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
    b L00401668
    nop
    dsll32 v0, a0, 28
L004015F0:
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
    b L00401668
    nop
    dsll32 v1, a0, 29
L00401628:
    dsrl32 v1, v1, 31
    beqz v1, L00401668
    nop
    lbu t1, 0x8(s0)
L00401638:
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
L00401668:
    lwc1 $f0, -0x777C(gp)
L0040166C:
    swc1 $f0, 0x20(s2)
    lw a0, 0x48(sp)
    b L004016A0
    daddu a1, zero, zero
    sll v1, a1, 3
L00401680:
    addu v1, v1, sp
    addiu s1, v1, 0x48
    lw v1, 0x0(s1)
    bnel a0, v1, L004016A0
    addiu a1, a1, 0x1
    b L004016AC
    nop
    addiu a1, a1, 0x1
L004016A0:
    blezl a1, L00401680
    sll v1, a1, 3
    daddu s1, zero, zero
L004016AC:
    beqz s1, L00401758
    nop
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L00401750
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L0040171C
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L0040170C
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
    addiu a2, a2, 0x1F40
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L0040170C:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L0040171C:
    beqz a0, L0040174C
    nop
    lbu v1, 0x0(a0)
    beqz v1, L0040174C
    nop
    lw a0, 0x4(a0)
    beqz a0, L0040174C
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0040174C:
    addiu v1, zero, -0x1
L00401750:
    sw v1, 0x4(s1)
    sw v1, 0x0(s1)
L00401758:
    ld ra, 0x30(sp)
L0040175C:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

