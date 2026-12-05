/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_00236220(void) {
    addiu sp, sp, -0x90
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    beqz s2, L00236788
    daddu s1, a3, zero
    lui at, 0x2000
    sltu at, s2, at
    beqz at, L00236284
    nop
    lui v1, 0x1FFF
    lw a0, 0x4(s4)
    ori v1, v1, 0xFFFF
    subu v1, v1, s2
    sltu at, v1, a0
    beql at, zero, L002362A8
    lw a1, 0x4(s4)
L00236284:
    lui v0, 0x78
    lui a1, 0x7C
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x70F0
    jal func_0067B560
    nop
    lw a1, 0x4(s4)
L002362A8:
    lw v1, 0x0(s4)
    addu a0, a1, s2
    sltu at, v1, a0
    bnel at, zero, L0023653C
    lw s5, 0x0(s4)
    lw v1, 0x8(s4)
    sll a0, a1, 3
    addu s5, v1, a0
    subu v1, s5, s3
    bgez v1, L002362DC
    sra a2, v1, 3
    addiu v1, v1, 0x7
    sra a2, v1, 3
L002362DC:
    sltu at, a2, s2
    beql at, zero, L00236390
    sll a1, s2, 3
    b L0023632C
    daddu a3, s5, zero
L002362F0:
    beql a3, zero, L0023631C
    lw v1, 0x4(s4)
    lw v1, 0x0(s1)
    sw v1, 0x0(a3)
    lw a0, 0x4(s1)
    beqz a0, L00236318
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L00236318:
    lw v1, 0x4(s4)
L0023631C:
    addiu a3, a3, 0x8
    addiu s2, s2, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L0023632C:
    sltu at, a2, s2
    bnez at, L002362F0
    nop
    b L0023637C
    daddu a1, s3, zero
L00236340:
    beql a3, zero, L0023636C
    lw v1, 0x4(s4)
    lw v1, 0x0(a1)
    sw v1, 0x0(a3)
    lw a0, 0x4(a1)
    beqz a0, L00236368
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L00236368:
    lw v1, 0x4(s4)
L0023636C:
    addiu a1, a1, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L0023637C:
    sltu v1, a1, s5
    bnez v1, L00236340
    nop
    b L002364A4
    nop
L00236390:
    daddu a3, s5, zero
    b L002363D8
    subu t0, s5, a1
L0023639C:
    beql a3, zero, L002363C8
    lw v1, 0x4(s4)
    lw v1, 0x0(t0)
    sw v1, 0x0(a3)
    lw a0, 0x4(t0)
    beqz a0, L002363C4
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L002363C4:
    lw v1, 0x4(s4)
L002363C8:
    addiu t0, t0, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L002363D8:
    sltu v1, t0, s5
    bnez v1, L0023639C
    nop
    subu v1, a2, s2
    sll a0, v1, 3
    subu v1, s5, a0
    sltu at, s1, v1
    bnel at, zero, L00236498
    addu s6, s3, a0
    sltu at, s1, s5
    beqz at, L0023640C
    nop
    addu s1, s1, a1
L0023640C:
    addu s6, s3, a0
    b L00236498
    nop
L00236418:
    addiu s5, s5, -0x8
    lw v1, 0x0(s6)
    sw v1, 0x0(s5)
    lw s0, 0x4(s6)
    lw v1, 0x4(s5)
    beq s0, v1, L00236498
    nop
    beql s0, zero, L0023644C
    lw s4, 0x4(s5)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s4, 0x4(s5)
L0023644C:
    beql s4, zero, L00236498
    sw s0, 0x4(s5)
    ld v1, 0x0(s4)
    daddiu v1, v1, -0x1
    bnez v1, L00236494
    sd v1, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v1, 0x8(s4)
    daddiu v1, v1, -0x1
    bnez v1, L00236494
    sd v1, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00236494:
    sw s0, 0x4(s5)
L00236498:
    sltu at, s3, s6
    bnel at, zero, L00236418
    addiu s6, s6, -0x8
L002364A4:
    b L0023652C
    nop
L002364AC:
    sw v1, 0x0(s3)
    lw s0, 0x4(s1)
    lw v1, 0x4(s3)
    beql s0, v1, L00236528
    addiu s3, s3, 0x8
    beql s0, zero, L002364D8
    lw s4, 0x4(s3)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s4, 0x4(s3)
L002364D8:
    beql s4, zero, L00236524
    sw s0, 0x4(s3)
    ld v1, 0x0(s4)
    daddiu v1, v1, -0x1
    bnez v1, L00236520
    sd v1, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v1, 0x8(s4)
    daddiu v1, v1, -0x1
    bnez v1, L00236520
    sd v1, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00236520:
    sw s0, 0x4(s3)
L00236524:
    addiu s3, s3, 0x8
L00236528:
    addiu s2, s2, -0x1
L0023652C:
    bnel s2, zero, L002364AC
    lw v1, 0x0(s1)
    b L0023678C
    ld ra, 0x70(sp)
L0023653C:
    sw zero, 0x80(sp)
    sw zero, 0x84(sp)
    beqz s5, L00236554
    sw zero, 0x88(sp)
    b L0023655C
    lui v0, 0x1FFF
L00236554:
    addiu s5, zero, 0x1
    lui v0, 0x1FFF
L0023655C:
    b L00236578
    ori v0, v0, 0xFFFF
L00236564:
    ori at, at, 0xFFFF
    sltu at, s5, at
    beql at, zero, L00236578
    daddu s5, v0, zero
    sll s5, s5, 1
L00236578:
    sltu at, s5, a0
    bnel at, zero, L00236564
    lui at, 0xFFF
    jal func_000D6BD0
    sll a0, s5, 3
    daddu s0, v0, zero
    bnel s0, zero, L002365BC
    lw v1, 0x4(s4)
    lui v0, 0x78
    lui a1, 0x7C
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x7110
    jal func_0067B560
    nop
    lw v1, 0x4(s4)
L002365BC:
    lw a0, 0x8(s4)
    sw s5, 0x80(sp)
    sll v1, v1, 3
    sw s0, 0x88(sp)
    b L00236610
    addu v1, a0, v1
L002365D4:
    beql s0, zero, L00236600
    lw a1, 0x84(sp)
    lw a1, 0x0(a0)
    sw a1, 0x0(s0)
    lw a2, 0x4(a0)
    beqz a2, L002365FC
    sw a2, 0x4(s0)
    ld a1, 0x0(a2)
    daddiu a1, a1, 0x1
    sd a1, 0x0(a2)
L002365FC:
    lw a1, 0x84(sp)
L00236600:
    addiu a0, a0, 0x8
    addiu s0, s0, 0x8
    addiu a1, a1, 0x1
    sw a1, 0x84(sp)
L00236610:
    sltu a1, a0, s3
    bnez a1, L002365D4
    nop
    b L00236660
    nop
L00236624:
    beql s0, zero, L00236650
    lw a1, 0x84(sp)
    lw a1, 0x0(s1)
    sw a1, 0x0(s0)
    lw a2, 0x4(s1)
    beqz a2, L0023664C
    sw a2, 0x4(s0)
    ld a1, 0x0(a2)
    daddiu a1, a1, 0x1
    sd a1, 0x0(a2)
L0023664C:
    lw a1, 0x84(sp)
L00236650:
    addiu s0, s0, 0x8
    addiu s2, s2, -0x1
    addiu a1, a1, 0x1
    sw a1, 0x84(sp)
L00236660:
    bnez s2, L00236624
    nop
    b L002366B0
    sltu a1, a0, v1
L00236670:
    beql s0, zero, L0023669C
    lw a1, 0x84(sp)
    lw a1, 0x0(a0)
    sw a1, 0x0(s0)
    lw a2, 0x4(a0)
    beqz a2, L00236698
    sw a2, 0x4(s0)
    ld a1, 0x0(a2)
    daddiu a1, a1, 0x1
    sd a1, 0x0(a2)
L00236698:
    lw a1, 0x84(sp)
L0023669C:
    addiu a0, a0, 0x8
    addiu s0, s0, 0x8
    addiu a1, a1, 0x1
    sw a1, 0x84(sp)
    sltu a1, a0, v1
L002366B0:
    bnez a1, L00236670
    nop
    addiu v1, sp, 0x80
    beql v1, s4, L002366F8
    lw v1, 0x84(sp)
    lw a2, 0x80(sp)
    lw v1, 0x0(s4)
    lw a1, 0x88(sp)
    lw a0, 0x84(sp)
    sw v1, 0x80(sp)
    sw a2, 0x0(s4)
    lw v1, 0x8(s4)
    sw v1, 0x88(sp)
    sw a1, 0x8(s4)
    lw v1, 0x4(s4)
    sw a0, 0x4(s4)
    sw v1, 0x84(sp)
    lw v1, 0x84(sp)
L002366F8:
    lw s0, 0x88(sp)
    sll v1, v1, 3
    b L00236768
    addu s2, s0, v1
L00236708:
    beql s2, zero, L0023676C
    sltu at, s0, s2
    addiu v1, s2, 0x4
    beqz v1, L00236768
    nop
    lw s1, 0x4(s2)
    beqz s1, L00236768
    nop
    ld v1, 0x0(s1)
    daddiu v1, v1, -0x1
    bnez v1, L00236768
    sd v1, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v1, 0x8(s1)
    daddiu v1, v1, -0x1
    bnez v1, L00236768
    sd v1, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00236768:
    sltu at, s0, s2
L0023676C:
    bnel at, zero, L00236708
    addiu s2, s2, -0x8
    lw a0, 0x88(sp)
    beqz a0, L00236788
    sw zero, 0x84(sp)
    jal func_000D6BF0
    nop
L00236788:
    ld ra, 0x70(sp)
L0023678C:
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

