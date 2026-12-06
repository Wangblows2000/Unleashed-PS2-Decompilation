/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void BasicString_ReplaceRange(void);
extern "C" void BasicString_Reserve(void);
extern "C" void func_000F2080(void);
extern "C" void func_000F2090(void);
extern "C" void func_00166C30(void);
extern "C" void func_00166C60(void);
extern "C" void func_00166D40(void);
extern "C" void func_002233A0(void);
extern "C" void func_00224C40(void);
extern "C" void func_002E7480(void);
extern "C" void func_002E74D0(void);
extern "C" void func_002E7D30(void);
extern "C" void func_002E7DE0(void);
extern "C" void func_002E7DF0(void);
extern "C" void func_002E7E00(void);
extern "C" void func_002E7E10(void);
extern "C" void func_002E7E60(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_002E79E0(void) {
    addiu sp, sp, -0x70
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    sq s0, 0x0(sp)
    jal func_000D6BD0
    addiu a0, zero, 0x1C
    daddu s2, v0, zero
    bnel s2, zero, L002E7A3C
    sw zero, 0x4(s2)
    lui v0, 0x78
    lui a1, 0x7D
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x250
    jal func_0067B560
    nop
    sw zero, 0x4(s2)
L002E7A3C:
    sw zero, 0x0(s2)
    lw s4, 0x0(s3)
    beql s4, zero, L002E7AFC
    lw s4, 0x4(s3)
    jal func_002E7480
    daddu a0, s1, zero
    daddu a0, v0, zero
    addiu a1, zero, 0x1
    jal func_002E7E60
    daddu a2, zero, zero
    sw zero, 0x4(v0)
    sw zero, 0x0(v0)
    lw a1, 0x0(s4)
    beqz a1, L002E7A90
    daddu s0, v0, zero
    jal func_002E79E0
    daddu a0, s1, zero
    sw v0, 0x0(s0)
    addiu a0, v0, 0x8
    jal func_00166D40
    daddu a1, s0, zero
L002E7A90:
    lw a1, 0x4(s4)
    beql a1, zero, L002E7AB8
    daddu a0, s1, zero
    jal func_002E79E0
    daddu a0, s1, zero
    sw v0, 0x4(s0)
    addiu a0, v0, 0x8
    jal func_00166D40
    daddu a1, s0, zero
    daddu a0, s1, zero
L002E7AB8:
    jal func_002E74D0
    nop
    daddu a0, v0, zero
    addiu a1, s0, 0xC
    jal func_002E7E10
    addiu a2, s4, 0xC
    jal func_00166C60
    daddu a0, s4, zero
    daddu a1, v0, zero
    jal func_00166C30
    daddu a0, s0, zero
    sw s0, 0x0(s2)
    lw v0, 0x8(s0)
    andi v0, v0, 0x1
    or v0, s2, v0
    sw v0, 0x8(s0)
    lw s4, 0x4(s3)
L002E7AFC:
    beql s4, zero, L002E7BB4
    addiu s1, s2, 0xC
    jal func_002E7480
    daddu a0, s1, zero
    daddu a0, v0, zero
    addiu a1, zero, 0x1
    jal func_002E7E60
    daddu a2, zero, zero
    sw zero, 0x4(v0)
    sw zero, 0x0(v0)
    lw a1, 0x0(s4)
    beqz a1, L002E7B48
    daddu s0, v0, zero
    jal func_002E79E0
    daddu a0, s1, zero
    sw v0, 0x0(s0)
    addiu a0, v0, 0x8
    jal func_00166D40
    daddu a1, s0, zero
L002E7B48:
    lw a1, 0x4(s4)
    beql a1, zero, L002E7B70
    daddu a0, s1, zero
    jal func_002E79E0
    daddu a0, s1, zero
    sw v0, 0x4(s0)
    addiu a0, v0, 0x8
    jal func_00166D40
    daddu a1, s0, zero
    daddu a0, s1, zero
L002E7B70:
    jal func_002E74D0
    nop
    daddu a0, v0, zero
    addiu a1, s0, 0xC
    jal func_002E7E10
    addiu a2, s4, 0xC
    jal func_00166C60
    daddu a0, s4, zero
    daddu a1, v0, zero
    jal func_00166C30
    daddu a0, s0, zero
    sw s0, 0x4(s2)
    lw v0, 0x8(s0)
    andi v0, v0, 0x1
    or v0, s2, v0
    sw v0, 0x8(s0)
    addiu s1, s2, 0xC
L002E7BB4:
    beql s1, zero, L002E7CE0
    lw v0, 0x8(s3)
    jal func_002233A0
    addiu a0, s3, 0xC
    daddu a1, v0, zero
    jal func_00224C40
    daddu a0, s1, zero
    jal func_000F2080
    addiu a0, s3, 0xC
    lw v0, 0x0(v0)
    andi v0, v0, 0x1
    bnel v0, zero, L002E7C18
    daddu a0, s1, zero
    jal func_000F2080
    addiu a0, s3, 0xC
    daddu s0, v0, zero
    jal func_000F2090
    daddu a0, s1, zero
    lwc1 $f2, 0x0(s0)
    lwc1 $f1, 0x4(s0)
    lwc1 $f0, 0x8(s0)
    swc1 $f2, 0x0(v0)
    swc1 $f1, 0x4(v0)
    b L002E7C98
    swc1 $f0, 0x8(v0)
L002E7C18:
    jal func_002E7E00
    nop
    daddu a0, zero, zero
L002E7C24:
    sll v1, a0, 2
    addu v1, v0, v1
    addiu a0, a0, 0x1
    sw zero, 0x0(v1)
    sltiu v1, a0, 0x3
    bnez v1, L002E7C24
    nop
    jal func_000F2080
    addiu a0, s3, 0xC
    lw a1, 0x4(v0)
    jal BasicString_Reserve
    daddu a0, s1, zero
    jal func_000F2080
    addiu a0, s3, 0xC
    addiu s4, v0, 0x4
    jal func_000F2080
    addiu a0, s3, 0xC
    addiu s0, v0, 0x8
    jal func_000F2080
    addiu a0, s3, 0xC
    lw t0, 0x0(s0)
    daddu a0, s1, zero
    lw v1, 0x0(s4)
    daddu a1, zero, zero
    lw a3, 0x8(v0)
    daddu a2, zero, zero
    lb t1, 0x6C(sp)
    jal BasicString_ReplaceRange
    addu t0, t0, v1
L002E7C98:
    jal func_000D6BD0
    addiu a0, zero, 0x18
    beqz v0, L002E7CD8
    daddu s0, v0, zero
    lw s4, 0x18(s3)
    jal func_002E7DF0
    addiu a0, s0, 0x4
    jal func_002E7DE0
    addiu a0, s0, 0xC
    addiu v0, s1, 0xC
    addiu a0, s0, 0x4
    sw v0, 0x0(s0)
    jal func_002E7D30
    addiu a1, s4, 0x4
    lw v0, 0x14(s4)
    sw v0, 0x14(s0)
L002E7CD8:
    sw s0, 0xC(s1)
    lw v0, 0x8(s3)
L002E7CE0:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L002E7D00
    lw v1, 0x8(s2)
    lw v0, 0x8(s2)
    ori v0, v0, 0x1
    b L002E7D0C
    sw v0, 0x8(s2)
L002E7D00:
    addiu v0, zero, -0x2
    and v0, v1, v0
    sw v0, 0x8(s2)
L002E7D0C:
    daddu v0, s2, zero
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

