/* ASM FALLBACK: C attempts did not reproduce the original (argument register choice and branch-likely on call result) */
#include "common.h"
extern "C" void func_00135B70(void);
extern "C" void func_0014D000(void);
extern "C" void func_0014DCF0(void);
extern "C" void func_0014E080(void);
extern "C" void func_0067B428(void);
extern "C" void func_00688688(void);
extern "C" void func_00689188(void);
#pragma schedule off
extern "C" asm void func_0014C440(void) {
    addiu sp, sp, -0x70
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    sq s0, 0x10(sp)
    daddu s1, a3, zero
    swc1 $f20, 0x0(sp)
    lui a2, 0x400
    lw a3, 0x0(a3)
    and v0, a3, a2
    beqz v0, L0014C694
    daddu s0, t0, zero
    lw v1, 0x0(s0)
    and v0, v1, a2
    beql v0, zero, L0014C698
    addiu v0, zero, 0x2B
    lui v0, 0x500
    ori v0, v0, 0x2
    bnel a3, v0, L0014C584
    lui v0, 0x500
    bne v1, v0, L0014C580
    nop
    addiu v0, zero, 0x25
    lw v1, 0x4(s0)
    beq s3, v0, L0014C51C
    lw a1, 0x4(s1)
    addiu v0, zero, 0x2A
    beql s3, v0, L0014C530
    mult s0, a1, v1
    addiu v0, zero, 0x2F
    beq s3, v0, L0014C4F4
    nop
    addiu v0, zero, 0x2D
    beql s3, v0, L0014C530
    subu s0, a1, v1
    addiu v0, zero, 0x2B
    beql s3, v0, L0014C530
    addu s0, a1, v1
    b L0014C52C
    lui v0, 0xDEAD
L0014C4F4:
    bnel v1, zero, L0014C510
    div a1, v1
    lui a1, 0x7B
    jal func_00135B70
    addiu a1, a1, -0x3F90
    b L0014C73C
    daddu v0, zero, zero
L0014C510:
    mflo s0
    b L0014C534
    lw v1, 0x0(s2)
L0014C51C:
    div a1, v1
    mfhi s0
    b L0014C530
    nop
L0014C52C:
    ori s0, v0, 0xBEEF
L0014C530:
    lw v1, 0x0(s2)
L0014C534:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014C570
    lui v0, 0x500
    lw v1, 0x4(s2)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014C56C
    sw v0, 0x4(v1)
    lw a0, 0x4(s2)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014C56C:
    lui v0, 0x500
L0014C570:
    sw s0, 0x4(s2)
    ori v0, v0, 0x2
    b L0014C738
    sw v0, 0x0(s2)
L0014C580:
    lui v0, 0x500
L0014C584:
    ori v0, v0, 0x2
    bnel a3, v0, L0014C598
    lwc1 $f12, 0x4(s1)
    lwc1 $f0, 0x4(s1)
    cvt.s.w $f12, $f0
L0014C598:
    lui v0, 0x500
    ori v0, v0, 0x2
    bnel v1, v0, L0014C5B0
    lwc1 $f20, 0x4(s0)
    lwc1 $f0, 0x4(s0)
    cvt.s.w $f20, $f0
L0014C5B0:
    addiu v0, zero, 0x25
    beq s3, v0, L0014C610
    nop
    addiu v0, zero, 0x2A
    beql s3, v0, L0014C644
    mul.s $f20, $f12, $f20
    addiu v0, zero, 0x2F
    beq s3, v0, L0014C5F4
    nop
    addiu v0, zero, 0x2D
    beql s3, v0, L0014C644
    sub.s $f20, $f12, $f20
    addiu v0, zero, 0x2B
    beql s3, v0, L0014C644
    add.s $f20, $f12, $f20
    b L0014C640
    lui v0, 0x4170
L0014C5F4:
    nop
    nop
    div.s $f20, $f12, $f20
    nop
    nop
    b L0014C644
    nop
L0014C610:
    jal func_00688688
    nop
    mov.s $f12, $f20
    jal func_00688688
    daddu s0, v0, zero
    daddu a0, s0, zero
    jal func_0067B428
    daddu a1, v0, zero
    jal func_00689188
    daddu a0, v0, zero
    b L0014C644
    mov.s $f20, $f0
L0014C640:
    mtc1 v0, $f20
L0014C644:
    lw v1, 0x0(s2)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014C684
    lui v0, 0x500
    lw v1, 0x4(s2)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014C680
    sw v0, 0x4(v1)
    lw a0, 0x4(s2)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014C680:
    lui v0, 0x500
L0014C684:
    swc1 $f20, 0x4(s2)
    ori v0, v0, 0x4
    b L0014C738
    sw v0, 0x0(s2)
L0014C694:
    addiu v0, zero, 0x2B
L0014C698:
    bnel s3, v0, L0014C6E4
    daddu t0, s2, zero
    lui v0, 0x800
    ori v1, v0, 0x10
    beql a3, v1, L0014C6C0
    daddu a0, s4, zero
    lw v0, 0x0(s0)
    bne v0, v1, L0014C6E0
    nop
    daddu a0, s4, zero
L0014C6C0:
    daddu a1, s1, zero
    daddu a2, s0, zero
    jal func_0014DCF0
    daddu a3, s2, zero
    bnel v0, zero, L0014C73C
    addiu v0, zero, 0x1
    b L0014C73C
    daddu v0, zero, zero
L0014C6E0:
    daddu t0, s2, zero
L0014C6E4:
    daddu a0, s4, zero
    daddu a1, s3, zero
    daddu a2, s1, zero
    jal func_0014D000
    daddu a3, s0, zero
    bnez v0, L0014C738
    nop
    jal func_0014E080
    daddu a0, s1, zero
    daddu a0, s0, zero
    jal func_0014E080
    daddu s0, v0, zero
    lui a1, 0x7B
    daddu a0, s4, zero
    daddu a2, s3, zero
    daddu a3, s0, zero
    daddu t0, v0, zero
    jal func_00135B70
    addiu a1, a1, -0x3F70
    b L0014C73C
    daddu v0, zero, zero
L0014C738:
    addiu v0, zero, 0x1
L0014C73C:
    ld ra, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

