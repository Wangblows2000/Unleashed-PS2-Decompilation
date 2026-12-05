/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_0051E4D0(void);
extern "C" void func_00523BC0(void);
extern "C" void func_00529C50(void);
extern "C" void func_00529DB0(void);
extern "C" void func_0052A450(void);
extern "C" void func_0052AAC0(void);
extern "C" void func_0052C090(void);
extern "C" void func_00531770(void);
extern "C" void func_00536390(void);
extern "C" void func_005363A0(void);
extern "C" void func_005363B0(void);
extern "C" void func_005363C0(void);
extern "C" void func_005363D0(void);
extern "C" void func_005363E0(void);
extern "C" void func_00536410(void);
extern "C" void func_005381A0(void);
extern "C" void func_00538210(void);
extern "C" void func_00538270(void);
#pragma schedule off
extern "C" asm void func_0052AF30(void) {
    addiu sp, sp, -0xA0
    lui v1, 0x8A
    sd ra, 0x70(sp)
    addiu v1, v1, -0x1480
    sq s6, 0x60(sp)
    addiu v0, zero, -0x1
    sq s5, 0x50(sp)
    daddu s6, zero, zero
    sq s4, 0x40(sp)
    daddu s5, zero, zero
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw v1, -0x4230(gp)
    lui v1, 0x77
    sw v0, -0x425C(gp)
    addiu v1, v1, -0x4670
    sw zero, -0x422C(gp)
    sw zero, -0x4258(gp)
    lui v0, 0x1FF0
    sw v1, -0x4260(gp)
    lw v1, 0x34(a0)
    and v0, v1, v0
    beqz v0, L0052AFB0
    daddu s4, a0, zero
    jal func_00531770
    nop
    lui s3, 0x87
    addiu s0, zero, 0x1
    b L0052AFB8
    addiu s3, s3, 0x28C0
L0052AFB0:
    lw s3, 0x1C(s4)
    lw s0, 0x38(s4)
L0052AFB8:
    lw s2, 0x4(s3)
    lw v1, 0x40(s2)
    andi v0, v1, 0x10
    beqz v0, L0052AFD4
    lw s1, 0x0(s3)
    b L0052B8CC
    daddu v0, zero, zero
L0052AFD4:
    andi v0, v1, 0x8
    beqz v0, L0052AFF0
    nop
    addiu v1, zero, 0x1
    lui v0, 0x8A
    b L0052AFF8
    sw v1, -0x36EC(v0)
L0052AFF0:
    lui v0, 0x8A
    lw s5, -0x36EC(v0)
L0052AFF8:
    lw v1, 0x40(s2)
    lui v0, 0x4000
    and v0, v1, v0
    beqz v0, L0052B010
    nop
    addiu s0, zero, 0x1
L0052B010:
    bnez s0, L0052B030
    nop
    lw v1, 0x0(s4)
    lw v0, 0x4(s4)
    bne v1, v0, L0052B030
    nop
    b L0052B8CC
    addiu v0, zero, 0x1
L0052B030:
    lui v0, 0x8A
    sw zero, -0x36C8(v0)
    lw v0, 0x44(s2)
    andi v0, v0, 0x40
    beql v0, zero, L0052B058
    lw v0, 0x40(s2)
    addiu v1, zero, 0x1
    lui v0, 0x8A
    sw v1, -0x36E0(v0)
    lw v0, 0x40(s2)
L0052B058:
    andi v0, v0, 0x1
    beql v0, zero, L0052B074
    lw v1, 0x40(s2)
    addiu v1, zero, 0x1
    lui v0, 0x8A
    sw v1, -0x3710(v0)
    lw v1, 0x40(s2)
L0052B074:
    lui v0, 0x100
    and v0, v1, v0
    beqz v0, L0052B0B0
    nop
    lui v0, 0x8A
    lw v0, -0x36EC(v0)
    bnez v0, L0052B0B0
    nop
    lui v0, 0x8A
    lw v0, -0x36F0(v0)
    bnez v0, L0052B0B0
    nop
    addiu v1, zero, 0x1
    lui v0, 0x8A
    sw v1, -0x36E4(v0)
L0052B0B0:
    lui v0, 0x8A
    lui a2, 0x8A
    lw a0, -0x36E4(v0)
    addiu a2, a2, -0x3960
    lui v1, 0x8A
    lui v0, 0x8A
    sll a3, a0, 5
    lw a1, -0x36C8(v0)
    lui v0, 0x8A
    lbu a0, -0x36DC(v0)
    addu v0, a2, a3
    lw v0, 0x0(v0)
    sll v0, v0, 8
    or v0, a1, v0
    beqz a0, L0052B2A8
    sw v0, -0x36C8(v1)
    addiu v0, zero, 0x80
    beq a0, v0, L0052B198
    daddu a1, zero, zero
    addiu v0, zero, 0x10
    beql a0, v0, L0052B188
    lw a0, 0x0(s4)
    addiu v0, zero, 0x8
    beql a0, v0, L0052B208
    addiu a1, zero, 0x1
    addiu v0, zero, 0x40
    beq a0, v0, L0052B17C
    nop
    addiu v0, zero, 0x4
    beq a0, v0, L0052B17C
    nop
    addiu v0, zero, 0x20
    beql a0, v0, L0052B208
    addiu s6, zero, 0x1
    addiu v0, zero, 0x2
    beql a0, v0, L0052B8CC
    addiu v0, zero, 0x1
    addiu v1, zero, 0x1
    beql a0, v1, L0052B158
    lw v0, -0x40E8(gp)
    b L0052B208
    nop
L0052B158:
    bnez v0, L0052B208
    nop
    lui v0, 0x8A
    lui s2, 0x77
    addiu s1, zero, 0x400
    sw v1, -0x36EC(v0)
    daddu s0, v1, zero
    b L0052B208
    addiu s2, s2, -0x49B0
L0052B17C:
    addiu a1, zero, 0x1
    b L0052B208
    nop
L0052B188:
    jal func_00529DB0
    nop
    b L0052B208
    addiu a1, zero, 0x1
L0052B198:
    andi v0, s1, 0x400
    beql v0, zero, L0052B1F0
    lui v0, 0x3F80
    lw v0, 0x44(s2)
    andi v0, v0, 0x10
    beql v0, zero, L0052B1D4
    lwc1 $f15, -0x40DC(gp)
    lwc1 $f15, -0x40DC(gp)
    lui v0, 0x3F80
    mtc1 zero, $f12
    mtc1 v0, $f14
    jal func_00529C50
    mov.s $f13, $f12
    b L0052B208
    addiu a1, zero, 0x1
L0052B1D4:
    mtc1 zero, $f12
    nop
    mov.s $f13, $f12
    jal func_00529C50
    mov.s $f14, $f12
    b L0052B204
    nop
L0052B1F0:
    mtc1 v0, $f13
    lwc1 $f15, -0x40DC(gp)
    mtc1 zero, $f12
    jal func_00529C50
    mov.s $f14, $f13
L0052B204:
    addiu a1, zero, 0x1
L0052B208:
    beqz a1, L0052B2A8
    nop
    lui v0, 0x8A
    addiu a0, sp, 0x80
    lw a1, -0x36D0(v0)
    jal func_005363E0
    daddu a2, zero, zero
    jal func_00536410
    addiu a0, sp, 0x80
    lui v0, 0x77
    lw a1, -0x422C(gp)
    ld a3, -0x7358(v0)
    addiu a2, zero, 0x47
    lw a0, -0x4230(gp)
    addiu v0, a1, 0x1
    jal func_00538270
    sw v0, -0x422C(gp)
    lui v0, 0x77
    lw a1, -0x422C(gp)
    lw v1, -0x737C(v0)
    lw a0, -0x4230(gp)
    addiu a3, a1, 0x1
    lui v0, 0x77
    sll v1, v1, 3
    addiu v0, v0, -0x7380
    sw a3, -0x422C(gp)
    addu v0, v0, v1
    ld a3, 0x8(v0)
    jal func_00538270
    addiu a2, zero, 0x4E
    lw a2, -0x422C(gp)
    lui a0, 0x8A
    addiu a0, a0, -0x1480
    jal func_005381A0
    addiu a1, zero, 0x100
    sw v0, -0x4230(gp)
    jal func_00538210
    daddu a0, v0, zero
    b L0052B8CC
    addiu v0, zero, 0x1
L0052B2A8:
    jal func_0052C090
    nop
    jal func_00523BC0
    nop
    andi v0, s1, 0x400
    beql v0, zero, L0052B4EC
    andi v0, s1, 0x800
    lw v1, 0x40(s2)
    lui v0, 0x8A
    lw a1, -0x36D0(v0)
    lw a2, 0x44(s2)
    andi a0, v1, 0x20
    lw v1, -0x414C(gp)
    not a3, a0
    lui v0, 0x8A
    lw a0, -0x425C(gp)
    or a1, a2, a1
    lw v0, -0x3684(v0)
    and a3, v1, a3
    lw v1, -0x4258(gp)
    or a1, a3, a1
    and a0, a1, a0
    or s1, v1, a0
    beq s1, v0, L0052B334
    nop
    addiu a0, sp, 0x80
    daddu a1, s1, zero
    jal func_005363E0
    daddu a2, zero, zero
    jal func_00536410
    addiu a0, sp, 0x80
    lui v1, 0x8A
    lui v0, 0x8A
    sw s1, -0x3684(v1)
    sw zero, -0x3680(v0)
L0052B334:
    bnel s5, zero, L0052B348
    daddu a0, s2, zero
    beql s0, zero, L0052B388
    daddu a0, s2, zero
    daddu a0, s2, zero
L0052B348:
    jal func_00536390
    nop
    jal func_005363B0
    nop
    beql s5, zero, L0052B394
    addiu v1, zero, 0xFF
    lwc1 $f0, 0x0(v0)
    swc1 $f0, 0x10(v0)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x14(v0)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x18(v0)
    sw zero, 0x0(v0)
    sw zero, 0x4(v0)
    b L0052B390
    sw zero, 0x8(v0)
L0052B388:
    jal func_005363C0
    nop
L0052B390:
    addiu v1, zero, 0xFF
L0052B394:
    lwu a3, 0x48(s2)
    lw a1, -0x422C(gp)
    dsll32 v0, v1, 0
    or v0, v1, v0
    lw a0, -0x4230(gp)
    dsll v1, a3, 16
    addiu a2, zero, 0x42
    or v1, a3, v1
    addiu t0, a1, 0x1
    and a3, v1, v0
    jal func_00538270
    sw t0, -0x422C(gp)
    lw a1, -0x422C(gp)
    lw a0, -0x4230(gp)
    addiu v0, a1, 0x1
    sw v0, -0x422C(gp)
    lwu a3, 0x3C(s2)
    jal func_00538270
    addiu a2, zero, 0x47
    lw a3, 0x40(s2)
    lui v1, 0x1
    lui v0, 0x77
    lw a1, -0x422C(gp)
    addiu v0, v0, -0x7380
    lw a0, -0x4230(gp)
    and v1, a3, v1
    sltu a3, zero, v1
    addiu v1, a1, 0x1
    sw v1, -0x422C(gp)
    xori v1, a3, 0x1
    sll v1, v1, 3
    addu v0, v0, v1
    ld a3, 0x8(v0)
    jal func_00538270
    addiu a2, zero, 0x4E
    andi v0, s1, 0x10
    beql v0, zero, L0052B4C8
    lw a2, -0x422C(gp)
    lw v1, 0x50(s2)
    addiu v0, zero, 0x4000
    andi v1, v1, 0x7F00
    beql v1, v0, L0052B4BC
    addiu a0, s2, 0x50
    addiu v0, zero, 0x1000
    beq v1, v0, L0052B4B8
    nop
    addiu v0, zero, 0x800
    beq v1, v0, L0052B4B8
    nop
    addiu v0, zero, 0x2000
    beq v1, v0, L0052B49C
    nop
    addiu v0, zero, 0x400
    beq v1, v0, L0052B478
    nop
    b L0052B4B8
    nop
L0052B478:
    lui v1, 0x8A
    lw a0, -0x4260(gp)
    lw v1, -0x36C8(v1)
    lui v0, 0x8A
    ori v1, v1, 0x10
    jal func_0051E4D0
    sw v1, -0x36C8(v0)
    b L0052B4B8
    nop
L0052B49C:
    lui v1, 0x8A
    lw a0, -0x4260(gp)
    lw v1, -0x36C8(v1)
    lui v0, 0x8A
    ori v1, v1, 0x8
    jal func_0051E4D0
    sw v1, -0x36C8(v0)
L0052B4B8:
    addiu a0, s2, 0x50
L0052B4BC:
    jal func_0052AAC0
    nop
    lw a2, -0x422C(gp)
L0052B4C8:
    lui a0, 0x8A
    addiu a0, a0, -0x1480
    jal func_005381A0
    addiu a1, zero, 0x100
    sw v0, -0x4230(gp)
    jal func_00538210
    daddu a0, v0, zero
    b L0052B864
    lw v1, -0x424C(gp)
L0052B4EC:
    beqz v0, L0052B860
    nop
    lw s3, 0x4(s3)
    lui v0, 0x8A
    lw a1, -0x36D0(v0)
    addiu a0, sp, 0x80
    lw t0, -0x414C(gp)
    lw v1, 0x40(s3)
    lw a2, 0x44(s3)
    lw v0, 0xB0(s3)
    andi a3, v1, 0x20
    or a1, a2, a1
    lw v1, 0xB4(s3)
    not a2, a3
    andi v0, v0, 0x20
    and a2, t0, a2
    not v0, v0
    or a3, a2, a1
    and a1, t0, v0
    or v1, v1, a1
    lw v0, -0x425C(gp)
    ori a2, v1, 0x200
    lw a1, -0x4258(gp)
    and v1, a3, v0
    and v0, a2, v0
    or s2, a1, v1
    or s1, a1, v0
    daddu a1, s2, zero
    jal func_005363E0
    daddu a2, s1, zero
    jal func_00536410
    addiu a0, sp, 0x80
    lui v1, 0x8A
    lui v0, 0x8A
    sw s2, -0x3684(v1)
    beqz s5, L0052B5EC
    sw s1, -0x3680(v0)
    jal func_00536390
    daddu a0, s3, zero
    jal func_005363B0
    nop
    lwc1 $f0, 0x0(v0)
    addiu a0, s3, 0x70
    swc1 $f0, 0x10(v0)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x14(v0)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x18(v0)
    sw zero, 0x0(v0)
    sw zero, 0x4(v0)
    jal func_005363A0
    sw zero, 0x8(v0)
    jal func_005363B0
    nop
    lwc1 $f0, 0x0(v0)
    swc1 $f0, 0x10(v0)
    lwc1 $f0, 0x4(v0)
    swc1 $f0, 0x14(v0)
    lwc1 $f0, 0x8(v0)
    swc1 $f0, 0x18(v0)
    sw zero, 0x0(v0)
    sw zero, 0x4(v0)
    b L0052B620
    sw zero, 0x8(v0)
L0052B5EC:
    addiu v0, zero, 0x1
    bnel s0, v0, L0052B610
    daddu a0, s3, zero
    jal func_00536390
    daddu a0, s3, zero
    jal func_005363A0
    addiu a0, s3, 0x70
    b L0052B624
    lw v1, 0x50(s3)
L0052B610:
    jal func_005363C0
    nop
    jal func_005363D0
    addiu a0, s3, 0x70
L0052B620:
    lw v1, 0x50(s3)
L0052B624:
    addiu v0, zero, 0x4000
    andi v1, v1, 0x7F00
    beq v1, v0, L0052B6AC
    lw s0, 0xC0(s3)
    addiu v0, zero, 0x1000
    beql v1, v0, L0052B6B0
    andi v1, s0, 0x7F00
    addiu v0, zero, 0x800
    beq v1, v0, L0052B6AC
    nop
    addiu v0, zero, 0x2000
    beq v1, v0, L0052B690
    nop
    addiu v0, zero, 0x400
    beq v1, v0, L0052B66C
    nop
    b L0052B6AC
    nop
L0052B66C:
    lui v1, 0x8A
    lw a0, -0x4260(gp)
    lw v1, -0x36C8(v1)
    lui v0, 0x8A
    ori v1, v1, 0x10
    jal func_0051E4D0
    sw v1, -0x36C8(v0)
    b L0052B6AC
    nop
L0052B690:
    lui v1, 0x8A
    lw a0, -0x4260(gp)
    lw v1, -0x36C8(v1)
    lui v0, 0x8A
    ori v1, v1, 0x8
    jal func_0051E4D0
    sw v1, -0x36C8(v0)
L0052B6AC:
    andi v1, s0, 0x7F00
L0052B6B0:
    addiu v0, zero, 0x4000
    beql v1, v0, L0052B774
    daddu s1, zero, zero
    addiu v0, zero, 0x1000
    beq v1, v0, L0052B770
    nop
    addiu v0, zero, 0x800
    beq v1, v0, L0052B770
    nop
    addiu v0, zero, 0x200
    beq v1, v0, L0052B748
    nop
    addiu v0, zero, 0x2000
    beq v1, v0, L0052B724
    nop
    addiu v0, zero, 0x400
    beq v1, v0, L0052B700
    nop
    b L0052B760
    lui v1, 0x8A
L0052B700:
    lui v1, 0x8A
    lw a0, -0x4260(gp)
    lw v1, -0x36C8(v1)
    lui v0, 0x8A
    ori v1, v1, 0x3
    jal func_0051E4D0
    sw v1, -0x36C8(v0)
    b L0052B770
    nop
L0052B724:
    lui v1, 0x8A
    lw a0, -0x4260(gp)
    lw v1, -0x36C8(v1)
    lui v0, 0x8A
    ori v1, v1, 0x2
    jal func_0051E4D0
    sw v1, -0x36C8(v0)
    b L0052B770
    nop
L0052B748:
    lui v1, 0x8A
    lui v0, 0x8A
    lw v1, -0x36C8(v1)
    ori v1, v1, 0x5
    b L0052B770
    sw v1, -0x36C8(v0)
L0052B760:
    lui v0, 0x8A
    lw v1, -0x36C8(v1)
    ori v1, v1, 0x1
    sw v1, -0x36C8(v0)
L0052B770:
    daddu s1, zero, zero
L0052B774:
    daddu s0, s3, zero
L0052B778:
    lwu t0, 0x48(s0)
    addiu v0, s1, 0x42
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
    addiu v0, s1, 0x47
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
    beql v0, zero, L0052B7F0
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L0052B7F0:
    sll v1, v0, 3
    addiu a0, s1, 0x4E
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
    addiu s1, s1, 0x1
    slti v0, s1, 0x2
    bnez v0, L0052B778
    addiu s0, s0, 0x70
    addiu a0, s3, 0x50
    jal func_0052A450
    addiu a1, s3, 0xC0
    lw a2, -0x422C(gp)
    lui a0, 0x8A
    addiu a0, a0, -0x1480
    jal func_005381A0
    addiu a1, zero, 0x100
    sw v0, -0x4230(gp)
    jal func_00538210
    daddu a0, v0, zero
L0052B860:
    lw v1, -0x424C(gp)
L0052B864:
    lui v0, 0x8A
    bnez v1, L0052B8A8
    sw zero, -0x36C0(v0)
    lui v0, 0x8A
    lw v0, -0x3710(v0)
    bnel v0, zero, L0052B8A0
    addiu v1, zero, 0x1
    lui v0, 0x8A
    lw v0, -0x36E0(v0)
    bnez v0, L0052B8A8
    nop
    lw v0, -0x4254(gp)
    beqz v0, L0052B8A8
    nop
    addiu v1, zero, 0x1
L0052B8A0:
    lui v0, 0x8A
    sw v1, -0x36C0(v0)
L0052B8A8:
    beql s6, zero, L0052B8CC
    addiu v0, zero, 0x1
    addiu a0, sp, 0x80
    daddu a1, zero, zero
    jal func_005363E0
    daddu a2, zero, zero
    jal func_00536410
    addiu a0, sp, 0x80
    addiu v0, zero, 0x1
L0052B8CC:
    ld ra, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

