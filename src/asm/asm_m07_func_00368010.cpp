/* ASM FALLBACK: C attempts did not reproduce the original (compare operand registers) */
#include "common.h"
extern "C" void func_00368390(void);
extern "C" void func_00420340(void);
extern "C" void func_004204F0(void);
extern "C" void func_00420500(void);
#pragma schedule off
extern "C" asm void func_00368010(void) {
    addiu sp, sp, -0x90
    lui v1, 0x76
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    daddu s7, t0, zero
    sq s5, 0x50(sp)
    daddu s6, a3, zero
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x5FC(v1)
    slt v1, s3, v1
    bnez v1, L00368244
    daddu s2, a2, zero
    lui v1, 0x76
    lw v1, 0x600(v1)
    slt at, v1, s3
    beqz at, L00368078
    nop
    b L00368248
    ld ra, 0x80(sp)
L00368078:
    lui v1, 0x76
    lw v1, 0x614(v1)
    slt v1, s2, v1
    bnez v1, L00368244
    nop
    lui v1, 0x76
    lw v1, 0x618(v1)
    slt at, v1, s2
    beql at, zero, L003680AC
    daddu s1, zero, zero
    b L00368244
    nop
    daddu s1, zero, zero
L003680AC:
    sll s0, s3, 5
    jal func_00420340
    sll s5, s2, 2
    addu v1, v0, s0
    addu v1, v1, s5
    lw v1, 0x34C4(v1)
    bnez v1, L00368244
    nop
    sltiu at, s2, 0x8
    beqz at, L003681B4
    nop
    lui a0, 0x7F
    daddu v1, s5, zero
    addiu a0, a0, -0x4760
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    daddu a0, s4, zero
    daddu a1, s3, zero
    jal func_00368390
    daddu a2, zero, zero
    beqz v0, L003681B4
    nop
    b L003681B4
    daddiu s1, zero, 0x1
    daddu a0, s4, zero
    daddu a1, s3, zero
    jal func_00368390
    addiu a2, zero, 0x1
    beqz v0, L003681B4
    nop
    b L003681B4
    daddiu s1, zero, 0x1
    daddu a0, s4, zero
    daddu a1, s3, zero
    jal func_00368390
    addiu a2, zero, 0x4
    beqz v0, L003681B4
    nop
    b L003681B4
    daddiu s1, zero, 0x1
    jal func_00420340
    nop
    jal func_004204F0
    daddu a0, v0, zero
    jal func_00420340
    andi s4, v0, 0xFF
    jal func_00420500
    daddu a0, v0, zero
    andi a0, s6, 0xFF
    andi v1, s4, 0xFF
    slt at, v1, a0
    bnez at, L003681A4
    andi a1, v0, 0xFF
    andi a0, s7, 0xFF
    andi v1, a1, 0xFF
    slt at, v1, a0
    bnel at, zero, L003681A8
    daddu v1, zero, zero
    b L003681A8
    daddiu v1, zero, 0x1
L003681A4:
    daddu v1, zero, zero
L003681A8:
    beqz v1, L003681B4
    nop
    daddiu s1, zero, 0x1
L003681B4:
    beqz s1, L00368244
    nop
    lui v1, 0x76
    lw v1, 0x5FC(v1)
    slt v1, s3, v1
    bnez v1, L00368244
    nop
    lui v1, 0x76
    lw v1, 0x600(v1)
    slt v1, v1, s3
    bnez v1, L00368244
    nop
    lui v1, 0x76
    lw v1, 0x614(v1)
    slt v1, s2, v1
    bnez v1, L00368244
    nop
    lui v1, 0x76
    lw v1, 0x618(v1)
    slt v1, v1, s2
    bnez v1, L00368244
    nop
    lui v1, 0x76
    lw v1, 0x620(v1)
    slti at, v1, 0x2
    beqz at, L00368244
    nop
    lui v1, 0x76
    lw v1, 0x624(v1)
    blez v1, L00368244
    nop
    jal func_00420340
    addiu s1, zero, 0x1
    addu v1, v0, s0
    addu v1, v1, s5
    sw s1, 0x34C4(v1)
L00368244:
    ld ra, 0x80(sp)
L00368248:
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

