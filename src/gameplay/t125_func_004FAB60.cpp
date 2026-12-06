/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void TMainTask_Construct(void);
extern "C" void func_001EC4E0(void);
extern "C" void func_001ED970(void);
extern "C" void func_004BE910(void);
extern "C" void func_004BEE40(void);
extern "C" void func_004F73E0(void);
extern "C" void func_004F7930(void);
extern "C" void func_004FD210(void);
extern "C" void func_00539F80(void);
extern "C" asm void func_004FAB60(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_001ED970
    lw a0, -0x5028(gp)
    daddu s2, v0, zero
    beql s2, zero, L_004FADF8
    ld ra, 0x40(sp)
    jal func_004F73E0
    nop
    jal func_004F7930
    daddu a0, v0, zero
    daddu s0, v0, zero
    jal func_004F73E0
    addiu s1, zero, 0x1A
    lw v1, 0x740(v0)
    sltiu at, v1, 0x8
    beql at, zero, L_004FAC70
    lw a2, 0x24(s3)
    lui a0, 0x81
    sll v1, v1, 2
    addiu a0, a0, 0x55B0
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    bnel s0, zero, L_004FABE4
    addiu s1, zero, 0x16
    addiu s1, zero, 0x15
L_004FABE4:
    b L_004FAC6C
    nop
    lw v1, 0x18(s3)
    andi v1, v1, 0x10
    beqz v1, L_004FAC10
    nop
    bnel s0, zero, L_004FAC08
    addiu s1, zero, 0x5
    addiu s1, zero, 0x4
L_004FAC08:
    b L_004FAC6C
    nop
L_004FAC10:
    bnel s0, zero, L_004FAC1C
    addiu s1, zero, 0x18
    addiu s1, zero, 0x17
L_004FAC1C:
    b L_004FAC6C
    nop
    bnel s0, zero, L_004FAC30
    addiu s1, zero, 0x1
    daddu s1, zero, zero
L_004FAC30:
    b L_004FAC6C
    nop
    bnel s0, zero, L_004FAC44
    addiu s1, zero, 0x3
    addiu s1, zero, 0x2
L_004FAC44:
    b L_004FAC6C
    nop
    bnel s0, zero, L_004FAC58
    addiu s1, zero, 0x9
    addiu s1, zero, 0x8
L_004FAC58:
    b L_004FAC6C
    nop
    bnel s0, zero, L_004FAC6C
    addiu s1, zero, 0x7
    addiu s1, zero, 0x6
L_004FAC6C:
    lw a2, 0x24(s3)
L_004FAC70:
    beql a2, s1, L_004FAD20
    lbu v1, 0x20(s3)
    addiu a1, zero, 0x1A
    bne s1, a1, L_004FAC8C
    daddiu a3, zero, 0x1
    b L_004FACD0
    daddu a3, zero, zero
L_004FAC8C:
    addiu a0, zero, 0x15
    bnel s1, a0, L_004FACB4
    addiu v1, zero, 0x16
    beq a2, a1, L_004FACD0
    nop
    addiu v1, zero, 0x16
    beq a2, v1, L_004FACD0
    nop
    b L_004FACD0
    daddu a3, zero, zero
L_004FACB4:
    bne s1, v1, L_004FACD0
    nop
    beq a2, a1, L_004FACD0
    nop
    beq a2, a0, L_004FACD0
    nop
    daddu a3, zero, zero
L_004FACD0:
    beqz a3, L_004FAD1C
    nop
    jal func_004F73E0
    nop
    lw v1, 0x740(v0)
    daddu a0, s2, zero
    daddu a1, zero, zero
    daddu a2, s1, zero
    daddu a3, zero, zero
    lui v0, 0x81
    sll v1, v1, 2
    addiu v0, v0, 0x5580
    addu v0, v0, v1
    lwc1 $f0, 0x0(v0)
    swc1 $f0, 0x28(s3)
    jal func_004BE910
    sw s1, 0x24(s3)
    addiu v1, zero, 0x1
    sb v1, 0x20(s3)
L_004FAD1C:
    lbu v1, 0x20(s3)
L_004FAD20:
    beqz v1, L_004FADF4
    nop
    jal func_004FD210
    lw a0, -0x4564(gp)
    addiu v1, zero, -0x6E
    beq v0, v1, L_004FADF4
    nop
    beql v0, zero, L_004FAD4C
    lwc1 $f1, 0x28(s3)
    sw zero, 0x28(s3)
    lwc1 $f1, 0x28(s3)
L_004FAD4C:
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L_004FADE0
    addiu v0, zero, 0x1A
    lw v0, -0x5298(gp)
    bnel v0, zero, L_004FADB8
    lw a0, -0x5298(gp)
    lb v0, -0x5328(gp)
    bnez v0, L_004FADA8
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x8A
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, -0x6DF8
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L_004FADA8:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
    lw a0, -0x5298(gp)
L_004FADB8:
    lw t9, 0x1C(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    jal func_001EC4E0
    mov.s $f12, $f0
    lwc1 $f1, 0x28(s3)
    sub.s $f0, $f1, $f0
    b L_004FADF4
    swc1 $f0, 0x28(s3)
L_004FADE0:
    daddu a0, s2, zero
    jal func_004BEE40
    sw v0, 0x24(s3)
    sb zero, 0x20(s3)
    sw zero, 0x28(s3)
L_004FADF4:
    ld ra, 0x40(sp)
L_004FADF8:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
