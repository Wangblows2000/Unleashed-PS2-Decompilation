/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00217A50(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5080(void);
extern "C" void func_002C5C30(void);
extern "C" void func_00458790(void);
extern "C" void func_004591C0(void);
extern "C" void func_00459DC0(void);
extern "C" void MoveUpDownScenes_PlayIdle(void);
extern "C" void func_0045A620(void);
extern "C" void func_0045AEA0(void);
extern "C" void func_00539F80(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_00459360(void) {
    addiu sp, sp, -0xA0
    lui a1, 0x80
    sd ra, 0x40(sp)
    addiu a1, a1, -0x43B8
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    addiu a0, sp, 0x70
    jal func_00681230
    swc1 $f20, 0x0(sp)
    lw v0, 0x108(s2)
    lui a2, 0x80
    addiu a1, sp, 0x70
    lw a0, 0xF0(v0)
    jal func_00217440
    addiu a2, a2, -0x4420
    beql v0, zero, L004593F0
    lw v0, 0x108(s2)
    lw v0, 0x108(s2)
    lui a3, 0x80
    addiu a0, sp, 0x98
    addiu a2, sp, 0x70
    addiu a3, a3, -0x4268
    lw a1, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    b L00459440
    lwc1 $f1, 0x40(s2)
    lw v0, 0x108(s2)
L004593F0:
    lw a0, 0xF0(v0)
    jal func_002173B0
    addiu a1, sp, 0x70
    beqz v0, L0045943C
    nop
    lw v0, 0x108(s2)
    lui a3, 0x80
    addiu a0, sp, 0x90
    addiu a2, sp, 0x70
    addiu a3, a3, -0x4260
    lw a1, 0xF0(v0)
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
L0045943C:
    lwc1 $f1, 0x40(s2)
L00459440:
    lwc1 $f3, -0x5D14(gp)
    mtc1 zero, $f0
    lwc1 $f2, -0x75C0(gp)
    adda.s $f0, $f1
    lwc1 $f20, 0x1C(s2)
    madd.s $f0, $f3, $f2
    swc1 $f0, 0x40(s2)
    lwc1 $f2, -0x5D18(gp)
    lwc1 $f1, -0x5D10(gp)
    lwc1 $f0, 0x40(s2)
    sub.s $f1, $f2, $f1
    c.le.s $f0, $f1
    bc1tl L00459480
    lwc1 $f2, 0x40(s2)
    swc1 $f1, 0x40(s2)
    lwc1 $f2, 0x40(s2)
L00459480:
    lui a1, 0x76
    lwc1 $f1, -0x5D10(gp)
    addiu a1, a1, 0x58D4
    lwc1 $f0, 0x1C(s2)
    addiu a0, sp, 0x50
    addiu v1, zero, 0x5
    add.s $f1, $f2, $f1
    add.s $f0, $f0, $f1
    swc1 $f0, 0x1C(s2)
L004594A4:
    lw v0, 0x0(a1)
    addiu v1, v1, -0x1
    sw v0, 0x0(a0)
    addiu a1, a1, 0x4
    addiu a0, a0, 0x4
    bgtz v1, L004594A4
    nop
    lw v0, 0x50(sp)
    bltzl v0, L004594DC
    srl v1, v0, 1
    mtc1 v0, $f0
    b L004594F4
    cvt.s.w $f12, $f0
    srl v1, v0, 1
L004594DC:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f12, $f0
    add.s $f12, $f12, $f12
L004594F4:
    jal func_00459DC0
    daddu a0, s2, zero
    lui v0, 0x43B4
    mtc1 v0, $f1
    nop
    mul.s $f1, $f1, $f0
    lwc1 $f0, 0x1C(s2)
    c.lt.s $f0, $f1
    bc1tl L00459590
    lw v0, 0x70(s2)
    swc1 $f1, 0x1C(s2)
    lui a1, 0x80
    lw v0, 0x108(s2)
    lw a0, 0xF0(v0)
    jal func_00217A50
    addiu a1, a1, -0x43B8
    bnez v0, L0045958C
    nop
    lw v0, 0x108(s2)
    lui a1, 0x80
    lw a0, 0xF0(v0)
    jal func_002178B0
    addiu a1, a1, -0x43B8
    jal func_0045A620
    daddu a0, s2, zero
    lwc1 $f1, 0x24(s2)
    c.lt.s $f1, $f0
    bc1tl L00459720
    ld ra, 0x40(sp)
    jal func_0045AEA0
    daddu a0, s2, zero
    jal MoveUpDownScenes_PlayIdle
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_00458790
    addiu a1, zero, 0x11
    b L0045971C
    nop
L0045958C:
    lw v0, 0x70(s2)
L00459590:
    bgezl v0, L0045964C
    lw v0, 0x104(s2)
    lui v0, 0x2C
    addiu a1, zero, 0x10
    ori a0, v0, 0x4A9
    addiu a2, zero, 0x1
    jal func_002C5C30
    daddu a3, zero, zero
    sw v0, 0x70(s2)
    sw zero, 0x104(s2)
    lw v0, -0x4D0C(gp)
    lw s1, 0x70(s2)
    bnez v0, L00459610
    daddu s0, zero, zero
    lb v0, -0x5344(gp)
    bnez v0, L00459604
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x7CF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L00459604:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
L00459610:
    lw v1, -0x4D0C(gp)
    beql v1, zero, L004596FC
    lwc1 $f12, 0x1C(s2)
    lbu v0, 0x0(v1)
    beqz v0, L004596F8
    nop
    lw a0, 0x4(v1)
    beqz a0, L004596F8
    nop
    daddu a1, s1, zero
    jal func_002C5080
    daddu a2, s0, zero
    b L004596F8
    nop
    lw v0, 0x104(s2)
L0045964C:
    slti at, v0, 0x64
    beql at, zero, L00459674
    lw v0, -0x4D0C(gp)
    addiu v0, v0, 0x5
    slti at, v0, 0x65
    bnez at, L00459670
    sw v0, 0x104(s2)
    addiu v0, zero, 0x64
    sw v0, 0x104(s2)
L00459670:
    lw v0, -0x4D0C(gp)
L00459674:
    lw s1, 0x70(s2)
    bnez v0, L004596C8
    lw s0, 0x104(s2)
    lb v0, -0x5344(gp)
    bnez v0, L004596BC
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x89
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x7CF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004596BC:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
L004596C8:
    lw v1, -0x4D0C(gp)
    beqz v1, L004596F8
    nop
    lbu v0, 0x0(v1)
    beqz v0, L004596F8
    nop
    lw a0, 0x4(v1)
    beqz a0, L004596F8
    nop
    daddu a1, s1, zero
    jal func_002C5080
    daddu a2, s0, zero
L004596F8:
    lwc1 $f12, 0x1C(s2)
L004596FC:
    daddu a0, s2, zero
    jal func_004591C0
    mov.s $f13, $f20
    lw v0, 0x108(s2)
    lui a1, 0x80
    lw a0, 0xF0(v0)
    jal func_00217920
    addiu a1, a1, -0x43B0
L0045971C:
    ld ra, 0x40(sp)
L00459720:
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

