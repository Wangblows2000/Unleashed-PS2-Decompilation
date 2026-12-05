/* ASM FALLBACK: 3 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00126960(void);
extern "C" void func_001386C0(void);
extern "C" void func_0013BC30(void);
extern "C" void func_0013C050(void);
#pragma schedule off
extern "C" asm void func_00126540(void) {
    addiu sp, sp, -0x80
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    lw v1, 0x0(a1)
    daddu s0, a2, zero
    beq v1, s0, L00126614
    daddu s1, a1, zero
    addiu v0, zero, 0x136
    bnel v1, v0, L00126584
    slti at, s0, 0x100
    addiu v0, zero, 0x102
    beql s0, v0, L00126618
    lui v0, 0x100
    slti at, s0, 0x100
L00126584:
    bnez at, L00126600
    nop
    addiu v0, zero, 0x105
    beql s0, v0, L001265DC
    lui v0, 0x7B
    addiu v0, zero, 0x104
    beql s0, v0, L001265D4
    lui v0, 0x7B
    addiu v0, zero, 0x103
    beql s0, v0, L001265CC
    lui v0, 0x7B
    addiu v0, zero, 0x102
    beql s0, v0, L001265C4
    lui v0, 0x7B
    b L001265E4
    addiu a0, s1, 0x10
L001265C4:
    b L001265EC
    addiu v0, v0, -0x4BE0
L001265CC:
    b L001265EC
    addiu v0, v0, -0x4BF0
L001265D4:
    b L001265EC
    addiu v0, v0, -0x4BF8
L001265DC:
    b L001265EC
    addiu v0, v0, -0x4C00
L001265E4:
    jal func_0013BC30
    daddu a1, s0, zero
L001265EC:
    lui a1, 0x7B
    daddu a2, v0, zero
    daddu a0, s1, zero
    jal func_00126960
    addiu a1, a1, -0x4C10
L00126600:
    lui a1, 0x7B
    daddu a0, s1, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    daddu a2, s0, zero
L00126614:
    lui v0, 0x100
L00126618:
    addiu v1, zero, 0x105
    ori v0, v0, 0x1
    sw zero, 0x6C(sp)
    beq s0, v1, L00126808
    sw v0, 0x68(sp)
    addiu v1, zero, 0x104
    beql s0, v1, L0012675C
    lw a2, 0x2C(s1)
    addiu v0, zero, 0x103
    beql s0, v0, L001266D8
    lw v0, 0x48(s1)
    addiu v0, zero, 0x102
    beql s0, v0, L00126658
    lw a1, 0x4(s1)
    b L001268BC
    addiu a0, s1, 0x10
L00126658:
    addiu a0, sp, 0x60
    lw a2, 0x28(s1)
    jal func_001386C0
    addiu a3, zero, -0x1
    lw a0, 0x60(sp)
    lui v1, 0x800
    lw a2, 0x68(sp)
    lw v0, 0x6C(sp)
    lw a1, 0x64(sp)
    and v1, a0, v1
    sw a0, 0x68(sp)
    beqz v1, L00126698
    sw a1, 0x6C(sp)
    lw v1, 0x4(a1)
    addiu v1, v1, 0x1
    sw v1, 0x4(a1)
L00126698:
    lui v1, 0x800
    and v1, a2, v1
    beqz v1, L001268B8
    nop
    dsll32 a0, v0, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001268B8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L001268B8
    nop
L001266D8:
    addiu a0, sp, 0x58
    lw a1, 0x4(s1)
    lw a2, 0x28(s1)
    jal func_001386C0
    addiu a3, v0, -0x1
    lw a0, 0x58(sp)
    lui v1, 0x800
    lw a2, 0x68(sp)
    lw v0, 0x6C(sp)
    lw a1, 0x5C(sp)
    and v1, a0, v1
    sw a0, 0x68(sp)
    beqz v1, L0012671C
    sw a1, 0x6C(sp)
    lw v1, 0x4(a1)
    addiu v1, v1, 0x1
    sw v1, 0x4(a1)
L0012671C:
    lui v1, 0x800
    and v1, a2, v1
    beqz v1, L001268B8
    nop
    dsll32 a0, v0, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001268B8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L001268B8
    nop
L0012675C:
    lui v1, 0x500
    ori a1, v1, 0x2
    lui a0, 0x800
    and a0, a1, a0
    daddu v1, zero, zero
    sw a1, 0x50(sp)
    sw a1, 0x68(sp)
    sw a2, 0x54(sp)
    beqz a0, L00126790
    sw a2, 0x6C(sp)
    lw a0, 0x4(a2)
    addiu a0, a0, 0x1
    sw a0, 0x4(a2)
L00126790:
    lui a0, 0x800
    and v0, v0, a0
    beql v0, zero, L001267CC
    lw v1, 0x50(sp)
    dsll32 a0, v1, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001267C8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001267C8:
    lw v1, 0x50(sp)
L001267CC:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001268B8
    nop
    lw a0, 0x54(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001268B8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L001268B8
    nop
L00126808:
    lui a0, 0x500
    sw zero, 0x4C(sp)
    ori a1, a0, 0x4
    daddu v1, zero, zero
    lwc1 $f0, 0x30(s1)
    lui a0, 0x800
    and a0, a1, a0
    sw a1, 0x48(sp)
    sw a1, 0x68(sp)
    swc1 $f0, 0x4C(sp)
    lw a1, 0x4C(sp)
    beqz a0, L00126848
    sw a1, 0x6C(sp)
    lw a0, 0x4(a1)
    addiu a0, a0, 0x1
    sw a0, 0x4(a1)
L00126848:
    lui a0, 0x800
    and v0, v0, a0
    beql v0, zero, L00126884
    lw v1, 0x48(sp)
    dsll32 a0, v1, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00126880
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00126880:
    lw v1, 0x48(sp)
L00126884:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001268B8
    nop
    lw a0, 0x4C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001268B8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001268B8:
    addiu a0, s1, 0x10
L001268BC:
    jal func_0013C050
    nop
    lwc1 $f1, 0x68(sp)
    lw v1, 0x68(sp)
    sw v0, 0x0(s1)
    lwc1 $f0, 0x6C(sp)
    lui v0, 0x800
    swc1 $f1, 0x0(s2)
    and v0, v1, v0
    beqz v0, L0012690C
    swc1 $f0, 0x4(s2)
    lw a0, 0x6C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0012690C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0012690C:
    ld ra, 0x30(sp)
    daddu v0, zero, zero
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

