/* ASM FALLBACK: 5 C attempts did not reproduce the original (bool flag test layout differs) */
#include "common.h"
extern "C" void func_0010D300(void);
extern "C" void func_0010D340(void);
extern "C" void func_001EE370(void);
extern "C" void func_00332690(void);
extern "C" void func_00333270(void);
#pragma schedule off
extern "C" asm void func_003383F0(void) {
    addiu sp, sp, -0x50
    lui v0, 0x88
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw v0, -0x83C(v0)
    bnez v0, L003384C4
    daddu s1, a0, zero
    jal func_001EE370
    lw a0, -0x5028(gp)
    jal func_00332690
    daddu a0, s1, zero
    lui v0, 0x88
    addiu v1, zero, 0x58
    lw a0, -0x850(v0)
    bnel a0, v1, L00338460
    sll v1, a0, 1
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f3, -0x1F8(v0)
    lwc1 $f2, -0x1F4(v1)
    lui v0, 0x76
    lwc1 $f1, -0x1F0(v0)
    swc1 $f3, 0x40(sp)
    swc1 $f2, 0x44(sp)
    b L0033848C
    swc1 $f1, 0x48(sp)
L00338460:
    lui v0, 0x76
    addu v1, v1, a0
    addiu v0, v0, -0x420
    sll v1, v1, 2
    addu v0, v0, v1
    lwc1 $f3, 0x0(v0)
    lwc1 $f2, 0x4(v0)
    lwc1 $f1, 0x8(v0)
    swc1 $f3, 0x40(sp)
    swc1 $f2, 0x44(sp)
    swc1 $f1, 0x48(sp)
L0033848C:
    b L003384AC
    daddu v1, zero, zero
L00338494:
    addu v0, v0, sp
    lwc1 $f1, 0x40(v0)
    c.lt.s $f0, $f1
    bc1tl L003384BC
    addiu v0, zero, 0x3
    addiu v1, v1, 0x1
L003384AC:
    sltiu v0, v1, 0x3
    bnel v0, zero, L00338494
    sll v0, v1, 2
    addiu v0, zero, 0x3
L003384BC:
    b L00338814
    subu s0, v0, v1
L003384C4:
    lui a0, 0x88
    daddu s0, zero, zero
    jal func_0010D300
    addiu a0, a0, -0x850
    beql v0, zero, L003385FC
    lui a0, 0x88
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L00338528
    daddu a0, s1, zero
    lbu v0, -0x64E8(gp)
    beql v0, zero, L00338518
    daddiu v0, zero, 0x1
    lw v0, -0x5028(gp)
    lw v0, 0x38(v0)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    beql v0, zero, L00338518
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L00338518:
    beql v0, zero, L003385EC
    daddu v0, zero, zero
    b L003385EC
    daddiu v0, zero, 0x1
L00338528:
    jal func_00332690
    nop
    lui a0, 0x88
    mov.s $f20, $f0
    jal func_0010D300
    addiu a0, a0, -0x850
    beql v0, zero, L003385D4
    daddu a0, s1, zero
    lui v0, 0x88
    lw v1, -0x850(v0)
    mtc1 zero, $f0
    addiu v0, zero, 0x58
    beql v1, v0, L003385C8
    lui v0, 0x43E1
    addiu v0, zero, 0x57
    beql v1, v0, L003385BC
    lui v0, 0x43D2
    addiu v0, zero, 0x4C
    beql v1, v0, L003385B0
    lui v0, 0x4396
    addiu v0, zero, 0x46
    beql v1, v0, L003385A4
    lui v0, 0x4396
    addiu v0, zero, 0x3A
    beql v1, v0, L00338598
    lui v0, 0x4396
    b L003385CC
    nop
L00338598:
    mtc1 v0, $f0
    b L003385CC
    nop
L003385A4:
    mtc1 v0, $f0
    b L003385CC
    nop
L003385B0:
    mtc1 v0, $f0
    b L003385CC
    nop
L003385BC:
    mtc1 v0, $f0
    b L003385CC
    nop
L003385C8:
    mtc1 v0, $f0
L003385CC:
    b L003385DC
    nop
L003385D4:
    jal func_00333270
    nop
L003385DC:
    c.lt.s $f20, $f0
    bc1fl L003385EC
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L003385EC:
    beqz v0, L00338814
    nop
    b L00338814
    addiu s0, zero, 0x3
L003385FC:
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L00338644
    daddu a0, s1, zero
    lbu v0, -0x64E8(gp)
    beql v0, zero, L00338634
    daddiu v0, zero, 0x1
    lw v0, -0x5028(gp)
    lw v0, 0x38(v0)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    beql v0, zero, L00338634
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L00338634:
    beql v0, zero, L00338708
    daddu v0, zero, zero
    b L00338708
    daddiu v0, zero, 0x1
L00338644:
    jal func_00332690
    nop
    lui a0, 0x88
    mov.s $f20, $f0
    jal func_0010D300
    addiu a0, a0, -0x850
    beql v0, zero, L003386F0
    daddu a0, s1, zero
    lui v0, 0x88
    lw v1, -0x850(v0)
    mtc1 zero, $f0
    addiu v0, zero, 0x58
    beql v1, v0, L003386E4
    lui v0, 0x43E1
    addiu v0, zero, 0x57
    beql v1, v0, L003386D8
    lui v0, 0x43D2
    addiu v0, zero, 0x4C
    beql v1, v0, L003386CC
    lui v0, 0x4396
    addiu v0, zero, 0x46
    beql v1, v0, L003386C0
    lui v0, 0x4396
    addiu v0, zero, 0x3A
    beql v1, v0, L003386B4
    lui v0, 0x4396
    b L003386E8
    nop
L003386B4:
    mtc1 v0, $f0
    b L003386E8
    nop
L003386C0:
    mtc1 v0, $f0
    b L003386E8
    nop
L003386CC:
    mtc1 v0, $f0
    b L003386E8
    nop
L003386D8:
    mtc1 v0, $f0
    b L003386E8
    nop
L003386E4:
    mtc1 v0, $f0
L003386E8:
    b L003386F8
    nop
L003386F0:
    jal func_00333270
    nop
L003386F8:
    c.lt.s $f20, $f0
    bc1fl L00338708
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L00338708:
    beqz v0, L00338714
    nop
    addiu s0, s0, 0x1
L00338714:
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    bnel v0, zero, L00338788
    daddu v0, zero, zero
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L00338748
    lbu v0, -0x64FC(gp)
    daddu v0, zero, zero
    b L00338788
    nop
L00338748:
    beql v0, zero, L0033876C
    lwc1 $f1, 0x148(s1)
    lwc1 $f1, 0x148(s1)
    lwc1 $f0, 0x14C(s1)
    c.lt.s $f1, $f0
    bc1tl L00338788
    daddu v0, zero, zero
    b L00338788
    daddiu v0, zero, 0x1
L0033876C:
    lwc1 $f0, 0x14C(s1)
    c.lt.s $f1, $f0
    bc1t L00338784
    nop
    b L00338788
    daddiu v0, zero, 0x1
L00338784:
    daddu v0, zero, zero
L00338788:
    beqz v0, L00338794
    nop
    addiu s0, s0, 0x1
L00338794:
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    bnel v0, zero, L00338808
    daddu v0, zero, zero
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L003387C8
    lbu v0, -0x64F8(gp)
    daddu v0, zero, zero
    b L00338808
    nop
L003387C8:
    beql v0, zero, L003387EC
    lwc1 $f1, 0x13C(s1)
    lwc1 $f1, 0x13C(s1)
    lwc1 $f0, 0x140(s1)
    c.lt.s $f1, $f0
    bc1tl L00338808
    daddu v0, zero, zero
    b L00338808
    daddiu v0, zero, 0x1
L003387EC:
    lwc1 $f0, 0x140(s1)
    c.lt.s $f1, $f0
    bc1t L00338804
    nop
    b L00338808
    daddiu v0, zero, 0x1
L00338804:
    daddu v0, zero, zero
L00338808:
    beqz v0, L00338814
    nop
    addiu s0, s0, 0x1
L00338814:
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L00338848
    sw s0, 0x54(s1)
    lw v1, -0x5028(gp)
    lw v1, 0x38(v1)
    xori v1, v1, 0x1
    sltiu v1, v1, 0x1
    beql v1, zero, L00338844
    daddu s0, zero, zero
    addiu s0, zero, 0x1
L00338844:
    sw s0, 0x54(s1)
L00338848:
    ld ra, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

