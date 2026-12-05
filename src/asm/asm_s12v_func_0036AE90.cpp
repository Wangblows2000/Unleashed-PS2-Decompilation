/* ASM FALLBACK: 5 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0010CF30(void);
extern "C" void func_0036B9F0(void);
extern "C" void func_0036BA90(void);
extern "C" void func_0036BAA0(void);
extern "C" void func_0036CAC0(void);
#pragma schedule off
extern "C" asm void func_0036AE90(void) {
    addiu sp, sp, -0x350
    lui v0, 0x76
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    lw a1, 0x62C(v0)
    slt t0, s2, a1
    bnez t0, L0036AED8
    daddu s1, a2, zero
    lui v0, 0x76
    lw a0, 0x630(v0)
    slt at, a0, s2
    beql at, zero, L0036AEE0
    lui v0, 0x76
L0036AED8:
    b L0036B394
    addiu v0, zero, 0x1
L0036AEE0:
    lw v1, 0x53C(v0)
    slt a2, s1, v1
    bnel a2, zero, L0036B394
    addiu v0, zero, 0x1
    lui v0, 0x76
    lw v0, 0x540(v0)
    slt at, v0, s1
    beqz at, L0036AF10
    nop
    addiu v0, zero, 0x1
    b L0036B394
    nop
L0036AF10:
    bnel t0, zero, L0036AF90
    daddiu s0, zero, 0x1
    slt at, a0, s2
    beqz at, L0036AF30
    nop
    daddiu s0, zero, 0x1
    b L0036AF90
    nop
L0036AF30:
    bnel a2, zero, L0036AF90
    daddiu s0, zero, 0x1
    slt at, v0, s1
    beql at, zero, L0036AF50
    lui t3, 0x76
    daddiu s0, zero, 0x1
    b L0036AF90
    nop
L0036AF50:
    addiu t2, sp, 0x2D0
    addiu t3, t3, 0x720
    addiu t1, zero, 0x20
L0036AF5C:
    lh t0, 0x0(t3)
    addiu t1, t1, -0x1
    lh a2, 0x2(t3)
    sh t0, 0x0(t2)
    sh a2, 0x2(t2)
    addiu t3, t3, 0x4
    bgtz t1, L0036AF5C
    addiu t2, t2, 0x4
    sll t0, s2, 4
    sll a2, s1, 3
    addu t0, t0, sp
    addu a2, a2, t0
    lhu s0, 0x2D0(a2)
L0036AF90:
    andi a2, a3, 0xFFFF
    bnel a2, zero, L0036B0FC
    daddu a0, s3, zero
    slt a2, s2, a1
    bnel a2, zero, L0036B020
    daddiu a3, zero, 0x1
    slt at, a0, s2
    beql at, zero, L0036AFC0
    slt a2, s1, v1
    daddiu a3, zero, 0x1
    b L0036B020
    nop
L0036AFC0:
    bnel a2, zero, L0036B020
    daddiu a3, zero, 0x1
    slt at, v0, s1
    beql at, zero, L0036AFE0
    lui t2, 0x76
    daddiu a3, zero, 0x1
    b L0036B020
    nop
L0036AFE0:
    addiu t1, sp, 0x250
    addiu t2, t2, 0x720
    addiu t0, zero, 0x20
L0036AFEC:
    lh a3, 0x0(t2)
    addiu t0, t0, -0x1
    lh a2, 0x2(t2)
    sh a3, 0x0(t1)
    sh a2, 0x2(t1)
    addiu t2, t2, 0x4
    bgtz t0, L0036AFEC
    addiu t1, t1, 0x4
    sll a3, s2, 4
    sll a2, s1, 3
    addu a3, a3, sp
    addu a2, a2, a3
    lhu a3, 0x254(a2)
L0036B020:
    slt a1, s2, a1
    bnel a1, zero, L0036B0A4
    daddiu v0, zero, 0x1
    slt at, a0, s2
    beql at, zero, L0036B044
    slt v1, s1, v1
    daddiu v0, zero, 0x1
    b L0036B0A4
    nop
L0036B044:
    bnel v1, zero, L0036B0A4
    daddiu v0, zero, 0x1
    slt at, v0, s1
    beql at, zero, L0036B064
    lui a2, 0x76
    daddiu v0, zero, 0x1
    b L0036B0A4
    nop
L0036B064:
    addiu a1, sp, 0x1D0
    addiu a2, a2, 0x720
    addiu a0, zero, 0x20
L0036B070:
    lh v1, 0x0(a2)
    addiu a0, a0, -0x1
    lh v0, 0x2(a2)
    sh v1, 0x0(a1)
    sh v0, 0x2(a1)
    addiu a2, a2, 0x4
    bgtz a0, L0036B070
    addiu a1, a1, 0x4
    sll v1, s2, 4
    sll v0, s1, 3
    addu v1, v1, sp
    addu v0, v0, v1
    lhu v0, 0x1D6(v0)
L0036B0A4:
    andi s2, a3, 0xFFFF
    b L0036B0D8
    andi s1, v0, 0xFFFF
L0036B0B0:
    jal func_0036CAC0
    daddu a1, s2, zero
    addiu a1, zero, 0x1
    bnel v0, a1, L0036B0D4
    addiu v0, s2, 0x1
    jal func_0036BA90
    daddu a0, s3, zero
    b L0036B394
    daddu v0, s2, zero
L0036B0D4:
    andi s2, v0, 0xFFFF
L0036B0D8:
    andi v0, s2, 0xFFFF
    slt at, s1, v0
    beql at, zero, L0036B0B0
    daddu a0, s3, zero
    daddu a0, s3, zero
    jal func_0036BA90
    daddu a1, zero, zero
    b L0036B394
    daddu v0, s0, zero
L0036B0FC:
    jal func_0036B9F0
    nop
    addiu v1, zero, 0x2
    bnel v0, v1, L0036B394
    addiu v0, zero, 0x6D
    jal func_0036BAA0
    daddu a0, s3, zero
    beql v0, zero, L0036B2A4
    lui v0, 0x88
    lui v0, 0x76
    lw a3, 0x62C(v0)
    slt v0, s2, a3
    bnel v0, zero, L0036B1C4
    daddiu t0, zero, 0x1
    lui v0, 0x76
    lw v0, 0x630(v0)
    slt at, v0, s2
    beql at, zero, L0036B154
    lui v0, 0x76
    daddiu t0, zero, 0x1
    b L0036B1C4
    nop
L0036B154:
    lw v0, 0x53C(v0)
    slt v0, s1, v0
    bnel v0, zero, L0036B1C4
    daddiu t0, zero, 0x1
    lui v0, 0x76
    lw v0, 0x540(v0)
    slt at, v0, s1
    beql at, zero, L0036B184
    lui a2, 0x76
    daddiu t0, zero, 0x1
    b L0036B1C4
    nop
L0036B184:
    addiu a1, sp, 0x150
    addiu a2, a2, 0x720
    addiu a0, zero, 0x20
L0036B190:
    lh v1, 0x0(a2)
    addiu a0, a0, -0x1
    lh v0, 0x2(a2)
    sh v1, 0x0(a1)
    sh v0, 0x2(a1)
    addiu a2, a2, 0x4
    bgtz a0, L0036B190
    addiu a1, a1, 0x4
    sll v1, s2, 4
    sll v0, s1, 3
    addu v1, v1, sp
    addu v0, v0, v1
    lhu t0, 0x154(v0)
L0036B1C4:
    slt v0, s2, a3
    bnel v0, zero, L0036B260
    daddiu v0, zero, 0x1
    lui v0, 0x76
    lw v0, 0x630(v0)
    slt at, v0, s2
    beql at, zero, L0036B1F0
    lui v0, 0x76
    daddiu v0, zero, 0x1
    b L0036B260
    nop
L0036B1F0:
    lw v0, 0x53C(v0)
    slt v0, s1, v0
    bnel v0, zero, L0036B260
    daddiu v0, zero, 0x1
    lui v0, 0x76
    lw v0, 0x540(v0)
    slt at, v0, s1
    beql at, zero, L0036B220
    lui a2, 0x76
    daddiu v0, zero, 0x1
    b L0036B260
    nop
L0036B220:
    addiu a1, sp, 0xD0
    addiu a2, a2, 0x720
    addiu a0, zero, 0x20
L0036B22C:
    lh v1, 0x0(a2)
    addiu a0, a0, -0x1
    lh v0, 0x2(a2)
    sh v1, 0x0(a1)
    sh v0, 0x2(a1)
    addiu a2, a2, 0x4
    bgtz a0, L0036B22C
    addiu a1, a1, 0x4
    sll v1, s2, 4
    sll v0, s1, 3
    addu v1, v1, sp
    addu v0, v0, v1
    lhu v0, 0xD6(v0)
L0036B260:
    andi s1, t0, 0xFFFF
    b L0036B28C
    andi s0, v0, 0xFFFF
L0036B26C:
    jal func_0036CAC0
    daddu a1, s1, zero
    addiu v1, zero, 0x1
    bnel v0, v1, L0036B288
    addiu v0, s1, 0x1
    b L0036B394
    daddu v0, s1, zero
L0036B288:
    andi s1, v0, 0xFFFF
L0036B28C:
    andi v0, s1, 0xFFFF
    slt at, s0, v0
    beql at, zero, L0036B26C
    daddu a0, s3, zero
    b L0036B394
    addiu v0, zero, 0x6D
L0036B2A4:
    jal func_0010CF30
    lhu a0, -0x7C8(v0)
    andi v1, v0, 0xFFFF
    lui v0, 0x76
    addiu v1, v1, 0x1
    lw v0, 0x62C(v0)
    slt v0, s2, v0
    bnez v0, L0036B2DC
    andi a3, v1, 0xFFFF
    lui v0, 0x76
    lw v0, 0x630(v0)
    slt at, v0, s2
    beql at, zero, L0036B2E4
    lui v0, 0x76
L0036B2DC:
    b L0036B354
    daddiu v0, zero, 0x1
L0036B2E4:
    lw v0, 0x53C(v0)
    slt v0, s1, v0
    bnel v0, zero, L0036B354
    daddiu v0, zero, 0x1
    lui v0, 0x76
    lw v0, 0x540(v0)
    slt at, v0, s1
    beql at, zero, L0036B314
    lui a2, 0x76
    daddiu v0, zero, 0x1
    b L0036B354
    nop
L0036B314:
    addiu a1, sp, 0x50
    addiu a2, a2, 0x720
    addiu a0, zero, 0x20
L0036B320:
    lh v1, 0x0(a2)
    addiu a0, a0, -0x1
    lh v0, 0x2(a2)
    sh v1, 0x0(a1)
    sh v0, 0x2(a1)
    addiu a2, a2, 0x4
    bgtz a0, L0036B320
    addiu a1, a1, 0x4
    sll v1, s2, 4
    sll v0, s1, 3
    addu v1, v1, sp
    addu v0, v0, v1
    lhu v0, 0x56(v0)
L0036B354:
    andi s1, a3, 0xFFFF
    b L0036B380
    andi s0, v0, 0xFFFF
L0036B360:
    jal func_0036CAC0
    daddu a1, s1, zero
    addiu v1, zero, 0x2
    bnel v0, v1, L0036B37C
    addiu v0, s1, 0x1
    b L0036B394
    daddu v0, s1, zero
L0036B37C:
    andi s1, v0, 0xFFFF
L0036B380:
    andi v0, s1, 0xFFFF
    slt at, s0, v0
    beql at, zero, L0036B360
    daddu a0, s3, zero
    addiu v0, zero, 0x6D
L0036B394:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x350
}
#pragma schedule on

