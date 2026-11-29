/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0051E680(void);
extern "C" void func_005245F0(void);
extern "C" void func_00536CA0(void);
extern "C" void func_00536CE0(void);
extern "C" void func_00538270(void);
#pragma schedule off
extern "C" asm void func_00523CE0(void) {
    addiu sp, sp, -0xC0
    addiu t1, zero, 0x2
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v0, -0x42A8(gp)
    bnez v0, L00523D20
    daddu a3, zero, zero
    b L0052426C
    addiu v0, zero, -0x1
L00523D20:
    lw s0, 0x4(v0)
    bnel s0, zero, L00523D34
    lhu v1, 0x6(a0)
    b L0052426C
    addiu v0, zero, -0x1
L00523D34:
    lhu v0, 0x6(a1)
    sw a0, 0xB8(sp)
    bne v1, v0, L00523D48
    sw a1, 0xBC(sp)
    addiu t1, zero, 0x1
L00523D48:
    lw v0, -0x4228(gp)
    lui a1, 0x8A
    daddu t0, zero, zero
    addiu a2, sp, 0xB8
    addiu a1, a1, -0x36B0
    addiu a0, sp, 0xB0
    addiu v1, sp, 0xA8
    addiu t5, zero, 0x1
L00523D68:
    beqz v0, L00523DA0
    nop
    lw t3, 0x0(a2)
    lw t2, 0x14(a1)
    lhu t3, 0x6(t3)
    beq t2, t3, L00523D88
    nop
    daddu a3, t5, zero
L00523D88:
    andi t3, t3, 0xFFFF
    sll t2, t3, 2
    addu t2, t2, t3
    sll t2, t2, 4
    addu t2, s0, t2
    sw t2, 0x0(a0)
L00523DA0:
    lw t3, 0x0(a2)
    addiu t0, t0, 0x1
    addiu a0, a0, 0x4
    sltiu t2, t0, 0x2
    lhu t4, 0x6(t3)
    addiu a2, a2, 0x4
    sll t3, t4, 2
    sw t4, 0x14(a1)
    addu t3, t3, t4
    addiu a1, a1, 0x4
    sll t3, t3, 4
    addu t3, s0, t3
    sw t3, 0x0(v1)
    bnez t2, L00523D68
    addiu v1, v1, 0x4
    lw v0, -0x4228(gp)
    beql v0, zero, L00523E34
    lw a2, 0xBC(sp)
    beqz a3, L00523E30
    nop
    daddu a1, t1, zero
    jalr ra, v0
    addiu a0, sp, 0xB0
    bgezl v0, L00523E0C
    addiu v1, zero, 0x2
    b L00524270
    ld ra, 0x70(sp)
L00523E0C:
    bne v0, v1, L00523E30
    nop
    lw a1, -0x422C(gp)
    addiu a2, zero, 0x3F
    lw a0, -0x4230(gp)
    daddu a3, zero, zero
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x422C(gp)
L00523E30:
    lw a2, 0xBC(sp)
L00523E34:
    addiu v0, zero, 0xFF
    dsll32 v1, v0, 0
    lw a1, -0x422C(gp)
    ori v0, zero, 0xFFFF
    lw a0, -0x4230(gp)
    lwu a3, 0x10(a2)
    or v0, v0, v1
    addiu v1, a1, 0x1
    sw v1, -0x422C(gp)
    addiu a2, zero, 0x3B
    dsll v1, a3, 16
    or v1, v1, a3
    jal func_00538270
    and a3, v1, v0
    lw v0, 0xA8(sp)
    daddu s1, zero, zero
    lw v1, 0xAC(sp)
    addiu s4, sp, 0xB8
    addiu s3, sp, 0x80
    addiu s2, sp, 0x90
    ld a1, 0x10(v0)
    ld a0, 0x18(v0)
    sd a1, 0x90(sp)
    ld v0, 0x10(v1)
    sd a0, 0x80(sp)
    sd v0, 0x98(sp)
    ld v0, 0x18(v1)
    sd v0, 0x88(sp)
L00523EA4:
    lw a1, 0x0(s4)
    lhu v1, 0x6(a1)
    sll v0, v1, 2
    addu v0, v0, v1
    sll v0, v0, 4
    addu v0, s0, v0
    lw s5, 0x4C(v0)
    jal func_005245F0
    daddu a0, s1, zero
    lw v0, 0x0(s4)
    lw v0, 0x0(v0)
    andi v0, v0, 0x10
    beqz v0, L00523EF8
    nop
    andi v0, zero, 0x1
    lbu a0, 0x4(s3)
    sll v1, v0, 2
    addiu v0, zero, -0x5
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x4(s3)
L00523EF8:
    lw v0, 0x0(s4)
    lw v1, 0x0(v0)
    andi v0, v1, 0x1
    bnez v0, L00523F60
    nop
    andi v1, v1, 0xF
    addiu v0, zero, 0x4
    beq v1, v0, L00523F38
    addiu a0, zero, 0x3
    addiu v0, zero, 0x2
    beq v1, v0, L00523F30
    nop
    b L00523F40
    nop
L00523F30:
    b L00523F40
    addiu a0, zero, 0x1
L00523F38:
    addiu a0, zero, 0x2
    nop
L00523F40:
    andi v0, a0, 0x3
    lbu a0, 0x4(s3)
    sll v1, v0, 3
    addiu v0, zero, -0x19
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x4(s3)
    nop
L00523F60:
    lbu a0, 0x0(s2)
    dsll32 v0, a0, 27
    dsrl32 v0, v0, 29
    beqz v0, L00523FE0
    nop
    andi v0, s5, 0x1000
    bnez v0, L00523FE0
    nop
    lw v1, 0x0(s4)
    addiu v0, zero, -0x2
    and a2, a0, v0
    addiu a0, zero, -0x19
    addiu v0, zero, -0x1000
    lw a3, 0x0(v1)
    lhu a1, 0x14(v1)
    andi a3, a3, 0x40
    srl a3, a3, 6
    andi a1, a1, 0x3
    andi a3, a3, 0x1
    lh v1, 0x16(v1)
    or a2, a2, a3
    sll a1, a1, 3
    sb a2, 0x0(s2)
    lbu a2, 0x2(s2)
    andi v1, v1, 0xFFF
    and a0, a2, a0
    or a0, a0, a1
    sb a0, 0x2(s2)
    lhu a0, 0x4(s2)
    and v0, a0, v0
    or v0, v0, v1
    sh v0, 0x4(s2)
L00523FE0:
    addiu v0, zero, 0x1
    bne s1, v0, L00524090
    nop
    andi v0, s5, 0x2000
    bnez v0, L00524090
    nop
    lbu v0, 0x6(s3)
    dsll32 v0, v0, 25
    dsrl32 v0, v0, 28
    bnez v0, L00524040
    nop
    lhu v0, 0x2(s3)
    dsll32 v0, v0, 22
    dsrl32 v0, v0, 26
    andi v0, v0, 0x4
    beqz v0, L00524090
    nop
    lbu a0, 0x7(s3)
    addiu v0, zero, -0x20
    daddiu v1, zero, 0xF
    and v0, a0, v0
    or v0, v0, v1
    b L00524090
    sb v0, 0x7(s3)
L00524040:
    lhu v0, 0x2(s3)
    dsll32 v0, v0, 22
    dsrl32 v0, v0, 26
    andi v0, v0, 0x4
    bnez v0, L00524078
    nop
    lbu a0, 0x7(s3)
    addiu v0, zero, -0x20
    daddiu v1, zero, 0x10
    and v0, a0, v0
    or v0, v0, v1
    b L00524090
    sb v0, 0x7(s3)
    nop
L00524078:
    lbu a0, 0x7(s3)
    addiu v0, zero, -0x20
    daddiu v1, zero, 0x1F
    and v0, a0, v0
    or v0, v0, v1
    sb v0, 0x7(s3)
L00524090:
    lw a1, -0x422C(gp)
    addiu v0, s1, 0x14
    lw a0, -0x4230(gp)
    dsll32 a2, v0, 0
    ld a3, 0x0(s2)
    addiu v0, a1, 0x1
    dsrl32 a2, a2, 0
    jal func_00538270
    sw v0, -0x422C(gp)
    lw a1, -0x422C(gp)
    addiu v0, s1, 0x6
    dsll32 a2, v0, 0
    lw a0, -0x4230(gp)
    ld a3, 0x0(s3)
    dsrl32 a2, a2, 0
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x422C(gp)
    addiu s1, s1, 0x1
    addiu s4, s4, 0x4
    sltiu v0, s1, 0x2
    addiu s3, s3, 0x8
    bnez v0, L00523EA4
    addiu s2, s2, 0x8
    lw a0, 0xB8(sp)
    lui v0, 0x2000
    lw v1, 0x0(a0)
    and v0, v1, v0
    beql v0, zero, L00524114
    lwc1 $f20, 0x8(a0)
    mtc1 zero, $f20
    b L00524118
    mov.s $f21, $f20
L00524114:
    lwc1 $f21, 0xC(a0)
L00524118:
    lui v0, 0x8A
    lw v0, -0x36C8(v0)
    andi v0, v0, 0x18
    bnez v0, L005241A8
    sw zero, -0x424C(gp)
    lui v0, 0x8A
    lwc1 $f0, -0x368C(v0)
    c.eq.s $f20, $f0
    bc1fl L00524158
    lui v0, 0x3F80
    lui v0, 0x8A
    lwc1 $f0, -0x3688(v0)
    c.eq.s $f21, $f0
    bc1tl L00524188
    lw v1, 0xB8(sp)
    lui v0, 0x3F80
L00524158:
    mtc1 v0, $f14
    mov.s $f12, $f20
    mov.s $f13, $f21
    jal func_00536CA0
    mov.s $f15, $f14
    jal func_00536CE0
    nop
    lui v1, 0x8A
    lui v0, 0x8A
    swc1 $f20, -0x368C(v1)
    swc1 $f21, -0x3688(v0)
    lw v1, 0xB8(sp)
L00524188:
    lui v0, 0x2000
    lw v1, 0x0(v1)
    and v0, v1, v0
    bnel v0, zero, L005241D0
    lw a0, 0xBC(sp)
    addiu v0, zero, 0x1
    b L005241CC
    sw v0, -0x424C(gp)
L005241A8:
    lui v0, 0x3F00
    lui v1, 0x77
    mtc1 v0, $f1
    nop
    add.s $f0, $f1, $f20
    lui v0, 0x77
    swc1 $f0, -0x4AA0(v1)
    add.s $f0, $f1, $f21
    swc1 $f0, -0x4A9C(v0)
L005241CC:
    lw a0, 0xBC(sp)
L005241D0:
    lui v0, 0x2000
    lw v1, 0x0(a0)
    and v0, v1, v0
    beql v0, zero, L005241F0
    lwc1 $f0, 0x8(a0)
    mtc1 zero, $f0
    b L005241F4
    mov.s $f2, $f0
L005241F0:
    lwc1 $f2, 0xC(a0)
L005241F4:
    lui v0, 0x8A
    addiu v1, zero, 0x5
    lw v0, -0x36C8(v0)
    andi a0, v0, 0x7
    beq a0, v1, L00524220
    nop
    addiu v0, zero, 0x1
    beq a0, v0, L00524220
    nop
    b L00524248
    lui v0, 0x3F00
L00524220:
    lui v1, 0x77
    lui v0, 0x77
    lui a0, 0x77
    addiu a1, zero, 0x3
    swc1 $f0, -0x4A60(v1)
    addiu a0, a0, -0x4A90
    jal func_0051E680
    swc1 $f2, -0x4A5C(v0)
    b L0052426C
    addiu v0, zero, 0x1
L00524248:
    lui v1, 0x77
    mtc1 v0, $f1
    nop
    add.s $f0, $f1, $f0
    lui v0, 0x77
    swc1 $f0, -0x4AA0(v1)
    add.s $f0, $f1, $f2
    swc1 $f0, -0x4A9C(v0)
    addiu v0, zero, 0x1
L0052426C:
    ld ra, 0x70(sp)
L00524270:
    lwc1 $f21, 0x4(sp)
    lq s5, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

