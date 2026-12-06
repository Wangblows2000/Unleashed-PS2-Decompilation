/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00218A10(void);
extern "C" void func_002825F0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_00287870(void);
extern "C" void func_00346C30(void);
extern "C" void func_003E84E0(void);
extern "C" void func_003E85F0(void);
extern "C" void func_00446030(void);
extern "C" void func_004F73E0(void);
extern "C" void func_004F7930(void);
extern "C" void func_00513FD0(void);
extern "C" void func_005143B0(void);
extern "C" void func_005145D0(void);
extern "C" void func_00514790(void);
#pragma schedule off
extern "C" asm void func_0050F670(void) {
    addiu sp, sp, -0xD0
    lui v0, 0x81
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    daddu s7, t0, zero
    sq s5, 0x50(sp)
    daddu s6, a3, zero
    sq s4, 0x40(sp)
    daddu s5, a2, zero
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    daddu s3, a1, zero
    sq s2, 0x20(sp)
    lw a1, 0x60E0(v0)
    addiu a0, s4, 0x6B0
    sq s1, 0x10(sp)
    jal func_005143B0
    sq s0, 0x0(sp)
    lui v0, 0x81
    lw a1, 0x60F8(v0)
    jal func_005143B0
    addiu a0, s4, 0x6B0
    lui v0, 0x81
    addiu a0, s4, 0x6B0
    lw s2, 0x6158(v0)
    jal func_005143B0
    daddu a1, s2, zero
    dsll32 s1, s5, 24
    addiu v0, zero, -0x1
    dsra32 s1, s1, 24
    beql s1, v0, L0050F714
    dsll32 s0, s6, 24
    lui v0, 0x81
    sll v1, s1, 2
    addiu v0, v0, 0x6550
    addu v0, v0, v1
    lw a1, 0x0(v0)
    jal func_005143B0
    addiu a0, s4, 0x6B0
    dsll32 s0, s6, 24
L0050F714:
    addiu v0, zero, -0x1
    dsra32 s0, s0, 24
    beql s0, v0, L0050F744
    dsll32 v1, s7, 24
    lui v0, 0x81
    sll v1, s0, 2
    addiu v0, v0, 0x6550
    addu v0, v0, v1
    lw a1, 0x0(v0)
    jal func_005143B0
    addiu a0, s4, 0x6B0
    dsll32 v1, s7, 24
L0050F744:
    addiu v0, zero, -0x1
    dsra32 v1, v1, 24
    beql v1, v0, L0050F774
    addiu v0, zero, -0x1
    lui v0, 0x81
    sll v1, v1, 2
    addiu v0, v0, 0x6550
    addu v0, v0, v1
    lw a1, 0x0(v0)
    jal func_005143B0
    addiu a0, s4, 0x6B0
    addiu v0, zero, -0x1
L0050F774:
    beql s1, v0, L0050F798
    daddu a0, s4, zero
    beq s0, v0, L0050F794
    nop
    jal func_003E84E0
    daddu a0, s4, zero
    b L0050F7A4
    sw s3, 0xD0(s4)
L0050F794:
    daddu a0, s4, zero
L0050F798:
    jal func_003E85F0
    nop
    sw s3, 0xD0(s4)
L0050F7A4:
    addiu v0, zero, -0x1
    sb s5, 0xD8(s4)
    sb s6, 0xD9(s4)
    sb s7, 0xDA(s4)
    sb v0, 0xDB(s4)
    lw v0, -0x4564(gp)
    jal func_004F73E0
    lb s0, 0x18(v0)
    jal func_004F7930
    daddu a0, v0, zero
    dsll32 a0, s0, 24
    dsll32 a3, v0, 24
    dsra32 a0, a0, 24
    sll v0, s3, 1
    sll v1, a0, 2
    dsra32 a3, a3, 24
    addu a2, v1, a0
    sll a1, a2, 2
    lui v1, 0x81
    addu a2, a2, a1
    addiu v1, v1, 0x63F0
    sll a2, a2, 1
    lw a0, 0x6C8(s4)
    addu v1, v1, a2
    addu v0, v0, v1
    addu v0, a3, v0
    lb s0, 0x0(v0)
    jal func_00346C30
    addiu a1, zero, 0x5
    addiu a0, sp, 0xC8
    addiu a1, s4, 0x6B0
    jal func_00218A10
    daddu a2, s2, zero
    jal func_002864C0
    addiu a0, sp, 0xC8
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0xA8
    jal func_00287870
    addiu a2, a2, 0x6738
    jal func_002864C0
    addiu a0, sp, 0xA8
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0xB0
    lwc1 $f1, 0xB0(sp)
    lui v0, 0x85
    lwc1 $f0, 0xB4(sp)
    addiu v0, v0, 0x380
    sw v0, 0xA8(sp)
    addiu a0, sp, 0xA8
    swc1 $f1, 0xC0(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0xC4(sp)
    jal func_002864C0
    addiu a0, sp, 0xC8
    lui a2, 0x81
    daddu a1, v0, zero
    addiu a0, sp, 0x98
    jal func_00287870
    addiu a2, a2, 0x6740
    jal func_002864C0
    addiu a0, sp, 0x98
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0xA0
    lwc1 $f1, 0xA0(sp)
    lui v0, 0x85
    lwc1 $f0, 0xA4(sp)
    addiu v0, v0, 0x380
    sw v0, 0x98(sp)
    addiu a0, sp, 0x98
    swc1 $f1, 0xB8(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 $f0, 0xBC(sp)
    lw a0, 0x6C8(s4)
    dsll32 a2, s0, 24
    dsra32 a2, a2, 24
    addiu a1, zero, 0x5
    addiu a3, sp, 0xC0
    jal func_00514790
    addiu t0, sp, 0xB8
    sw v0, 0xD4(s4)
    lwc1 $f12, -0x7EE0(gp)
    lw a1, 0x6C8(s4)
    daddu a3, s2, zero
    daddu a2, v0, zero
    jal func_005145D0
    addiu a0, s4, 0x6B0
    lw a1, 0xD4(s4)
    jal func_00513FD0
    daddu a0, s4, zero
    addiu v0, zero, 0x1
    daddu a0, s4, zero
    jal func_00446030
    sb v0, 0x157(s4)
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
    ld ra, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

