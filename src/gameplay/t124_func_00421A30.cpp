/* ASM FALLBACK: 6 C attempts; register allocation differences remain */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_001F9760(void);
extern "C" void func_00218A10(void);
extern "C" void func_002825F0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_00286520(void);
extern "C" void func_00287870(void);
extern "C" void CsdmScene_GetOrCreateMotionPattern_Wrapper(void);
extern "C" void CVectorSq_Destruct(void);
extern "C" void func_00317830(void);
extern "C" void func_00420B60(void);
extern "C" void func_00420E30(void);
extern "C" void func_00422220(void);
#pragma schedule off
extern "C" asm void func_00421A30(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    lw a1, 0x0(s3)
    jal func_00422220
    addiu a0, sp, 0xB0
    jal func_00317830
    addiu a0, sp, 0xB0
    daddu a1, v0, zero
    addiu a0, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x6C(sp)
    addiu a0, sp, 0xB0
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    b L00421C90
    daddu s0, zero, zero
L00421A94:
    jal func_00218A10
    daddu a1, s2, zero
    jal func_00286520
    addiu a0, sp, 0xC8
    bnel v0, zero, L00421ACC
    addiu a0, sp, 0xC8
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
    b L00421C8C
    addiu s0, s0, 0x1
L00421ACC:
    jal func_002864C0
    nop
    jal CsdmScene_GetOrCreateMotionPattern_Wrapper
    daddu a0, v0, zero
    beql v0, zero, L00421B04
    addiu a0, sp, 0xC8
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
    b L00421C88
    nop
L00421B04:
    jal func_002864C0
    nop
    lui a2, 0x80
    daddu a1, v0, zero
    addiu a0, sp, 0xA0
    jal func_00287870
    addiu a2, a2, -0x7948
    jal func_002864C0
    addiu a0, sp, 0xA0
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0xA8
    lwc1 f1, 0xA8(sp)
    lui v0, 0x85
    lwc1 f0, 0xAC(sp)
    addiu v0, v0, 0x380
    sw v0, 0xA0(sp)
    addiu a0, sp, 0xA0
    swc1 f1, 0xC0(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 f0, 0xC4(sp)
    jal func_002864C0
    addiu a0, sp, 0xC8
    lui a2, 0x80
    daddu a1, v0, zero
    addiu a0, sp, 0x90
    jal func_00287870
    addiu a2, a2, -0x7940
    jal func_002864C0
    addiu a0, sp, 0x90
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x98
    lwc1 f1, 0x98(sp)
    lui v0, 0x85
    lwc1 f0, 0x9C(sp)
    addiu v0, v0, 0x380
    sw v0, 0x90(sp)
    addiu a0, sp, 0x90
    swc1 f1, 0xB8(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 f0, 0xBC(sp)
    lwc1 f1, 0x60(sp)
    lwc1 f0, 0xC0(sp)
    c.lt.s f1, f0
    bc1tl L00421C50
    lw a1, 0x0(s1)
    lwc1 f0, 0xB8(sp)
    c.le.s f1, f0
    bc1f L00421C4C
    nop
    lwc1 f1, 0x64(sp)
    lwc1 f0, 0xC4(sp)
    c.lt.s f1, f0
    bc1t L00421C4C
    nop
    lwc1 f0, 0xBC(sp)
    c.le.s f1, f0
    bc1f L00421C4C
    nop
    lw a1, 0x0(s1)
    jal func_000DCC90
    addiu a0, sp, 0x80
    daddu a0, s3, zero
    jal func_00420B60
    addiu a1, sp, 0x80
    addiu a0, sp, 0x80
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
    lui v1, 0x85
    daddu v0, s0, zero
    addiu v1, v1, -0x5D40
    b L00421CAC
    sw v1, 0x6C(sp)
L00421C4C:
    lw a1, 0x0(s1)
L00421C50:
    jal func_000DCC90
    addiu a0, sp, 0x70
    daddu a0, s3, zero
    jal func_00420E30
    addiu a1, sp, 0x70
    addiu a0, sp, 0x70
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
L00421C88:
    addiu s0, s0, 0x1
L00421C8C:
    addiu s1, s1, 0x4
L00421C90:
    lw a2, 0x0(s1)
    bnel a2, zero, L00421A94
    addiu a0, sp, 0xC8
    lui v1, 0x85
    addiu v0, zero, -0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x6C(sp)
L00421CAC:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
