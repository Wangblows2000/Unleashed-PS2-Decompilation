/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D71D0(void);
extern "C" void BasicString_ReplaceRange(void);
extern "C" void func_002FBCB0(void);
extern "C" void func_002FBF20(void);
extern "C" void func_002FCD20(void);
extern "C" void func_002FD2F0(void);
extern "C" void func_002FD320(void);
extern "C" void func_002FD460(void);
extern "C" void func_002FD510(void);
extern "C" void func_002FD540(void);
extern "C" void func_002FD600(void);
extern "C" void func_002FD6B0(void);
extern "C" void func_002FD6E0(void);
extern "C" void func_002FD880(void);
extern "C" void func_002FDFE0(void);
#pragma schedule off
extern "C" asm void func_002FCDD0(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    lw v0, 0x0(a1)
    addiu a0, zero, 0x3C
    sw v0, 0xBC(sp)
    sw zero, 0xA8(sp)
    jal func_000D6BD0
    sw zero, 0xAC(sp)
    beql v0, zero, L002FCE24
    daddu a1, v0, zero
    jal func_002FD880
    daddu a0, v0, zero
    daddu a1, v0, zero
L002FCE24:
    jal func_002FD6E0
    addiu a0, sp, 0x88
    addiu a0, sp, 0x88
    jal func_002FD6B0
    addiu a1, sp, 0xA8
    addiu a0, sp, 0x88
    jal func_002FD600
    addiu a1, zero, -0x1
    jal func_002FCD20
    addiu a0, sp, 0xBC
    daddu s0, v0, zero
    lw a3, 0xBC(sp)
    lw v0, 0xA8(sp)
    daddu a1, zero, zero
    lb t1, 0xB0(sp)
    daddu a2, zero, zero
    addu t0, a3, s0
    jal BasicString_ReplaceRange
    addiu a0, v0, 0x30
    lw v0, 0xBC(sp)
    andi a0, s0, 0x3
    addu v0, v0, s0
    beqz a0, L002FCEB0
    sw v0, 0xBC(sp)
    addiu v1, zero, 0x4
    daddu a1, zero, zero
    b L002FCEA4
    subu a0, v1, a0
L002FCE94:
    addiu a1, a1, 0x1
    dsra32 v0, v0, 0
    addiu v0, v0, 0x1
    sw v0, 0xBC(sp)
L002FCEA4:
    sltu v1, a1, a0
    bnel v1, zero, L002FCE94
    dsll32 v0, v0, 0
L002FCEB0:
    jal func_002FCD20
    addiu a0, sp, 0xBC
    daddu s0, v0, zero
    b L002FCEF4
    daddu s3, zero, zero
L002FCEC4:
    jal func_002FCD20
    addiu a0, sp, 0xBC
    lw a0, 0xA8(sp)
    addiu a2, zero, 0x1
    sw v0, 0xB8(sp)
    addiu a3, sp, 0xB8
    lw v1, 0x4(a0)
    lw v0, 0x8(a0)
    sll v1, v1, 2
    jal func_000D71D0
    addu a1, v0, v1
    addiu s3, s3, 0x1
L002FCEF4:
    sltu v0, s3, s0
    bnez v0, L002FCEC4
    nop
    jal func_002FCD20
    addiu a0, sp, 0xBC
    daddu s0, v0, zero
    b L002FCFF8
    daddu s4, zero, zero
L002FCF14:
    sw zero, 0xA0(sp)
    jal func_000D6BD0
    sw zero, 0xA4(sp)
    daddu a1, v0, zero
    jal func_002FD540
    addiu a0, sp, 0x80
    addiu a0, sp, 0x80
    jal func_002FD510
    addiu a1, sp, 0xA0
    addiu a0, sp, 0x80
    jal func_002FD460
    addiu a1, zero, -0x1
    lw s3, 0xA0(sp)
    jal func_002FCD20
    addiu a0, sp, 0xBC
    sw v0, 0x0(s3)
    lw s3, 0xA0(sp)
    jal func_002FCD20
    addiu a0, sp, 0xBC
    sw v0, 0x4(s3)
    lw s3, 0xA0(sp)
    jal func_002FCD20
    addiu a0, sp, 0xBC
    sw v0, 0x8(s3)
    lw s3, 0xA0(sp)
    jal func_002FCD20
    addiu a0, sp, 0xBC
    sw v0, 0xC(s3)
    addiu a2, zero, 0x1
    lw v0, 0xA8(sp)
    addiu a3, sp, 0xA0
    lw v1, 0x28(v0)
    addiu a0, v0, 0x24
    lw v0, 0x2C(v0)
    sll v1, v1, 3
    jal func_002FBF20
    addu a1, v0, v1
    lw s3, 0xA4(sp)
    beql s3, zero, L002FCFF8
    addiu s4, s4, 0x1
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002FCFF4
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002FCFF4
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002FCFF4:
    addiu s4, s4, 0x1
L002FCFF8:
    sltu v0, s4, s0
    bnel v0, zero, L002FCF14
    addiu a0, zero, 0x10
    jal func_002FCD20
    addiu a0, sp, 0xBC
    daddu s0, v0, zero
    b L002FD0FC
    daddu s4, zero, zero
L002FD018:
    sw zero, 0x98(sp)
    jal func_000D6BD0
    sw zero, 0x9C(sp)
    daddu a1, v0, zero
    jal func_002FD540
    addiu a0, sp, 0x78
    addiu a0, sp, 0x78
    jal func_002FD510
    addiu a1, sp, 0x98
    addiu a0, sp, 0x78
    jal func_002FD460
    addiu a1, zero, -0x1
    lw s3, 0x98(sp)
    jal func_002FCD20
    addiu a0, sp, 0xBC
    sw v0, 0x0(s3)
    lw s3, 0x98(sp)
    jal func_002FCD20
    addiu a0, sp, 0xBC
    sw v0, 0x4(s3)
    lw s3, 0x98(sp)
    jal func_002FCD20
    addiu a0, sp, 0xBC
    sw v0, 0x8(s3)
    lw s3, 0x98(sp)
    jal func_002FCD20
    addiu a0, sp, 0xBC
    sw v0, 0xC(s3)
    addiu a2, zero, 0x1
    lw v0, 0xA8(sp)
    addiu a3, sp, 0x98
    lw v1, 0x10(v0)
    addiu a0, v0, 0xC
    lw v0, 0x14(v0)
    sll v1, v1, 3
    jal func_002FBF20
    addu a1, v0, v1
    lw s3, 0x9C(sp)
    beql s3, zero, L002FD0FC
    addiu s4, s4, 0x1
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002FD0F8
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002FD0F8
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002FD0F8:
    addiu s4, s4, 0x1
L002FD0FC:
    sltu v0, s4, s0
    bnel v0, zero, L002FD018
    addiu a0, zero, 0x10
    jal func_002FCD20
    addiu a0, sp, 0xBC
    daddu s4, v0, zero
    b L002FD248
    daddu s0, zero, zero
L002FD11C:
    sw zero, 0x90(sp)
    jal func_000D6BD0
    sw zero, 0x94(sp)
    beql v0, zero, L002FD140
    daddu a1, v0, zero
    sw zero, 0x8(v0)
    sw zero, 0xC(v0)
    sw zero, 0x10(v0)
    daddu a1, v0, zero
L002FD140:
    jal func_002FD320
    addiu a0, sp, 0x70
    addiu a0, sp, 0x70
    jal func_002FD2F0
    addiu a1, sp, 0x90
    addiu a0, sp, 0x70
    jal func_002FBCB0
    addiu a1, zero, -0x1
    lw s3, 0x90(sp)
    jal func_002FCD20
    addiu a0, sp, 0xBC
    sw v0, 0x0(s3)
    lw s3, 0x90(sp)
    jal func_002FCD20
    addiu a0, sp, 0xBC
    sw v0, 0x4(s3)
    jal func_002FCD20
    addiu a0, sp, 0xBC
    daddu s3, v0, zero
    b L002FD1C8
    daddu s5, zero, zero
L002FD194:
    jal func_002FCD20
    addiu a0, sp, 0xBC
    sw v0, 0xB4(sp)
    addiu a2, zero, 0x1
    lw v0, 0x90(sp)
    addiu a3, sp, 0xB4
    lw v1, 0xC(v0)
    addiu a0, v0, 0x8
    lw v0, 0x10(v0)
    sll v1, v1, 2
    jal func_000D71D0
    addu a1, v0, v1
    addiu s5, s5, 0x1
L002FD1C8:
    sltu v0, s5, s3
    bnez v0, L002FD194
    nop
    lw v0, 0xA8(sp)
    addiu a2, zero, 0x1
    addiu a3, sp, 0x90
    lw v1, 0x1C(v0)
    addiu a0, v0, 0x18
    lw v0, 0x20(v0)
    sll v1, v1, 3
    jal func_002FDFE0
    addu a1, v0, v1
    lw s3, 0x94(sp)
    beql s3, zero, L002FD248
    addiu s0, s0, 0x1
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002FD244
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002FD244
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002FD244:
    addiu s0, s0, 0x1
L002FD248:
    sltu v0, s0, s4
    bnel v0, zero, L002FD11C
    addiu a0, zero, 0x14
    lw v0, 0xBC(sp)
    sw v0, 0x0(s1)
    lw v0, 0xA8(sp)
    sw v0, 0x0(s2)
    lw v1, 0xAC(sp)
    beqz v1, L002FD27C
    sw v1, 0x4(s2)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002FD27C:
    lw s0, 0xAC(sp)
    beql s0, zero, L002FD2CC
    ld ra, 0x60(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002FD2C8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002FD2C8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002FD2C8:
    ld ra, 0x60(sp)
L002FD2CC:
    daddu v0, zero, zero
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

