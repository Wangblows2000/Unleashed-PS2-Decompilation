/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_005388B0(void);
#pragma schedule off
extern "C" asm void func_005345B0(void) {
    addiu sp, sp, -0x60
    addiu t5, zero, 0x6000
    sd ra, 0x50(sp)
    lhu t6, 0x8(a0)
    lhu t2, 0xC(a0)
    lhu t4, 0xE(a0)
    andi t7, t6, 0xFF
    lhu v1, 0xA(a0)
    andi t6, t6, 0xFE00
    beq t6, t5, L0053480C
    daddu t3, a1, zero
    addiu t5, zero, 0x6400
    beql t6, t5, L005347BC
    sd a3, 0x0(sp)
    addiu t5, zero, 0x6200
    beql t6, t5, L0053476C
    sd a3, 0x0(sp)
    addiu a1, zero, 0x6C00
    beql t6, a1, L0053471C
    sd zero, 0x0(sp)
    addiu a1, zero, 0x6A00
    beql t6, a1, L005346CC
    addiu t5, zero, 0x2
    addiu a1, zero, 0x6800
    beql t6, a1, L0053467C
    sd zero, 0x0(sp)
    addiu a1, zero, 0x6600
    beql t6, a1, L0053462C
    addiu t5, zero, 0x2
    b L00534920
    ld ra, 0x50(sp)
L0053462C:
    daddu a3, t2, zero
    sd t5, 0x0(sp)
    addiu v0, zero, 0xF70
    sd zero, 0x8(sp)
    addiu a1, t3, 0x100
    sd zero, 0x10(sp)
    addiu a0, a0, 0x10
    sd zero, 0x18(sp)
    addiu a2, zero, 0x14
    sd v1, 0x20(sp)
    daddu t2, zero, zero
    sd t0, 0x28(sp)
    sd t1, 0x30(sp)
    daddu t0, t4, zero
    sd t5, 0x38(sp)
    addiu t1, zero, 0x1
    jal func_005388B0
    sd v0, 0x40(sp)
    b L0053491C
    nop
L0053467C:
    daddu a3, t2, zero
    sd zero, 0x8(sp)
    addiu t2, zero, 0x2
    sd zero, 0x10(sp)
    addiu v0, zero, 0xF70
    sd zero, 0x18(sp)
    addiu a1, t3, 0x100
    sd v1, 0x20(sp)
    addiu a0, a0, 0x10
    sd t0, 0x28(sp)
    addiu a2, zero, 0x14
    sd t1, 0x30(sp)
    daddu t0, t4, zero
    sd t2, 0x38(sp)
    addiu t1, zero, 0x1
    sd v0, 0x40(sp)
    jal func_005388B0
    daddu t2, zero, zero
    b L0053491C
    nop
L005346CC:
    daddu a3, t2, zero
    sd t5, 0x0(sp)
    addiu v0, zero, 0xF70
    sd zero, 0x8(sp)
    addiu a1, t3, 0x200
    sd zero, 0x10(sp)
    addiu a0, a0, 0x10
    sd zero, 0x18(sp)
    addiu a2, zero, 0x13
    sd v1, 0x20(sp)
    daddu t2, zero, zero
    sd t0, 0x28(sp)
    sd t1, 0x30(sp)
    daddu t0, t4, zero
    sd t5, 0x38(sp)
    addiu t1, zero, 0x1
    jal func_005388B0
    sd v0, 0x40(sp)
    b L0053491C
    nop
L0053471C:
    daddu a3, t2, zero
    sd zero, 0x8(sp)
    addiu t2, zero, 0x2
    sd zero, 0x10(sp)
    addiu v0, zero, 0xF70
    sd zero, 0x18(sp)
    addiu a1, t3, 0x400
    sd v1, 0x20(sp)
    addiu a0, a0, 0x10
    sd t0, 0x28(sp)
    addiu a2, zero, 0x13
    sd t1, 0x30(sp)
    daddu t0, t4, zero
    sd t2, 0x38(sp)
    addiu t1, zero, 0x1
    sd v0, 0x40(sp)
    jal func_005388B0
    daddu t2, zero, zero
    b L0053491C
    nop
L0053476C:
    daddu t3, a2, zero
    sd zero, 0x8(sp)
    daddu a3, t2, zero
    sd zero, 0x10(sp)
    addiu t2, zero, 0x2
    sd zero, 0x18(sp)
    addiu v0, zero, 0xF70
    sd v1, 0x20(sp)
    addiu a0, a0, 0x10
    sd t0, 0x28(sp)
    addiu a2, zero, 0x14
    sd t1, 0x30(sp)
    daddu t0, t4, zero
    sd t2, 0x38(sp)
    addiu t1, zero, 0x1
    sd v0, 0x40(sp)
    jal func_005388B0
    daddu t2, zero, zero
    b L0053491C
    nop
L005347BC:
    daddu t3, a2, zero
    sd zero, 0x8(sp)
    daddu a3, t2, zero
    sd zero, 0x10(sp)
    addiu t2, zero, 0x2
    sd zero, 0x18(sp)
    addiu v0, zero, 0xF70
    sd v1, 0x20(sp)
    addiu a0, a0, 0x10
    sd t0, 0x28(sp)
    addiu a2, zero, 0x13
    sd t1, 0x30(sp)
    daddu t0, t4, zero
    sd t2, 0x38(sp)
    addiu t1, zero, 0x1
    sd v0, 0x40(sp)
    jal func_005388B0
    daddu t2, zero, zero
    b L0053491C
    nop
L0053480C:
    addiu a2, zero, 0xA
    beql t7, a2, L005348D4
    sd zero, 0x0(sp)
    addiu a2, zero, 0x9
    beql t7, a2, L00534884
    sd zero, 0x0(sp)
    addiu a2, zero, 0x8
    beql t7, a2, L00534838
    sd zero, 0x0(sp)
    b L0053491C
    nop
L00534838:
    daddu a3, t2, zero
    sd zero, 0x8(sp)
    addiu a2, zero, 0x2
    sd zero, 0x10(sp)
    addiu v0, zero, 0xF70
    sd zero, 0x18(sp)
    addiu a0, a0, 0x10
    sd v1, 0x20(sp)
    daddu t2, zero, zero
    sd t0, 0x28(sp)
    daddu t3, zero, zero
    sd t1, 0x30(sp)
    daddu t0, t4, zero
    sd a2, 0x38(sp)
    addiu t1, zero, 0x1
    jal func_005388B0
    sd v0, 0x40(sp)
    b L0053491C
    nop
L00534884:
    daddu a3, t2, zero
    sd zero, 0x8(sp)
    addiu t3, zero, 0x2
    sd zero, 0x10(sp)
    addiu v0, zero, 0xF70
    sd zero, 0x18(sp)
    addiu a0, a0, 0x10
    sd v1, 0x20(sp)
    daddu a2, zero, zero
    sd t0, 0x28(sp)
    daddu t2, zero, zero
    sd t1, 0x30(sp)
    daddu t0, t4, zero
    sd t3, 0x38(sp)
    addiu t1, zero, 0x1
    sd v0, 0x40(sp)
    jal func_005388B0
    daddu t3, zero, zero
    b L0053491C
    nop
L005348D4:
    daddu a3, t2, zero
    sd zero, 0x8(sp)
    addiu t3, zero, 0x2
    sd zero, 0x10(sp)
    addiu v0, zero, 0xF70
    sd zero, 0x18(sp)
    addiu a2, zero, 0x1
    sd v1, 0x20(sp)
    addiu a0, a0, 0x10
    sd t0, 0x28(sp)
    daddu t2, zero, zero
    sd t1, 0x30(sp)
    daddu t0, t4, zero
    sd t3, 0x38(sp)
    daddu t1, a2, zero
    sd v0, 0x40(sp)
    jal func_005388B0
    daddu t3, zero, zero
L0053491C:
    ld ra, 0x50(sp)
L00534920:
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

