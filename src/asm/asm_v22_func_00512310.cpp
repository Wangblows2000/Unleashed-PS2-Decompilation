/* ASM FALLBACK: 1 C attempt (twin of 0x00511F80, 4 attempts there) did not reproduce the original */
#include "common.h"
extern "C" void func_00217920(void);
extern "C" void func_00218A10(void);
extern "C" void func_002194A0(void);
extern "C" void func_002825F0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_00287870(void);
extern "C" void func_003448A0(void);
extern "C" void func_00346C30(void);
extern "C" void func_004FD360(void);
extern "C" void func_00513FD0(void);
extern "C" void func_00514790(void);
extern "C" void func_00515100(void);
extern "C" void func_006FF170(void);
#pragma schedule off
extern "C" asm void func_00512310(void) {
    addiu sp, sp, -0xE0
    addiu v0, zero, 0x10
    sd ra, 0x50(sp)
    addiu v1, sp, 0x70
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    beqz v1, L00512358
    sq s0, 0x0(sp)
L0051233C:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0051233C
    nop
L00512358:
    lui v1, 0x81
    lui v0, 0x81
    lw a3, 0x5D98(v1)
    addiu a0, sp, 0x60
    lw a2, 0x5DB0(v0)
    lui v1, 0x81
    sw a3, 0x70(sp)
    lw a1, 0x5DC8(v1)
    lui v0, 0x81
    lw v0, 0x5DE0(v0)
    sw a2, 0x74(sp)
    addiu v1, zero, 0x10
    sw a1, 0x78(sp)
    beqz a0, L005123B0
    sw v0, 0x7C(sp)
L00512394:
    sb zero, 0x0(a0)
    addiu v1, v1, -0x1
    addiu a0, a0, 0x1
    nop
    nop
    bnez v1, L00512394
    nop
L005123B0:
    lui v1, 0x81
    lui v0, 0x81
    lw a2, 0x5E58(v1)
    daddu a1, zero, zero
    lw a0, 0x5E70(v0)
    lui v1, 0x81
    sw a2, 0x60(sp)
    lw v1, 0x5E88(v1)
    lui v0, 0x81
    lw s0, 0x5EA0(v0)
    sw a0, 0x64(sp)
    sw v1, 0x68(sp)
    lbu v1, -0x56F8(gp)
    lbu v0, -0x56F7(gp)
    lw a0, 0x6C8(s2)
    sb v1, 0xDC(sp)
    sb v0, 0xDD(sp)
    lbu v1, -0x56F6(gp)
    lbu v0, -0x56F5(gp)
    sw s0, 0x6C(sp)
    sb v1, 0xDE(sp)
    jal func_00346C30
    sb v0, 0xDF(sp)
    daddu s1, zero, zero
    sll s3, s1, 2
L00512414:
    lui a3, 0x81
    addu v0, s3, sp
    addiu a0, sp, 0xB8
    lw s4, 0x70(v0)
    addiu a1, s2, 0x6B0
    addiu a3, a3, 0x6800
    addiu t0, zero, 0x1
    jal func_002194A0
    daddu a2, s4, zero
    lui v0, 0x85
    addiu a0, sp, 0xB8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB8(sp)
    addu v0, s3, sp
    lui a3, 0x81
    lw a2, 0x60(v0)
    addiu a0, sp, 0xB0
    addiu a1, s2, 0x6B0
    addiu a3, a3, 0x6800
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB0(sp)
    daddu a2, s4, zero
    addiu a0, sp, 0xD0
    jal func_00218A10
    addiu a1, s2, 0x6B0
    jal func_002864C0
    addiu a0, sp, 0xD0
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0xA0
    jal func_00287870
    addiu a2, a2, 0x6738
    jal func_002864C0
    addiu a0, sp, 0xA0
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0xA8
    lwc1 $f1, 0xA8(sp)
    lui v0, 0x85
    lwc1 $f0, 0xAC(sp)
    addiu v0, v0, 0x380
    sw v0, 0xA0(sp)
    addiu a0, sp, 0xA0
    swc1 $f1, 0xC8(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0xCC(sp)
    jal func_002864C0
    addiu a0, sp, 0xD0
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0x90
    jal func_00287870
    addiu a2, a2, 0x6740
    jal func_002864C0
    addiu a0, sp, 0x90
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x98
    lwc1 $f1, 0x98(sp)
    lui v0, 0x85
    lwc1 $f0, 0x9C(sp)
    addiu v0, v0, 0x380
    sw v0, 0x90(sp)
    addiu a0, sp, 0x90
    swc1 $f1, 0xC0(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0xC4(sp)
    addu v0, s2, s3
    addu v1, s1, sp
    addiu s3, v0, 0xAC
    lb s4, 0xDC(v1)
    lb v0, 0x9C(s2)
    daddu a1, zero, zero
    lw a0, 0x6C8(s2)
    addiu a3, sp, 0xC8
    addiu t0, sp, 0xC0
    jal func_00514790
    addu a2, v0, s4
    sw v0, 0x0(s3)
    daddu a1, v0, zero
    jal func_00513FD0
    daddu a0, s2, zero
    lw a0, -0x4564(gp)
    jal func_004FD360
    addiu a1, zero, -0x1
    lb v1, 0x9C(s2)
    daddu a0, v0, zero
    jal func_006FF170
    addu a1, v1, s4
    beql v0, zero, L005125C4
    lw a1, 0x0(s3)
    lui v0, 0x3F80
    lw a0, 0x6C8(s2)
    mtc1 v0, $f12
    jal func_003448A0
    lw a1, 0x0(s3)
    b L005125D0
    nop
L005125C4:
    mtc1 zero, $f12
    jal func_003448A0
    lw a0, 0x6C8(s2)
L005125D0:
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD0(sp)
    addiu s1, s1, 0x1
    sltiu v0, s1, 0x4
    bnel v0, zero, L00512414
    sll s3, s1, 2
    mtc1 zero, $f12
    lw a0, 0x6C8(s2)
    jal func_003448A0
    lw a1, 0xB4(s2)
    mtc1 zero, $f12
    lw a0, 0x6C8(s2)
    jal func_003448A0
    lw a1, 0xB8(s2)
    lui v0, 0x81
    lw a1, 0x5DE0(v0)
    jal func_00217920
    addiu a0, s2, 0x6B0
    daddu a1, s0, zero
    jal func_00217920
    addiu a0, s2, 0x6B0
    daddu a0, s2, zero
    jal func_00515100
    addiu a1, s2, 0x134
    lui v0, 0x81
    lui a3, 0x81
    lw a2, 0x5E10(v0)
    addiu a1, s2, 0x6B0
    addiu a0, sp, 0x88
    addiu a3, a3, 0x66D8
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

