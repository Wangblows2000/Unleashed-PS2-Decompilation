/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0010B540(void);
extern "C" void func_00118C60(void);
extern "C" void func_00118E10(void);
extern "C" void func_00137E60(void);
extern "C" void func_00137F90(void);
#pragma schedule off
extern "C" asm void func_001377F0(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a3, 0xA8(a0)
    beqz a3, L00137C60
    daddu s0, a0, zero
    lw a2, 0x8(a3)
    lui v0, 0x800
    b L0013785C
    ori a0, v0, 0x10
    addiu t0, a2, -0x1
L00137820:
    lw v0, 0x4(a3)
    sll v1, t0, 2
    addu v1, v1, t0
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    bnel v0, a0, L0013785C
    addiu a2, a2, -0x1
    lw v1, 0x4(v1)
    lw v0, 0x4(a1)
    bne v1, v0, L00137858
    nop
    b L0013786C
    addiu v0, zero, -0x1
L00137858:
    addiu a2, a2, -0x1
L0013785C:
    bgtzl a2, L00137820
    addiu t0, a2, -0x1
    addiu t0, zero, -0x1
    addiu v0, zero, -0x1
L0013786C:
    bnel t0, v0, L00137A9C
    lw v1, 0x0(a1)
    lw a2, 0x58(a3)
    b L001378B0
    daddu t0, zero, zero
    sll v0, t0, 2
L00137884:
    lw v1, 0x54(a3)
    addu a0, v0, t0
    sll a0, a0, 2
    lw v0, 0x4(a1)
    addu v1, v1, a0
    lw v1, 0x8(v1)
    bnel v1, v0, L001378B0
    addiu t0, t0, 0x1
    b L001378C4
    addiu v0, zero, -0x1
    addiu t0, t0, 0x1
L001378B0:
    slt v0, t0, a2
    bnel v0, zero, L00137884
    sll v0, t0, 2
    addiu t0, zero, -0x1
    addiu v0, zero, -0x1
L001378C4:
    beql t0, v0, L00137C64
    lw v1, 0x0(a1)
    lw v1, 0x0(a1)
    lui v0, 0x800
    sw v1, 0xB8(sp)
    lwc1 $f0, 0x4(a1)
    swc1 $f0, 0xBC(sp)
    lw v1, 0xB8(sp)
    and v0, v1, v0
    beql v0, zero, L00137904
    lui v0, 0x500
    lw v1, 0xBC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
    lui v0, 0x500
L00137904:
    sw t0, 0xB4(sp)
    ori v0, v0, 0x2
    addiu a0, sp, 0x74
    sw v0, 0xB0(sp)
    jal func_00118E10
    addiu s1, sp, 0x70
    jal func_00118E10
    addiu a0, sp, 0x7C
    addiu a0, sp, 0x74
    jal func_00118C60
    addiu a1, sp, 0xB8
    addiu a0, s1, 0xC
    jal func_00118C60
    addiu a1, sp, 0xB0
    addiu v0, zero, 0x2
    sw v0, 0x70(sp)
    lw v1, 0x58(s0)
    lw v0, 0x5C(s0)
    sltu at, v1, v0
    bnel at, zero, L00137968
    lw a1, 0x58(s0)
    sll a1, v1, 1
    jal func_00137F90
    addiu a0, s0, 0x54
    lw a1, 0x58(s0)
L00137968:
    addiu a0, zero, 0x14
    addiu v1, a1, 0x1
    sll v0, a1, 2
    addu v0, v0, a1
    sw v1, 0x58(s0)
    sll v1, v0, 2
    lw v0, 0x54(s0)
    jal func_0010B540
    addu a1, v0, v1
    daddu a0, v0, zero
    beql a0, zero, L001379A4
    lw a0, 0x7C(sp)
    jal func_00137E60
    addiu a1, sp, 0x70
    lw a0, 0x7C(sp)
L001379A4:
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L001379E0
    lw a0, 0x74(sp)
    lw a0, 0x80(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L001379DC
    sw v1, 0x4(a0)
    lw a0, 0x80(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001379DC:
    lw a0, 0x74(sp)
L001379E0:
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L00137A1C
    lw a0, 0xB0(sp)
    lw a0, 0x78(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00137A18
    sw v1, 0x4(a0)
    lw a0, 0x78(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00137A18:
    lw a0, 0xB0(sp)
L00137A1C:
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L00137A58
    lw a0, 0xB8(sp)
    lw a0, 0xB4(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00137A54
    sw v1, 0x4(a0)
    lw a0, 0xB4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00137A54:
    lw a0, 0xB8(sp)
L00137A58:
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L00137E4C
    ld ra, 0x20(sp)
    lw a0, 0xBC(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00137E48
    sw v1, 0x4(a0)
    lw a0, 0xBC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00137E48
    nop
    lw v1, 0x0(a1)
L00137A9C:
    lui v0, 0x800
    sw v1, 0xA8(sp)
    lwc1 $f0, 0x4(a1)
    swc1 $f0, 0xAC(sp)
    lw v1, 0xA8(sp)
    and v0, v1, v0
    beql v0, zero, L00137AD0
    lui v0, 0x500
    lw v1, 0xAC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
    lui v0, 0x500
L00137AD0:
    sw t0, 0xA4(sp)
    ori v0, v0, 0x2
    addiu a0, sp, 0x54
    sw v0, 0xA0(sp)
    jal func_00118E10
    addiu s1, sp, 0x50
    jal func_00118E10
    addiu a0, sp, 0x5C
    addiu a0, sp, 0x54
    jal func_00118C60
    addiu a1, sp, 0xA8
    addiu a0, s1, 0xC
    jal func_00118C60
    addiu a1, sp, 0xA0
    sw zero, 0x50(sp)
    lw v1, 0x58(s0)
    lw v0, 0x5C(s0)
    sltu at, v1, v0
    bnel at, zero, L00137B30
    lw a1, 0x58(s0)
    sll a1, v1, 1
    jal func_00137F90
    addiu a0, s0, 0x54
    lw a1, 0x58(s0)
L00137B30:
    addiu a0, zero, 0x14
    addiu v1, a1, 0x1
    sll v0, a1, 2
    addu v0, v0, a1
    sw v1, 0x58(s0)
    sll v1, v0, 2
    lw v0, 0x54(s0)
    jal func_0010B540
    addu a1, v0, v1
    daddu a0, v0, zero
    beql a0, zero, L00137B6C
    lw a0, 0x5C(sp)
    jal func_00137E60
    addiu a1, sp, 0x50
    lw a0, 0x5C(sp)
L00137B6C:
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L00137BA8
    lw a0, 0x54(sp)
    lw a0, 0x60(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00137BA4
    sw v1, 0x4(a0)
    lw a0, 0x60(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00137BA4:
    lw a0, 0x54(sp)
L00137BA8:
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L00137BE4
    lw a0, 0xA0(sp)
    lw a0, 0x58(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00137BE0
    sw v1, 0x4(a0)
    lw a0, 0x58(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00137BE0:
    lw a0, 0xA0(sp)
L00137BE4:
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L00137C20
    lw a0, 0xA8(sp)
    lw a0, 0xA4(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00137C1C
    sw v1, 0x4(a0)
    lw a0, 0xA4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00137C1C:
    lw a0, 0xA8(sp)
L00137C20:
    lui v1, 0x800
    and v1, a0, v1
    beqz v1, L00137E48
    nop
    lw a0, 0xAC(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00137E48
    sw v1, 0x4(a0)
    lw a0, 0xAC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00137E48
    nop
L00137C60:
    lw v1, 0x0(a1)
L00137C64:
    lui v0, 0x800
    sw v1, 0x98(sp)
    lwc1 $f0, 0x4(a1)
    swc1 $f0, 0x9C(sp)
    lw v1, 0x98(sp)
    and v0, v1, v0
    beql v0, zero, L00137C98
    lw v1, 0x0(a1)
    lw v1, 0x9C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
    lw v1, 0x0(a1)
L00137C98:
    lui v0, 0x800
    sw v1, 0x90(sp)
    lwc1 $f0, 0x4(a1)
    swc1 $f0, 0x94(sp)
    lw v1, 0x90(sp)
    and v0, v1, v0
    beql v0, zero, L00137CCC
    addiu a0, sp, 0x34
    lw v1, 0x94(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
    addiu a0, sp, 0x34
L00137CCC:
    jal func_00118E10
    addiu s1, sp, 0x30
    jal func_00118E10
    addiu a0, sp, 0x3C
    addiu a0, sp, 0x34
    jal func_00118C60
    addiu a1, sp, 0x98
    addiu a0, s1, 0xC
    jal func_00118C60
    addiu a1, sp, 0x90
    addiu v0, zero, 0x1
    sw v0, 0x30(sp)
    lw v1, 0x58(s0)
    lw v0, 0x5C(s0)
    sltu at, v1, v0
    bnel at, zero, L00137D20
    lw a1, 0x58(s0)
    sll a1, v1, 1
    jal func_00137F90
    addiu a0, s0, 0x54
    lw a1, 0x58(s0)
L00137D20:
    addiu a0, zero, 0x14
    addiu v1, a1, 0x1
    sll v0, a1, 2
    addu v0, v0, a1
    sw v1, 0x58(s0)
    sll v1, v0, 2
    lw v0, 0x54(s0)
    jal func_0010B540
    addu a1, v0, v1
    daddu a0, v0, zero
    beql a0, zero, L00137D5C
    lw a0, 0x3C(sp)
    jal func_00137E60
    addiu a1, sp, 0x30
    lw a0, 0x3C(sp)
L00137D5C:
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L00137D98
    lw a0, 0x34(sp)
    lw a0, 0x40(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00137D94
    sw v1, 0x4(a0)
    lw a0, 0x40(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00137D94:
    lw a0, 0x34(sp)
L00137D98:
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L00137DD4
    lw a0, 0x90(sp)
    lw a0, 0x38(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00137DD0
    sw v1, 0x4(a0)
    lw a0, 0x38(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00137DD0:
    lw a0, 0x90(sp)
L00137DD4:
    lui v1, 0x800
    and v1, a0, v1
    beql v1, zero, L00137E10
    lw a0, 0x98(sp)
    lw a0, 0x94(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00137E0C
    sw v1, 0x4(a0)
    lw a0, 0x94(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00137E0C:
    lw a0, 0x98(sp)
L00137E10:
    lui v1, 0x800
    and v1, a0, v1
    beqz v1, L00137E48
    nop
    lw a0, 0x9C(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, -0x1
    bnez v1, L00137E48
    sw v1, 0x4(a0)
    lw a0, 0x9C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00137E48:
    ld ra, 0x20(sp)
L00137E4C:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

