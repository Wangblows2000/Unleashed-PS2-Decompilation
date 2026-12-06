/* ASM FALLBACK: C attempt: stack placement of the copied vector local below all temporaries not reproducible (6 attempts) */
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
extern "C" asm void func_00421CD0(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    lw a1, 0x0(s2)
    daddu s0, a2, zero
    jal func_00422220
    addiu a0, sp, 0x90
    jal func_00317830
    addiu a0, sp, 0x90
    daddu a1, v0, zero
    addiu a0, sp, 0x40
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x4C(sp)
    addiu a0, sp, 0x90
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    daddu a1, s1, zero
    addiu a0, sp, 0xA8
    jal func_00218A10
    daddu a2, s0, zero
    jal func_00286520
    addiu a0, sp, 0xA8
    bnel v0, zero, @L00421D74
    addiu a0, sp, 0xA8
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    b @L00421F4C
    sw v1, 0x4C(sp)
@L00421D74:
    jal func_002864C0
    nop
    jal CsdmScene_GetOrCreateMotionPattern_Wrapper
    daddu a0, v0, zero
    beql v0, zero, @L00421DB8
    addiu a0, sp, 0xA8
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    b @L00421F4C
    sw v1, 0x4C(sp)
@L00421DB8:
    jal func_002864C0
    nop
    lui a2, 0x80
    daddu a1, v0, zero
    addiu a0, sp, 0x80
    jal func_00287870
    addiu a2, a2, -0x7948
    jal func_002864C0
    addiu a0, sp, 0x80
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x88
    lwc1 f1, 0x88(sp)
    lui v0, 0x85
    lwc1 f0, 0x8C(sp)
    addiu v0, v0, 0x380
    sw v0, 0x80(sp)
    addiu a0, sp, 0x80
    swc1 f1, 0xA0(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 f0, 0xA4(sp)
    jal func_002864C0
    addiu a0, sp, 0xA8
    lui a2, 0x80
    daddu a1, v0, zero
    addiu a0, sp, 0x70
    jal func_00287870
    addiu a2, a2, -0x7940
    jal func_002864C0
    addiu a0, sp, 0x70
    daddu a1, v0, zero
    jal func_002825F0
    addiu a0, sp, 0x78
    lwc1 f1, 0x78(sp)
    lui v0, 0x85
    lwc1 f0, 0x7C(sp)
    addiu v0, v0, 0x380
    sw v0, 0x70(sp)
    addiu a0, sp, 0x70
    swc1 f1, 0x98(sp)
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    swc1 f0, 0x9C(sp)
    lwc1 f1, 0x40(sp)
    lwc1 f0, 0xA0(sp)
    c.lt.s f1, f0
    bc1tl @L00421F04
    daddu a1, s0, zero
    lwc1 f0, 0x98(sp)
    c.le.s f1, f0
    bc1f @L00421F00
    nop
    lwc1 f1, 0x44(sp)
    lwc1 f0, 0xA4(sp)
    c.lt.s f1, f0
    bc1t @L00421F00
    nop
    lwc1 f0, 0x9C(sp)
    c.le.s f1, f0
    bc1f @L00421F00
    nop
    daddu a1, s0, zero
    jal func_000DCC90
    addiu a0, sp, 0x60
    daddu a0, s2, zero
    jal func_00420B60
    addiu a1, sp, 0x60
    addiu a0, sp, 0x60
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    b @L00421F4C
    sw v1, 0x4C(sp)
@L00421F00:
    daddu a1, s0, zero
@L00421F04:
    jal func_000DCC90
    addiu a0, sp, 0x50
    daddu a0, s2, zero
    jal func_00420E30
    addiu a1, sp, 0x50
    addiu a0, sp, 0x50
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xA8(sp)
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
@L00421F4C:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
