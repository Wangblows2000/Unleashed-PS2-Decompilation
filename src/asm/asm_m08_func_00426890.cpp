/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_002C2510(void);
extern "C" void func_002C4FC0(void);
extern "C" void func_002C5C30(void);
extern "C" void func_002C5D30(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_00426890(void) {
    addiu sp, sp, -0x50
    sltiu at, a1, 0x8
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, t1, zero
    sq s1, 0x10(sp)
    addiu s2, zero, 0x1
    sq s0, 0x0(sp)
    beqz at, L00426BA4
    daddu s0, a2, zero
    sll v1, a1, 2
    lui a1, 0x80
    addiu a1, a1, -0x7710
    addu v1, v1, a1
    lw v1, 0x0(v1)
    jr v1
    nop
    sltu v0, zero, t0
    daddu a1, a3, zero
    daddu a0, s0, zero
    daddu a2, zero, zero
    jal func_002C5D30
    daddu a3, v0, zero
    b L00426BA4
    nop
    daddu a2, zero, zero
    b L00426924
    addiu a1, zero, -0x1
    sll v1, a2, 3
L00426908:
    addu s1, a0, v1
    lw v1, 0x0(s1)
    bnel v1, a1, L00426924
    addiu a2, a2, 0x1
    b L00426934
    nop
    addiu a2, a2, 0x1
L00426924:
    slti v1, a2, 0x2
    bnel v1, zero, L00426908
    sll v1, a2, 3
    daddu s1, zero, zero
L00426934:
    beql s1, zero, L00426BA8
    ld ra, 0x40(sp)
    sltu v0, zero, t0
    daddu a1, a3, zero
    daddu a0, s0, zero
    daddu a2, zero, zero
    jal func_002C5D30
    daddu a3, v0, zero
    addiu v1, zero, -0x1
    beq v0, v1, L00426BA4
    nop
    sw v0, 0x4(s1)
    b L00426BA4
    sw s0, 0x0(s1)
    sltu a2, zero, s3
    sltu a3, zero, t0
    daddu a0, s0, zero
    jal func_002C5C30
    daddu a1, zero, zero
    b L00426BA4
    nop
    daddu a2, zero, zero
    b L004269B4
    addiu a1, zero, -0x1
    sll v1, a2, 3
L00426998:
    addu s1, a0, v1
    lw v1, 0x0(s1)
    bnel v1, a1, L004269B4
    addiu a2, a2, 0x1
    b L004269C4
    nop
    addiu a2, a2, 0x1
L004269B4:
    slti v1, a2, 0x2
    bnel v1, zero, L00426998
    sll v1, a2, 3
    daddu s1, zero, zero
L004269C4:
    beqz s1, L00426BA4
    nop
    sltu a2, zero, s3
    sltu a3, zero, t0
    daddu a0, s0, zero
    jal func_002C5C30
    daddu a1, zero, zero
    addiu v1, zero, -0x1
    beq v0, v1, L00426BA4
    nop
    sw v0, 0x4(s1)
    b L00426BA4
    sw s0, 0x0(s1)
    daddu s2, zero, zero
    beqz s0, L00426BA4
    nop
    lw v1, -0x4D0C(gp)
    bnel v1, zero, L00426A5C
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L00426A4C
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
    addiu a2, a2, 0x7810
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00426A4C:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L00426A5C:
    beqz a0, L00426BA4
    nop
    lbu v1, 0x0(a0)
    beqz v1, L00426BA4
    nop
    lw a0, 0x4(a0)
    beqz a0, L00426BA4
    nop
    sltu t0, zero, s2
    sltu t1, zero, s3
    daddu a1, s0, zero
    addiu a2, zero, 0x64
    jal func_002C4FC0
    daddu a3, zero, zero
    b L00426BA4
    nop
    daddu s2, zero, zero
    daddu a2, zero, zero
    b L00426ACC
    addiu a1, zero, -0x1
    sll v1, a2, 3
L00426AB0:
    addu s1, a0, v1
    lw v1, 0x0(s1)
    bnel v1, a1, L00426ACC
    addiu a2, a2, 0x1
    b L00426ADC
    nop
    addiu a2, a2, 0x1
L00426ACC:
    slti v1, a2, 0x2
    bnel v1, zero, L00426AB0
    sll v1, a2, 3
    daddu s1, zero, zero
L00426ADC:
    beqz s1, L00426BA4
    nop
    bnel s0, zero, L00426AF8
    lw v1, -0x4D0C(gp)
    b L00426B90
    addiu a0, zero, -0x1
    lw v1, -0x4D0C(gp)
L00426AF8:
    bnel v1, zero, L00426B4C
    lw a0, -0x4D0C(gp)
    lb v1, -0x5344(gp)
    bnez v1, L00426B3C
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
    addiu a2, a2, 0x7810
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L00426B3C:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
    lw a0, -0x4D0C(gp)
L00426B4C:
    beql a0, zero, L00426B90
    addiu a0, zero, -0x1
    lbu v1, 0x0(a0)
    beqz v1, L00426B8C
    nop
    lw a0, 0x4(a0)
    beqz a0, L00426B8C
    nop
    sltu t0, zero, s2
    sltu t1, zero, s3
    daddu a1, s0, zero
    addiu a2, zero, 0x64
    jal func_002C4FC0
    daddu a3, zero, zero
    b L00426B90
    daddu a0, v0, zero
L00426B8C:
    addiu a0, zero, -0x1
L00426B90:
    addiu v1, zero, -0x1
    beq a0, v1, L00426BA4
    nop
    sw a0, 0x4(s1)
    sw s0, 0x0(s1)
L00426BA4:
    ld ra, 0x40(sp)
L00426BA8:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

