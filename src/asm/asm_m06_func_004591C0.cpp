/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_002173B0(void);
extern "C" void func_00458790(void);
extern "C" void MoveUpDownScenes_PlayIdle(void);
extern "C" void func_0045AEA0(void);
#pragma schedule off
extern "C" asm void func_004591C0(void) {
    addiu sp, sp, -0x40
    lbu v1, -0x5D1C(gp)
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    mov.s $f21, $f12
    beqz v1, L00459208
    mov.s $f20, $f13
    lw v0, 0x108(s1)
    lui a1, 0x80
    lw a0, 0xF0(v0)
    jal func_002173B0
    addiu a1, a1, -0x4288
    beql v0, zero, L00459348
    ld ra, 0x30(sp)
L00459208:
    b L00459338
    daddu s0, zero, zero
    sll a0, s0, 2
L00459214:
    lui v1, 0x76
    addu a0, a0, s0
    addiu v1, v1, 0x5780
    sll a0, a0, 2
    addu v1, v1, a0
    lw v1, 0x0(v1)
    bltzl v1, L00459244
    srl a0, v1, 1
    mtc1 v1, $f0
    b L0045925C
    cvt.s.w $f1, $f0
    srl a0, v1, 1
L00459244:
    andi v1, v1, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L0045925C:
    lwc1 $f0, 0x18(s1)
    c.le.s $f1, $f0
    bc1fl L00459338
    addiu s0, s0, 0x1
    addiu v1, zero, 0x9C4
    addiu a0, zero, 0x2710
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    lui v1, 0x43B4
    sub.s $f2, $f1, $f0
    mtc1 a0, $f0
    nop
    cvt.s.w $f0, $f0
    div.s $f1, $f2, $f0
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    c.le.s $f1, $f21
    bc1f L004592BC
    nop
    c.le.s $f1, $f20
    bc1fl L004592D8
    lwc1 $f0, 0x3C(s1)
L004592BC:
    c.lt.s $f1, $f21
    bc1t L00459334
    nop
    c.lt.s $f1, $f20
    bc1f L00459334
    nop
    lwc1 $f0, 0x3C(s1)
L004592D8:
    c.eq.s $f2, $f0
    bc1fl L004592FC
    lbu a0, 0x4(s1)
    lbu v1, 0x4(s1)
    dsll32 v1, v1, 28
    dsrl32 v1, v1, 31
    bnez v1, L00459344
    nop
    lbu a0, 0x4(s1)
L004592FC:
    addiu v0, zero, -0x9
    daddiu v1, zero, 0x8
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x4(s1)
    swc1 $f2, 0x3C(s1)
    swc1 $f1, 0x1C(s1)
    jal func_0045AEA0
    daddu a0, s1, zero
    jal MoveUpDownScenes_PlayIdle
    daddu a0, s1, zero
    daddu a0, s1, zero
    jal func_00458790
    daddu a1, s0, zero
L00459334:
    addiu s0, s0, 0x1
L00459338:
    sltiu v1, s0, 0x12
    bnel v1, zero, L00459214
    sll a0, s0, 2
L00459344:
    ld ra, 0x30(sp)
L00459348:
    lwc1 $f21, 0x4(sp)
    lq s1, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

