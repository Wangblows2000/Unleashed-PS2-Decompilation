/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001090D0(void);
extern "C" void func_001F81C0(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001FA0A0(void);
extern "C" void func_002152F0(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00327F90(void);
extern "C" void func_003D7DB0(void);
extern "C" void func_003D83D0(void);
extern "C" void func_00539F80(void);
extern "C" void func_00693F80(void);
extern "C" void func_00693FE0(void);
#pragma schedule off
extern "C" asm void func_0047F3A0(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f20, 0x20C(a0)
    jal func_001F81C0
    lw a0, 0x1A0(a0)
    swc1 $f0, 0x20C(s2)
    lwc1 $f12, 0x20C(s2)
    jal func_003D83D0
    addiu a0, s2, 0x1DC
    lwc1 $f1, 0x20C(s2)
    c.eq.s $f20, $f1
    bc1tl L0047F740
    lw v1, 0x210(s2)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1t L0047F550
    nop
    jal func_00693FE0
    nop
    daddu s0, v0, zero
    addiu a0, sp, 0x60
    jal func_001F9D00
    addiu a1, s2, 0xC0
    beqz s0, L0047F540
    nop
    lbu a0, 0x8(s0)
    andi v0, a0, 0x1
    beql v0, zero, L0047F478
    dsll32 v0, a0, 30
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x0(s0)
    dsll32 v0, a0, 26
    dsrl32 a1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a0, s2, 0x210
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x60
    lbu v0, 0x8(s0)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnel v0, zero, L0047F510
    lbu t1, 0x8(s0)
    b L0047F540
    nop
L0047F478:
    dsrl32 v0, v0, 31
    beql v0, zero, L0047F500
    dsll32 v0, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L0047F4CC
    dsll32 v0, a0, 27
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a1, v1, 0x4
    dsrl32 t1, v0, 31
    addiu a0, s2, 0x210
    jal func_00327F90
    addiu a3, sp, 0x60
    b L0047F540
    nop
L0047F4CC:
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a1, v1, 0x2
    dsrl32 t1, v0, 31
    addiu a0, s2, 0x210
    jal func_00327F90
    addiu a3, sp, 0x60
    b L0047F540
    nop
L0047F500:
    dsrl32 v0, v0, 31
    beqz v0, L0047F540
    nop
    lbu t1, 0x8(s0)
L0047F510:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x210
    addiu a3, sp, 0x60
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L0047F540:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0047F81C
    sw v0, 0x6C(sp)
L0047F550:
    jal func_00693F80
    nop
    daddu s0, v0, zero
    beql s0, zero, L0047F5F4
    daddu v0, zero, zero
    lbu v0, 0x8(s0)
    andi v0, v0, 0x1
    beql v0, zero, L0047F5B0
    lw v1, 0x4(s0)
    lw v1, 0x0(s0)
    b L0047F59C
    daddu a0, zero, zero
L0047F580:
    addu v0, s2, v0
    addiu a1, v0, 0x210
    lw v0, 0x210(v0)
    bnel v1, v0, L0047F59C
    addiu a0, a0, 0x1
    b L0047F5A8
    nop
L0047F59C:
    blezl a0, L0047F580
    sll v0, a0, 3
    daddu a1, zero, zero
L0047F5A8:
    b L0047F5E0
    nop
L0047F5B0:
    b L0047F5D4
    daddu a0, zero, zero
L0047F5B8:
    addu v0, s2, v0
    addiu a1, v0, 0x210
    lw v0, 0x210(v0)
    bnel v1, v0, L0047F5D4
    addiu a0, a0, 0x1
    b L0047F5E0
    nop
L0047F5D4:
    blezl a0, L0047F5B8
    sll v0, a0, 3
    daddu a1, zero, zero
L0047F5E0:
    beqz a1, L0047F5F0
    nop
    b L0047F5F4
    addiu v0, zero, 0x1
L0047F5F0:
    daddu v0, zero, zero
L0047F5F4:
    bnel v0, zero, L0047F820
    addiu a0, sp, 0x70
    addiu a0, sp, 0x50
    jal func_001F9D00
    addiu a1, s2, 0xC0
    beqz s0, L0047F730
    nop
    lbu a0, 0x8(s0)
    andi v0, a0, 0x1
    beql v0, zero, L0047F668
    dsll32 v0, a0, 30
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x0(s0)
    dsll32 v0, a0, 26
    dsrl32 a1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a0, s2, 0x210
    dsrl32 t1, v0, 31
    jal func_00327F90
    addiu a3, sp, 0x50
    lbu v0, 0x8(s0)
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    bnel v0, zero, L0047F700
    lbu t1, 0x8(s0)
    b L0047F730
    nop
L0047F668:
    dsrl32 v0, v0, 31
    beql v0, zero, L0047F6F0
    dsll32 v0, a0, 29
    dsll32 v0, a0, 29
    dsrl32 v0, v0, 31
    beql v0, zero, L0047F6BC
    dsll32 v0, a0, 27
    dsll32 v0, a0, 27
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a1, v1, 0x4
    dsrl32 t1, v0, 31
    addiu a0, s2, 0x210
    jal func_00327F90
    addiu a3, sp, 0x50
    b L0047F730
    nop
L0047F6BC:
    dsll32 v1, a0, 28
    dsrl32 t0, v0, 31
    lw a2, 0x4(s0)
    dsll32 v0, a0, 26
    dsrl32 v1, v1, 31
    lwc1 $f12, 0xC(s0)
    addiu a1, v1, 0x2
    dsrl32 t1, v0, 31
    addiu a0, s2, 0x210
    jal func_00327F90
    addiu a3, sp, 0x50
    b L0047F730
    nop
L0047F6F0:
    dsrl32 v0, v0, 31
    beqz v0, L0047F730
    nop
    lbu t1, 0x8(s0)
L0047F700:
    lwc1 $f12, 0xC(s0)
    lw a2, 0x4(s0)
    addiu a0, s2, 0x210
    addiu a3, sp, 0x50
    dsll32 v0, t1, 27
    dsll32 v1, t1, 28
    dsrl32 t0, v0, 31
    dsrl32 v1, v1, 31
    dsll32 v0, t1, 26
    addiu a1, v1, 0x6
    jal func_00327F90
    dsrl32 t1, v0, 31
L0047F730:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0047F81C
    sw v0, 0x5C(sp)
L0047F740:
    b L0047F764
    daddu a0, zero, zero
L0047F748:
    addu v0, s2, v0
    addiu s1, v0, 0x210
    lw v0, 0x210(v0)
    bnel v1, v0, L0047F764
    addiu a0, a0, 0x1
    b L0047F770
    nop
L0047F764:
    blezl a0, L0047F748
    sll v0, a0, 3
    daddu s1, zero, zero
L0047F770:
    beqz s1, L0047F81C
    nop
    lw s0, 0x4(s1)
    addiu v0, zero, -0x1
    beql s0, v0, L0047F814
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0047F7E0
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0047F7D0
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
    addiu a2, a2, -0x7FA0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0047F7D0:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0047F7E0:
    beqz v1, L0047F810
    nop
    lbu v0, 0x0(v1)
    beqz v0, L0047F810
    nop
    lw a0, 0x4(v1)
    beqz a0, L0047F810
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0047F810:
    addiu v0, zero, -0x1
L0047F814:
    sw v0, 0x4(s1)
    sw v0, 0x0(s1)
L0047F81C:
    addiu a0, sp, 0x70
L0047F820:
    jal func_001FA0A0
    nop
    lw a1, 0x208(s2)
    addiu a0, s2, 0x1A4
    addiu a2, sp, 0x70
    jal func_003D7DB0
    addiu a3, s2, 0xC0
    daddu a0, s2, zero
    jal func_001090D0
    daddu a1, zero, zero
    daddu a0, v0, zero
    jal func_002152F0
    addiu a1, sp, 0x70
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

