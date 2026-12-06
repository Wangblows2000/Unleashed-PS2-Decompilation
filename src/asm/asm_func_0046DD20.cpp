/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00217530(void);
extern "C" void func_002178B0(void);
extern "C" void func_00218350(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_00469B70(void);
extern "C" void func_00539F80(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_0046DD20(void) {
    addiu sp, sp, -0xA0
    lui a1, 0x80
    sd ra, 0x40(sp)
    lui a2, 0x80
    sq s3, 0x30(sp)
    addiu a1, a1, -0x3458
    sq s2, 0x20(sp)
    addiu a2, a2, -0x3278
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_00469B70
    daddu s0, a0, zero
    lui a1, 0x80
    daddu a0, s0, zero
    addiu a1, a1, -0x3278
    jal func_00469B70
    daddu a2, a1, zero
    lui a1, 0x80
    lui a2, 0x80
    daddu a0, s0, zero
    addiu a1, a1, -0x3318
    jal func_00469B70
    addiu a2, a2, -0x3328
    lui a1, 0x80
    daddu a0, s0, zero
    addiu a1, a1, -0x3328
    jal func_00469B70
    daddu a2, a1, zero
    lui v0, 0x76
    lui v1, 0x76
    lwc1 $f2, 0x61E8(v0)
    daddu s2, zero, zero
    lwc1 $f1, 0x61EC(v1)
    lui v0, 0x76
    lwc1 $f0, 0x61F0(v0)
    swc1 $f2, 0x90(sp)
    swc1 $f1, 0x94(sp)
    swc1 $f0, 0x98(sp)
L0046DDB8:
    lui a1, 0x80
    lui a2, 0x80
    addiu a3, s2, 0x41
    addiu a0, sp, 0x60
    addiu a1, a1, -0x3398
    jal func_00681230
    addiu a2, a2, -0x3390
    b L0046DE20
    daddu s1, zero, zero
L0046DDDC:
    jal func_00217530
    addiu a1, sp, 0x60
    beql v0, zero, L0046DE20
    addiu s1, s1, 0x1
    lw a3, 0x90(sp)
    addiu a0, sp, 0x88
    addiu a1, s0, 0x24C
    addiu a2, sp, 0x60
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    addiu s1, s1, 0x1
L0046DE20:
    sll v0, s1, 2
    addu v0, v0, sp
    lw a2, 0x90(v0)
    bnel a2, zero, L0046DDDC
    addiu a0, s0, 0x24C
    addiu s2, s2, 0x1
    sltiu v0, s2, 0x6
    bnez v0, L0046DDB8
    nop
    lui v1, 0x76
    lui v0, 0x76
    lwc1 $f0, 0x6200(v1)
    daddu s3, zero, zero
    lwc1 $f2, 0x6204(v0)
    lui v1, 0x76
    swc1 $f0, 0x50(sp)
    lui v0, 0x76
    lwc1 $f1, 0x6208(v1)
    swc1 $f2, 0x54(sp)
    lwc1 $f0, 0x620C(v0)
    swc1 $f1, 0x58(sp)
    b L0046DEE0
    swc1 $f0, 0x5C(sp)
L0046DE7C:
    b L0046DEC8
    daddu s2, zero, zero
L0046DE84:
    jal func_00217530
    addiu a0, s0, 0x24C
    beql v0, zero, L0046DEC8
    addiu s2, s2, 0x1
    lw a2, 0x0(s1)
    addiu a0, sp, 0x80
    lw a3, 0x90(sp)
    addiu a1, s0, 0x24C
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    addiu s2, s2, 0x1
L0046DEC8:
    sll v0, s2, 2
    addu v0, v0, sp
    lw a2, 0x90(v0)
    bnel a2, zero, L0046DE84
    lw a1, 0x0(s1)
    addiu s3, s3, 0x1
L0046DEE0:
    sll v0, s3, 2
    addu v0, v0, sp
    addiu s1, v0, 0x50
    lw v0, 0x0(s1)
    bnez v0, L0046DE7C
    nop
    lui a1, 0x80
    addiu a0, sp, 0x60
    jal func_00681230
    addiu a1, a1, -0x3438
    lw v0, 0x30(s0)
    bltz v0, L0046DFDC
    nop
    lui a2, 0x80
    addiu a0, s0, 0x24C
    addiu a1, sp, 0x60
    jal func_00217530
    addiu a2, a2, -0x3458
    beqz v0, L0046DFDC
    nop
    addiu a0, s0, 0x24C
    addiu a1, sp, 0x60
    jal func_00218350
    daddu a2, zero, zero
    addiu a0, s0, 0x24C
    jal func_002178B0
    addiu a1, sp, 0x60
    lw v0, -0x4D0C(gp)
    bnez v0, L0046DFA0
    lw s1, 0x30(s0)
    lb v0, -0x5344(gp)
    bnez v0, L0046DF94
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
    addiu a2, a2, 0x7EA0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0046DF94:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
L0046DFA0:
    lw v1, -0x4D0C(gp)
    beql v1, zero, L0046DFD8
    addiu v0, zero, -0x1
    lbu v0, 0x0(v1)
    beqz v0, L0046DFD4
    nop
    lw a0, 0x4(v1)
    beqz a0, L0046DFD4
    nop
    addiu a2, zero, -0x1
    daddu a1, s1, zero
    jal func_002C5000
    daddu a3, a2, zero
L0046DFD4:
    addiu v0, zero, -0x1
L0046DFD8:
    sw v0, 0x30(s0)
L0046DFDC:
    lui a1, 0x80
    addiu a0, sp, 0x60
    jal func_00681230
    addiu a1, a1, -0x3428
    lw v1, 0x34(s0)
    bltzl v1, L0046E0C4
    ld ra, 0x40(sp)
    lui a2, 0x80
    addiu a0, s0, 0x24C
    addiu a1, sp, 0x60
    jal func_00217530
    addiu a2, a2, -0x3458
    beqz v0, L0046E0C0
    nop
    addiu a0, s0, 0x24C
    addiu a1, sp, 0x60
    jal func_00218350
    daddu a2, zero, zero
    addiu a0, s0, 0x24C
    jal func_002178B0
    addiu a1, sp, 0x60
    lw v1, -0x4D0C(gp)
    bnez v1, L0046E084
    lw s1, 0x34(s0)
    lb v1, -0x5344(gp)
    bnez v1, L0046E078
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
    addiu a2, a2, 0x7EA0
    addiu v1, zero, 0x1
    sb v1, -0x5344(gp)
L0046E078:
    lui v1, 0x87
    addiu v1, v1, 0x4A00
    sw v1, -0x4D0C(gp)
L0046E084:
    lw a0, -0x4D0C(gp)
    beql a0, zero, L0046E0BC
    addiu v1, zero, -0x1
    lbu v1, 0x0(a0)
    beqz v1, L0046E0B8
    nop
    lw a0, 0x4(a0)
    beqz a0, L0046E0B8
    nop
    addiu a2, zero, -0x1
    daddu a1, s1, zero
    jal func_002C5000
    daddu a3, a2, zero
L0046E0B8:
    addiu v1, zero, -0x1
L0046E0BC:
    sw v1, 0x34(s0)
L0046E0C0:
    ld ra, 0x40(sp)
L0046E0C4:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

