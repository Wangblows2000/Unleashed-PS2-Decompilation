/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0013BE80(void);
extern "C" void func_0013D370(void);
extern "C" void func_0013E1C0(void);
extern "C" void func_0013E820(void);
extern "C" void func_0067DA60(void);
extern "C" void func_0067DA80(void);
extern "C" void func_0067DA98(void);
#pragma schedule off
extern "C" asm void func_0013C050(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw v0, 0xC(a0)
    b L0013D33C
    sw v0, 0x10(a0)
L0013C074:
    beql a0, zero, L0013D34C
    daddu v0, zero, zero
    addiu v0, zero, 0x2B
    beql a0, v0, L0013D130
    lw a0, 0x28(s1)
    addiu v0, zero, 0x2D
    beql a0, v0, L0013D00C
    lw a0, 0x28(s1)
    addiu v0, zero, 0x25
    beql a0, v0, L0013CF48
    lw a0, 0x28(s1)
    addiu v0, zero, 0x2A
    beql a0, v0, L0013CE84
    lw a0, 0x28(s1)
    addiu v0, zero, 0x3A
    beql a0, v0, L0013CDC0
    lw a0, 0x28(s1)
    addiu v0, zero, 0x7C
    beql a0, v0, L0013CCFC
    lw a0, 0x28(s1)
    addiu v0, zero, 0x26
    beql a0, v0, L0013CC38
    lw a0, 0x28(s1)
    addiu v0, zero, 0x2E
    beql a0, v0, L0013CB04
    lw a0, 0x28(s1)
    addiu v0, zero, 0x7E
    beql a0, v0, L0013CAA8
    lw a0, 0x28(s1)
    addiu v0, zero, 0x5E
    beq a0, v0, L0013CAA4
    nop
    addiu v0, zero, 0x3F
    beq a0, v0, L0013CAA4
    nop
    addiu v0, zero, 0x2C
    beq a0, v0, L0013CAA4
    nop
    addiu v0, zero, 0x3B
    beq a0, v0, L0013CAA4
    nop
    addiu v0, zero, 0x5D
    beq a0, v0, L0013CAA4
    nop
    addiu v0, zero, 0x5B
    beq a0, v0, L0013CAA4
    nop
    addiu v0, zero, 0x29
    beq a0, v0, L0013CAA4
    nop
    addiu v0, zero, 0x28
    beq a0, v0, L0013CAA4
    nop
    addiu v0, zero, 0x7D
    beq a0, v0, L0013CAA4
    nop
    addiu v0, zero, 0x7B
    beq a0, v0, L0013CAA4
    nop
    addiu v0, zero, 0x27
    beql a0, v0, L0013CA6C
    lbu a1, 0x2C(s1)
    addiu v0, zero, 0x22
    beq a0, v0, L0013CA68
    nop
    addiu v0, zero, 0x40
    beql a0, v0, L0013C9C0
    lw a0, 0x28(s1)
    addiu v0, zero, 0x21
    beql a0, v0, L0013C8F8
    lw a0, 0x28(s1)
    addiu v0, zero, 0x3E
    beql a0, v0, L0013C76C
    lw a0, 0x28(s1)
    addiu v0, zero, 0x3C
    beql a0, v0, L0013C580
    lw a0, 0x28(s1)
    addiu v0, zero, 0x3D
    beql a0, v0, L0013C4BC
    lw a0, 0x28(s1)
    addiu v0, zero, 0x2F
    beql a0, v0, L0013C2B0
    lw a0, 0x28(s1)
    addiu v1, zero, 0xA
    beql a0, v1, L0013C248
    lw v0, 0xC(s1)
    addiu v0, zero, 0x20
    beql a0, v0, L0013C1FC
    lw a0, 0x28(s1)
    addiu v0, zero, 0xD
    beq a0, v0, L0013C1F8
    nop
    addiu v0, zero, 0x9
    beq a0, v0, L0013C1F8
    nop
    b L0013D254
    nop
L0013C1F8:
    lw a0, 0x28(s1)
L0013C1FC:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C22C
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C22C:
    beql s0, zero, L0013C238
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C238:
    lw v0, 0x14(s1)
    addiu v0, v0, 0x1
    b L0013D33C
    sw v0, 0x14(s1)
L0013C248:
    addiu v0, v0, 0x1
    sw v0, 0xC(s1)
    lw v0, 0x0(s1)
    sw v0, 0x8(s1)
    sw v1, 0x0(s1)
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C28C
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C28C:
    beql s0, zero, L0013C298
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C298:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x1
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    b L0013D33C
    sw v0, 0x14(s1)
L0013C2B0:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C2E0
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C2E0:
    beql s0, zero, L0013C2EC
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C2EC:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x3E
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu a0, 0x2C(s1)
    beql a0, v0, L0013C454
    lw a0, 0x28(s1)
    addiu v0, zero, 0x3D
    beql a0, v0, L0013C3F8
    lw a0, 0x28(s1)
    addiu v0, zero, 0x2F
    beql a0, v0, L0013C390
    lw a0, 0x28(s1)
    addiu v1, zero, 0x2A
    beql a0, v1, L0013C334
    lw a0, 0x28(s1)
    b L0013C4B0
    lw v1, 0x0(s1)
L0013C334:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C364
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C364:
    beql s0, zero, L0013C370
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C370:
    lw v0, 0x14(s1)
    daddu a0, s1, zero
    addiu v0, v0, 0x1
    jal func_0013BE80
    sw v0, 0x14(s1)
    b L0013D340
    lbu a0, 0x2C(s1)
L0013C38C:
    lw a0, 0x28(s1)
L0013C390:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C3C0
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C3C0:
    beql s0, zero, L0013C3CC
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C3CC:
    lw v1, 0x14(s1)
    addiu v0, zero, 0xA
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    beq v1, v0, L0013D33C
    nop
    bgtz v1, L0013C38C
    nop
    b L0013D33C
    nop
L0013C3F8:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C428
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C428:
    beql s0, zero, L0013C434
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C434:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x13E
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C454:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C484
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C484:
    beql s0, zero, L0013C490
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C490:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x141
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C4B0:
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C4BC:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C4EC
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C4EC:
    beql s0, zero, L0013C4F8
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C4F8:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x3D
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    beql v1, v0, L0013C524
    lw a0, 0x28(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C524:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C554
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C554:
    beql s0, zero, L0013C560
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C560:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x108
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C580:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C5B0
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C5B0:
    beql s0, zero, L0013C5BC
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C5BC:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x3D
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu a0, 0x2C(s1)
    bnel a0, v0, L0013C634
    addiu v0, zero, 0x2D
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C608
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C608:
    beql s0, zero, L0013C614
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C614:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x10A
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C634:
    bnel a0, v0, L0013C698
    addiu v0, zero, 0x3C
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C66C
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C66C:
    beql s0, zero, L0013C678
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C678:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x119
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C698:
    bnel a0, v0, L0013C6FC
    addiu v1, zero, 0x2F
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C6D0
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C6D0:
    beql s0, zero, L0013C6DC
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C6DC:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x128
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C6FC:
    bnel a0, v1, L0013C760
    lw v1, 0x0(s1)
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C734
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C734:
    beql s0, zero, L0013C740
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C740:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x140
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C760:
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C76C:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C79C
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C79C:
    beql s0, zero, L0013C7A8
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C7A8:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x3D
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    bnel v1, v0, L0013C820
    addiu v0, zero, 0x3E
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C7F4
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C7F4:
    beql s0, zero, L0013C800
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C800:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x10B
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C820:
    bnel v1, v0, L0013C8EC
    lw v1, 0x0(s1)
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C858
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C858:
    beql s0, zero, L0013C864
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C864:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x3E
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    bnel v1, v0, L0013C8DC
    lw v1, 0x0(s1)
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C8B0
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C8B0:
    beql s0, zero, L0013C8BC
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C8BC:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x132
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C8DC:
    addiu v0, zero, 0x129
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C8EC:
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C8F8:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C928
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C928:
    beql s0, zero, L0013C934
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C934:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x3D
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    beql v1, v0, L0013C964
    lw a0, 0x28(s1)
    lw v1, 0x0(s1)
    addiu v0, zero, 0x21
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C964:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C994
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C994:
    beql s0, zero, L0013C9A0
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C9A0:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x109
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013C9C0:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013C9F0
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013C9F0:
    beql s0, zero, L0013C9FC
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013C9FC:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x22
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    beql v1, v0, L0013CA30
    daddu a0, s1, zero
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4600
    daddu a0, s1, zero
L0013CA30:
    addiu a1, zero, 0x22
    jal func_0013D370
    addiu a2, zero, 0x1
    addiu v1, zero, -0x1
    beql v0, v1, L0013CA58
    lw a0, 0x44(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013CA58:
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x45F0
L0013CA68:
    lbu a1, 0x2C(s1)
L0013CA6C:
    daddu a0, s1, zero
    jal func_0013D370
    daddu a2, zero, zero
    addiu v1, zero, -0x1
    beql v0, v1, L0013CA94
    lw a0, 0x44(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013CA94:
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x45F0
L0013CAA4:
    lw a0, 0x28(s1)
L0013CAA8:
    lw v0, 0x24(s1)
    jalr ra, v0
    lbu s0, 0x2C(s1)
    daddu s2, v0, zero
    slti at, s2, 0x100
    bnez at, L0013CAD8
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013CAD8:
    beql s2, zero, L0013CAE4
    sb zero, 0x2C(s1)
    sb s2, 0x2C(s1)
L0013CAE4:
    lw v1, 0x14(s1)
    daddu v0, s0, zero
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw s0, 0x0(s1)
L0013CB04:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013CB34
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013CB34:
    beql s0, zero, L0013CB40
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013CB40:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x2E
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    beql v1, v0, L0013CB6C
    lw a0, 0x28(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013CB6C:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013CB9C
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013CB9C:
    beql s0, zero, L0013CBA8
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013CBA8:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x2E
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    beql v1, v0, L0013CBDC
    lw a0, 0x28(s1)
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x45D0
    lw a0, 0x28(s1)
L0013CBDC:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013CC0C
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013CC0C:
    beql s0, zero, L0013CC18
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013CC18:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x138
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013CC38:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013CC68
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013CC68:
    beql s0, zero, L0013CC74
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013CC74:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x26
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    beql v1, v0, L0013CCA0
    lw a0, 0x28(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013CCA0:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013CCD0
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013CCD0:
    beql s0, zero, L0013CCDC
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013CCDC:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x10E
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013CCFC:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013CD2C
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013CD2C:
    beql s0, zero, L0013CD38
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013CD38:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x7C
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    beql v1, v0, L0013CD64
    lw a0, 0x28(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013CD64:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013CD94
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013CD94:
    beql s0, zero, L0013CDA0
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013CDA0:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x10F
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013CDC0:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013CDF0
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013CDF0:
    beql s0, zero, L0013CDFC
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013CDFC:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x3A
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    beql v1, v0, L0013CE28
    lw a0, 0x28(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013CE28:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013CE58
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013CE58:
    beql s0, zero, L0013CE64
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013CE64:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x12B
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013CE84:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013CEB4
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013CEB4:
    beql s0, zero, L0013CEC0
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013CEC0:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x3D
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    bnel v1, v0, L0013CF38
    lw v1, 0x0(s1)
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013CF0C
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013CF0C:
    beql s0, zero, L0013CF18
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013CF18:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x13D
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013CF38:
    addiu v0, zero, 0x2A
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013CF48:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013CF78
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013CF78:
    beql s0, zero, L0013CF84
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013CF84:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x3D
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    bnel v1, v0, L0013CFFC
    lw v1, 0x0(s1)
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013CFD0
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013CFD0:
    beql s0, zero, L0013CFDC
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013CFDC:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x13F
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013CFFC:
    addiu v0, zero, 0x25
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013D00C:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013D03C
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D03C:
    beql s0, zero, L0013D048
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013D048:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x3D
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    bnel v1, v0, L0013D0C0
    addiu v0, zero, 0x2D
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013D094
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D094:
    beql s0, zero, L0013D0A0
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013D0A0:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x122
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013D0C0:
    bnel v1, v0, L0013D124
    lw v1, 0x0(s1)
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013D0F8
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D0F8:
    beql s0, zero, L0013D104
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013D104:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x130
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013D124:
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013D130:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013D160
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D160:
    beql s0, zero, L0013D16C
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013D16C:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x3D
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lbu v1, 0x2C(s1)
    bnel v1, v0, L0013D1E4
    addiu v0, zero, 0x2B
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013D1B8
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D1B8:
    beql s0, zero, L0013D1C4
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013D1C4:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x121
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013D1E4:
    bnel v1, v0, L0013D248
    lw v1, 0x0(s1)
    lw v0, 0x24(s1)
    jalr ra, v0
    lw a0, 0x28(s1)
    daddu s0, v0, zero
    slti at, s0, 0x100
    bnez at, L0013D21C
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D21C:
    beql s0, zero, L0013D228
    sb zero, 0x2C(s1)
    sb s0, 0x2C(s1)
L0013D228:
    lw v1, 0x14(s1)
    addiu v0, zero, 0x12F
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013D248:
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013D254:
    jal func_0067DA98
    nop
    beql v0, zero, L0013D27C
    lbu a0, 0x2C(s1)
    jal func_0013E1C0
    daddu a0, s1, zero
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013D27C:
    jal func_0067DA60
    nop
    bnel v0, zero, L0013D2A0
    daddu a0, s1, zero
    lbu s0, 0x2C(s1)
    addiu v0, zero, 0x5F
    bnel s0, v0, L0013D2B8
    daddu a0, s0, zero
    daddu a0, s1, zero
L0013D2A0:
    jal func_0013E820
    nop
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw v0, 0x0(s1)
L0013D2B8:
    jal func_0067DA80
    nop
    beql v0, zero, L0013D2E0
    lw a0, 0x28(s1)
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x45B0
    lw a0, 0x28(s1)
L0013D2E0:
    lw v0, 0x24(s1)
    jalr ra, v0
    nop
    daddu s2, v0, zero
    slti at, s2, 0x100
    bnez at, L0013D310
    nop
    lw a0, 0x44(s1)
    lui a1, 0x7B
    lw v0, 0x40(s1)
    jalr ra, v0
    addiu a1, a1, -0x4640
L0013D310:
    beql s2, zero, L0013D31C
    sb zero, 0x2C(s1)
    sb s2, 0x2C(s1)
L0013D31C:
    lw v1, 0x14(s1)
    daddu v0, s0, zero
    addiu v1, v1, 0x1
    sw v1, 0x14(s1)
    lw v1, 0x0(s1)
    sw v1, 0x8(s1)
    b L0013D34C
    sw s0, 0x0(s1)
L0013D33C:
    lbu a0, 0x2C(s1)
L0013D340:
    bnez a0, L0013C074
    nop
    daddu v0, zero, zero
L0013D34C:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

