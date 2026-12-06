/* ASM FALLBACK: MSL runtime with fp frame; sp/fp restore not reproducible from game-code C flags */
#include "common.h"
extern "C" void func_0053B540(void);
#pragma schedule off
extern "C" asm void __dynamic_cast(void) {
    addiu sp, sp, -0x30
    sd ra, 0x10(sp)
    sq fp, 0x0(sp)
    bnez a0, L0053995C
    addu fp, sp, zero
    b L00539B68
    daddu v0, zero, zero
L0053995C:
    dsll32 v0, a1, 0
    dsra32 v0, v0, 0
    addu v0, a0, v0
    lw v0, 0x0(v0)
    lw t1, 0x0(v0)
    beqz t1, L00539B38
    nop
    lw a1, 0x4(v0)
    beqz a2, L00539B68
    addu v0, a0, a1
    lw v1, 0x0(a2)
    lw t3, 0x0(t1)
    daddu t2, v1, zero
L00539990:
    lb a0, 0x0(t2)
    lb a2, 0x0(t3)
    beq a2, a0, L005399A8
    addiu t2, t2, 0x1
    b L005399B4
    daddu a0, zero, zero
L005399A8:
    bnez a2, L00539990
    addiu t3, t3, 0x1
    addiu a0, zero, 0x1
L005399B4:
    beql a0, zero, L005399C8
    lw t5, 0x4(t1)
    b L00539B6C
    addu sp, fp, zero
    lw t5, 0x4(t1)
L005399C8:
    beqz t5, L00539B38
    nop
    lw a2, 0x0(t5)
    beqz a2, L00539B38
    nop
    dsll32 t2, a1, 0
    addiu t1, zero, 0x1
    dsra32 t2, t2, 0
    lui t4, 0x8000
    lw t3, 0x4(t5)
L005399F0:
    and a0, t3, t4
    beqz a0, L00539AE8
    nop
    dsll32 a0, t3, 1
    dsrl32 a0, a0, 1
    dsll32 a0, a0, 0
    dsra32 a0, a0, 0
    daddu a0, t2, a0
    bnez a0, L00539AD0
    lw t3, 0x8(t5)
    lw t7, 0x0(a2)
    daddu t6, v1, zero
L00539A20:
    lb a0, 0x0(t6)
    lb a2, 0x0(t7)
    beq a2, a0, L00539A38
    addiu t6, t6, 0x1
    b L00539A48
    daddu a0, zero, zero
L00539A38:
    bnez a2, L00539A20
    addiu t7, t7, 0x1
    daddu a0, t1, zero
    nop
L00539A48:
    beql a0, zero, L00539AD4
    addiu a0, t3, -0x1
    addiu t6, t5, 0xC
    blez t3, L00539B38
    daddu t5, zero, zero
    addiu a0, zero, 0x1
L00539A60:
    lw t1, 0x4(t6)
    addu v1, a1, t1
    bnel v1, zero, L00539ABC
    addiu t5, t5, 0x1
    lw v1, 0x0(t6)
    lw t2, 0x0(a3)
    lw t4, 0x0(v1)
    nop
L00539A80:
    lb v1, 0x0(t2)
    lb a2, 0x0(t4)
    beq a2, v1, L00539A98
    addiu t2, t2, 0x1
    b L00539AA8
    daddu v1, zero, zero
L00539A98:
    bnez a2, L00539A80
    addiu t4, t4, 0x1
    daddu v1, a0, zero
    nop
L00539AA8:
    beqz v1, L00539AB8
    nop
    b L00539B68
    addu v0, v0, t1
L00539AB8:
    addiu t5, t5, 0x1
L00539ABC:
    slt v1, t5, t3
    bnez v1, L00539A60
    addiu t6, t6, 0x8
    b L00539B38
    nop
L00539AD0:
    addiu a0, t3, -0x1
L00539AD4:
    addiu a2, t5, 0xC
    sll a0, a0, 3
    b L00539B28
    addu t5, a2, a0
    nop
L00539AE8:
    lw t7, 0x0(a2)
    daddu t6, v1, zero
L00539AF0:
    lb a0, 0x0(t6)
    lb a2, 0x0(t7)
    beq a2, a0, L00539B08
    addiu t6, t6, 0x1
    b L00539B18
    daddu a0, zero, zero
L00539B08:
    bnez a2, L00539AF0
    addiu t7, t7, 0x1
    daddu a0, t1, zero
    nop
L00539B18:
    beql a0, zero, L00539B2C
    addiu t5, t5, 0x8
    b L00539B68
    addu v0, v0, t3
L00539B28:
    addiu t5, t5, 0x8
L00539B2C:
    lw a2, 0x0(t5)
    bnel a2, zero, L005399F0
    lw t3, 0x4(t5)
L00539B38:
    beql t0, zero, L00539B68
    daddu v0, zero, zero
    lui v0, 0x85
    lui a0, 0x81
    addiu v0, v0, -0x4BC0
    lui a2, 0x16
    addiu a0, a0, 0x7EB0
    sw v0, 0x2C(fp)
    addiu a1, fp, 0x2C
    jal func_0053B540
    addiu a2, a2, 0x7720
    daddu v0, zero, zero
L00539B68:
    addu sp, fp, zero
L00539B6C:
    ld ra, 0x10(sp)
    lq fp, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on
/* __dynamic_cast was func_00539940 (address 0x00539940); evidence: analysis/naming/names.csv */
