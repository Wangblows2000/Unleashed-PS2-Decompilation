/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00217440(void);
extern "C" void func_00218A10(void);
extern "C" void func_002825F0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_00287870(void);
extern "C" void func_003448A0(void);
extern "C" void func_00346C30(void);
extern "C" void func_00446030(void);
extern "C" void func_004FD360(void);
extern "C" void func_00513FD0(void);
extern "C" void func_005143B0(void);
extern "C" void func_005145D0(void);
extern "C" void func_00514790(void);
extern "C" void func_006FF170(void);
#pragma schedule off
extern "C" asm void func_0050E840(void) {
    addiu sp, sp, -0xB0
    lui a2, 0x81
    sd ra, 0x50(sp)
    lui v0, 0x81
    sq s4, 0x40(sp)
    addiu a2, a2, 0x66F8
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    addiu a0, s3, 0x6B0
    lw s1, 0x5D80(v0)
    sq s0, 0x0(sp)
    jal func_00217440
    daddu a1, s1, zero
    addiu a0, s3, 0x6B0
    jal func_005143B0
    daddu a1, s1, zero
    lui v0, 0x81
    addiu a0, s3, 0x6B0
    lw s4, 0x5D98(v0)
    jal func_005143B0
    daddu a1, s4, zero
    lui v0, 0x81
    addiu a0, s3, 0x6B0
    lw s2, 0x5DB0(v0)
    jal func_005143B0
    daddu a1, s2, zero
    lui v0, 0x81
    addiu a0, s3, 0x6B0
    lw s0, 0x5DC8(v0)
    jal func_005143B0
    daddu a1, s0, zero
    lui v0, 0x81
    lw a1, 0x5DF8(v0)
    jal func_005143B0
    addiu a0, s3, 0x6B0
    lui v0, 0x81
    lw a1, 0x5E10(v0)
    jal func_005143B0
    addiu a0, s3, 0x6B0
    lui v0, 0x81
    lw a1, 0x5E28(v0)
    jal func_005143B0
    addiu a0, s3, 0x6B0
    lui v0, 0x81
    lw a1, 0x5E40(v0)
    jal func_005143B0
    addiu a0, s3, 0x6B0
    lui v0, 0x81
    lw a1, 0x5E58(v0)
    jal func_005143B0
    addiu a0, s3, 0x6B0
    lui v0, 0x81
    lw a1, 0x5E70(v0)
    jal func_005143B0
    addiu a0, s3, 0x6B0
    lui v0, 0x81
    lw a1, 0x5E88(v0)
    jal func_005143B0
    addiu a0, s3, 0x6B0
    addiu v0, zero, 0x1
    addiu v1, sp, 0xA0
    sb v0, 0x154(s3)
    beqz v1, L0050E964
    addiu v0, zero, 0xC
L0050E948:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0050E948
    nop
L0050E964:
    lw a0, 0x6C8(s3)
    daddu a1, zero, zero
    sw s4, 0xA0(sp)
    sw s2, 0xA4(sp)
    jal func_00346C30
    sw s0, 0xA8(sp)
    daddu s2, zero, zero
    lw a0, -0x4564(gp)
L0050E984:
    jal func_004FD360
    addiu a1, zero, -0x1
    lb v1, 0x9C(s3)
    daddu a0, v0, zero
    jal func_006FF170
    addu a1, v1, s2
    beql v0, zero, L0050EB0C
    addiu s2, s2, 0x1
    sll s4, s2, 2
    addiu a0, sp, 0x98
    addu v0, s4, sp
    addiu a1, s3, 0x6B0
    lw s0, 0xA0(v0)
    jal func_00218A10
    daddu a2, s0, zero
    jal func_002864C0
    addiu a0, sp, 0x98
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0x78
    jal func_00287870
    addiu a2, a2, 0x6738
    jal func_002864C0
    addiu a0, sp, 0x78
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x80
    lwc1 $f1, 0x80(sp)
    lui v0, 0x85
    lwc1 $f0, 0x84(sp)
    addiu v0, v0, 0x380
    sw v0, 0x78(sp)
    addiu a0, sp, 0x78
    swc1 $f1, 0x90(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0x94(sp)
    jal func_002864C0
    addiu a0, sp, 0x98
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0x68
    jal func_00287870
    addiu a2, a2, 0x6740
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
    swc1 $f1, 0x88(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0x8C(sp)
    lb v0, 0x9C(s3)
    addu v1, s3, s4
    lw a0, 0x6C8(s3)
    addiu s4, v1, 0xAC
    daddu a1, zero, zero
    addiu a3, sp, 0x90
    addu a2, v0, s2
    jal func_00514790
    addiu t0, sp, 0x88
    sw v0, 0x0(s4)
    daddu a1, v0, zero
    jal func_00513FD0
    daddu a0, s3, zero
    lui a2, 0x81
    addiu a0, s3, 0x6B0
    daddu a1, s1, zero
    jal func_00217440
    addiu a2, a2, 0x6730
    beql v0, zero, L0050EADC
    lw a2, 0x0(s4)
    lui v0, 0x3F80
    lw a0, 0x6C8(s3)
    mtc1 v0, $f12
    jal func_003448A0
    lw a1, 0x0(s4)
    b L0050EAF0
    nop
L0050EADC:
    lwc1 $f12, -0x7EE0(gp)
    lw a1, 0x6C8(s3)
    daddu a3, s0, zero
    jal func_005145D0
    addiu a0, s3, 0x6B0
L0050EAF0:
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    addiu s2, s2, 0x1
L0050EB0C:
    sltiu v0, s2, 0x3
    bnel v0, zero, L0050E984
    lw a0, -0x4564(gp)
    jal func_00446030
    daddu a0, s3, zero
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

