/* ASM FALLBACK: inlined singleton getters and local string-table loops not reproduced in C */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_002173B0(void);
extern "C" void func_002194A0(void);
extern "C" void func_00286430(void);
extern "C" void func_002C5C30(void);
extern "C" void func_003367D0(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_00336970(void) {
    addiu sp, sp, -0x80
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lbu v1, 0x4C(a0)
    andi v1, v1, 0x1
    bnez v1, L00336C68
    daddu s2, a0, zero
    jal func_003367D0
    nop
    lbu v1, 0x4C(s2)
    dsll32 v1, v1, 29
    dsrl32 v1, v1, 31
    bnel v1, zero, L00336C6C
    ld ra, 0x30(sp)
    lui v1, 0x76
    lui a0, 0x76
    lwc1 $f2, -0x110(v1)
    daddu s0, zero, zero
    lwc1 $f1, -0x10C(a0)
    lui v1, 0x76
    lwc1 $f0, -0x108(v1)
    swc1 $f2, 0x70(sp)
    swc1 $f1, 0x74(sp)
    b L003369F4
    swc1 $f0, 0x78(sp)
L003369DC:
    jal func_002173B0
    addiu a0, s2, 0x1D8
    bnel v0, zero, L003369F4
    addiu s0, s0, 0x1
    b L00336A0C
    daddu v1, zero, zero
L003369F4:
    sll v1, s0, 2
    addu v1, v1, sp
    lw a1, 0x70(v1)
    bnez a1, L003369DC
    nop
    daddiu v1, zero, 0x1
L00336A0C:
    beqz v1, L00336C68
    nop
    lw v0, -0x52B0(gp)
    bnez v0, L00336A68
    lw s1, 0x6C(s2)
    lb v0, -0x533C(gp)
    bnez v0, L00336A5C
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x6960
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L00336A5C:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L00336A68:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    lw v1, 0x8(v0)
    andi v1, v1, 0xC0
    beql v1, zero, L00336A9C
    lw v1, 0x6C(s2)
    addiu v1, s1, 0x1
    bgez v1, L00336A98
    andi s1, v1, 0x1
    beqz s1, L00336A98
    nop
    addiu s1, s1, -0x2
L00336A98:
    lw v1, 0x6C(s2)
L00336A9C:
    beql s1, v1, L00336B74
    lw s0, 0x6C(s2)
    sw s1, 0x6C(s2)
    lui v0, 0x76
    lwc1 $f2, -0x100(v0)
    daddu s0, zero, zero
    lui v0, 0x76
    lwc1 $f1, -0xFC(v0)
    swc1 $f2, 0x50(sp)
    lui v0, 0x76
    lwc1 $f0, -0xF8(v0)
    swc1 $f1, 0x54(sp)
    b L00336B44
    swc1 $f0, 0x58(sp)
L00336AD4:
    bnel s0, s1, L00336B14
    lui a3, 0x7D
    lui a3, 0x7D
    addiu a0, sp, 0x48
    addiu a1, s2, 0x1D8
    addiu a3, a3, 0x52E8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x48
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal func_00286430
    sw v0, 0x48(sp)
    b L00336B44
    addiu s0, s0, 0x1
L00336B14:
    addiu a0, sp, 0x40
    addiu a1, s2, 0x1D8
    addiu a3, a3, 0x4FB8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x40
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal func_00286430
    sw v0, 0x40(sp)
    addiu s0, s0, 0x1
L00336B44:
    sll v0, s0, 2
    addu v0, v0, sp
    lw a2, 0x50(v0)
    bnez a2, L00336AD4
    nop
    lui v0, 0xF
    addiu a1, zero, 0x10
    ori a0, v0, 0x3A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    lw s0, 0x6C(s2)
L00336B74:
    bltz s0, L00336C68
    nop
    lw v0, -0x52B0(gp)
    bnel v0, zero, L00336BD4
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L00336BC4
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0x6960
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L00336BC4:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L00336BD4:
    jal func_000E19A0
    nop
    lw v1, 0x8(v0)
    andi v1, v1, 0x1
    beqz v1, L00336C68
    nop
    lwc1 $f1, -0x64E0(gp)
    sll v0, s0, 2
    lwc1 $f0, -0x64DC(gp)
    lui a3, 0x7D
    addu v0, v0, sp
    addiu a0, sp, 0x60
    swc1 $f1, 0x68(sp)
    addiu a1, s2, 0x1D8
    swc1 $f0, 0x6C(sp)
    addiu a3, a3, 0x52F0
    lw a2, 0x68(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal func_00286430
    sw v0, 0x60(sp)
    lbu a0, 0x4C(s2)
    addiu v1, zero, -0x5
    lui v0, 0x10
    daddiu a3, zero, 0x4
    addiu a2, zero, 0x1
    addiu a1, zero, 0x10
    and v1, a0, v1
    ori a0, v0, 0x3A9
    or v0, v1, a3
    daddu a3, zero, zero
    jal func_002C5C30
    sb v0, 0x4C(s2)
L00336C68:
    ld ra, 0x30(sp)
L00336C6C:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

