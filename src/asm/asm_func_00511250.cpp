/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_002173B0(void);
extern "C" void func_00217440(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00217A50(void);
extern "C" void func_00218A10(void);
extern "C" void func_002194A0(void);
extern "C" void func_002825F0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_00287870(void);
extern "C" void func_003448A0(void);
extern "C" void func_00346C30(void);
extern "C" void func_004FD360(void);
extern "C" void func_005126A0(void);
extern "C" void func_00513D10(void);
extern "C" void func_00513FD0(void);
extern "C" void func_00514790(void);
extern "C" void func_005150F0(void);
extern "C" void func_00515100(void);
extern "C" void func_006FF170(void);
#pragma schedule off
extern "C" asm void func_00511250(void) {
    addiu sp, sp, -0x160
    addiu v0, zero, 0xC
    sd ra, 0x40(sp)
    addiu v1, sp, 0x150
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    beqz v1, L00511294
    daddu s0, a0, zero
L00511278:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L00511278
    nop
L00511294:
    lui v0, 0x81
    lui v1, 0x81
    lw a2, 0x5D98(v0)
    lw a1, 0x5DB0(v1)
    lui v0, 0x81
    sw a2, 0x150(sp)
    lw a0, 0x5DC8(v0)
    addiu v1, sp, 0x140
    sw a1, 0x154(sp)
    addiu v0, zero, 0xC
    beqz v1, L005112E0
    sw a0, 0x158(sp)
L005112C4:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L005112C4
    nop
L005112E0:
    lui v1, 0x81
    lui v0, 0x81
    lw a2, 0x5E58(v1)
    addiu a0, s0, 0x6B0
    lw a1, 0x5E70(v0)
    lui v1, 0x81
    sw a2, 0x140(sp)
    lui v0, 0x81
    lw v1, 0x5E88(v1)
    lw s1, 0x5D80(v0)
    sw a1, 0x144(sp)
    sw v1, 0x148(sp)
    jal func_002173B0
    daddu a1, s1, zero
    beql v0, zero, L00511374
    daddu s3, zero, zero
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s1, zero
    jal func_00217440
    addiu a2, a2, 0x6580
    beqz v0, L00511370
    nop
    lui a3, 0x81
    daddu a2, s1, zero
    addiu a0, sp, 0x120
    addiu a1, s0, 0x6B0
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x120(sp)
L00511370:
    daddu s3, zero, zero
L00511374:
    sll s1, s3, 2
L00511378:
    addiu a0, s0, 0x6B0
    addu v0, s1, sp
    lw s2, 0x150(v0)
    jal func_002173B0
    daddu a1, s2, zero
    beql v0, zero, L00511428
    addiu a0, s0, 0x6B0
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s2, zero
    jal func_00217440
    addiu a2, a2, 0x6580
    beqz v0, L00511424
    nop
    lui a3, 0x81
    addiu a0, sp, 0x118
    addiu a1, s0, 0x6B0
    daddu a2, s2, zero
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x118
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x118(sp)
    addu v0, s1, sp
    lui a3, 0x81
    lw a2, 0x140(v0)
    addiu a0, sp, 0x110
    addiu a1, s0, 0x6B0
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x110
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x110(sp)
    b L005114C4
    addiu a0, s0, 0x6B0
L00511424:
    addiu a0, s0, 0x6B0
L00511428:
    jal func_002173B0
    daddu a1, s2, zero
    beqz v0, L005114C0
    nop
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s2, zero
    jal func_00217440
    addiu a2, a2, 0x6728
    beqz v0, L005114C0
    nop
    lui a3, 0x81
    addiu a0, sp, 0x108
    addiu a1, s0, 0x6B0
    daddu a2, s2, zero
    addiu a3, a3, 0x67E8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x108
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x108(sp)
    addu v0, s1, sp
    lui a3, 0x81
    lw a2, 0x140(v0)
    addiu a0, sp, 0x100
    addiu a1, s0, 0x6B0
    addiu a3, a3, 0x67E8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x100(sp)
L005114C0:
    addiu a0, s0, 0x6B0
L005114C4:
    jal func_002173B0
    daddu a1, s2, zero
    beql v0, zero, L00511560
    addiu a0, s0, 0x6B0
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s2, zero
    jal func_00217440
    addiu a2, a2, 0x67F8
    beqz v0, L0051155C
    nop
    lui a3, 0x81
    addiu a0, sp, 0xF8
    addiu a1, s0, 0x6B0
    daddu a2, s2, zero
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xF8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF8(sp)
    addu v0, s1, sp
    lui a3, 0x81
    lw a2, 0x140(v0)
    addiu a0, sp, 0xF0
    addiu a1, s0, 0x6B0
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xF0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xF0(sp)
L0051155C:
    addiu a0, s0, 0x6B0
L00511560:
    jal func_002173B0
    daddu a1, s2, zero
    beql v0, zero, L005115FC
    addiu a0, s0, 0x6B0
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s2, zero
    jal func_00217440
    addiu a2, a2, 0x6800
    beqz v0, L005115F8
    nop
    lui a3, 0x81
    addiu a0, sp, 0xE8
    addiu a1, s0, 0x6B0
    daddu a2, s2, zero
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
    addu v0, s1, sp
    lui a3, 0x81
    lw a2, 0x140(v0)
    addiu a0, sp, 0xE0
    addiu a1, s0, 0x6B0
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE0(sp)
L005115F8:
    addiu a0, s0, 0x6B0
L005115FC:
    jal func_002173B0
    daddu a1, s2, zero
    beqz v0, L00511694
    nop
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s2, zero
    jal func_00217440
    addiu a2, a2, 0x66D8
    beqz v0, L00511694
    nop
    lui a3, 0x81
    addiu a0, sp, 0xD8
    addiu a1, s0, 0x6B0
    daddu a2, s2, zero
    addiu a3, a3, 0x67E8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD8(sp)
    addu v0, s1, sp
    lui a3, 0x81
    lw a2, 0x140(v0)
    addiu a0, sp, 0xD0
    addiu a1, s0, 0x6B0
    addiu a3, a3, 0x67E8
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD0(sp)
L00511694:
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s2, zero
    jal func_00217440
    addiu a2, a2, 0x67E8
    beqz v0, L00511728
    nop
    lb v0, 0x9D(s0)
    beq s3, v0, L00511728
    nop
    lui a3, 0x81
    addiu a0, sp, 0xC8
    addiu a1, s0, 0x6B0
    daddu a2, s2, zero
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
    addu v0, s1, sp
    lui a3, 0x81
    lw a2, 0x140(v0)
    addiu a0, sp, 0xC0
    addiu a1, s0, 0x6B0
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC0(sp)
L00511728:
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s2, zero
    jal func_00217440
    addiu a2, a2, 0x6730
    beql v0, zero, L005117C0
    addiu s3, s3, 0x1
    lb v0, 0x9D(s0)
    bne s3, v0, L005117BC
    nop
    lui a3, 0x81
    daddu a2, s2, zero
    addiu a0, sp, 0xB8
    addiu a1, s0, 0x6B0
    addiu a3, a3, 0x6728
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB8(sp)
    addu v0, s1, sp
    lui a3, 0x81
    lw a2, 0x140(v0)
    addiu a0, sp, 0xB0
    addiu a1, s0, 0x6B0
    addiu a3, a3, 0x6728
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
L005117BC:
    addiu s3, s3, 0x1
L005117C0:
    sltiu v0, s3, 0x3
    bnel v0, zero, L00511378
    sll s1, s3, 2
    lui v0, 0x81
    addiu a0, s0, 0x6B0
    lw s1, 0x5DF8(v0)
    jal func_002173B0
    daddu a1, s1, zero
    beqz v0, L00511838
    nop
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s1, zero
    jal func_00217440
    addiu a2, a2, 0x6580
    beqz v0, L00511838
    nop
    lui a3, 0x81
    daddu a2, s1, zero
    addiu a0, sp, 0xA8
    addiu a1, s0, 0x6B0
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
L00511838:
    lui v0, 0x81
    addiu a0, s0, 0x6B0
    lw s2, 0x5E28(v0)
    jal func_002173B0
    daddu a1, s2, zero
    beql v0, zero, L005118A8
    addiu a0, s0, 0x6B0
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s2, zero
    jal func_00217440
    addiu a2, a2, 0x6580
    beqz v0, L005118A4
    nop
    lui a3, 0x81
    addiu a0, sp, 0xA0
    addiu a1, s0, 0x6B0
    daddu a2, s2, zero
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
L005118A4:
    addiu a0, s0, 0x6B0
L005118A8:
    jal func_002173B0
    daddu a1, s2, zero
    beql v0, zero, L00511944
    lb v0, 0x9C(s0)
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s2, zero
    jal func_00217440
    addiu a2, a2, 0x66D8
    beqz v0, L00511940
    nop
    lui a3, 0x81
    addiu a0, sp, 0x98
    addiu a1, s0, 0x6B0
    daddu a2, s2, zero
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    lui v0, 0x81
    lui a3, 0x81
    lw a2, 0x5E10(v0)
    addiu a0, sp, 0x90
    addiu a1, s0, 0x6B0
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
L00511940:
    lb v0, 0x9C(s0)
L00511944:
    sltiu v0, v0, 0x3
    bnel v0, zero, L00511964
    addiu a0, s0, 0x6B0
    addiu a0, s0, 0x6B0
    jal func_002178B0
    daddu a1, s2, zero
    b L0051196C
    nop
L00511964:
    jal func_00217920
    daddu a1, s2, zero
L0051196C:
    lui v0, 0x81
    addiu a0, s0, 0x6B0
    lw s1, 0x5E10(v0)
    jal func_002173B0
    daddu a1, s1, zero
    beql v0, zero, L005119DC
    addiu a0, s0, 0x6B0
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s1, zero
    jal func_00217440
    addiu a2, a2, 0x6580
    beqz v0, L005119D8
    nop
    lui a3, 0x81
    addiu a0, sp, 0x88
    addiu a1, s0, 0x6B0
    daddu a2, s1, zero
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
L005119D8:
    addiu a0, s0, 0x6B0
L005119DC:
    jal func_002173B0
    daddu a1, s1, zero
    beql v0, zero, L00511A74
    lb v0, 0x9C(s0)
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s1, zero
    jal func_00217440
    addiu a2, a2, 0x66D8
    beqz v0, L00511A70
    nop
    lui a3, 0x81
    addiu a0, sp, 0x80
    addiu a1, s0, 0x6B0
    daddu a2, s1, zero
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    lui a3, 0x81
    daddu a2, s2, zero
    addiu a0, sp, 0x78
    addiu a1, s0, 0x6B0
    addiu a3, a3, 0x6730
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
L00511A70:
    lb v0, 0x9C(s0)
L00511A74:
    bgtzl v0, L00511A90
    daddu a1, s1, zero
    daddu a1, s1, zero
    jal func_002178B0
    addiu a0, s0, 0x6B0
    b L00511A98
    nop
L00511A90:
    jal func_00217920
    addiu a0, s0, 0x6B0
L00511A98:
    lui v0, 0x81
    addiu a0, s0, 0x6B0
    lw s2, 0x5DE0(v0)
    jal func_002173B0
    daddu a1, s2, zero
    bnel v0, zero, L00511B84
    addiu a0, s0, 0x6B0
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s2, zero
    jal func_00217440
    addiu a2, a2, 0x67F8
    beqz v0, L00511B80
    nop
    lb v0, 0x9C(s0)
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    addiu v0, v0, -0x1
    jal func_005126A0
    andi a2, v0, 0xFF
    lbu a2, 0x9C(s0)
    daddu a0, s0, zero
    jal func_005126A0
    addiu a1, zero, 0x2
    lb v0, 0x9C(s0)
    daddu a0, s0, zero
    addiu a1, zero, 0x3
    addiu v0, v0, 0x1
    jal func_005126A0
    andi a2, v0, 0xFF
    lb v0, 0x9C(s0)
    daddu a0, s0, zero
    addiu a1, zero, 0x4
    addiu v0, v0, 0x2
    jal func_005126A0
    andi a2, v0, 0xFF
    daddu a0, s0, zero
    jal func_005150F0
    addiu a1, s0, 0x104
    daddu a0, s0, zero
    jal func_00515100
    addiu a1, s0, 0x114
    daddu a0, s0, zero
    jal func_00515100
    addiu a1, s0, 0x124
    daddu a0, s0, zero
    jal func_00515100
    addiu a1, s0, 0x134
    mtc1 zero, $f12
    lw a0, 0x6C8(s0)
    jal func_003448A0
    lw a1, 0xAC(s0)
    mtc1 zero, $f12
    lw a0, 0x6C8(s0)
    jal func_003448A0
    lw a1, 0xB8(s0)
    b L00511F58
    daddu a0, s0, zero
L00511B80:
    addiu a0, s0, 0x6B0
L00511B84:
    jal func_002173B0
    daddu a1, s2, zero
    bnel v0, zero, L00511C64
    addiu a0, s0, 0x6B0
    lui a2, 0x81
    addiu a0, s0, 0x6B0
    daddu a1, s2, zero
    jal func_00217440
    addiu a2, a2, 0x6800
    beqz v0, L00511C60
    nop
    lb v0, 0x9C(s0)
    daddu a0, s0, zero
    addiu a1, zero, 0x1
    addiu v0, v0, 0x1
    jal func_005126A0
    andi a2, v0, 0xFF
    lb v0, 0x9C(s0)
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    addiu v0, v0, 0x2
    jal func_005126A0
    andi a2, v0, 0xFF
    lb v0, 0x9C(s0)
    daddu a0, s0, zero
    addiu a1, zero, 0x3
    addiu v0, v0, 0x3
    jal func_005126A0
    andi a2, v0, 0xFF
    lbu a2, 0x9C(s0)
    daddu a0, s0, zero
    jal func_005126A0
    addiu a1, zero, 0x4
    daddu a0, s0, zero
    jal func_00515100
    addiu a1, s0, 0x104
    daddu a0, s0, zero
    jal func_00515100
    addiu a1, s0, 0x114
    daddu a0, s0, zero
    jal func_005150F0
    addiu a1, s0, 0x124
    daddu a0, s0, zero
    jal func_00515100
    addiu a1, s0, 0x134
    mtc1 zero, $f12
    lw a0, 0x6C8(s0)
    jal func_003448A0
    lw a1, 0xB4(s0)
    mtc1 zero, $f12
    lw a0, 0x6C8(s0)
    jal func_003448A0
    lw a1, 0xB8(s0)
    b L00511F54
    nop
L00511C60:
    addiu a0, s0, 0x6B0
L00511C64:
    jal func_00217A50
    daddu a1, s2, zero
    bnel v0, zero, L00511ED8
    lbu a2, 0x9C(s0)
    lw a0, 0x6C8(s0)
    jal func_00346C30
    daddu a1, zero, zero
    daddu s3, zero, zero
    sll s1, s3, 2
L00511C88:
    addiu a0, sp, 0x138
    addu v0, s1, sp
    lw a2, 0x150(v0)
    jal func_00218A10
    addiu a1, s0, 0x6B0
    jal func_002864C0
    addiu a0, sp, 0x138
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0x68
    jal func_00287870
    addiu a2, a2, 0x6738
    jal func_002864C0
    addiu a0, sp, 0x68
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x70
    lwc1 $f1, 0x70(sp)
    lui v0, 0x85
    lwc1 $f0, 0x74(sp)
    addiu v0, v0, 0x380
    sw v0, 0x68(sp)
    addiu a0, sp, 0x68
    swc1 $f1, 0x130(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0x134(sp)
    jal func_002864C0
    addiu a0, sp, 0x138
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0x58
    jal func_00287870
    addiu a2, a2, 0x6740
    jal func_002864C0
    addiu a0, sp, 0x58
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x60
    lwc1 $f1, 0x60(sp)
    lui v0, 0x85
    lwc1 $f0, 0x64(sp)
    addiu v0, v0, 0x380
    sw v0, 0x58(sp)
    addiu a0, sp, 0x58
    swc1 $f1, 0x128(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0x12C(sp)
    lb v0, 0x9C(s0)
    addu v1, s0, s1
    lw a0, 0x6C8(s0)
    addiu s1, v1, 0xAC
    daddu a1, zero, zero
    addiu a3, sp, 0x130
    addu a2, v0, s3
    jal func_00514790
    addiu t0, sp, 0x128
    sw v0, 0x0(s1)
    daddu a1, v0, zero
    jal func_00513FD0
    daddu a0, s0, zero
    lui v0, 0x85
    addiu a0, sp, 0x138
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x138(sp)
    addiu s3, s3, 0x1
    sltiu v0, s3, 0x3
    bnel v0, zero, L00511C88
    sll s1, s3, 2
    lui v0, 0x3F80
    lw a0, 0x6C8(s0)
    mtc1 v0, $f12
    jal func_003448A0
    lw a1, 0xAC(s0)
    lui v0, 0x3F80
    lw a0, 0x6C8(s0)
    mtc1 v0, $f12
    jal func_003448A0
    lw a1, 0xB0(s0)
    lui v0, 0x3F80
    lw a0, 0x6C8(s0)
    mtc1 v0, $f12
    jal func_003448A0
    lw a1, 0xB4(s0)
    lbu a2, 0x9C(s0)
    daddu a0, s0, zero
    jal func_005126A0
    addiu a1, zero, 0x1
    lb v0, 0x9C(s0)
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    addiu v0, v0, 0x1
    jal func_005126A0
    andi a2, v0, 0xFF
    lb v0, 0x9C(s0)
    daddu a0, s0, zero
    addiu a1, zero, 0x3
    addiu v0, v0, 0x2
    jal func_005126A0
    andi a2, v0, 0xFF
    daddu a0, s0, zero
    jal func_00515100
    addiu a1, s0, 0x104
    daddu a0, s0, zero
    jal func_00515100
    addiu a1, s0, 0x114
    daddu a0, s0, zero
    jal func_00515100
    addiu a1, s0, 0x124
    daddu a0, s0, zero
    jal func_005150F0
    addiu a1, s0, 0x134
    mtc1 zero, $f12
    lw a0, 0x6C8(s0)
    jal func_003448A0
    lw a1, 0xB8(s0)
    daddu s1, zero, zero
    lw a0, -0x4564(gp)
L00511E6C:
    jal func_004FD360
    addiu a1, zero, -0x1
    lb v1, 0x9C(s0)
    daddu a0, v0, zero
    jal func_006FF170
    addu a1, v1, s1
    bnel v0, zero, L00511EA8
    addiu s1, s1, 0x1
    sll v0, s1, 2
    addu v0, s0, v0
    lw a1, 0xAC(v0)
    mtc1 zero, $f12
    jal func_003448A0
    lw a0, 0x6C8(s0)
    addiu s1, s1, 0x1
L00511EA8:
    sltiu v0, s1, 0x3
    bnel v0, zero, L00511E6C
    lw a0, -0x4564(gp)
    daddu a1, s2, zero
    jal func_002178B0
    addiu a0, s0, 0x6B0
    lui v0, 0x81
    lw a1, 0x5EA0(v0)
    jal func_002178B0
    addiu a0, s0, 0x6B0
    b L00511F54
    nop
L00511ED8:
    daddu a0, s0, zero
    jal func_005126A0
    addiu a1, zero, 0x1
    lb v0, 0x9C(s0)
    daddu a0, s0, zero
    addiu a1, zero, 0x2
    addiu v0, v0, 0x1
    jal func_005126A0
    andi a2, v0, 0xFF
    lb v0, 0x9C(s0)
    daddu a0, s0, zero
    addiu a1, zero, 0x3
    addiu v0, v0, 0x2
    jal func_005126A0
    andi a2, v0, 0xFF
    daddu a0, s0, zero
    jal func_00515100
    addiu a1, s0, 0x104
    daddu a0, s0, zero
    jal func_00515100
    addiu a1, s0, 0x114
    daddu a0, s0, zero
    jal func_00515100
    addiu a1, s0, 0x124
    daddu a0, s0, zero
    jal func_005150F0
    addiu a1, s0, 0x134
    mtc1 zero, $f12
    lw a0, 0x6C8(s0)
    jal func_003448A0
    lw a1, 0xB8(s0)
L00511F54:
    daddu a0, s0, zero
L00511F58:
    jal func_00513D10
    nop
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x160
}
#pragma schedule on

