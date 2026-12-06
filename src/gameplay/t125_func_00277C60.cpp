/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void func_000D15C0(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000E9D30(void);
extern "C" void func_001ECFB0(void);
extern "C" void CRigidBody_Construct2(void);
extern "C" void func_002157C0(void);
extern "C" void func_00278130(void);
extern "C" void func_00552A30(void);
extern "C" void hkpRigidBody_Construct(void);
extern "C" void func_005D16F0(void);
extern "C" void func_005F4340(void);
extern char D_0084A6A0[];
extern "C" asm void func_00277C60(void) {
    addiu sp, sp, -0x150
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    daddu s6, a3, zero
    sq s4, 0x40(sp)
    daddu s5, a2, zero
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, t0, zero
    sq s0, 0x0(sp)
    daddu s1, t2, zero
    daddu s0, t3, zero
    jal func_005D16F0
    addiu a0, sp, 0x80
    sb s3, 0x130(sp)
    addiu a1, zero, 0x200
    lwc1 $f2, 0x8(s2)
    lw a0, -0x5018(gp)
    lwc1 $f1, 0x4(s2)
    addiu a2, zero, 0x2C
    lwc1 $f0, 0x0(s2)
    swc1 $f0, 0x90(sp)
    sw zero, 0x9C(sp)
    swc1 $f1, 0x94(sp)
    swc1 $f2, 0x98(sp)
    lwc1 $f3, 0xC(s1)
    lwc1 $f2, 0x8(s1)
    lwc1 $f1, 0x4(s1)
    lwc1 $f0, 0x0(s1)
    swc1 $f0, 0xA0(sp)
    sw s6, 0x84(sp)
    swc1 $f1, 0xA4(sp)
    swc1 $f2, 0xA8(sp)
    jal func_00552A30
    swc1 $f3, 0xAC(sp)
    addiu v1, zero, 0x200
    daddu s2, v0, zero
    beqz s2, L_00277D1C
    sh v1, 0x4(v0)
    daddu a0, s2, zero
    jal hkpRigidBody_Construct
    addiu a1, sp, 0x80
    daddu s2, v0, zero
L_00277D1C:
    jal func_000D6BD0
    addiu a0, zero, 0xD0
    daddu s1, v0, zero
    beql s1, zero, L_00277D50
    addiu a0, zero, 0x20
    beqz s4, L_00277D3C
    daddu a1, s4, zero
    addiu a1, s4, 0x20
L_00277D3C:
    daddu a0, s1, zero
    jal CRigidBody_Construct2
    daddu a2, s2, zero
    daddu s1, v0, zero
    addiu a0, zero, 0x20
L_00277D50:
    sw s1, 0x140(sp)
    addiu s3, sp, 0x140
    jal func_000D6BD0
    sw zero, 0x144(sp)
    beql v0, zero, L_00277D94
    sw v0, 0x144(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, 0x260
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s1, 0x18(v0)
    sw v0, 0x144(sp)
L_00277D94:
    bnel v0, zero, L_00277DDC
    addiu a0, s3, 0x4
    beqz s1, L_00277DB8
    nop
    lw t9, 0x0(s1)
    daddu a0, s1, zero
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L_00277DB8:
    lui v0, 0x85
    addiu a0, sp, 0x14C
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x14C(sp)
    la v0, D_0084A6A0
    sw v0, 0x14C(sp)
    addiu a0, s3, 0x4
L_00277DDC:
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    lw v0, 0x140(sp)
    sw v0, 0xD0(s4)
    lw s1, 0x144(sp)
    lw v0, 0xD4(s4)
    beql s1, v0, L_00277E68
    lw s1, 0x144(sp)
    beql s1, zero, L_00277E18
    lw s3, 0xD4(s4)
    ld v0, 0x0(s1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s1)
    lw s3, 0xD4(s4)
L_00277E18:
    beql s3, zero, L_00277E64
    sw s1, 0xD4(s4)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L_00277E60
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L_00277E60
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L_00277E60:
    sw s1, 0xD4(s4)
L_00277E64:
    lw s1, 0x144(sp)
L_00277E68:
    beql s1, zero, L_00277EB4
    daddu a1, s5, zero
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L_00277EB0
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L_00277EB0
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L_00277EB0:
    daddu a1, s5, zero
L_00277EB4:
    jal func_00278130
    daddu a0, s4, zero
    beql s0, zero, L_00277ED4
    daddu a0, s2, zero
    lw a0, 0xD0(s4)
    jal func_002157C0
    daddu a1, s0, zero
    daddu a0, s2, zero
L_00277ED4:
    jal func_005F4340
    nop
    lw a0, -0x5028(gp)
    jal func_001ECFB0
    lw a1, 0xD0(s4)
    ld ra, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x150
}
