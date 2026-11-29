/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0010D300(void);
extern "C" void func_0010D340(void);
extern "C" void func_00332690(void);
extern "C" void func_00333270(void);
extern "C" void func_00338860(void);
#pragma schedule off
extern "C" asm void func_00338B20(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    lw s0, 0x54(a0)
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    bnez v0, L00338B64
    nop
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L00338B78
    lui v0, 0x88
L00338B64:
    beql s0, zero, L00338DF0
    daddu a0, s1, zero
    addiu v0, zero, 0x1
    b L00338DEC
    sw v0, 0x5C(s1)
L00338B78:
    lw v0, -0x83C(v0)
    bnel v0, zero, L00338B8C
    lbu v0, 0x9A(s1)
    b L00338DEC
    sw s0, 0x5C(s1)
L00338B8C:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    bnez v0, L00338CB4
    daddu s0, zero, zero
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L00338BE8
    daddu a0, s1, zero
    lbu v0, -0x64E8(gp)
    beql v0, zero, L00338BD8
    daddiu v0, zero, 0x1
    lw v0, -0x5028(gp)
    lw v0, 0x38(v0)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    beql v0, zero, L00338BD8
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L00338BD8:
    beql v0, zero, L00338CAC
    daddu v0, zero, zero
    b L00338CAC
    daddiu v0, zero, 0x1
L00338BE8:
    jal func_00332690
    nop
    lui a0, 0x88
    mov.s $f20, $f0
    jal func_0010D300
    addiu a0, a0, -0x850
    beql v0, zero, L00338C94
    daddu a0, s1, zero
    lui v0, 0x88
    lw v1, -0x850(v0)
    mtc1 zero, $f0
    addiu v0, zero, 0x58
    beql v1, v0, L00338C88
    lui v0, 0x43E1
    addiu v0, zero, 0x57
    beql v1, v0, L00338C7C
    lui v0, 0x43D2
    addiu v0, zero, 0x4C
    beql v1, v0, L00338C70
    lui v0, 0x4396
    addiu v0, zero, 0x46
    beql v1, v0, L00338C64
    lui v0, 0x4396
    addiu v0, zero, 0x3A
    beql v1, v0, L00338C58
    lui v0, 0x4396
    b L00338C8C
    nop
L00338C58:
    mtc1 v0, $f0
    b L00338C8C
    nop
L00338C64:
    mtc1 v0, $f0
    b L00338C8C
    nop
L00338C70:
    mtc1 v0, $f0
    b L00338C8C
    nop
L00338C7C:
    mtc1 v0, $f0
    b L00338C8C
    nop
L00338C88:
    mtc1 v0, $f0
L00338C8C:
    b L00338C9C
    nop
L00338C94:
    jal func_00333270
    nop
L00338C9C:
    c.lt.s $f20, $f0
    bc1fl L00338CAC
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L00338CAC:
    beql v0, zero, L00338CBC
    lbu v0, 0x9A(s1)
L00338CB4:
    addiu s0, s0, 0x1
    lbu v0, 0x9A(s1)
L00338CBC:
    dsll32 v0, v0, 30
    dsrl32 v0, v0, 31
    sltu v0, zero, v0
    bnel v0, zero, L00338D50
    addiu s0, s0, 0x1
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    bnel v0, zero, L00338D44
    daddu v0, zero, zero
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L00338D04
    lbu v0, -0x64FC(gp)
    daddu v0, zero, zero
    b L00338D44
    nop
L00338D04:
    beql v0, zero, L00338D28
    lwc1 $f1, 0x148(s1)
    lwc1 $f1, 0x148(s1)
    lwc1 $f0, 0x14C(s1)
    c.lt.s $f1, $f0
    bc1tl L00338D44
    daddu v0, zero, zero
    b L00338D44
    daddiu v0, zero, 0x1
L00338D28:
    lwc1 $f0, 0x14C(s1)
    c.lt.s $f1, $f0
    bc1t L00338D40
    nop
    b L00338D44
    daddiu v0, zero, 0x1
L00338D40:
    daddu v0, zero, zero
L00338D44:
    beql v0, zero, L00338D54
    lbu v0, 0x9A(s1)
    addiu s0, s0, 0x1
L00338D50:
    lbu v0, 0x9A(s1)
L00338D54:
    dsll32 v0, v0, 29
    dsrl32 v0, v0, 31
    sltu v0, zero, v0
    bnel v0, zero, L00338DE8
    addiu s0, s0, 0x1
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    bnel v0, zero, L00338DDC
    daddu v0, zero, zero
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L00338D9C
    lbu v0, -0x64F8(gp)
    daddu v0, zero, zero
    b L00338DDC
    nop
L00338D9C:
    beql v0, zero, L00338DC0
    lwc1 $f1, 0x13C(s1)
    lwc1 $f1, 0x13C(s1)
    lwc1 $f0, 0x140(s1)
    c.lt.s $f1, $f0
    bc1tl L00338DDC
    daddu v0, zero, zero
    b L00338DDC
    daddiu v0, zero, 0x1
L00338DC0:
    lwc1 $f0, 0x140(s1)
    c.lt.s $f1, $f0
    bc1t L00338DD8
    nop
    b L00338DDC
    daddiu v0, zero, 0x1
L00338DD8:
    daddu v0, zero, zero
L00338DDC:
    beql v0, zero, L00338DEC
    sw s0, 0x5C(s1)
    addiu s0, s0, 0x1
L00338DE8:
    sw s0, 0x5C(s1)
L00338DEC:
    daddu a0, s1, zero
L00338DF0:
    jal func_00338860
    nop
    ld ra, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

