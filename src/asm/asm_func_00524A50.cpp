/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0051E4D0(void);
extern "C" void func_00523CE0(void);
extern "C" void func_00536390(void);
extern "C" void func_005363A0(void);
extern "C" void func_005363C0(void);
extern "C" void func_005363D0(void);
extern "C" void func_005363E0(void);
extern "C" void func_00536410(void);
extern "C" void func_005381A0(void);
extern "C" void func_00538210(void);
extern "C" void func_00538270(void);
#pragma schedule off
extern "C" asm void func_00524A50(void) {
    addiu sp, sp, -0x70
    lui v0, 0x4000
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x1C(a0)
    lw s1, 0x4(v1)
    lw v1, 0x40(s1)
    and v0, v1, v0
    beqz v0, L00524A88
    lw s0, 0x38(a0)
    addiu s0, zero, 0x1
L00524A88:
    andi v0, v1, 0x20
    lw a0, 0xB0(s1)
    not v1, v0
    lw t0, -0x414C(gp)
    lui v0, 0x8A
    lw a2, 0x44(s1)
    lw a1, -0x36D0(v0)
    andi a0, a0, 0x20
    and a3, t0, v1
    not a0, a0
    lw v1, 0xB4(s1)
    and a0, t0, a0
    lui v0, 0x8A
    or a1, a2, a1
    lw v0, -0x3684(v0)
    or s3, a3, a1
    or v1, v1, a0
    bne s3, v0, L00524AE4
    ori s2, v1, 0x200
    lui v0, 0x8A
    lw v0, -0x3680(v0)
    beql s2, v0, L00524B10
    addiu v0, zero, 0x1
L00524AE4:
    addiu a0, sp, 0x50
    daddu a1, s3, zero
    jal func_005363E0
    daddu a2, s2, zero
    jal func_00536410
    addiu a0, sp, 0x50
    lui v1, 0x8A
    lui v0, 0x8A
    sw s3, -0x3684(v1)
    sw s2, -0x3680(v0)
    addiu v0, zero, 0x1
L00524B10:
    bnel s0, v0, L00524B30
    daddu a0, s1, zero
    jal func_00536390
    daddu a0, s1, zero
    jal func_005363A0
    addiu a0, s1, 0x70
    b L00524B44
    lw v1, 0x50(s1)
L00524B30:
    jal func_005363C0
    nop
    jal func_005363D0
    addiu a0, s1, 0x70
    lw v1, 0x50(s1)
L00524B44:
    addiu v0, zero, 0x4000
    andi v1, v1, 0x7F00
    beq v1, v0, L00524BD4
    lw s0, 0xC0(s1)
    addiu v0, zero, 0x1000
    beql v1, v0, L00524BD8
    andi v1, s0, 0x7F00
    addiu v0, zero, 0x800
    beq v1, v0, L00524BD4
    nop
    addiu v0, zero, 0x2000
    beq v1, v0, L00524BB4
    nop
    addiu v0, zero, 0x400
    beq v1, v0, L00524B8C
    nop
    b L00524BD4
    nop
L00524B8C:
    lui v1, 0x8A
    lui a0, 0x77
    lw v1, -0x36C8(v1)
    lui v0, 0x8A
    addiu a0, a0, -0x4AD0
    ori v1, v1, 0x10
    jal func_0051E4D0
    sw v1, -0x36C8(v0)
    b L00524BD4
    nop
L00524BB4:
    lui v1, 0x8A
    lui a0, 0x77
    lw v1, -0x36C8(v1)
    lui v0, 0x8A
    addiu a0, a0, -0x4AD0
    ori v1, v1, 0x8
    jal func_0051E4D0
    sw v1, -0x36C8(v0)
L00524BD4:
    andi v1, s0, 0x7F00
L00524BD8:
    addiu v0, zero, 0x4000
    beql v1, v0, L00524CA4
    daddu s2, zero, zero
    addiu v0, zero, 0x1000
    beq v1, v0, L00524CA0
    nop
    addiu v0, zero, 0x800
    beq v1, v0, L00524CA0
    nop
    addiu v0, zero, 0x200
    beq v1, v0, L00524C78
    nop
    addiu v0, zero, 0x2000
    beq v1, v0, L00524C50
    nop
    addiu v0, zero, 0x400
    beq v1, v0, L00524C28
    nop
    b L00524C90
    lui v1, 0x8A
L00524C28:
    lui v1, 0x8A
    lui a0, 0x77
    lw v1, -0x36C8(v1)
    lui v0, 0x8A
    addiu a0, a0, -0x4AD0
    ori v1, v1, 0x3
    jal func_0051E4D0
    sw v1, -0x36C8(v0)
    b L00524CA0
    nop
L00524C50:
    lui v1, 0x8A
    lui a0, 0x77
    lw v1, -0x36C8(v1)
    lui v0, 0x8A
    addiu a0, a0, -0x4AD0
    ori v1, v1, 0x2
    jal func_0051E4D0
    sw v1, -0x36C8(v0)
    b L00524CA0
    nop
L00524C78:
    lui v1, 0x8A
    lui v0, 0x8A
    lw v1, -0x36C8(v1)
    ori v1, v1, 0x5
    b L00524CA0
    sw v1, -0x36C8(v0)
L00524C90:
    lui v0, 0x8A
    lw v1, -0x36C8(v1)
    ori v1, v1, 0x1
    sw v1, -0x36C8(v0)
L00524CA0:
    daddu s2, zero, zero
L00524CA4:
    daddu s0, s1, zero
L00524CA8:
    lwu t0, 0x48(s0)
    addiu v0, s2, 0x42
    dsll32 a2, v0, 0
    addiu v1, zero, 0xFF
    dsll32 v0, v1, 0
    lw a1, -0x422C(gp)
    dsll a3, t0, 16
    or v0, v1, v0
    or a3, t0, a3
    lw a0, -0x4230(gp)
    and a3, a3, v0
    dsra32 a2, a2, 0
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x422C(gp)
    lw a1, -0x422C(gp)
    addiu v0, s2, 0x47
    dsll32 a2, v0, 0
    lw a0, -0x4230(gp)
    addiu v0, a1, 0x1
    sw v0, -0x422C(gp)
    lwu a3, 0x3C(s0)
    jal func_00538270
    dsra32 a2, a2, 0
    lw v1, 0x40(s0)
    lui v0, 0x1
    and v0, v1, v0
    beql v0, zero, L00524D20
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L00524D20:
    sll v1, v0, 3
    addiu a0, s2, 0x4E
    lui v0, 0x77
    dsll32 a2, a0, 0
    addiu v0, v0, -0x7380
    lw a1, -0x422C(gp)
    addu v0, v0, v1
    lw a0, -0x4230(gp)
    ld a3, 0x8(v0)
    dsra32 a2, a2, 0
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x422C(gp)
    addiu s2, s2, 0x1
    slti v0, s2, 0x2
    bnez v0, L00524CA8
    addiu s0, s0, 0x70
    addiu a0, s1, 0x50
    jal func_00523CE0
    addiu a1, s1, 0xC0
    lw v1, -0x424C(gp)
    lui v0, 0x8A
    bnez v1, L00524DB8
    sw zero, -0x36C0(v0)
    lui v0, 0x8A
    lw v0, -0x3710(v0)
    bnel v0, zero, L00524DB0
    addiu v1, zero, 0x1
    lui v0, 0x8A
    lw v0, -0x36E0(v0)
    bnel v0, zero, L00524DBC
    lw a2, -0x422C(gp)
    lw v0, -0x4254(gp)
    beqz v0, L00524DB8
    nop
    addiu v1, zero, 0x1
L00524DB0:
    lui v0, 0x8A
    sw v1, -0x36C0(v0)
L00524DB8:
    lw a2, -0x422C(gp)
L00524DBC:
    lui a0, 0x8A
    addiu a0, a0, -0x3640
    jal func_005381A0
    addiu a1, zero, 0x100
    sw v0, -0x4230(gp)
    jal func_00538210
    daddu a0, v0, zero
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

