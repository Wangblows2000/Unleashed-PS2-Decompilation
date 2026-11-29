/* ASM FALLBACK: frame-pointer (fp) prologue/epilogue from a throwing runtime path; not producible with exceptions off */
#include "common.h"
extern "C" u8 D_0076C580[];
extern "C" void func_0053B540();
#pragma schedule off
extern "C" asm void func_00539B80(void) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq fp, 0x20(sp)
    sq s1, 0x10(sp)
    addu fp, sp, zero
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    bnez s1, L_00539BC8
    daddu s0, a1, zero
    lui v0, 0x86
    lui a0, 0x81
    addiu v0, v0, -0x2990
    lui a2, 0x54
    addiu a0, a0, 0x7EE0
    sw v0, 0x4C(fp)
    addiu a1, fp, 0x4C
    jal func_0053B540
    addiu a2, a2, -0x63F0
L_00539BC8:
    dsll32 v0, s0, 0
    dsra32 v0, v0, 0
    addu v0, s1, v0
    lw v0, 0x0(v0)
    lw v0, 0x0(v0)
    bnez v0, L_00539BEC
    nop
    la v0, D_0076C580
L_00539BEC:
    addu sp, fp, zero
    ld ra, 0x30(sp)
    lq fp, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
