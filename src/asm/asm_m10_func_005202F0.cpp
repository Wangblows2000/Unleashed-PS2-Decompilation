/* ASM FALLBACK: library code with pipeline/alignment nops not emitted by mwccps2 3.0.1 -O4,s; C not attempted */
#include "common.h"
extern "C" void func_00517F30(void);
extern "C" void func_005180C0(void);
extern "C" void func_00520E40(void);
extern "C" void func_00520F30(void);
extern "C" void func_00521020(void);
extern "C" void func_00536300(void);
extern "C" void func_00536330(void);
extern "C" void func_00536940(void);
#pragma schedule off
extern "C" asm void func_005202F0(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, zero, zero
    sq s1, 0x10(sp)
    lui s2, 0x8A
    sq s0, 0x0(sp)
    daddu s1, zero, zero
    daddu s0, zero, zero
    addiu s2, s2, -0x3E70
L00520320:
    lw v1, 0x0(s2)
    addiu v0, zero, 0x1
    bne v1, v0, L00520470
    nop
    lw v1, 0x4(s2)
    addiu v0, zero, 0x20
    beq v1, v0, L005203B8
    nop
    addiu v0, zero, 0x8
    beq v1, v0, L005203B8
    nop
    addiu v0, zero, 0x10
    beq v1, v0, L00520370
    nop
    addiu v0, zero, 0x4
    beq v1, v0, L00520370
    nop
    b L00520470
    nop
    nop
L00520370:
    addiu a0, s2, 0x30
    lwc1 $f1, 0x4C(s2)
    addiu a1, sp, 0xC0
    lwc1 $f0, 0x40(s2)
    lwc1 $f3, 0x48(s2)
    lwc1 $f2, 0x3C(s2)
    sub.s $f0, $f1, $f0
    swc1 $f0, 0xC4(sp)
    lwc1 $f1, 0x50(s2)
    lwc1 $f0, 0x44(s2)
    sub.s $f2, $f3, $f2
    sub.s $f0, $f1, $f0
    swc1 $f2, 0xC0(sp)
    jal func_00517F30
    swc1 $f0, 0xC8(sp)
    b L00520470
    nop
    nop
L005203B8:
    lw v1, 0x6C(s2)
    addiu v0, zero, 0x4
    beq v1, v0, L00520428
    nop
    addiu v0, zero, 0x1
    beq v1, v0, L00520408
    nop
    beqz v1, L005203E8
    nop
    b L00520440
    nop
    nop
L005203E8:
    lw a1, 0x60(s2)
    lw a2, 0x64(s2)
    lw a3, 0x68(s2)
    jal func_00520E40
    addiu a0, sp, 0x60
    b L00520440
    nop
    nop
L00520408:
    lw a1, 0x60(s2)
    lw a2, 0x64(s2)
    lw a3, 0x68(s2)
    jal func_00520F30
    addiu a0, sp, 0x60
    b L00520440
    nop
    nop
L00520428:
    lw a1, 0x60(s2)
    lw a2, 0x64(s2)
    lw a3, 0x68(s2)
    jal func_00521020
    addiu a0, sp, 0x60
    nop
L00520440:
    lui v0, 0xBF80
    addiu a0, sp, 0xC0
    sw v0, 0xC8(sp)
    addiu a1, sp, 0x60
    daddu a2, a0, zero
    sw zero, 0xC0(sp)
    jal func_005180C0
    sw zero, 0xC4(sp)
    addiu a0, s2, 0x30
    jal func_00517F30
    addiu a1, sp, 0xC0
    nop
L00520470:
    addiu s3, s3, 0x1
    slti v0, s3, 0x8
    bnez v0, L00520320
    addiu s2, s2, 0x84
    lui v0, 0x8A
    lui v1, 0x8A
    sw zero, -0x3988(v0)
    lui a3, 0x8A
    sw zero, -0x398C(v1)
    lui v0, 0x8A
    lui v1, 0x8A
    sw zero, -0x3980(v0)
    lui v0, 0x77
    sw zero, -0x3984(v1)
    addiu a3, a3, -0x3E70
    daddu a1, zero, zero
    addiu a2, sp, 0xA0
    addiu t1, zero, 0x3
    daddu v1, a3, zero
    addiu v0, v0, -0x7390
    addiu a0, zero, 0x1
L005204C4:
    lw t2, 0x0(a3)
    bne t2, a0, L00520548
    daddu t0, zero, zero
    lw t4, 0x8(a3)
    sll t2, t4, 2
    addu t3, v1, t2
    addu t2, v0, t2
    lw t3, 0x4E4(t3)
    lw t2, 0x0(t2)
    slt at, t3, t2
    beqz at, L00520530
    nop
    sll t0, t4, 4
    sll t2, t3, 2
    addu t3, v1, t0
    addu t2, t2, t3
    sw a3, 0x4A4(t2)
    lw t2, 0x8(a3)
    sll t2, t2, 2
    addu t3, v1, t2
    lw t2, 0x4E4(t3)
    addiu t2, t2, 0x1
    sw t2, 0x4E4(t3)
    lw t2, 0x8(a3)
    bne t2, t1, L00520530
    daddu t0, a0, zero
    daddu s0, a0, zero
L00520530:
    beqz t0, L00520548
    nop
    sw a3, 0x0(a2)
    addiu s1, s1, 0x1
    addiu a2, a2, 0x4
    nop
L00520548:
    addiu a1, a1, 0x1
    slti t0, a1, 0x8
    bnez t0, L005204C4
    addiu a3, a3, 0x84
    bltz s0, L00520890
    daddu t3, zero, zero
    lui t7, 0x8A
    lui a3, 0x77
    addiu t7, t7, -0x3960
    addiu t0, zero, 0x1
    addiu v0, zero, 0x3
    addiu a3, a3, -0x73D0
    addiu a2, sp, 0xA0
    addiu s3, zero, 0x2
L00520580:
    lw v1, -0x56E4(gp)
    daddu t8, zero, zero
    blez v1, L00520638
    daddu t1, zero, zero
    slti at, v1, 0x9
    bnez at, L00520600
    addiu a0, v1, -0x8
    bltz v1, L005205C0
    daddu a1, zero, zero
    lui at, 0x7FFF
    ori at, at, 0xFFFF
    slt at, v1, at
    beqz at, L005205C0
    nop
    daddu a1, t0, zero
    nop
L005205C0:
    beqz a1, L00520600
    nop
    daddu a1, a3, zero
    nop
L005205D0:
    sw t0, 0x18(a1)
    sw t0, 0x38(a1)
    addiu t1, t1, 0x8
    sw t0, 0x58(a1)
    slt v1, t1, a0
    sw t0, 0x78(a1)
    sw t0, 0x98(a1)
    sw t0, 0xB8(a1)
    sw t0, 0xD8(a1)
    sw t0, 0xF8(a1)
    bnez v1, L005205D0
    addiu a1, a1, 0x100
L00520600:
    lw a0, -0x56E4(gp)
    slt at, t1, a0
    beqz at, L00520638
    nop
    sll v1, t1, 5
    addu a1, a3, v1
L00520618:
    addiu t1, t1, 0x1
    sw t0, 0x18(a1)
    slt v1, t1, a0
    addiu a1, a1, 0x20
    nop
    bnez v1, L00520618
    nop
    nop
L00520638:
    sw zero, 0x4(t7)
    sw zero, 0x8(t7)
    daddu t2, zero, zero
    sw zero, 0xC(t7)
    sw zero, 0x10(t7)
    blez s1, L00520820
    sw zero, 0x14(t7)
    daddu t6, a2, zero
L00520658:
    lw a1, 0x0(t6)
    lw a0, -0x56E4(gp)
    daddu s2, zero, zero
    lw a1, 0x8(a1)
    blez a0, L00520718
    daddu v1, zero, zero
    slti at, a0, 0x9
    bnez at, L005206E0
    addiu t1, a0, -0x8
    bltz a0, L005206A0
    daddu t4, zero, zero
    lui at, 0x7FFF
    ori at, at, 0xFFFF
    slt at, a0, at
    beqz at, L005206A0
    nop
    daddu t4, t0, zero
    nop
L005206A0:
    beqz t4, L005206E0
    nop
    daddu t4, a3, zero
    nop
L005206B0:
    sw t0, 0x1C(t4)
    sw t0, 0x3C(t4)
    addiu v1, v1, 0x8
    sw t0, 0x5C(t4)
    slt a0, v1, t1
    sw t0, 0x7C(t4)
    sw t0, 0x9C(t4)
    sw t0, 0xBC(t4)
    sw t0, 0xDC(t4)
    sw t0, 0xFC(t4)
    bnez a0, L005206B0
    addiu t4, t4, 0x100
L005206E0:
    lw t1, -0x56E4(gp)
    slt at, v1, t1
    beqz at, L00520718
    nop
    sll a0, v1, 5
    addu t4, a3, a0
L005206F8:
    addiu v1, v1, 0x1
    sw t0, 0x1C(t4)
    slt a0, v1, t1
    addiu t4, t4, 0x20
    nop
    bnez a0, L005206F8
    nop
    nop
L00520718:
    lw a0, -0x56E4(gp)
    blez a0, L005207B0
    daddu t1, zero, zero
    sll v1, a1, 2
    daddu t5, a3, zero
    addu t4, t7, v1
    addiu t4, t4, 0x4
    nop
L00520738:
    lw s4, 0x18(t5)
    beqz s4, L005207A0
    nop
    bnez t3, L00520758
    nop
    beq a1, v0, L005207A0
    nop
    nop
L00520758:
    addu s4, v1, t5
    lw t9, 0x0(t4)
    lw s4, 0x4(s4)
    sltu at, t9, s4
    beqz at, L00520798
    nop
    lw t9, 0x14(t7)
    lw s4, 0x14(t5)
    addiu t9, t9, 0x1
    bne s4, t9, L005207A0
    daddu s2, t0, zero
    lw v1, 0x0(t5)
    daddu t8, t0, zero
    b L005207B0
    sw v1, 0x0(t7)
    nop
L00520798:
    sw zero, 0x1C(t5)
    nop
L005207A0:
    addiu t1, t1, 0x1
    slt t9, t1, a0
    bnez t9, L00520738
    addiu t5, t5, 0x20
L005207B0:
    beqz s2, L00520810
    nop
    sll v1, a1, 2
    addu a0, t7, v1
    lw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x4(a0)
    lw v1, 0x14(t7)
    addiu v1, v1, 0x1
    bnez t8, L00520820
    sw v1, 0x14(t7)
    lw a0, -0x56E4(gp)
    blez a0, L00520810
    daddu a1, zero, zero
    daddu t1, a3, zero
    nop
L005207F0:
    lw v1, 0x1C(t1)
    bnez v1, L00520800
    nop
    sw zero, 0x18(t1)
L00520800:
    addiu a1, a1, 0x1
    slt v1, a1, a0
    bnez v1, L005207F0
    addiu t1, t1, 0x20
L00520810:
    addiu t2, t2, 0x1
    slt v1, t2, s1
    bnez v1, L00520658
    addiu t6, t6, 0x4
L00520820:
    bnez t8, L00520880
    nop
    lw a0, -0x56E4(gp)
    blez a0, L00520870
    daddu a1, zero, zero
    daddu t1, a3, zero
L00520838:
    lw v1, 0x18(t1)
    sltu v1, zero, v1
    xori v1, v1, 0x1
    bnez v1, L00520860
    nop
    lw v1, 0x0(t1)
    daddu t8, t0, zero
    b L00520870
    sw v1, 0x0(t7)
    nop
L00520860:
    addiu a1, a1, 0x1
    slt v1, a1, a0
    bnez v1, L00520838
    addiu t1, t1, 0x20
L00520870:
    bnez t8, L00520880
    nop
    sw s3, 0x0(t7)
    nop
L00520880:
    addiu t3, t3, 0x1
    slt at, s0, t3
    beqz at, L00520580
    addiu t7, t7, 0x20
L00520890:
    bnez s0, L00520918
    nop
    lui v0, 0x8A
    lui v1, 0x8A
    lw a0, -0x3960(v0)
    lui a1, 0x8A
    lui v0, 0x8A
    sw a0, -0x3940(v1)
    lwc1 $f2, -0x395C(v0)
    lui v1, 0x8A
    lui a0, 0x8A
    lui v0, 0x8A
    lwc1 $f1, -0x3958(v0)
    lui v0, 0x8A
    lwc1 $f0, -0x3954(v0)
    lui v0, 0x8A
    swc1 $f2, -0x393C(v0)
    lui v0, 0x8A
    swc1 $f1, -0x3938(v0)
    lui v0, 0x8A
    swc1 $f0, -0x3934(v0)
    lui v0, 0x8A
    lwc1 $f0, -0x3950(v1)
    lw a2, -0x394C(v0)
    lui v0, 0x8A
    sw a2, -0x392C(a0)
    swc1 $f0, -0x3930(a1)
    lui v1, 0x8A
    lw a1, -0x3948(v0)
    lui v0, 0x8A
    sw a1, -0x3928(v1)
    lw a0, -0x3944(v0)
    lui v0, 0x8A
    sw a0, -0x3924(v0)
L00520918:
    lui v0, 0x8A
    lw v0, -0x398C(v0)
    blez v0, L00520978
    daddu s0, zero, zero
    lui s1, 0x8A
    addiu s1, s1, -0x3E70
L00520930:
    lw s2, 0x4A4(s1)
    mtc1 zero, $f15
    lwc1 $f12, 0x1C(s2)
    lwc1 $f13, 0x20(s2)
    lwc1 $f14, 0x24(s2)
    jal func_00536300
    daddu a0, s0, zero
    lwc1 $f12, 0x30(s2)
    lwc1 $f13, 0x34(s2)
    lwc1 $f14, 0x38(s2)
    jal func_00536330
    daddu a0, s0, zero
    lui v0, 0x8A
    addiu s0, s0, 0x1
    lw v0, -0x398C(v0)
    slt v0, s0, v0
    bnez v0, L00520930
    addiu s1, s1, 0x4
L00520978:
    lui v0, 0x77
    lw v1, -0x7390(v0)
    slt at, s0, v1
    beqz at, L005209C0
    nop
L0052098C:
    mtc1 zero, $f12
    daddu a0, s0, zero
    mov.s $f13, $f12
    mov.s $f14, $f12
    jal func_00536300
    mov.s $f15, $f12
    lui v0, 0x77
    addiu s0, s0, 0x1
    lw v1, -0x7390(v0)
    slt v0, s0, v1
    bnez v0, L0052098C
    nop
    nop
L005209C0:
    lui v0, 0x8A
    lw v0, -0x3930(v0)
    bnez v0, L005209E0
    nop
    lui v0, 0x8A
    lw v0, -0x3950(v0)
    beqz v0, L00520A5C
    nop
L005209E0:
    lui v0, 0x8A
    lw v0, -0x398C(v0)
    slt at, v0, v1
    beql at, zero, L00520A50
    addiu v1, zero, 0x1
    addiu v1, zero, 0x2
    lui v0, 0x8A
    sw v1, -0x397C(v0)
    lui v0, 0x8A
    lw v0, -0x3980(v0)
    blez v0, L00520A64
    daddu s0, zero, zero
    lui s1, 0x8A
    addiu s1, s1, -0x3E70
L00520A18:
    lw v0, 0x4D4(s1)
    lwc1 $f12, 0x30(v0)
    lwc1 $f13, 0x34(v0)
    lwc1 $f14, 0x38(v0)
    jal func_00536330
    addiu a0, s0, 0x2
    lui v0, 0x8A
    addiu s0, s0, 0x1
    lw v0, -0x3980(v0)
    slt v0, s0, v0
    bnez v0, L00520A18
    addiu s1, s1, 0x4
    b L00520A64
    nop
L00520A50:
    lui v0, 0x8A
    b L00520A64
    sw v1, -0x397C(v0)
L00520A5C:
    lui v0, 0x8A
    sw zero, -0x397C(v0)
L00520A64:
    jal func_00536940
    nop
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

