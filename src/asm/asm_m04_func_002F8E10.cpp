/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001F9760(void);
extern "C" void func_002F96D0(void);
extern "C" void func_002F98C0(void);
#pragma schedule off
extern "C" asm void func_002F8E10(void) {
    addiu sp, sp, -0x70
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, zero, zero
    b L002F8F34
    daddu s0, a1, zero
    sll v0, s1, 3
L002F8E3C:
    daddu a1, s0, zero
    addu v0, v0, s1
    sll v0, v0, 2
    addu v0, v0, s1
    sll v0, v0, 4
    addu v0, s2, v0
    jal func_002F98C0
    addiu a0, v0, 0x60
    beql v0, zero, L002F8F34
    addiu s1, s1, 0x1
    b L002F8F20
    slti v1, s1, 0x3
    sll v1, s1, 3
L002F8E70:
    addu v1, v1, s1
    sll v1, v1, 2
    addu v1, v1, s1
    sll v1, v1, 4
    addu s0, s2, v1
    lw v1, 0x2C0(s0)
    blezl v1, L002F8F44
    ld ra, 0x40(sp)
    lw a1, 0x2E0(s0)
    addiu v1, s1, 0x1
    sll v0, v1, 3
    lui a2, 0x85
    addu v0, v0, v1
    addiu a2, a2, -0x5D40
    sw a1, 0x50(sp)
    sll v0, v0, 2
    lw a1, 0x2E4(s0)
    addu v0, v0, v1
    sll v0, v0, 4
    addiu a0, sp, 0x60
    addu s3, s2, v0
    sw a1, 0x54(sp)
    lwc1 $f0, 0x2E8(s0)
    addiu a1, s3, 0xA0
    swc1 $f0, 0x58(sp)
    lw v0, 0x2EC(s0)
    sw v0, 0x5C(sp)
    jal func_001F9760
    sw a2, 0x6C(sp)
    lw a1, 0x50(sp)
    lwc1 $f13, 0x2B4(s0)
    lwc1 $f12, 0x58(sp)
    lw a2, 0x5C(sp)
    addiu a0, s0, 0x60
    jal func_002F96D0
    addiu a3, s2, 0x50
    lw a1, 0x50(sp)
    jal func_002F98C0
    addiu a0, s3, 0x60
    lui v1, 0x85
    addiu s1, s1, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x6C(sp)
    slti v1, s1, 0x3
L002F8F20:
    bnel v1, zero, L002F8E70
    sll v1, s1, 3
    b L002F8F40
    nop
    addiu s1, s1, 0x1
L002F8F34:
    slti v1, s1, 0x4
    bnel v1, zero, L002F8E3C
    sll v0, s1, 3
L002F8F40:
    ld ra, 0x40(sp)
L002F8F44:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

