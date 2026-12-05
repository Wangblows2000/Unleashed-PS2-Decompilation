/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0051A5E0(void);
extern "C" void func_0051A650(void);
extern "C" void func_0051A6D0(void);
extern "C" void func_0051A750(void);
extern "C" void func_0051A980(void);
extern "C" void func_0051AA40(void);
extern "C" void func_0051AB90(void);
extern "C" void func_0051AC90(void);
extern "C" void func_0051B150(void);
extern "C" void func_0051B2A0(void);
extern "C" void func_0051B4B0(void);
extern "C" void func_0051B680(void);
extern "C" void func_0051B790(void);
extern "C" void func_0051B9A0(void);
extern "C" void func_0051BB70(void);
extern "C" void func_0051BC80(void);
extern "C" void func_0051BFA0(void);
extern "C" void func_0051C290(void);
extern "C" void func_0051C470(void);
extern "C" void func_0051C600(void);
extern "C" void func_0051C720(void);
#pragma schedule off
extern "C" asm void func_00519600(void) {
    addiu sp, sp, -0x50
    addiu v1, zero, 0x4000
    sd ra, 0x30(sp)
    daddu t2, zero, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw t0, 0x0(a0)
    daddu s0, a1, zero
    lw v0, 0x24(a0)
    lw a1, 0x1C(a0)
    andi t1, t0, 0x1C
    andi t0, t0, 0x7800
    beq t0, v1, L00519948
    daddu s2, zero, zero
    addiu v1, zero, 0x3800
    beql t0, v1, L005197B4
    addiu t0, zero, 0x10
    addiu v1, zero, 0x800
    beql t0, v1, L0051967C
    sll v1, t2, 2
    addiu v1, zero, 0x1000
    beql t0, v1, L00519678
    addiu t2, t2, 0x1
    addiu v1, zero, 0x2000
    beql t0, v1, L00519674
    addiu t2, t2, 0x1
    b L005199EC
    daddu v0, s2, zero
L00519674:
    addiu t2, t2, 0x1
L00519678:
    sll v1, t2, 2
L0051967C:
    addiu a2, zero, 0x10
    bne t1, a2, L00519708
    addu s0, s0, v1
    sll v1, t2, 1
    lw a0, 0x4(a0)
    addu v1, v1, sp
    addiu s1, v1, 0x48
    addiu v1, zero, 0x20
    andi a0, a0, 0xE77
    beq a0, v1, L005196F0
    addiu s2, zero, 0x1
    addiu v1, zero, 0x4
    beql a0, v1, L005196DC
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    beql a0, v1, L005196C8
    daddu a0, v0, zero
    b L005199E8
    nop
L005196C8:
    jal func_0051AB90
    daddu a2, s1, zero
    lh v0, 0x0(s1)
    b L005199E8
    sw v0, 0x0(s0)
L005196DC:
    jal func_0051A6D0
    daddu a2, s1, zero
    lh v0, 0x0(s1)
    b L005199E8
    sw v0, 0x0(s0)
L005196F0:
    daddu a0, v0, zero
    jal func_0051C720
    daddu a2, s1, zero
    lh v0, 0x0(s1)
    b L005199E8
    sw v0, 0x0(s0)
L00519708:
    lw a0, 0x4(a0)
    addiu v1, zero, 0x800
    andi a0, a0, 0xE77
    beq a0, v1, L005199E8
    nop
    addiu v1, zero, 0x400
    beq a0, v1, L005199E8
    nop
    addiu v1, zero, 0x200
    beq a0, v1, L005199E8
    nop
    addiu v1, zero, 0x1
    beq a0, v1, L005199E8
    nop
    addiu v1, zero, 0x20
    beql a0, v1, L005197A4
    daddu a0, v0, zero
    beql a0, a2, L00519794
    daddu a0, v0, zero
    addiu v1, zero, 0x4
    beql a0, v1, L00519784
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    beql a0, v1, L00519774
    daddu a0, v0, zero
    b L005199E8
    nop
L00519774:
    jal func_0051A980
    daddu a2, s0, zero
    b L005199E8
    addiu s2, zero, 0x1
L00519784:
    jal func_0051A5E0
    daddu a2, s0, zero
    b L005199E8
    addiu s2, zero, 0x1
L00519794:
    jal func_0051B150
    daddu a2, s0, zero
    b L005199E8
    addiu s2, zero, 0x1
L005197A4:
    jal func_0051C600
    daddu a2, s0, zero
    b L005199E8
    addiu s2, zero, 0x1
L005197B4:
    bnel t1, t0, L0051989C
    lw v1, 0x4(a0)
    lw v1, 0x4(a0)
    andi a0, v1, 0xE77
    beq a0, t0, L005199E8
    nop
    addiu v1, zero, 0x800
    beql a0, v1, L0051988C
    daddu a0, v0, zero
    addiu v1, zero, 0x400
    beql a0, v1, L0051987C
    daddu a0, v0, zero
    addiu v1, zero, 0x200
    beql a0, v1, L0051986C
    daddu a0, v0, zero
    addiu v1, zero, 0x4
    beql a0, v1, L00519844
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    beql a0, v1, L0051981C
    daddu a0, v0, zero
    addiu v0, zero, 0x1
    beq a0, v0, L005199E8
    nop
    b L005199E8
    nop
L0051981C:
    jal func_0051AC90
    addiu a2, sp, 0x48
    lh v0, 0x48(sp)
    addiu s2, zero, 0x1
    sw v0, 0x0(s0)
    lh v0, 0x4A(sp)
    sw v0, 0x4(s0)
    lh v0, 0x4C(sp)
    b L005199E8
    sw v0, 0x8(s0)
L00519844:
    jal func_0051A750
    addiu a2, sp, 0x48
    lh v0, 0x48(sp)
    addiu s2, zero, 0x1
    sw v0, 0x0(s0)
    lh v0, 0x4A(sp)
    sw v0, 0x4(s0)
    lh v0, 0x4C(sp)
    b L005199E8
    sw v0, 0x8(s0)
L0051986C:
    jal func_0051B2A0
    nop
    b L005199E8
    addiu s2, zero, 0x2
L0051987C:
    jal func_0051B790
    nop
    b L005199E8
    addiu s2, zero, 0x2
L0051988C:
    jal func_0051BC80
    nop
    b L005199E8
    addiu s2, zero, 0x2
L0051989C:
    andi a0, v1, 0xE77
    beq a0, t0, L005199E8
    nop
    addiu v1, zero, 0x800
    beql a0, v1, L00519938
    daddu a0, v0, zero
    addiu v1, zero, 0x400
    beql a0, v1, L00519928
    daddu a0, v0, zero
    addiu v1, zero, 0x200
    beql a0, v1, L00519918
    daddu a0, v0, zero
    addiu v1, zero, 0x4
    beql a0, v1, L00519908
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    beql a0, v1, L005198F8
    daddu a0, v0, zero
    addiu v0, zero, 0x1
    beq a0, v0, L005199E8
    nop
    b L005199E8
    nop
L005198F8:
    jal func_0051AA40
    daddu a2, s0, zero
    b L005199E8
    addiu s2, zero, 0x1
L00519908:
    jal func_0051A650
    daddu a2, s0, zero
    b L005199E8
    addiu s2, zero, 0x1
L00519918:
    jal func_0051B4B0
    nop
    b L005199E8
    addiu s2, zero, 0x2
L00519928:
    jal func_0051B9A0
    nop
    b L005199E8
    addiu s2, zero, 0x2
L00519938:
    jal func_0051BFA0
    nop
    b L005199E8
    addiu s2, zero, 0x2
L00519948:
    lw a0, 0x4(a0)
    addiu v1, zero, 0x10
    andi a0, a0, 0xE77
    beq a0, v1, L005199E8
    nop
    addiu v1, zero, 0x800
    beql a0, v1, L005199DC
    daddu a0, v0, zero
    addiu v1, zero, 0x400
    beql a0, v1, L005199CC
    daddu a0, v0, zero
    addiu v1, zero, 0x200
    beql a0, v1, L005199BC
    daddu a0, v0, zero
    addiu v1, zero, 0x4
    beql a0, v1, L005199AC
    daddu a0, v0, zero
    addiu v0, zero, 0x2
    beq a0, v0, L005199E8
    nop
    addiu v0, zero, 0x1
    beq a0, v0, L005199E8
    nop
    b L005199E8
    nop
L005199AC:
    jal func_0051C470
    nop
    b L005199E8
    addiu s2, zero, 0x2
L005199BC:
    jal func_0051B680
    nop
    b L005199E8
    addiu s2, zero, 0x2
L005199CC:
    jal func_0051BB70
    nop
    b L005199E8
    addiu s2, zero, 0x2
L005199DC:
    jal func_0051C290
    nop
    addiu s2, zero, 0x2
L005199E8:
    daddu v0, s2, zero
L005199EC:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

