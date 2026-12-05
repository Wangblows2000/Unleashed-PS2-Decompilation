/* ASM FALLBACK: same shape as 0x002FEA20; 11 C attempts on that shape did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_002FCC20(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_002FFEE0(void) {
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
    beqz s2, L003003B8
    daddu s1, a3, zero
    lui at, 0x2000
    sltu at, s2, at
    beqz at, L002FFF44
    nop
    lui v1, 0x1FFF
    lw a0, 0x4(s4)
    ori v1, v1, 0xFFFF
    subu v1, v1, s2
    sltu at, v1, a0
    beql at, zero, L002FFF68
    lw a1, 0x4(s4)
L002FFF44:
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x2220
    jal func_0067B560
    nop
    lw a1, 0x4(s4)
L002FFF68:
    lw v1, 0x0(s4)
    addu a0, a1, s2
    sltu at, v1, a0
    bnel at, zero, L003001FC
    sw zero, 0x80(sp)
    lw v1, 0x8(s4)
    sll a0, a1, 3
    addu s5, v1, a0
    subu v1, s5, s3
    bgez v1, L002FFF9C
    sra a2, v1, 3
    addiu v1, v1, 0x7
    sra a2, v1, 3
L002FFF9C:
    sltu at, a2, s2
    beql at, zero, L00300050
    sll a1, s2, 3
    b L002FFFEC
    daddu a3, s5, zero
L002FFFB0:
    beql a3, zero, L002FFFDC
    lw v1, 0x4(s4)
    lw v1, 0x0(s1)
    sw v1, 0x0(a3)
    lw a0, 0x4(s1)
    beqz a0, L002FFFD8
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L002FFFD8:
    lw v1, 0x4(s4)
L002FFFDC:
    addiu a3, a3, 0x8
    addiu s2, s2, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L002FFFEC:
    sltu at, a2, s2
    bnez at, L002FFFB0
    nop
    b L0030003C
    daddu a1, s3, zero
L00300000:
    beql a3, zero, L0030002C
    lw v1, 0x4(s4)
    lw v1, 0x0(a1)
    sw v1, 0x0(a3)
    lw a0, 0x4(a1)
    beqz a0, L00300028
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L00300028:
    lw v1, 0x4(s4)
L0030002C:
    addiu a1, a1, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L0030003C:
    sltu v1, a1, s5
    bnez v1, L00300000
    nop
    b L00300164
    nop
L00300050:
    daddu a3, s5, zero
    b L00300098
    subu t0, s5, a1
L0030005C:
    beql a3, zero, L00300088
    lw v1, 0x4(s4)
    lw v1, 0x0(t0)
    sw v1, 0x0(a3)
    lw a0, 0x4(t0)
    beqz a0, L00300084
    sw a0, 0x4(a3)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L00300084:
    lw v1, 0x4(s4)
L00300088:
    addiu t0, t0, 0x8
    addiu a3, a3, 0x8
    addiu v1, v1, 0x1
    sw v1, 0x4(s4)
L00300098:
    sltu v1, t0, s5
    bnez v1, L0030005C
    nop
    subu v1, a2, s2
    sll a0, v1, 3
    subu v1, s5, a0
    sltu at, s1, v1
    bnel at, zero, L00300158
    addu s6, s3, a0
    sltu at, s1, s5
    beqz at, L003000CC
    nop
    addu s1, s1, a1
L003000CC:
    addu s6, s3, a0
    b L00300158
    nop
L003000D8:
    addiu s5, s5, -0x8
    lw v1, 0x0(s6)
    sw v1, 0x0(s5)
    lw s0, 0x4(s6)
    lw v1, 0x4(s5)
    beq s0, v1, L00300158
    nop
    beql s0, zero, L0030010C
    lw s4, 0x4(s5)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s4, 0x4(s5)
L0030010C:
    beql s4, zero, L00300158
    sw s0, 0x4(s5)
    ld v1, 0x0(s4)
    daddiu v1, v1, -0x1
    bnez v1, L00300154
    sd v1, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v1, 0x8(s4)
    daddiu v1, v1, -0x1
    bnez v1, L00300154
    sd v1, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L00300154:
    sw s0, 0x4(s5)
L00300158:
    sltu at, s3, s6
    bnel at, zero, L003000D8
    addiu s6, s6, -0x8
L00300164:
    b L003001EC
    nop
L0030016C:
    sw v1, 0x0(s3)
    lw s0, 0x4(s1)
    lw v1, 0x4(s3)
    beql s0, v1, L003001E8
    addiu s3, s3, 0x8
    beql s0, zero, L00300198
    lw s4, 0x4(s3)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s4, 0x4(s3)
L00300198:
    beql s4, zero, L003001E4
    sw s0, 0x4(s3)
    ld v1, 0x0(s4)
    daddiu v1, v1, -0x1
    bnez v1, L003001E0
    sd v1, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v1, 0x8(s4)
    daddiu v1, v1, -0x1
    bnez v1, L003001E0
    sd v1, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L003001E0:
    sw s0, 0x4(s3)
L003001E4:
    addiu s3, s3, 0x8
L003001E8:
    addiu s2, s2, -0x1
L003001EC:
    bnel s2, zero, L0030016C
    lw v1, 0x0(s1)
    b L003003BC
    ld ra, 0x70(sp)
L003001FC:
    sw zero, 0x84(sp)
    sw zero, 0x88(sp)
    lw s5, 0x0(s4)
    beql s5, zero, L00300210
    addiu s5, zero, 0x1
L00300210:
    lui v0, 0x1FFF
    b L00300230
    ori v0, v0, 0xFFFF
L0030021C:
    ori at, at, 0xFFFF
    sltu at, s5, at
    beql at, zero, L00300230
    daddu s5, v0, zero
    sll s5, s5, 1
L00300230:
    sltu at, s5, a0
    bnel at, zero, L0030021C
    lui at, 0xFFF
    jal func_000D6BD0
    sll a0, s5, 3
    daddu s0, v0, zero
    bnel s0, zero, L00300274
    sw s5, 0x80(sp)
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x2240
    jal func_0067B560
    nop
    sw s5, 0x80(sp)
L00300274:
    sw s0, 0x88(sp)
    lw v0, 0x4(s4)
    lw v1, 0x8(s4)
    sll v0, v0, 3
    b L003002C8
    addu v0, v1, v0
L0030028C:
    beql s0, zero, L003002B8
    lw a0, 0x84(sp)
    lw a0, 0x0(v1)
    sw a0, 0x0(s0)
    lw a1, 0x4(v1)
    beqz a1, L003002B4
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L003002B4:
    lw a0, 0x84(sp)
L003002B8:
    addiu v1, v1, 0x8
    addiu s0, s0, 0x8
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
L003002C8:
    sltu a0, v1, s3
    bnez a0, L0030028C
    nop
    b L00300318
    nop
L003002DC:
    beql s0, zero, L00300308
    lw a0, 0x84(sp)
    lw a0, 0x0(s1)
    sw a0, 0x0(s0)
    lw a1, 0x4(s1)
    beqz a1, L00300304
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L00300304:
    lw a0, 0x84(sp)
L00300308:
    addiu s0, s0, 0x8
    addiu s2, s2, -0x1
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
L00300318:
    bnez s2, L003002DC
    nop
    b L00300368
    sltu a0, v1, v0
L00300328:
    beql s0, zero, L00300354
    lw a0, 0x84(sp)
    lw a0, 0x0(v1)
    sw a0, 0x0(s0)
    lw a1, 0x4(v1)
    beqz a1, L00300350
    sw a1, 0x4(s0)
    ld a0, 0x0(a1)
    daddiu a0, a0, 0x1
    sd a0, 0x0(a1)
L00300350:
    lw a0, 0x84(sp)
L00300354:
    addiu v1, v1, 0x8
    addiu s0, s0, 0x8
    addiu a0, a0, 0x1
    sw a0, 0x84(sp)
    sltu a0, v1, v0
L00300368:
    bnez a0, L00300328
    nop
    addiu v0, sp, 0x80
    beql v0, s4, L003003B0
    addiu a0, sp, 0x80
    lw v1, 0x80(sp)
    lw v0, 0x0(s4)
    sw v0, 0x80(sp)
    sw v1, 0x0(s4)
    lw v1, 0x88(sp)
    lw v0, 0x8(s4)
    sw v0, 0x88(sp)
    sw v1, 0x8(s4)
    lw v1, 0x84(sp)
    lw v0, 0x4(s4)
    sw v0, 0x84(sp)
    sw v1, 0x4(s4)
    addiu a0, sp, 0x80
L003003B0:
    jal func_002FCC20
    addiu a1, zero, -0x1
L003003B8:
    ld ra, 0x70(sp)
L003003BC:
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

