/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0013EB80(void);
extern "C" void func_001403C0(void);
extern "C" void func_001576B0(void);
#pragma schedule off
extern "C" asm void func_0011B5A0(void) {
    addiu sp, sp, -0x70
    lui v0, 0x100
    sd ra, 0x30(sp)
    ori v0, v0, 0x1
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    daddu s0, a2, zero
    sw v0, 0x58(sp)
    daddu a0, s0, zero
    addiu a1, sp, 0x6E
    addiu a2, zero, 0x2
    jalr ra, s1
    sw zero, 0x5C(sp)
    addiu v1, zero, 0x2
    beql v0, v1, L0011B710
    lhu v1, 0x6E(sp)
    lw a0, 0x80(s2)
    lui a1, 0x7B
    addiu a1, a1, -0x52A0
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x54(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0011B624
    sw a0, 0x50(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0011B624:
    lwc1 $f1, 0x44(s2)
    lw a0, 0x40(s2)
    lwc1 $f0, 0x54(sp)
    lw v1, 0x50(sp)
    lui v0, 0x800
    swc1 $f1, 0x68(sp)
    swc1 $f0, 0x44(s2)
    and v0, v1, v0
    beqz v0, L0011B65C
    sw v1, 0x40(s2)
    lw v1, 0x44(s2)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0011B65C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0011B694
    lw v1, 0x50(sp)
    lw a0, 0x68(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011B690
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011B690:
    lw v1, 0x50(sp)
L0011B694:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011B6CC
    lw v1, 0x58(sp)
    lw a0, 0x54(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011B6C8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011B6C8:
    lw v1, 0x58(sp)
L0011B6CC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011B8E8
    addiu v0, zero, -0x1
    lw v1, 0x5C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011B704
    sw v0, 0x4(v1)
    lw a0, 0x5C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011B704:
    addiu v0, zero, -0x1
    b L0011B8E8
    nop
L0011B710:
    ori v0, zero, 0xFAFA
    beql v1, v0, L0011B840
    daddu a1, s0, zero
    lw a0, 0x80(s2)
    lui a1, 0x7B
    addiu a1, a1, -0x5290
    jal func_0013EB80
    addiu a2, zero, -0x1
    lui v1, 0x800
    sw v0, 0x4C(sp)
    ori a0, v1, 0x10
    and v1, a0, v1
    beqz v1, L0011B754
    sw a0, 0x48(sp)
    lw v1, 0x4(v0)
    addiu v1, v1, 0x1
    sw v1, 0x4(v0)
L0011B754:
    lwc1 $f1, 0x44(s2)
    lw a0, 0x40(s2)
    lwc1 $f0, 0x4C(sp)
    lw v1, 0x48(sp)
    lui v0, 0x800
    swc1 $f1, 0x64(sp)
    swc1 $f0, 0x44(s2)
    and v0, v1, v0
    beqz v0, L0011B78C
    sw v1, 0x40(s2)
    lw v1, 0x44(s2)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0011B78C:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0011B7C4
    lw v1, 0x48(sp)
    lw a0, 0x64(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011B7C0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011B7C0:
    lw v1, 0x48(sp)
L0011B7C4:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011B7FC
    lw v1, 0x58(sp)
    lw a0, 0x4C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011B7F8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011B7F8:
    lw v1, 0x58(sp)
L0011B7FC:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011B8E8
    addiu v0, zero, -0x1
    lw v1, 0x5C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011B834
    sw v0, 0x4(v1)
    lw a0, 0x5C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011B834:
    addiu v0, zero, -0x1
    b L0011B8E8
    nop
L0011B840:
    daddu a2, s1, zero
    daddu a0, s2, zero
    jal func_001403C0
    addiu a3, sp, 0x58
    bnel v0, zero, L0011B8A0
    daddu a0, s2, zero
    lw v1, 0x58(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011B8E8
    addiu v0, zero, -0x1
    lw v1, 0x5C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011B894
    sw v0, 0x4(v1)
    lw a0, 0x5C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011B894:
    addiu v0, zero, -0x1
    b L0011B8E8
    nop
L0011B8A0:
    jal func_001576B0
    addiu a1, sp, 0x58
    lw v1, 0x58(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011B8E8
    daddu v0, zero, zero
    lw v1, 0x5C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011B8E4
    sw v0, 0x4(v1)
    lw a0, 0x5C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011B8E4:
    daddu v0, zero, zero
L0011B8E8:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

