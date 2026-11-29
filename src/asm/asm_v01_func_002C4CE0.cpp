/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_002C5590(void);
extern "C" void func_002C5BE0(void);
extern "C" void func_002C6850(void);
#pragma schedule off
extern "C" asm void func_002C4CE0(void) {
    addiu sp, sp, -0xC0
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    daddu fp, a2, zero
    sq s6, 0x70(sp)
    daddu s7, t3, zero
    sq s5, 0x60(sp)
    daddu s6, a3, zero
    sq s4, 0x50(sp)
    daddu s5, a0, zero
    sq s3, 0x40(sp)
    daddu s4, a1, zero
    sq s2, 0x30(sp)
    daddu s3, t0, zero
    sq s1, 0x20(sp)
    daddu s2, t2, zero
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    sw t1, 0xBC(sp)
    lbu v0, 0x3(a0)
    bnez v0, L002C4D44
    mov.s $f20, $f12
    b L002C4F84
    addiu v0, zero, -0x1
L002C4D44:
    lbu v0, 0x4(s5)
    beqz v0, L002C4D5C
    nop
    bnez s7, L002C4D5C
    nop
    lb s3, 0x5(s5)
L002C4D5C:
    beql s2, zero, L002C4D84
    daddu a3, zero, zero
    mov.s $f12, $f20
    jal func_002C6850
    daddu a0, s2, zero
    beqz v0, L002C4D80
    nop
    b L002C4F84
    addiu v0, zero, -0x1
L002C4D80:
    daddu a3, zero, zero
L002C4D84:
    daddu a2, zero, zero
    daddu a1, zero, zero
    addiu v1, zero, 0x1
    sll v0, a1, 4
L002C4D94:
    subu v0, v0, a1
    sll v0, v0, 2
    addu v0, s5, v0
    addiu a0, v0, 0x28
    lw v0, 0x38(v0)
    bnel s4, v0, L002C4DC4
    addiu a1, a1, 0x1
    lw v0, 0x34(a0)
    blez v0, L002C4DC0
    addiu a3, a3, 0x1
    daddu a2, v1, zero
L002C4DC0:
    addiu a1, a1, 0x1
L002C4DC4:
    slti v0, a1, 0x30
    bnel v0, zero, L002C4D94
    sll v0, a1, 4
    beql a2, zero, L002C4DE0
    lbu v0, 0xC0(sp)
    b L002C4F84
    addiu v0, zero, -0x1
L002C4DE0:
    bnel v0, zero, L002C4E00
    lb a1, 0x0(s5)
    slti v0, a3, 0x4
    bnez v0, L002C4DFC
    nop
    b L002C4F84
    addiu v0, zero, -0x1
L002C4DFC:
    lb a1, 0x0(s5)
L002C4E00:
    addiu v0, zero, 0x10
    daddu a3, zero, zero
    addiu a0, s5, 0x28
    sll v1, a1, 4
    daddu s0, a1, zero
    subu v1, v1, a1
    sll v1, v1, 2
    addu v1, s5, v1
    addiu a2, v1, 0x28
    b L002C4E68
    daddu s1, a2, zero
L002C4E2C:
    bnel v1, zero, L002C4E40
    lhu v1, 0x8(s1)
    daddu s1, a0, zero
    daddu s0, zero, zero
    lhu v1, 0x8(s1)
L002C4E40:
    beql v1, zero, L002C4EE4
    daddu a1, s4, zero
    lb v1, 0xD(s1)
    slt at, v1, v0
    beql at, zero, L002C4E60
    addiu a3, a3, 0x1
    daddu v0, v1, zero
    addiu a3, a3, 0x1
L002C4E60:
    addiu s1, s1, 0x3C
    addiu s0, s0, 0x1
L002C4E68:
    slti v1, a3, 0x30
    bnel v1, zero, L002C4E2C
    slti v1, s0, 0x30
    slt at, s6, v0
    bnel at, zero, L002C4F84
    addiu v0, zero, -0x1
    daddu s0, a1, zero
    daddu s1, a2, zero
    daddu a1, zero, zero
    b L002C4EC8
    addiu a0, s5, 0x28
L002C4E94:
    bnel v1, zero, L002C4EA8
    lb v1, 0xD(s1)
    daddu s1, a0, zero
    daddu s0, zero, zero
    lb v1, 0xD(s1)
L002C4EA8:
    bnel v1, v0, L002C4EC0
    addiu a1, a1, 0x1
    lhu v1, 0x8(s1)
    beqz v1, L002C4EE0
    nop
    addiu a1, a1, 0x1
L002C4EC0:
    addiu s1, s1, 0x3C
    addiu s0, s0, 0x1
L002C4EC8:
    slti v1, a1, 0x30
    bnel v1, zero, L002C4E94
    slti v1, s0, 0x30
    addiu v0, zero, -0x1
    b L002C4F84
    nop
L002C4EE0:
    daddu a1, s4, zero
L002C4EE4:
    daddu a2, fp, zero
    mov.s $f12, $f20
    daddu a3, s2, zero
    jal func_002C5590
    daddu a0, s1, zero
    bgezl s3, L002C4F08
    slti at, s3, 0x65
    daddu s3, zero, zero
    slti at, s3, 0x65
L002C4F08:
    bnel at, zero, L002C4F18
    lw v0, 0xBC(sp)
    addiu s3, zero, 0x64
    lw v0, 0xBC(sp)
L002C4F18:
    sb s3, 0x6(s1)
    sw v0, 0x30(s1)
    sw s0, 0x0(s1)
    beqz s7, L002C4F4C
    sb s6, 0xD(s1)
    lhu v0, 0x8(s1)
    daddu a0, s1, zero
    addiu a1, zero, 0x1
    ori v0, v0, 0x8000
    jal func_002C5BE0
    sh v0, 0x8(s1)
    b L002C4F5C
    addiu v0, s0, 0x1
L002C4F4C:
    daddu a0, s1, zero
    jal func_002C5BE0
    addiu a1, zero, 0x1
    addiu v0, s0, 0x1
L002C4F5C:
    b L002C4F70
    sb v0, 0x0(s5)
L002C4F64:
    lb v0, 0x0(s5)
    addiu v0, v0, -0x30
    sb v0, 0x0(s5)
L002C4F70:
    lb v0, 0x0(s5)
    slti at, v0, 0x30
    beqz at, L002C4F64
    nop
    daddu v0, s0, zero
L002C4F84:
    ld ra, 0xA0(sp)
    lwc1 $f20, 0x0(sp)
    lq fp, 0x90(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

