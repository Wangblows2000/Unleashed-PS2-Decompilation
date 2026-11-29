/* ASM FALLBACK: inlined std::map/bitset compare with lq/sq bool spills; not attempted in C within deadline */
#include "common.h"
extern "C" void func_001E8710(void);
extern "C" void func_002A76B0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_002A73E0(void) {
    addiu sp, sp, -0xE0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    daddu fp, a1, zero
    sq s6, 0x60(sp)
    addiu v0, fp, 0x4
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, zero, zero
    sq s0, 0x0(sp)
    lw s1, 0x4(a1)
    daddiu s0, zero, 0x1
    sw v0, 0xD0(sp)
    beqz s1, @L002A7534
    sb s0, 0xCF(sp)
    b @L002A752C
    nop
@L002A743C:
    daddu a0, s3, zero
    daddu a1, s5, zero
    jal func_001E8710
    sw s1, 0xD0(sp)
    beql v0, zero, @L002A74FC
    daddu s0, zero, zero
    b @L002A750C
    daddu v1, zero, zero
@L002A745C:
    bnel v0, zero, @L002A7488
    srl v0, s0, 6
    lui v0, 0x78
    lui a1, 0x7C
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x3220
    jal func_0067B560
    nop
    srl v0, s0, 6
@L002A7488:
    andi v1, s0, 0x3F
    sll s6, v0, 3
    addiu v0, zero, 0x1
    dsllv s7, v0, v1
    addu v0, s3, s6
    sltiu v1, s0, 0x80
    ld v0, 0x0(v0)
    and v0, s7, v0
    sltu v0, zero, v0
    bnez v1, @L002A74D4
    sq v0, 0xB0(sp)
    lui v0, 0x78
    lui a1, 0x7C
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x3220
    jal func_0067B560
    nop
@L002A74D4:
    lq v0, 0xB0(sp)
    andi v1, v0, 0xFF
    addu v0, s5, s6
    ld v0, 0x0(v0)
    and v0, s7, v0
    sltu v0, zero, v0
    beql v1, v0, @L002A74FC
    addiu s0, s0, 0x1
    b @L002A750C
    nop
@L002A74FC:
    slti v0, s0, 0x80
    bnel v0, zero, @L002A745C
    sltiu v0, s0, 0x80
    daddu v1, zero, zero
@L002A750C:
    beql v1, zero, @L002A7520
    daddu s2, s1, zero
    lw s1, 0x0(s1)
    b @L002A752C
    daddiu s0, zero, 0x1
@L002A7520:
    daddu s0, zero, zero
    lw s1, 0x4(s1)
    sb zero, 0xCF(sp)
@L002A752C:
    bnel s1, zero, @L002A743C
    addiu s5, s1, 0x10
@L002A7534:
    beql s2, zero, @L002A7618
    lw a1, 0xD0(sp)
    addiu s5, s2, 0x10
    daddu a1, s3, zero
    jal func_001E8710
    daddu a0, s5, zero
    beql v0, zero, @L002A75FC
    daddu s1, zero, zero
    b @L002A760C
    daddu a0, zero, zero
@L002A755C:
    bnel v1, zero, @L002A7588
    srl v1, s1, 6
    lui v0, 0x78
    lui a1, 0x7C
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x3220
    jal func_0067B560
    nop
    srl v1, s1, 6
@L002A7588:
    andi a0, s1, 0x3F
    sll s6, v1, 3
    addiu v1, zero, 0x1
    dsllv s7, v1, a0
    addu v1, s5, s6
    sltiu a0, s1, 0x80
    ld v1, 0x0(v1)
    and v1, s7, v1
    sltu v1, zero, v1
    bnez a0, @L002A75D4
    sq v1, 0xA0(sp)
    lui v0, 0x78
    lui a1, 0x7C
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x3220
    jal func_0067B560
    nop
@L002A75D4:
    lq v1, 0xA0(sp)
    andi a0, v1, 0xFF
    addu v1, s3, s6
    ld v1, 0x0(v1)
    and v1, s7, v1
    sltu v1, zero, v1
    beql a0, v1, @L002A75FC
    addiu s1, s1, 0x1
    b @L002A760C
    nop
@L002A75FC:
    slti v1, s1, 0x80
    bnel v1, zero, @L002A755C
    sltiu v1, s1, 0x80
    daddu a0, zero, zero
@L002A760C:
    beql a0, zero, @L002A763C
    sw s2, 0x0(s4)
    lw a1, 0xD0(sp)
@L002A7618:
    daddu a0, fp, zero
    lbu a3, 0xCF(sp)
    daddu a2, s0, zero
    jal func_002A76B0
    daddu t0, s3, zero
    sw v0, 0x0(s4)
    lbu v1, -0x6B2C(gp)
    b @L002A7644
    sb v1, 0x4(s4)
@L002A763C:
    lbu v1, -0x6B28(gp)
    sb v1, 0x4(s4)
@L002A7644:
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xE0
}
