/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0011C860(void);
extern "C" void func_0015A2F0(void);
extern "C" void func_0015A940(void);
extern "C" void func_0015B400(void);
extern "C" void func_0067DA98(void);
extern "C" void func_00680D18(void);
#pragma schedule off
extern "C" asm void func_0015ACF0(void) {
    addiu sp, sp, -0x70
    addiu v0, zero, 0x2E
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a1, 0x8(a0)
    lb v1, 0x0(a1)
    beq v1, v0, L0015AFB8
    daddu s1, a0, zero
    addiu v0, zero, 0x24
    beql v1, v0, L0015AF44
    addiu v0, a1, 0x1
    addiu v0, zero, 0x5B
    beql v1, v0, L0015AEF0
    addiu v0, a1, 0x1
    addiu v0, zero, 0x28
    beql v1, v0, L0015AD50
    addiu a0, a1, 0x1
    b L0015B030
    daddu a1, zero, zero
L0015AD50:
    addiu v0, zero, 0x3F
    sw a0, 0x8(s1)
    lb v1, 0x1(a1)
    bnel v1, v0, L0015AE1C
    lw s0, 0x20(s1)
    addiu v1, a0, 0x1
    addiu v0, zero, 0x3A
    sw v1, 0x8(s1)
    lb v1, 0x1(a0)
    beql v1, v0, L0015ADA4
    lw v0, 0x8(s1)
    lw v1, 0x30(s1)
    beql v1, zero, L0015AD98
    lw a0, 0x2C(s1)
    lui v0, 0x7B
    addiu v0, v0, -0x3330
    sw v0, 0x0(v1)
    lw a0, 0x2C(s1)
L0015AD98:
    jal func_00680D18
    addiu a1, zero, -0x1
    lw v0, 0x8(s1)
L0015ADA4:
    addiu v0, v0, 0x1
    sw v0, 0x8(s1)
    lw v0, 0x1C(s1)
    lw v1, 0x18(s1)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beql at, zero, L0015ADE4
    lw a1, 0x1C(s1)
    sll v0, v1, 1
    sll a1, v1, 4
    sw v0, 0x18(s1)
    lw a0, 0x14(s1)
    jal func_0011C860
    sll a2, v1, 5
    sw v0, 0x14(s1)
    lw a1, 0x1C(s1)
L0015ADE4:
    addiu v1, zero, 0x103
    addiu v0, zero, -0x1
    addiu a0, a1, 0x1
    sw a0, 0x1C(s1)
    sll a1, a1, 4
    lw a0, 0x14(s1)
    addu a0, a0, a1
    sw v1, 0x0(a0)
    sw v0, 0x4(a0)
    sw v0, 0x8(a0)
    sw v0, 0xC(a0)
    lw v0, 0x1C(s1)
    b L0015AE90
    addiu s0, v0, -0x1
L0015AE1C:
    addiu v0, s0, 0x1
    sw v0, 0x20(s1)
    lw v0, 0x1C(s1)
    lw v1, 0x18(s1)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beql at, zero, L0015AE5C
    lw a1, 0x1C(s1)
    sll v0, v1, 1
    sll a1, v1, 4
    sw v0, 0x18(s1)
    lw a0, 0x14(s1)
    jal func_0011C860
    sll a2, v1, 5
    sw v0, 0x14(s1)
    lw a1, 0x1C(s1)
L0015AE5C:
    addiu v1, zero, 0x102
    addiu v0, zero, -0x1
    addiu a0, a1, 0x1
    sw a0, 0x1C(s1)
    sll a1, a1, 4
    lw a0, 0x14(s1)
    addu a0, a0, a1
    sw v1, 0x0(a0)
    sw v0, 0x4(a0)
    sw s0, 0x8(a0)
    sw v0, 0xC(a0)
    lw v0, 0x1C(s1)
    addiu s0, v0, -0x1
L0015AE90:
    jal func_0015B400
    daddu a0, s1, zero
    lw a1, 0x14(s1)
    sll a0, s0, 4
    addiu v1, zero, 0x29
    addu a0, a0, a1
    sw v0, 0x4(a0)
    lw v0, 0x8(s1)
    lb v0, 0x0(v0)
    beql v0, v1, L0015AEE4
    lw v0, 0x8(s1)
    lw v1, 0x30(s1)
    beql v1, zero, L0015AED8
    lw a0, 0x2C(s1)
    lui v0, 0x7B
    addiu v0, v0, -0x3330
    sw v0, 0x0(v1)
    lw a0, 0x2C(s1)
L0015AED8:
    jal func_00680D18
    addiu a1, zero, -0x1
    lw v0, 0x8(s1)
L0015AEE4:
    addiu v0, v0, 0x1
    b L0015B03C
    sw v0, 0x8(s1)
L0015AEF0:
    jal func_0015A940
    sw v0, 0x8(s1)
    lw v1, 0x8(s1)
    daddu s0, v0, zero
    addiu v0, zero, 0x5D
    lb v1, 0x0(v1)
    beql v1, v0, L0015AF38
    lw v0, 0x8(s1)
    lw v1, 0x30(s1)
    beql v1, zero, L0015AF2C
    lw a0, 0x2C(s1)
    lui v0, 0x7B
    addiu v0, v0, -0x3330
    sw v0, 0x0(v1)
    lw a0, 0x2C(s1)
L0015AF2C:
    jal func_00680D18
    addiu a1, zero, -0x1
    lw v0, 0x8(s1)
L0015AF38:
    addiu v0, v0, 0x1
    b L0015B03C
    sw v0, 0x8(s1)
L0015AF44:
    sw v0, 0x8(s1)
    lw v0, 0x1C(s1)
    lw v1, 0x18(s1)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beql at, zero, L0015AF80
    lw a1, 0x1C(s1)
    sll v0, v1, 1
    sll a1, v1, 4
    sw v0, 0x18(s1)
    lw a0, 0x14(s1)
    jal func_0011C860
    sll a2, v1, 5
    sw v0, 0x14(s1)
    lw a1, 0x1C(s1)
L0015AF80:
    addiu v1, zero, 0x10A
    addiu v0, zero, -0x1
    addiu a0, a1, 0x1
    sw a0, 0x1C(s1)
    sll a1, a1, 4
    lw a0, 0x14(s1)
    addu a0, a0, a1
    sw v1, 0x0(a0)
    sw v0, 0x4(a0)
    sw v0, 0x8(a0)
    sw v0, 0xC(a0)
    lw v0, 0x1C(s1)
    b L0015B03C
    addiu s0, v0, -0x1
L0015AFB8:
    addiu v0, a1, 0x1
    sw v0, 0x8(s1)
    lw v0, 0x1C(s1)
    lw v1, 0x18(s1)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beql at, zero, L0015AFF8
    lw a1, 0x1C(s1)
    sll v0, v1, 1
    sll a1, v1, 4
    sw v0, 0x18(s1)
    lw a0, 0x14(s1)
    jal func_0011C860
    sll a2, v1, 5
    sw v0, 0x14(s1)
    lw a1, 0x1C(s1)
L0015AFF8:
    addiu v1, zero, 0x104
    addiu v0, zero, -0x1
    addiu a0, a1, 0x1
    sw a0, 0x1C(s1)
    sll a1, a1, 4
    lw a0, 0x14(s1)
    addu a0, a0, a1
    sw v1, 0x0(a0)
    sw v0, 0x4(a0)
    sw v0, 0x8(a0)
    sw v0, 0xC(a0)
    lw v0, 0x1C(s1)
    b L0015B03C
    addiu s0, v0, -0x1
L0015B030:
    jal func_0015A2F0
    nop
    daddu s0, v0, zero
L0015B03C:
    lw a0, 0x8(s1)
    addiu v0, zero, 0x7B
    daddu a1, zero, zero
    daddu s5, zero, zero
    lb v1, 0x0(a0)
    beq v1, v0, L0015B0C0
    daddu s4, zero, zero
    addiu v0, zero, 0x3F
    beql v1, v0, L0015B0B0
    addiu v0, a0, 0x1
    addiu v0, zero, 0x2B
    beql v1, v0, L0015B098
    addiu v0, a0, 0x1
    addiu v0, zero, 0x2A
    beql v1, v0, L0015B084
    addiu v0, a0, 0x1
    b L0015B2D8
    nop
L0015B084:
    ori v1, zero, 0xFFFF
    sw v0, 0x8(s1)
    andi s4, v1, 0xFFFF
    b L0015B2D8
    addiu a1, zero, 0x1
L0015B098:
    addiu a1, zero, 0x1
    sw v0, 0x8(s1)
    daddiu s5, zero, 0x1
    ori v0, zero, 0xFFFF
    b L0015B2D8
    andi s4, v0, 0xFFFF
L0015B0B0:
    addiu a1, zero, 0x1
    sw v0, 0x8(s1)
    b L0015B2D8
    daddiu s4, zero, 0x1
L0015B0C0:
    addiu v0, a0, 0x1
    sw v0, 0x8(s1)
    jal func_0067DA98
    lb a0, 0x1(a0)
    bnel v0, zero, L0015B100
    lw v0, 0x8(s1)
    lw v1, 0x30(s1)
    beql v1, zero, L0015B0F4
    lw a0, 0x2C(s1)
    lui v0, 0x7B
    addiu v0, v0, -0x3280
    sw v0, 0x0(v1)
    lw a0, 0x2C(s1)
L0015B0F4:
    jal func_00680D18
    addiu a1, zero, -0x1
    lw v0, 0x8(s1)
L0015B100:
    addiu s2, zero, 0xA
    lb v1, 0x0(v0)
    addiu v0, v0, 0x1
    addiu s3, v1, -0x30
    b L0015B174
    sw v0, 0x8(s1)
L0015B118:
    sll v0, s3, 2
    addu v1, v0, s3
    lui v0, 0x3B9A
    sll v1, v1, 1
    addiu a0, a1, 0x1
    ori v0, v0, 0xCA00
    sw a0, 0x8(s1)
    lb a0, 0x0(a1)
    addiu a0, a0, -0x30
    bne s2, v0, L0015B168
    addu s3, a0, v1
    lw v1, 0x30(s1)
    beql v1, zero, L0015B160
    lw a0, 0x2C(s1)
    lui v0, 0x7B
    addiu v0, v0, -0x32A0
    sw v0, 0x0(v1)
    lw a0, 0x2C(s1)
L0015B160:
    jal func_00680D18
    addiu a1, zero, -0x1
L0015B168:
    sll v0, s2, 2
    addu v0, v0, s2
    sll s2, v0, 1
L0015B174:
    lw v0, 0x8(s1)
    jal func_0067DA98
    lb a0, 0x0(v0)
    bnel v0, zero, L0015B118
    lw a1, 0x8(s1)
    lw a0, 0x8(s1)
    addiu v0, zero, 0x2C
    lb v1, 0x0(a0)
    beq v1, v0, L0015B1BC
    andi s5, s3, 0xFFFF
    addiu v0, zero, 0x7D
    beql v1, v0, L0015B1B0
    addiu v0, a0, 0x1
    b L0015B2B4
    lw v1, 0x30(s1)
L0015B1B0:
    andi s4, s5, 0xFFFF
    b L0015B2D4
    sw v0, 0x8(s1)
L0015B1BC:
    addiu v1, a0, 0x1
    ori v0, zero, 0xFFFF
    sw v1, 0x8(s1)
    lb a0, 0x1(a0)
    jal func_0067DA98
    andi s4, v0, 0xFFFF
    beql v0, zero, L0015B270
    lw v1, 0x8(s1)
    lw v0, 0x8(s1)
    addiu s2, zero, 0xA
    lb v1, 0x0(v0)
    addiu v0, v0, 0x1
    addiu s3, v1, -0x30
    b L0015B254
    sw v0, 0x8(s1)
L0015B1F8:
    sll v0, s3, 2
    addu v1, v0, s3
    lui v0, 0x3B9A
    sll v1, v1, 1
    addiu a0, a1, 0x1
    ori v0, v0, 0xCA00
    sw a0, 0x8(s1)
    lb a0, 0x0(a1)
    addiu a0, a0, -0x30
    bne s2, v0, L0015B248
    addu s3, a0, v1
    lw v1, 0x30(s1)
    beql v1, zero, L0015B240
    lw a0, 0x2C(s1)
    lui v0, 0x7B
    addiu v0, v0, -0x32A0
    sw v0, 0x0(v1)
    lw a0, 0x2C(s1)
L0015B240:
    jal func_00680D18
    addiu a1, zero, -0x1
L0015B248:
    sll v0, s2, 2
    addu v0, v0, s2
    sll s2, v0, 1
L0015B254:
    lw v0, 0x8(s1)
    jal func_0067DA98
    lb a0, 0x0(v0)
    bnel v0, zero, L0015B1F8
    lw a1, 0x8(s1)
    andi s4, s3, 0xFFFF
    lw v1, 0x8(s1)
L0015B270:
    addiu v0, zero, 0x7D
    lb v1, 0x0(v1)
    beql v1, v0, L0015B2A8
    lw v0, 0x8(s1)
    lw v1, 0x30(s1)
    beql v1, zero, L0015B29C
    lw a0, 0x2C(s1)
    lui v0, 0x7B
    addiu v0, v0, -0x3330
    sw v0, 0x0(v1)
    lw a0, 0x2C(s1)
L0015B29C:
    jal func_00680D18
    addiu a1, zero, -0x1
    lw v0, 0x8(s1)
L0015B2A8:
    addiu v0, v0, 0x1
    b L0015B2D4
    sw v0, 0x8(s1)
L0015B2B4:
    beql v1, zero, L0015B2CC
    lw a0, 0x2C(s1)
    lui v0, 0x7B
    addiu v0, v0, -0x3270
    sw v0, 0x0(v1)
    lw a0, 0x2C(s1)
L0015B2CC:
    jal func_00680D18
    addiu a1, zero, -0x1
L0015B2D4:
    addiu a1, zero, 0x1
L0015B2D8:
    beql a1, zero, L0015B380
    lw v1, 0x8(s1)
    lw v0, 0x1C(s1)
    lw v1, 0x18(s1)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beql at, zero, L0015B318
    lw a2, 0x1C(s1)
    sll v0, v1, 1
    sll a1, v1, 4
    sw v0, 0x18(s1)
    lw a0, 0x14(s1)
    jal func_0011C860
    sll a2, v1, 5
    sw v0, 0x14(s1)
    lw a2, 0x1C(s1)
L0015B318:
    andi v1, s5, 0xFFFF
    andi v0, s4, 0xFFFF
    sll v1, v1, 16
    or v1, v1, v0
    addiu a0, zero, 0x100
    addiu a1, a2, 0x1
    addiu v0, zero, -0x1
    sw a1, 0x1C(s1)
    sll a2, a2, 4
    lw a1, 0x14(s1)
    addu a1, a1, a2
    sw a0, 0x0(a1)
    sw v0, 0x4(a1)
    sw v0, 0x8(a1)
    sw v0, 0xC(a1)
    lw a0, 0x1C(s1)
    lw v0, 0x14(s1)
    addiu a1, a0, -0x1
    sll a0, a1, 4
    addu v0, a0, v0
    sw s0, 0x4(v0)
    lw v0, 0x14(s1)
    daddu s0, a1, zero
    addu v0, a0, v0
    sw v1, 0x8(v0)
    lw v1, 0x8(s1)
L0015B380:
    addiu v0, zero, 0x7C
    lb v1, 0x0(v1)
    beql v1, v0, L0015B3D8
    daddu v0, s0, zero
    addiu v0, zero, 0x29
    beq v1, v0, L0015B3D4
    nop
    addiu v0, zero, 0x2A
    beq v1, v0, L0015B3D4
    nop
    addiu v0, zero, 0x2B
    beq v1, v0, L0015B3D4
    nop
    beqz v1, L0015B3D4
    nop
    jal func_0015ACF0
    daddu a0, s1, zero
    lw a0, 0x14(s1)
    sll v1, s0, 4
    addu v1, v1, a0
    sw v0, 0xC(v1)
L0015B3D4:
    daddu v0, s0, zero
L0015B3D8:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

