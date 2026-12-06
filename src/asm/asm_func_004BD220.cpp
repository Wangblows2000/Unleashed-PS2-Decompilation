/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000D6500(void);
extern "C" void func_000DA1A0(void);
extern "C" void func_000DA210(void);
extern "C" void func_000DA330(void);
extern "C" void func_000DAC00(void);
extern "C" void func_000FD190(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FDA10(void);
extern "C" void func_00218A70(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_004BCFF0(void);
extern "C" void func_004BD990(void);
extern "C" void func_004BDD20(void);
extern "C" void func_004BE280(void);
extern "C" void func_0053A030(void);
#pragma schedule off
extern "C" asm void func_004BD220(void) {
    addiu sp, sp, -0x70
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    lh a0, 0x5CC(a0)
    beql a0, zero, L004BD768
    ld ra, 0x20(sp)
    addiu a1, zero, 0x1
    bnel a0, a1, L004BD2C4
    addiu v1, zero, 0x2
    lbu v1, 0x618(s0)
    bnez v1, L004BD764
    nop
    lw v1, -0x4688(gp)
    sb zero, 0x5C0(s0)
    addiu v1, v1, 0x1
    slti at, v1, 0x6
    bnez at, L004BD764
    sw v1, -0x4688(gp)
    addiu a0, s0, 0x328
    sw zero, -0x4688(gp)
    jal func_000DA210
    sb zero, 0x5C0(s0)
    jal func_000FD610
    addiu a0, s0, 0x2FC
    beql v0, zero, L004BD29C
    addiu a0, zero, 0x7
    jal func_000FD190
    addiu a0, s0, 0x2FC
    addiu a0, zero, 0x7
L004BD29C:
    jal func_000D6500
    nop
    lh v1, 0x5CC(s0)
    bnel v1, zero, L004BD2BC
    addiu v1, v1, 0x1
    addiu v1, zero, 0x1
    b L004BD764
    sh v1, 0x5CC(s0)
L004BD2BC:
    b L004BD764
    sh v1, 0x5CC(s0)
L004BD2C4:
    bnel a0, v1, L004BD44C
    addiu v1, zero, 0x3
    lbu v1, 0x60D(s0)
    dsll32 a2, a1, 16
    beqz v1, L004BD35C
    dsra32 a2, a2, 16
    lh a0, 0x678(s0)
    addiu v1, zero, 0x3
    bnel a0, v1, L004BD2F4
    lui v1, 0x80
    b L004BD3B4
    lh a0, 0x678(s0)
L004BD2F4:
    sll a0, a0, 1
    addiu v1, v1, 0x2D20
    addu a0, v1, a0
    lh v1, 0x664(s0)
    lh a0, 0x0(a0)
    subu v1, a0, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    bgezl v1, L004BD32C
    dsll32 a0, v1, 16
    negu v1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    dsll32 a0, v1, 16
L004BD32C:
    lh a1, 0x66A(s0)
    dsra32 a0, a0, 16
    sll v1, a0, 1
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, a1, v1
    dsll32 v1, v1, 16
    dsra32 v1, v1, 16
    addiu v1, v1, 0x1
    dsll32 a2, v1, 16
    b L004BD3B0
    dsra32 a2, a2, 16
L004BD35C:
    lh a0, 0x678(s0)
    bnez a0, L004BD388
    nop
    jal func_004BD990
    nop
    dsll32 v1, v0, 16
    dsra32 v1, v1, 16
    addiu v1, v1, 0x1
    dsll32 a2, v1, 16
    b L004BD3B0
    dsra32 a2, a2, 16
L004BD388:
    bnel a0, a1, L004BD3B0
    addiu v1, zero, 0x3
    jal func_004BDD20
    nop
    dsll32 v1, v0, 16
    dsra32 v1, v1, 16
    addiu v1, v1, 0x1
    dsll32 a2, v1, 16
    b L004BD3B0
    dsra32 a2, a2, 16
L004BD3B0:
    lh a0, 0x678(s0)
L004BD3B4:
    addiu v1, zero, 0x3
    beq a0, v1, L004BD404
    addiu a1, zero, -0x1
    addiu v1, zero, 0x2
    beql a0, v1, L004BD3F8
    dsll32 v1, a2, 16
    addiu v1, zero, 0x1
    beq a0, v1, L004BD3F4
    nop
    beql a0, zero, L004BD3E8
    dsll32 v1, a2, 16
    b L004BD410
    nop
L004BD3E8:
    dsra32 v1, v1, 16
    b L004BD410
    addiu a1, v1, 0x87
L004BD3F4:
    dsll32 v1, a2, 16
L004BD3F8:
    dsra32 v1, v1, 16
    b L004BD410
    addiu a1, v1, 0xE7
L004BD404:
    dsll32 v1, a2, 16
    dsra32 v1, v1, 16
    addiu a1, v1, 0x117
L004BD410:
    blezl a1, L004BD430
    lh v1, 0x5CC(s0)
    lh a2, 0x684(s0)
    addiu a0, s0, 0x2FC
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    lh v1, 0x5CC(s0)
L004BD430:
    bnel v1, zero, L004BD444
    addiu v1, v1, 0x1
    addiu v1, zero, 0x1
    b L004BD764
    sh v1, 0x5CC(s0)
L004BD444:
    b L004BD764
    sh v1, 0x5CC(s0)
L004BD44C:
    bnel a0, v1, L004BD694
    addiu v1, zero, 0x7FFF
    addiu v1, sp, 0x30
    beqz v1, L004BD47C
    addiu v0, zero, 0x30
L004BD460:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L004BD460
    nop
L004BD47C:
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f0, 0x7050(v0)
    ld a0, 0x7048(v1)
    lui v0, 0x76
    sd a0, 0x30(sp)
    lwc1 $f2, 0x7058(v0)
    lui v1, 0x76
    swc1 $f0, 0x38(sp)
    daddu a0, s0, zero
    lwc1 $f1, 0x705C(v1)
    lui v0, 0x76
    lwc1 $f0, 0x7060(v0)
    swc1 $f2, 0x3C(sp)
    lui v1, 0x76
    swc1 $f1, 0x40(sp)
    lui v0, 0x76
    lwc1 $f1, 0x7068(v0)
    swc1 $f0, 0x44(sp)
    lui v0, 0x76
    lwc1 $f0, 0x706C(v0)
    swc1 $f1, 0x48(sp)
    lui v0, 0x76
    lwc1 $f1, 0x7070(v0)
    swc1 $f0, 0x4C(sp)
    lwc1 $f0, 0x7078(v1)
    swc1 $f1, 0x50(sp)
    lui v0, 0x76
    lwc1 $f1, 0x707C(v0)
    swc1 $f0, 0x54(sp)
    lui v0, 0x76
    lwc1 $f0, 0x7080(v0)
    swc1 $f1, 0x58(sp)
    swc1 $f0, 0x5C(sp)
    lh v1, 0x678(s0)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, sp
    jal func_0053A030
    addiu t9, v0, 0x30
    beqz v0, L004BD764
    nop
    jal func_000FD610
    addiu a0, s0, 0x2FC
    andi v1, v0, 0xFF
    beqz v1, L004BD764
    nop
    lbu v1, 0x618(s0)
    bnez v1, L004BD764
    nop
    lbu v1, 0x60D(s0)
    bnez v1, L004BD764
    nop
    addiu a0, s0, 0x328
    jal func_000DA1A0
    addiu a1, zero, 0x8
    daddu s1, zero, zero
    addiu a0, s0, 0x2FC
L004BD568:
    jal func_000FDA10
    daddu a1, s1, zero
    lw a2, 0x14(v0)
    addiu a0, s0, 0x328
    daddu a1, s1, zero
    jal func_000DA330
    daddu a3, zero, zero
    addiu s1, s1, 0x1
    slti v0, s1, 0x8
    bnel v0, zero, L004BD568
    addiu a0, s0, 0x2FC
    jal func_000DAC00
    addiu a0, s0, 0x328
    lh v1, 0x5CC(s0)
    bnel v1, zero, L004BD5B4
    addiu v1, v1, 0x1
    addiu v1, zero, 0x1
    b L004BD5B8
    sh v1, 0x5CC(s0)
L004BD5B4:
    sh v1, 0x5CC(s0)
L004BD5B8:
    addiu v1, zero, 0x7FFF
    addiu t0, zero, 0x1
    sh v1, 0x5CC(s0)
    sb t0, 0x5C0(s0)
    lbu v1, 0x619(s0)
    bnez v1, L004BD764
    nop
    lui v1, 0x3F80
    lui a0, 0x3F00
    sw v1, 0x654(s0)
    sw a0, 0x658(s0)
    addiu v1, zero, 0x3
    sb t0, 0x619(s0)
    lh a0, 0x678(s0)
    bne a0, v1, L004BD764
    nop
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x68
    addiu a1, s0, 0x2E4
    addiu a2, a2, 0x2E68
    jal func_002194A0
    addiu a3, a3, 0x2EC8
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
    lui a2, 0x80
    lui a3, 0x80
    addiu a0, sp, 0x60
    addiu a1, s0, 0x2E4
    addiu a2, a2, 0x31B0
    addiu a3, a3, 0x30B8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x60(sp)
    jal func_004BE280
    nop
    dsll32 a3, v0, 16
    lui a1, 0x80
    lui a2, 0x80
    addiu a0, s0, 0x2E4
    dsra32 a3, a3, 16
    addiu a1, a1, 0x31B0
    jal func_00218A70
    addiu a2, a2, 0x31B8
    b L004BD764
    nop
L004BD694:
    bne a0, v1, L004BD764
    nop
    mtc1 zero, $f12
    addiu a0, s0, 0x2FC
    mov.s $f13, $f12
    daddu a1, zero, zero
    jal func_004BCFF0
    sh zero, 0x5CC(s0)
    lui v0, 0x3F80
    addiu a0, s0, 0x2FC
    mtc1 v0, $f12
    mtc1 zero, $f13
    jal func_004BCFF0
    addiu a1, zero, 0x1
    lui v0, 0x4000
    addiu a0, s0, 0x2FC
    mtc1 v0, $f12
    mtc1 zero, $f13
    jal func_004BCFF0
    addiu a1, zero, 0x2
    lui v0, 0x4040
    addiu a0, s0, 0x2FC
    mtc1 v0, $f12
    mtc1 zero, $f13
    jal func_004BCFF0
    addiu a1, zero, 0x3
    lui v0, 0x3F80
    addiu a0, s0, 0x2FC
    mtc1 zero, $f12
    mtc1 v0, $f13
    jal func_004BCFF0
    addiu a1, zero, 0x4
    lui v0, 0x3F80
    addiu a0, s0, 0x2FC
    mtc1 v0, $f12
    addiu a1, zero, 0x5
    jal func_004BCFF0
    mov.s $f13, $f12
    lui v1, 0x4000
    lui v0, 0x3F80
    mtc1 v1, $f12
    addiu a0, s0, 0x2FC
    mtc1 v0, $f13
    jal func_004BCFF0
    addiu a1, zero, 0x6
    lui v0, 0x4040
    addiu a0, s0, 0x2FC
    mtc1 v0, $f12
    lui v0, 0x3F80
    mtc1 v0, $f13
    jal func_004BCFF0
    addiu a1, zero, 0x7
L004BD764:
    ld ra, 0x20(sp)
L004BD768:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

