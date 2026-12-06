/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000D15C0(void);
extern "C" void func_000D2760(void);
extern "C" void DisplayerBase_Construct2(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void TMainTask_Construct(void);
extern "C" void func_000E5540(void);
extern "C" void func_000E9D30(void);
extern "C" void CMessageManager_Construct(void);
extern "C" void func_00109F00(void);
extern "C" void func_001ECFB0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA490(void);
extern "C" void CRigidBody_Construct2(void);
extern "C" void func_002157C0(void);
extern "C" void CGameObject3D_Construct(void);
extern "C" void func_0023AD20(void);
extern "C" void func_0023AD70(void);
extern "C" void func_00539F80(void);
extern "C" void func_00552A30(void);
extern "C" void hkpSphereShape_Construct(void);
extern "C" void hkpRigidBody_Construct(void);
extern "C" void func_005D16F0(void);
extern "C" void func_005F4340(void);
#pragma schedule off
extern "C" asm void EnemyShot_Construct(void) {
    addiu sp, sp, -0x150
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v0, -0x5298(gp)
    bnez v0, L002D9D30
    daddu s1, a0, zero
    lb v0, -0x5328(gp)
    bnez v0, L002D9D24
    nop
    lui a0, 0x87
    jal TMainTask_Construct
    addiu a0, a0, 0x7120
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x7120
    addiu a1, a1, 0x4CE0
    jal func_00539F80
    addiu a2, a2, 0x5B90
    addiu v0, zero, 0x1
    sb v0, -0x5328(gp)
L002D9D24:
    lui v0, 0x87
    addiu v0, v0, 0x7120
    sw v0, -0x5298(gp)
L002D9D30:
    lw a0, -0x5298(gp)
    jal func_000E5540
    addiu a1, zero, 0x7
    daddu a1, v0, zero
    jal CGameObject3D_Construct
    daddu a0, s1, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, 0x31E0
    addiu s0, s1, 0x60
    addiu v0, v0, 0x3210
    sw v1, 0x1C(s1)
    sw v0, 0x48(s1)
    addiu a0, s0, 0x10
    sb zero, 0x50(s1)
    lui v0, 0x85
    lwc1 $f0, 0x0(s2)
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x10
    swc1 $f0, 0x60(s1)
    lwc1 $f0, 0x4(s2)
    swc1 $f0, 0x64(s1)
    lwc1 $f0, 0x8(s2)
    swc1 $f0, 0x68(s1)
    lwc1 $f0, 0xC(s2)
    swc1 $f0, 0x6C(s1)
    jal func_001F9760
    sw v0, 0x7C(s1)
    addiu a0, s0, 0x20
    jal func_001FA490
    addiu a1, s2, 0x20
    lui v0, 0x85
    addiu a0, s0, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x60
    jal func_001F9760
    sw v0, 0x6C(s0)
    lui v0, 0x85
    addiu a0, s0, 0x70
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x70
    jal func_001F9760
    sw v0, 0x7C(s0)
    lwc1 $f0, 0x80(s2)
    addiu a0, s1, 0x10C
    swc1 $f0, 0x80(s0)
    lwc1 $f0, 0x84(s2)
    swc1 $f0, 0x84(s0)
    lwc1 $f0, 0x88(s2)
    swc1 $f0, 0x88(s0)
    lw v0, 0x8C(s2)
    sw v0, 0x8C(s0)
    lw v0, 0x90(s2)
    sw v0, 0x90(s0)
    lw v0, 0x94(s2)
    sw v0, 0x94(s0)
    sw zero, 0x100(s1)
    jal DisplayerBase_Construct2
    sw zero, 0x104(s1)
    lui v0, 0x85
    addiu a0, sp, 0x120
    addiu v0, v0, -0x5D40
    addiu a1, s1, 0x70
    jal func_001F9760
    sw v0, 0x12C(sp)
    lwc1 $f20, 0x60(s1)
    lwc1 $f21, 0x64(s1)
    lwc1 $f22, 0x68(s1)
    lwc1 $f23, 0x6C(s1)
    beqz s1, L002D9E50
    daddu s0, s1, zero
    addiu s0, s1, 0x20
L002D9E50:
    lw v0, -0x51E8(gp)
    bnel v0, zero, L002D9EA8
    lw a0, -0x51E8(gp)
    lb v0, -0x5220(gp)
    bnez v0, L002D9E98
    nop
    lui a0, 0x88
    jal CMessageManager_Construct
    addiu a0, a0, -0x3840
    lui a0, 0x88
    lui a1, 0x11
    lui a2, 0x88
    addiu a0, a0, -0x3840
    addiu a1, a1, -0x62A0
    jal func_00539F80
    addiu a2, a2, 0x5BA0
    addiu v0, zero, 0x1
    sb v0, -0x5220(gp)
L002D9E98:
    lui v0, 0x88
    addiu v0, v0, -0x3840
    sw v0, -0x51E8(gp)
    lw a0, -0x51E8(gp)
L002D9EA8:
    daddu a2, s0, zero
    jal func_00109F00
    addiu a1, zero, 0x1
    lw a0, -0x5018(gp)
    addiu a1, zero, 0x20
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x20
    daddu a0, v0, zero
    beqz a0, L002D9EE0
    sh v1, 0x4(v0)
    jal hkpSphereShape_Construct
    lwc1 $f12, 0xE8(s1)
    daddu a0, v0, zero
L002D9EE0:
    sw a0, 0x108(s1)
    lw v0, 0xF0(s1)
    beql v0, zero, L002DA130
    daddu a0, s1, zero
    jal func_005D16F0
    addiu a0, sp, 0x60
    lw a0, -0x5018(gp)
    addiu a1, zero, 0x200
    jal func_00552A30
    addiu a2, zero, 0x2C
    addiu v1, zero, 0x200
    daddu s0, v0, zero
    beqz s0, L002D9F28
    sh v1, 0x4(v0)
    daddu a0, s0, zero
    jal hkpRigidBody_Construct
    addiu a1, sp, 0x60
    daddu s0, v0, zero
L002D9F28:
    lwc1 $f2, 0x120(sp)
    addiu v0, zero, 0x6
    lwc1 $f1, 0x124(sp)
    sb v0, 0x110(sp)
    lwc1 $f0, 0x128(sp)
    sw zero, 0x7C(sp)
    swc1 $f20, 0x80(sp)
    addiu a0, zero, 0xD0
    swc1 $f21, 0x84(sp)
    swc1 $f22, 0x88(sp)
    swc1 $f23, 0x8C(sp)
    swc1 $f2, 0x70(sp)
    swc1 $f1, 0x74(sp)
    swc1 $f0, 0x78(sp)
    lw v0, 0x108(s1)
    jal func_000D6BD0
    sw v0, 0x64(sp)
    daddu s3, v0, zero
    beql s3, zero, L002D9F98
    addiu a0, zero, 0x20
    beqz s1, L002D9F84
    daddu a1, s1, zero
    addiu a1, s1, 0x20
L002D9F84:
    daddu a0, s3, zero
    jal CRigidBody_Construct2
    daddu a2, s0, zero
    daddu s3, v0, zero
    addiu a0, zero, 0x20
L002D9F98:
    sw s3, 0x140(sp)
    addiu s2, sp, 0x140
    jal func_000D6BD0
    sw zero, 0x144(sp)
    beql v0, zero, L002D9FDC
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
    sw s3, 0x18(v0)
    sw v0, 0x144(sp)
L002D9FDC:
    bnel v0, zero, L002DA024
    addiu a0, s2, 0x4
    beqz s3, L002DA000
    nop
    lw t9, 0x0(s3)
    daddu a0, s3, zero
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L002DA000:
    lui v0, 0x85
    addiu a0, sp, 0x14C
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0x14C(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0x14C(sp)
    addiu a0, s2, 0x4
L002DA024:
    daddu a1, s3, zero
    jal func_000E9D30
    daddu a2, s3, zero
    lw v0, 0x140(sp)
    sw v0, 0x100(s1)
    lw s2, 0x144(sp)
    lw v0, 0x104(s1)
    beql s2, v0, L002DA0B0
    lw s2, 0x144(sp)
    beql s2, zero, L002DA060
    lw s3, 0x104(s1)
    ld v0, 0x0(s2)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s2)
    lw s3, 0x104(s1)
L002DA060:
    beql s3, zero, L002DA0AC
    sw s2, 0x104(s1)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002DA0A8
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002DA0A8
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002DA0A8:
    sw s2, 0x104(s1)
L002DA0AC:
    lw s2, 0x144(sp)
L002DA0B0:
    beql s2, zero, L002DA0FC
    lw a0, 0x100(s1)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002DA0F8
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002DA0F8
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002DA0F8:
    lw a0, 0x100(s1)
L002DA0FC:
    lw t9, 0x0(a0)
    lw t9, 0x14(t9)
    jalr ra, t9
    lw a1, 0xEC(s1)
    lw a1, -0x4DB4(gp)
    jal func_002157C0
    lw a0, 0x100(s1)
    jal func_005F4340
    daddu a0, s0, zero
    lw a1, 0x100(s1)
    jal func_001ECFB0
    lw a0, -0x5028(gp)
    daddu a0, s1, zero
L002DA130:
    jal func_0023AD20
    nop
    lui a1, 0x7D
    addiu a0, sp, 0x130
    jal func_000DCC90
    addiu a1, a1, -0xB90
    lw a2, 0x108(s1)
    daddu a0, s1, zero
    lw a3, -0x4FCC(gp)
    addiu a1, sp, 0x130
    jal func_0023AD70
    addiu t0, s1, 0x80
    addiu a0, sp, 0x130
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v1, 0x85
    daddu v0, s1, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x12C(sp)
    ld ra, 0x50(sp)
    lwc1 $f23, 0xC(sp)
    lq s3, 0x40(sp)
    lwc1 $f22, 0x8(sp)
    lq s2, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on
/* EnemyShot_Construct was func_002D9CB0 (address 0x002D9CB0); evidence: analysis/naming/names.csv */
