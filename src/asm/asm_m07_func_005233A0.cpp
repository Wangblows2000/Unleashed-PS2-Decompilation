/* ASM FALLBACK: library code with pipeline nops not emitted by mwccps2 3.0.1 -O4,s game settings */
#include "common.h"
extern "C" void func_00522D50(void);
extern "C" void func_00522F20(void);
extern "C" void func_00523300(void);
extern "C" void func_00523900(void);
extern "C" void func_0052F570(void);
extern "C" void func_00536A60(void);
#pragma schedule off
extern "C" asm void func_005233A0(void) {
    addiu sp, sp, -0x70
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, zero, zero
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    lui a0, 0x77
    sq s1, 0x10(sp)
    daddu s3, a1, zero
    daddu s2, a2, zero
    daddu s1, a3, zero
    addiu a0, a0, -0x7410
    jal func_00523300
    sq s0, 0x0(sp)
    lui a1, 0x8A
    addiu a0, zero, 0x1
    jal func_00536A60
    addiu a1, a1, -0x3920
    lw s0, 0x8(s3)
    lui v1, 0x8A
    daddu a0, zero, zero
    sw zero, -0x377C(v1)
    lw v1, 0x4(s3)
    slt at, a0, v1
    beqz at, L00523618
    nop
    lw v1, 0x10(s0)
L00523414:
    lui v0, 0x8A
    beqz s1, L00523430
    sw v1, -0x3780(v0)
    sll v0, v1, 2
    addu v0, s1, v0
    lw s5, 0x0(v0)
    nop
L00523430:
    lw a1, 0x0(s3)
    jal func_00523900
    daddu a0, s5, zero
    bnez v0, L005235D8
    nop
    lui v0, 0x8A
    lui v1, 0x8A
    lw a0, -0x3790(v0)
    lui t0, 0x8A
    lui a2, 0x8A
    lui a3, 0x8A
    lui a1, 0x8A
    sw a0, -0x378C(v1)
    lui v0, 0x8A
    lw t2, 0x18(s0)
    lui a0, 0x8A
    lw t1, -0x3788(v0)
    lui v1, 0x8A
    addiu a0, a0, -0x3790
    sw t2, -0x3790(t0)
    lw t0, 0x14(s4)
    sll t2, t2, 3
    lui v0, 0x8A
    sw t1, -0x3784(a2)
    addu a2, t0, t2
    sw a2, -0x3774(a3)
    lw a2, 0x1C(s0)
    sw a2, -0x3788(a1)
    lw a1, 0x1C(s4)
    sll a2, a2, 3
    addu a1, a1, a2
    sw zero, -0x3758(v0)
    jal func_00522D50
    sw a1, -0x3770(v1)
    beqz v0, L005235D8
    nop
    lui v0, 0x8A
    lui v1, 0x8A
    lw a0, -0x36C8(v0)
    lw a1, -0x36CC(v1)
    lui v0, 0x8A
    lw v0, -0x3968(v0)
    lui v1, 0x8A
    or a0, a1, a0
    beqz v0, L005234F8
    sw a0, -0x36CC(v1)
    lui a0, 0x77
    jal func_00523300
    addiu a0, a0, -0x7410
    nop
L005234F8:
    lui v0, 0x8A
    lw v0, -0x36C8(v0)
    addiu a0, zero, 0x2
    andi v1, v0, 0x1F
    beq v1, a0, L00523580
    nop
    addiu v0, zero, 0x3
    beq v1, v0, L00523568
    nop
    addiu v0, zero, 0x8
    beq v1, v0, L00523558
    nop
    addiu v0, zero, 0x10
    beq v1, v0, L00523548
    nop
    beqz v1, L00523590
    nop
    b L00523590
    nop
    nop
L00523548:
    jal func_00536A60
    lw a1, -0x42E0(gp)
    b L00523590
    nop
L00523558:
    jal func_00536A60
    lw a1, -0x42E0(gp)
    b L00523590
    nop
L00523568:
    lw a1, -0x42E0(gp)
    jal func_00536A60
    daddu a0, v0, zero
    b L00523590
    nop
    nop
L00523580:
    lw a1, -0x42E0(gp)
    jal func_00536A60
    addiu a0, zero, 0x3
    nop
L00523590:
    lui v0, 0x8A
    lw a0, -0x3770(v0)
    lw v1, 0x0(a0)
    lui v0, 0xFF
    and v0, v1, v0
    beqz v0, L005235D0
    nop
    lw v1, 0x20(s0)
    daddu a2, s2, zero
    lw v0, 0x24(s4)
    sll v1, v1, 3
    jal func_0052F570
    addu a1, v0, v1
    addiu v1, zero, 0x1
    b L005235D8
    sw v1, -0x4250(gp)
L005235D0:
    jal func_00522F20
    daddu a1, s2, zero
L005235D8:
    lui v1, 0x8A
    lw v1, -0x3754(v1)
    bnez v1, L00523600
    nop
    lui a0, 0x8A
    lui v1, 0x8A
    lw a0, -0x377C(a0)
    addiu s0, s0, 0x24
    addiu a0, a0, 0x1
    sw a0, -0x377C(v1)
L00523600:
    lui v1, 0x8A
    lw a0, -0x377C(v1)
    lw v1, 0x4(s3)
    slt v1, a0, v1
    bnel v1, zero, L00523414
    lw v1, 0x10(s0)
L00523618:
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

