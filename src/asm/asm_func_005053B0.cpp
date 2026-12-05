/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_005017E0(void);
extern "C" void func_005202F0(void);
extern "C" void func_00520C30(void);
extern "C" void func_00521110(void);
extern "C" void func_00521160(void);
extern "C" void func_005212E0(void);
extern "C" void func_00521B10(void);
extern "C" void func_00525660(void);
extern "C" void func_005256E0(void);
extern "C" void func_00525710(void);
extern "C" void func_00525EF0(void);
extern "C" void func_00526050(void);
extern "C" void func_005265A0(void);
extern "C" void func_005267A0(void);
extern "C" void func_00527F50(void);
extern "C" void func_00528130(void);
extern "C" void func_00537200(void);
extern "C" void func_005381F0(void);
#pragma schedule off
extern "C" asm void func_005053B0(void) {
    addiu sp, sp, -0x190
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    sq s0, 0x10(sp)
    daddu s1, a3, zero
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    mov.s $f22, $f12
    mov.s $f21, $f13
    jal func_005017E0
    mov.s $f20, $f14
    lbu a0, 0x1B(s3)
    daddu s0, v0, zero
    addiu v1, zero, 0x1
    lhu v0, 0x4(s3)
    dsll32 a0, a0, 26
    dsrl32 a0, a0, 28
    sllv v1, v1, a0
    mtc1 v1, $f0
    bltz v0, L00505424
    cvt.s.w $f1, $f0
    mtc1 v0, $f0
    b L00505440
    cvt.s.w $f0, $f0
L00505424:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00505440:
    nop
    nop
    div.s $f2, $f0, $f1
    ld v1, 0x18(s3)
    addiu a0, zero, 0x1
    lhu v0, 0x6(s3)
    dsll v1, v1, 30
    dsrl32 v1, v1, 28
    sllv v1, a0, v1
    mtc1 v1, $f0
    bltz v0, L0050547C
    cvt.s.w $f1, $f0
    mtc1 v0, $f0
    b L00505498
    cvt.s.w $f0, $f0
L0050547C:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00505498:
    nop
    nop
    div.s $f0, $f0, $f1
    lui a1, 0x77
    lui a0, 0x77
    lui v1, 0x77
    lui v0, 0x77
    swc1 $f2, -0x75F8(a1)
    swc1 $f2, -0x75C8(v1)
    swc1 $f0, -0x75DC(a0)
    jal func_00537200
    swc1 $f0, -0x75C4(v0)
    jal func_005381F0
    daddu a0, s0, zero
    jal func_00528130
    addiu a0, zero, 0x1
    addiu a0, zero, 0x1
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_00527F50
    addiu a3, zero, 0x3
    addiu a2, zero, 0x1
    daddu a0, zero, zero
    daddu a1, zero, zero
    jal func_00525710
    daddu a3, a2, zero
    lui v0, 0xBF80
    lui v1, 0x3F80
    mtc1 v0, $f12
    addiu a0, sp, 0x110
    mtc1 v1, $f13
    lui v0, 0x42C8
    mtc1 v0, $f17
    mov.s $f14, $f12
    mov.s $f15, $f13
    jal func_005212E0
    mov.s $f16, $f13
    addiu a0, sp, 0x110
    jal func_00521B10
    addiu a1, zero, 0x1
    jal func_00520C30
    addiu a0, sp, 0xD0
    jal func_00525EF0
    addiu a0, sp, 0xD0
    lui v0, 0x3F80
    addiu a0, sp, 0x150
    mtc1 v0, $f14
    mov.s $f12, $f20
    jal func_00521110
    mov.s $f13, $f20
    jal func_00525EF0
    addiu a0, sp, 0x150
    lw a0, 0x70(s3)
    jal func_005256E0
    daddu a1, zero, zero
    jal func_00525660
    daddu a0, s2, zero
    daddu a1, s1, zero
    addiu a0, zero, 0x4
    daddu a2, zero, zero
    jal func_00526050
    daddu a3, zero, zero
    lw a2, -0x5708(gp)
    blez a2, L00505684
    daddu v0, zero, zero
    lui a0, 0x437F
    lui v1, 0x4F00
    mtc1 a0, $f0
    nop
    mul.s $f1, $f0, $f22
    mtc1 v1, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L005055D4
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L005055EC
    andi a0, a0, 0xFF
L005055D4:
    lui v1, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v1
    andi a0, a0, 0xFF
L005055EC:
    lui v1, 0x4300
    andi a1, a0, 0xFF
    mtc1 v1, $f0
    sll a0, a1, 24
    sll v1, a1, 16
    or a0, a0, v1
    sll v1, a1, 8
    or a1, v1, a0
    mul.s $f1, $f0, $f21
    lui v1, 0x4F00
    mtc1 v1, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L00505638
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L00505650
    andi a0, a0, 0xFF
L00505638:
    lui v1, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v1
    andi a0, a0, 0xFF
L00505650:
    andi v1, a0, 0xFF
    lui a0, 0x77
    or a1, v1, a1
    b L00505678
    addiu a0, a0, -0x7620
L00505664:
    addu v1, v1, v0
    sll v1, v1, 3
    addiu v0, v0, 0x1
    addu v1, a0, v1
    sw a1, 0xC(v1)
L00505678:
    slt v1, v0, a2
    bnel v1, zero, L00505664
    sll v1, v0, 1
L00505684:
    lui a1, 0x77
    addiu a0, zero, 0x1
    jal func_005265A0
    addiu a1, a1, -0x7620
    jal func_005267A0
    nop
    lw a0, -0x52C4(gp)
    lw t9, 0x0(a0)
    lw t9, 0x30(t9)
    jalr ra, t9
    nop
    addiu a2, v0, 0x98
    addiu a1, sp, 0x60
    addiu a0, zero, 0x6
L005056BC:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L005056BC
    addiu a1, a1, 0x8
    lw a1, 0x64(sp)
    lwc1 $f12, 0x68(sp)
    lwc1 $f13, 0x6C(sp)
    lwc1 $f14, 0x70(sp)
    jal func_00521160
    addiu a0, sp, 0x90
    addiu a0, sp, 0x90
    jal func_00521B10
    daddu a1, zero, zero
    jal func_005202F0
    nop
    ld ra, 0x50(sp)
    lwc1 $f22, 0x8(sp)
    lq s3, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x190
}
#pragma schedule on

