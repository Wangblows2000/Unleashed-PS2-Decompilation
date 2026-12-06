/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E1CD0(void);
extern "C" void func_000E1DB0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00161D50(void);
extern "C" void func_001ED970(void);
extern "C" void func_001FA0A0(void);
extern "C" void func_002AF3C0(void);
extern "C" void func_002AF860(void);
extern "C" void func_002AFA30(void);
extern "C" void func_00389E90(void);
extern "C" void func_003ABAA0(void);
extern "C" void func_004730D0(void);
extern "C" void func_00473130(void);
extern "C" void func_00473180(void);
extern "C" void func_004743F0(void);
extern "C" void func_004746D0(void);
extern "C" void func_00475250(void);
extern "C" void func_004755F0(void);
extern "C" void func_004CBF60(void);
extern "C" void func_004CBF90(void);
extern "C" void func_004CCC00(void);
extern "C" void func_004E2080(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void GimSonicShrineRobo_vfunc03(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x40(sp)
    mtc1 zero, $f2
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f0, 0x6E8(a0)
    mov.s $f20, $f12
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f20
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    sw v0, 0x6E8(a0)
    swc1 $f20, 0x564(a0)
    sw zero, 0xE8(sp)
    sw zero, 0xEC(sp)
    swc1 $f20, 0xE8(sp)
    lw v0, 0x6E8(a0)
    sw v0, 0xEC(sp)
    lw v0, 0x55C(a0)
    sltiu at, v0, 0x7
    beqz at, L004763EC
    daddu s2, a0, zero
    lui v1, 0x80
    sll v0, v0, 2
    addiu v1, v1, -0x2570
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    lwc1 $f0, 0x560(s2)
    sub.s $f0, $f0, $f20
    c.le.s $f0, $f2
    bc1f L004763EC
    swc1 $f0, 0x560(s2)
    swc1 $f2, 0x560(s2)
    lw v0, 0x55C(s2)
    addiu v0, v0, 0x1
    b L004763EC
    sw v0, 0x55C(s2)
    jal func_004746D0
    nop
    b L004763F0
    lw a0, 0x664(s2)
    jal func_004746D0
    nop
    b L004763EC
    nop
    lui v0, 0x4000
    mtc1 v0, $f0
    nop
    div.s $f0, $f20, $f0
    lwc1 $f1, 0x560(s2)
    sub.s $f0, $f1, $f0
    c.le.s $f0, $f2
    bc1f L004763EC
    swc1 $f0, 0x560(s2)
    swc1 $f2, 0x560(s2)
    addiu v0, zero, 0x5
    b L004763EC
    sw v0, 0x55C(s2)
    jal func_001FA0A0
    addiu a0, sp, 0xA0
    addiu a0, zero, 0x4
    jal func_00389E90
    addiu a1, sp, 0xA0
    jal func_001ED970
    lw a0, -0x5028(gp)
    jal func_003ABAA0
    daddu a0, v0, zero
    lui v0, 0x4270
    sw v0, 0x560(s2)
    lw v0, 0x55C(s2)
    addiu v0, v0, 0x1
    b L004763EC
    sw v0, 0x55C(s2)
    lwc1 $f0, 0x560(s2)
    sub.s $f0, $f0, $f20
    c.le.s $f0, $f2
    bc1f L004763EC
    swc1 $f0, 0x560(s2)
    swc1 $f2, 0x560(s2)
    jal func_00475250
    addiu a1, zero, 0x1
    jal func_004CBF60
    lw a0, 0x5A8(s2)
    lhu v0, 0x4(s2)
    ori v0, v0, 0x1
    sh v0, 0x4(s2)
L004763EC:
    lw a0, 0x664(s2)
L004763F0:
    jal func_004CCC00
    mov.s $f12, $f20
    addiu a0, s2, 0x504
    jal func_00161D50
    addiu a1, sp, 0xE8
    lbu v0, 0x64C(s2)
    beql v0, zero, L00476460
    lbu v1, 0x56A(s2)
    lw v0, 0x640(s2)
    addiu v0, v0, -0x1
    bltz v0, L00476454
    sw v0, 0x640(s2)
    jal func_00473130
    daddu a0, s2, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x90
    jal func_000ED300
    addiu a2, s2, 0x630
    daddu a0, s2, zero
    jal func_004730D0
    addiu a1, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0047645C
    sw v0, 0x9C(sp)
L00476454:
    sw zero, 0x640(s2)
    sb zero, 0x64C(s2)
L0047645C:
    lbu v1, 0x56A(s2)
L00476460:
    addiu v0, zero, 0x3
    beql v1, v0, L00476498
    daddu a0, s2, zero
    lw v0, 0x5AC(s2)
    addiu v1, zero, 0x1
    bne v0, v1, L00476494
    nop
    lw v0, 0x644(s2)
    addiu v0, v0, -0x1
    bgez v0, L00476494
    sw v0, 0x644(s2)
    sw zero, 0x644(s2)
    sb v1, 0x64E(s2)
L00476494:
    daddu a0, s2, zero
L00476498:
    jal func_00473180
    nop
    jal func_004E2080
    daddu a0, s2, zero
    lbu v0, 0x5B8(s2)
    beql v0, zero, L004764E8
    daddu a0, s2, zero
    lwc1 $f2, 0x5B0(s2)
    lui v0, 0x3F80
    lwc1 $f1, 0x5B4(s2)
    mtc1 v0, $f0
    nop
    add.s $f1, $f1, $f2
    c.lt.s $f1, $f0
    bc1t L004764E4
    swc1 $f1, 0x5B4(s2)
    sw zero, 0x5B4(s2)
    sb zero, 0x5B8(s2)
    sb zero, 0x64D(s2)
L004764E4:
    daddu a0, s2, zero
L004764E8:
    jal func_004743F0
    nop
    daddu s1, zero, zero
    sll v0, s1, 2
L004764F8:
    addu v0, s2, v0
    addiu s0, v0, 0x604
    lw v0, 0x604(v0)
    bltzl v0, L004765EC
    addiu s1, s1, 0x1
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L00476564
    lw a0, -0x4D3C(gp)
    lb v0, -0x5284(gp)
    bnez v0, L00476554
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x7F60
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L00476554:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a0, -0x4D3C(gp)
L00476564:
    jal func_002AF860
    lw a1, 0x0(s0)
    beqz v0, L004765E8
    nop
    daddu a0, s2, zero
    daddu a1, s1, zero
    jal func_004755F0
    addiu a2, sp, 0x50
    lw v0, -0x4D3C(gp)
    bnel v0, zero, L004765DC
    lw a1, 0x0(s0)
    lb v0, -0x5284(gp)
    bnez v0, L004765CC
    nop
    lui a0, 0x88
    jal func_002AF3C0
    addiu a0, a0, -0x3A00
    lui a0, 0x88
    lui a1, 0x2B
    lui a2, 0x89
    addiu a0, a0, -0x3A00
    addiu a1, a1, -0xC00
    jal func_00539F80
    addiu a2, a2, 0x7F60
    addiu v0, zero, 0x1
    sb v0, -0x5284(gp)
L004765CC:
    lui v0, 0x88
    addiu v0, v0, -0x3A00
    sw v0, -0x4D3C(gp)
    lw a1, 0x0(s0)
L004765DC:
    lw a0, -0x4D3C(gp)
    jal func_002AFA30
    addiu a2, sp, 0x50
L004765E8:
    addiu s1, s1, 0x1
L004765EC:
    sltiu v0, s1, 0x9
    bnel v0, zero, L004764F8
    sll v0, s1, 2
    lbu v0, 0x600(s2)
    beql v0, zero, L00476704
    lw a0, 0x5A8(s2)
    lwc1 $f1, 0x5F8(s2)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f20
    c.le.s $f1, $f0
    bc1f L00476700
    swc1 $f1, 0x5F8(s2)
    sb zero, 0x600(s2)
    lbu v0, 0x600(s2)
    beql v0, zero, L004766A0
    swc1 $f0, 0x5F8(s2)
    lui v0, 0x4234
    sw v0, 0x5F8(s2)
    lw v0, -0x52B0(gp)
    bnel v0, zero, L00476690
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L00476680
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x7F50
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L00476680:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L00476690:
    jal func_000E1CD0
    daddu a1, zero, zero
    b L00476700
    nop
L004766A0:
    lw v0, -0x52B0(gp)
    bnel v0, zero, L004766F8
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004766E8
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x89
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x7F50
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L004766E8:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004766F8:
    jal func_000E1DB0
    daddu a1, zero, zero
L00476700:
    lw a0, 0x5A8(s2)
L00476704:
    jal func_004CBF90
    nop
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on
/* GimSonicShrineRobo_vfunc03 was func_00476280 (address 0x00476280); evidence: analysis/naming/names.csv */
