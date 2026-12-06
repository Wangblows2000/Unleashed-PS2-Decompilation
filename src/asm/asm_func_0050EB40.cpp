/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00217440(void);
extern "C" void func_00218A10(void);
extern "C" void func_002825F0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_00287870(void);
extern "C" void func_003448A0(void);
extern "C" void func_003449F0(void);
extern "C" void func_00346C30(void);
extern "C" void func_00446030(void);
extern "C" void func_005126A0(void);
extern "C" void func_00513FD0(void);
extern "C" void func_005143B0(void);
extern "C" void func_005145D0(void);
extern "C" void func_00514790(void);
#pragma schedule off
extern "C" asm void func_0050EB40(void) {
    addiu sp, sp, -0xC0
    lui a2, 0x81
    sd ra, 0x40(sp)
    lui v0, 0x81
    sq s3, 0x30(sp)
    addiu a2, a2, 0x66F8
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    lw s2, 0x5ED0(v0)
    addiu a0, s3, 0x6B0
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_00217440
    daddu a1, s2, zero
    beql v0, zero, L0050EEEC
    ld ra, 0x40(sp)
    lui v0, 0x81
    lw a1, 0x5EB8(v0)
    jal func_005143B0
    addiu a0, s3, 0x6B0
    addiu a0, s3, 0x6B0
    jal func_005143B0
    daddu a1, s2, zero
    lui v0, 0x81
    addiu a0, s3, 0x6B0
    lw s1, 0x5F00(v0)
    jal func_005143B0
    daddu a1, s1, zero
    lui v0, 0x81
    addiu a0, s3, 0x6B0
    lw s0, 0x5EE8(v0)
    jal func_005143B0
    daddu a1, s0, zero
    lui v0, 0x81
    lw a1, 0x6050(v0)
    jal func_005143B0
    addiu a0, s3, 0x6B0
    lui v0, 0x81
    lw a1, 0x6068(v0)
    jal func_005143B0
    addiu a0, s3, 0x6B0
    lui v0, 0x81
    lw a1, 0x6080(v0)
    jal func_005143B0
    addiu a0, s3, 0x6B0
    lui v0, 0x81
    lw a1, 0x60C8(v0)
    jal func_005143B0
    addiu a0, s3, 0x6B0
    lw a0, 0x6C8(s3)
    jal func_00346C30
    addiu a1, zero, 0x1
    daddu a2, s0, zero
    addiu a0, sp, 0xB8
    jal func_00218A10
    addiu a1, s3, 0x6B0
    jal func_002864C0
    addiu a0, sp, 0xB8
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0x80
    jal func_00287870
    addiu a2, a2, 0x6738
    jal func_002864C0
    addiu a0, sp, 0x80
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x88
    lwc1 $f1, 0x88(sp)
    lui v0, 0x85
    lwc1 $f0, 0x8C(sp)
    addiu v0, v0, 0x380
    sw v0, 0x80(sp)
    addiu a0, sp, 0x80
    swc1 $f1, 0xB0(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0xB4(sp)
    jal func_002864C0
    addiu a0, sp, 0xB8
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0x70
    jal func_00287870
    addiu a2, a2, 0x6740
    jal func_002864C0
    addiu a0, sp, 0x70
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x78
    lwc1 $f1, 0x78(sp)
    lui v0, 0x85
    lwc1 $f0, 0x7C(sp)
    addiu v0, v0, 0x380
    sw v0, 0x70(sp)
    addiu a0, sp, 0x70
    swc1 $f1, 0xA8(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0xAC(sp)
    lw a0, 0x6C8(s3)
    addiu a1, zero, 0x1
    addiu a2, zero, 0x6
    addiu a3, sp, 0xB0
    jal func_00514790
    addiu t0, sp, 0xA8
    sw v0, 0xC0(s3)
    daddu a2, v0, zero
    lui v0, 0x81
    lw a1, 0x6C8(s3)
    lw s0, 0x5EE8(v0)
    lwc1 $f12, -0x7EE0(gp)
    addiu a0, s3, 0x6B0
    jal func_005145D0
    daddu a3, s0, zero
    lw a1, 0xC0(s3)
    jal func_00513FD0
    daddu a0, s3, zero
    addiu a2, zero, -0x3E7
    daddu a3, s0, zero
    sw a2, 0xC4(s3)
    lwc1 $f12, -0x7EE0(gp)
    lw a1, 0x6C8(s3)
    jal func_005145D0
    addiu a0, s3, 0x6B0
    lw a1, 0xC4(s3)
    jal func_00513FD0
    daddu a0, s3, zero
    lui v0, 0x85
    addiu a0, sp, 0xB8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xB8(sp)
    addiu a0, sp, 0xA0
    addiu a1, s3, 0x6B0
    jal func_00218A10
    daddu a2, s1, zero
    jal func_002864C0
    addiu a0, sp, 0xA0
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0x60
    jal func_00287870
    addiu a2, a2, 0x6738
    jal func_002864C0
    addiu a0, sp, 0x60
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x68
    lwc1 $f1, 0x68(sp)
    lui v0, 0x85
    lwc1 $f0, 0x6C(sp)
    addiu v0, v0, 0x380
    sw v0, 0x60(sp)
    addiu a0, sp, 0x60
    swc1 $f1, 0x98(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0x9C(sp)
    jal func_002864C0
    addiu a0, sp, 0xA0
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0x50
    jal func_00287870
    addiu a2, a2, 0x6740
    jal func_002864C0
    addiu a0, sp, 0x50
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x58
    lwc1 $f1, 0x58(sp)
    lui v0, 0x85
    lwc1 $f0, 0x5C(sp)
    addiu v0, v0, 0x380
    sw v0, 0x50(sp)
    addiu a0, sp, 0x50
    swc1 $f1, 0x90(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0x94(sp)
    lb v1, 0x9C(s3)
    addiu a1, zero, 0x1
    lb v0, 0x9F(s3)
    addiu a3, sp, 0x98
    lw a0, 0x6C8(s3)
    addiu t0, sp, 0x90
    jal func_00514790
    addu a2, v1, v0
    sw v0, 0xBC(s3)
    daddu a1, v0, zero
    jal func_00513FD0
    daddu a0, s3, zero
    lui a2, 0x81
    daddu a1, s2, zero
    addiu a0, s3, 0x6B0
    jal func_00217440
    addiu a2, a2, 0x6730
    beql v0, zero, L0050EE80
    lw a1, 0x6C8(s3)
    lui v0, 0x3F80
    lw a0, 0x6C8(s3)
    mtc1 v0, $f12
    jal func_003448A0
    lw a1, 0xBC(s3)
    b L0050EE98
    lw a1, 0xBC(s3)
L0050EE80:
    lwc1 $f12, -0x7EE0(gp)
    lw a2, 0xBC(s3)
    daddu a3, s1, zero
    jal func_005145D0
    addiu a0, s3, 0x6B0
    lw a1, 0xBC(s3)
L0050EE98:
    lw a0, 0x6C8(s3)
    jal func_003449F0
    addiu a2, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA0(sp)
    lb v1, 0x9C(s3)
    daddu a0, s3, zero
    lb v0, 0x9F(s3)
    daddu a1, zero, zero
    addu v0, v1, v0
    jal func_005126A0
    andi a2, v0, 0xFF
    addiu v0, zero, 0x1
    daddu a0, s3, zero
    jal func_00446030
    sb v0, 0x155(s3)
    ld ra, 0x40(sp)
L0050EEEC:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

