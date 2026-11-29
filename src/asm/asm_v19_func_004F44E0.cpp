/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001F81C0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693BA0(void);
#pragma schedule off
extern "C" asm void func_004F44E0(void) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    jal func_001F81C0
    lw a0, 0x1A4(a0)
    mtc1 zero, $f1
    nop
    c.le.s $f0, $f1
    bc1tl L004F4540
    lw a0, 0x330(s2)
    lui v1, 0x3F80
    mtc1 v1, $f1
    nop
    c.lt.s $f0, $f1
    bc1f L004F453C
    nop
    lw a0, 0x214(s2)
    addiu v1, zero, 0x2
    bnel a0, v1, L004F4620
    sltiu at, a0, 0x2
L004F453C:
    lw a0, 0x330(s2)
L004F4540:
    b L004F4564
    daddu a1, zero, zero
L004F4548:
    addu v1, s2, v1
    addiu s1, v1, 0x330
    lw v1, 0x330(v1)
    bnel a0, v1, L004F4564
    addiu a1, a1, 0x1
    b L004F4570
    nop
L004F4564:
    blezl a1, L004F4548
    sll v1, a1, 3
    daddu s1, zero, zero
L004F4570:
    beql s1, zero, L004F4818
    ld ra, 0x30(sp)
    lw s0, 0x4(s1)
    addiu v1, zero, -0x1
    beql s0, v1, L004F4614
    addiu v1, zero, -0x1
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L004F45E0
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L004F45D0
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
    addiu a2, a2, -0x7660
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L004F45D0:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L004F45E0:
    beqz a0, L004F4610
    nop
    lbu v1, 0x0(a0)
    beqz v1, L004F4610
    nop
    lw a0, 0x4(a0)
    beqz a0, L004F4610
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L004F4610:
    addiu v1, zero, -0x1
L004F4614:
    sw v1, 0x4(s1)
    b L004F4814
    sw v1, 0x0(s1)
L004F4620:
    beqz at, L004F4814
    nop
    jal func_00693BA0
    nop
    daddu s0, v0, zero
    beql s0, zero, L004F46CC
    daddu v1, zero, zero
    lbu v1, 0x8(s0)
    andi v1, v1, 0x1
    beql v1, zero, L004F4688
    lw a0, 0x4(s0)
    lw a0, 0x0(s0)
    b L004F4674
    daddu a1, zero, zero
L004F4658:
    addu v1, s2, v1
    addiu a2, v1, 0x330
    lw v1, 0x330(v1)
    bnel a0, v1, L004F4674
    addiu a1, a1, 0x1
    b L004F4680
    nop
L004F4674:
    blezl a1, L004F4658
    sll v1, a1, 3
    daddu a2, zero, zero
L004F4680:
    b L004F46B8
    nop
L004F4688:
    b L004F46AC
    daddu a1, zero, zero
L004F4690:
    addu v1, s2, v1
    addiu a2, v1, 0x330
    lw v1, 0x330(v1)
    bnel a0, v1, L004F46AC
    addiu a1, a1, 0x1
    b L004F46B8
    nop
L004F46AC:
    blezl a1, L004F4690
    sll v1, a1, 3
    daddu a2, zero, zero
L004F46B8:
    beqz a2, L004F46C8
    nop
    b L004F46CC
    addiu v1, zero, 0x1
L004F46C8:
    daddu v1, zero, zero
L004F46CC:
    bnez v1, L004F4814
    nop
    addiu a0, sp, 0x40
    jal func_001F9D00
    addiu a1, s2, 0xC0
    beqz s0, L004F4808
    nop
    lbu a2, 0x8(s0)
    andi v1, a2, 0x1
    beql v1, zero, L004F4740
    dsll32 v1, a2, 30
    dsll32 v0, a2, 27
    dsll32 v1, a2, 28
    dsrl32 t0, v0, 31
    dsrl32 a1, v1, 31
    dsll32 v0, a2, 26
    addiu a0, s2, 0x330
    lw a2, 0x0(s0)
    lwc1 $f12, 0xC(s0)
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x40
    lbu v1, 0x8(s0)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L004F47D8
    lbu t1, 0x8(s0)
    b L004F4808
    nop
L004F4740:
    dsrl32 v1, v1, 31
    beql v1, zero, L004F47C8
    dsll32 v1, a2, 29
    dsll32 v0, a2, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L004F4794
    dsll32 v0, a2, 28
    dsll32 v0, a2, 28
    addiu a0, s2, 0x330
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
    b L004F4808
    nop
L004F4794:
    addiu a0, s2, 0x330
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
    b L004F4808
    nop
L004F47C8:
    dsrl32 v1, v1, 31
    beqz v1, L004F4808
    nop
    lbu t1, 0x8(s0)
L004F47D8:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x330
    addiu a3, sp, 0x40
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L004F4808:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
L004F4814:
    ld ra, 0x30(sp)
L004F4818:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

