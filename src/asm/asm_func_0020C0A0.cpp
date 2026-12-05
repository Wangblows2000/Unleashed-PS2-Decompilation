/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_000DB420(void);
extern "C" void func_001F9760(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_0020C0A0(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    daddu s3, a2, zero
    sq s1, 0x10(sp)
    daddu s2, a3, zero
    beqz s3, L0020C590
    sq s0, 0x0(sp)
    lui at, 0x555
    ori at, at, 0x5556
    sltu at, s3, at
    beqz at, L0020C110
    nop
    lui v1, 0x555
    lw a0, 0x4(s5)
    ori v1, v1, 0x5555
    subu v1, v1, s3
    sltu at, v1, a0
    beql at, zero, L0020C134
    lw a1, 0x4(s5)
L0020C110:
    lui v0, 0x78
    lui a1, 0x7C
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x4BF0
    jal func_0067B560
    nop
    lw a1, 0x4(s5)
L0020C134:
    lw v1, 0x0(s5)
    addu a0, a1, s3
    sltu at, v1, a0
    bnel at, zero, L0020C354
    lw s0, 0x0(s5)
    sll v1, a1, 1
    lw a0, 0x8(s5)
    addu a1, v1, a1
    sll a1, a1, 4
    addiu v1, zero, 0x30
    addu s0, a0, a1
    subu a0, s0, s4
    div a0, v1
    mflo s7
    sltu at, s7, s3
    beql at, zero, L0020C230
    sll v1, s3, 1
    b L0020C1C4
    daddu s1, s0, zero
L0020C180:
    beql s1, zero, L0020C1B4
    lw v1, 0x4(s5)
    lw v1, 0x0(s2)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x10
    addiu a1, s2, 0x10
    sw v1, 0x0(s1)
    jal func_001F9760
    sw v0, 0x1C(s1)
    lwc1 $f0, 0x20(s2)
    swc1 $f0, 0x20(s1)
    lw v1, 0x4(s5)
L0020C1B4:
    addiu s1, s1, 0x30
    addiu s3, s3, -0x1
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L0020C1C4:
    sltu at, s7, s3
    bnez at, L0020C180
    nop
    b L0020C21C
    daddu s6, s4, zero
L0020C1D8:
    beql s1, zero, L0020C20C
    lw v1, 0x4(s5)
    lw v1, 0x0(s6)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x10
    addiu a1, s6, 0x10
    sw v1, 0x0(s1)
    jal func_001F9760
    sw v0, 0x1C(s1)
    lwc1 $f0, 0x20(s6)
    swc1 $f0, 0x20(s1)
    lw v1, 0x4(s5)
L0020C20C:
    addiu s6, s6, 0x30
    addiu s1, s1, 0x30
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L0020C21C:
    sltu v1, s6, s0
    bnez v1, L0020C1D8
    nop
    b L0020C30C
    nop
L0020C230:
    daddu s1, s0, zero
    addu v1, v1, s3
    sll fp, v1, 4
    b L0020C288
    subu s6, s0, fp
L0020C244:
    beql s1, zero, L0020C278
    lw v1, 0x4(s5)
    lw v1, 0x0(s6)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x10
    addiu a1, s6, 0x10
    sw v1, 0x0(s1)
    jal func_001F9760
    sw v0, 0x1C(s1)
    lwc1 $f0, 0x20(s6)
    swc1 $f0, 0x20(s1)
    lw v1, 0x4(s5)
L0020C278:
    addiu s6, s6, 0x30
    addiu s1, s1, 0x30
    addiu v1, v1, 0x1
    sw v1, 0x4(s5)
L0020C288:
    sltu v1, s6, s0
    bnez v1, L0020C244
    nop
    subu a0, s7, s3
    sll v1, a0, 1
    addu v1, v1, a0
    sll a0, v1, 4
    subu v1, s0, a0
    sltu at, s2, v1
    bnel at, zero, L0020C300
    addu s1, s4, a0
    sltu at, s2, s0
    beqz at, L0020C2C4
    nop
    addu s2, s2, fp
L0020C2C4:
    addu s1, s4, a0
    b L0020C300
    nop
L0020C2D0:
    addiu s0, s0, -0x30
    lw v0, 0x0(s1)
    addiu a0, sp, 0xB0
    addiu a1, s0, 0x10
    addiu a2, s1, 0x10
    jal func_000DB420
    sw v0, 0x0(s0)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xBC(sp)
    lwc1 $f0, 0x20(s1)
    swc1 $f0, 0x20(s0)
L0020C300:
    sltu at, s4, s1
    bnel at, zero, L0020C2D0
    addiu s1, s1, -0x30
L0020C30C:
    b L0020C344
    nop
L0020C314:
    addiu a0, sp, 0xA0
    addiu a1, s4, 0x10
    addiu a2, s2, 0x10
    jal func_000DB420
    sw v0, 0x0(s4)
    lui v1, 0x85
    addiu s3, s3, -0x1
    addiu v1, v1, -0x5D40
    sw v1, 0xAC(sp)
    lwc1 $f0, 0x20(s2)
    swc1 $f0, 0x20(s4)
    addiu s4, s4, 0x30
L0020C344:
    bnel s3, zero, L0020C314
    lw v0, 0x0(s2)
    b L0020C594
    ld ra, 0x90(sp)
L0020C354:
    sw zero, 0xC0(sp)
    sw zero, 0xC4(sp)
    beqz s0, L0020C36C
    sw zero, 0xC8(sp)
    b L0020C374
    lui v0, 0x555
L0020C36C:
    addiu s0, zero, 0x1
    lui v0, 0x555
L0020C374:
    b L0020C390
    ori v0, v0, 0x5555
L0020C37C:
    ori at, at, 0xAAAA
    sltu at, s0, at
    beql at, zero, L0020C390
    daddu s0, v0, zero
    sll s0, s0, 1
L0020C390:
    sltu at, s0, a0
    bnel at, zero, L0020C37C
    lui at, 0x2AA
    sll v0, s0, 1
    addu v0, v0, s0
    jal func_000D6BD0
    sll a0, v0, 4
    daddu s1, v0, zero
    bnel s1, zero, L0020C3DC
    lw a0, 0x4(s5)
    lui v0, 0x78
    lui a1, 0x7C
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x4C10
    jal func_0067B560
    nop
    lw a0, 0x4(s5)
L0020C3DC:
    sw s0, 0xC0(sp)
    lw s0, 0x8(s5)
    sll v1, a0, 1
    sw s1, 0xC8(sp)
    addu v1, v1, a0
    sll v1, v1, 4
    b L0020C440
    addu s6, s0, v1
L0020C3FC:
    beql s1, zero, L0020C430
    lw v1, 0xC4(sp)
    lw v1, 0x0(s0)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x10
    addiu a1, s0, 0x10
    sw v1, 0x0(s1)
    jal func_001F9760
    sw v0, 0x1C(s1)
    lwc1 $f0, 0x20(s0)
    swc1 $f0, 0x20(s1)
    lw v1, 0xC4(sp)
L0020C430:
    addiu s0, s0, 0x30
    addiu s1, s1, 0x30
    addiu v1, v1, 0x1
    sw v1, 0xC4(sp)
L0020C440:
    sltu v1, s0, s4
    bnez v1, L0020C3FC
    nop
    b L0020C498
    nop
L0020C454:
    beql s1, zero, L0020C488
    lw v1, 0xC4(sp)
    lw v1, 0x0(s2)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x10
    addiu a1, s2, 0x10
    sw v1, 0x0(s1)
    jal func_001F9760
    sw v0, 0x1C(s1)
    lwc1 $f0, 0x20(s2)
    swc1 $f0, 0x20(s1)
    lw v1, 0xC4(sp)
L0020C488:
    addiu s1, s1, 0x30
    addiu s3, s3, -0x1
    addiu v1, v1, 0x1
    sw v1, 0xC4(sp)
L0020C498:
    bnez s3, L0020C454
    nop
    b L0020C4F0
    sltu v1, s0, s6
L0020C4A8:
    beql s1, zero, L0020C4DC
    lw v1, 0xC4(sp)
    lw v1, 0x0(s0)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, s1, 0x10
    addiu a1, s0, 0x10
    sw v1, 0x0(s1)
    jal func_001F9760
    sw v0, 0x1C(s1)
    lwc1 $f0, 0x20(s0)
    swc1 $f0, 0x20(s1)
    lw v1, 0xC4(sp)
L0020C4DC:
    addiu s0, s0, 0x30
    addiu s1, s1, 0x30
    addiu v1, v1, 0x1
    sw v1, 0xC4(sp)
    sltu v1, s0, s6
L0020C4F0:
    bnez v1, L0020C4A8
    nop
    addiu v1, sp, 0xC0
    beql v1, s5, L0020C538
    lw a1, 0xC4(sp)
    lw a2, 0xC0(sp)
    lw v1, 0x0(s5)
    lw a1, 0xC8(sp)
    lw a0, 0xC4(sp)
    sw v1, 0xC0(sp)
    sw a2, 0x0(s5)
    lw v1, 0x8(s5)
    sw v1, 0xC8(sp)
    sw a1, 0x8(s5)
    lw v1, 0x4(s5)
    sw a0, 0x4(s5)
    sw v1, 0xC4(sp)
    lw a1, 0xC4(sp)
L0020C538:
    lui v1, 0x85
    lw a2, 0xC8(sp)
    addiu v1, v1, -0x5D40
    sll a0, a1, 1
    addu a0, a0, a1
    sll a0, a0, 4
    b L0020C570
    addu a1, a2, a0
L0020C558:
    beql a1, zero, L0020C574
    sltu at, a2, a1
    addiu a0, a1, 0x10
    beqz a0, L0020C570
    nop
    sw v1, 0x1C(a1)
L0020C570:
    sltu at, a2, a1
L0020C574:
    bnel at, zero, L0020C558
    addiu a1, a1, -0x30
    lw a0, 0xC8(sp)
    beqz a0, L0020C590
    sw zero, 0xC4(sp)
    jal func_000D6BF0
    nop
L0020C590:
    ld ra, 0x90(sp)
L0020C594:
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
    addiu sp, sp, 0xD0
}
#pragma schedule on

