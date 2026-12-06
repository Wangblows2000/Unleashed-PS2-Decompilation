/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
#include "common.h"
extern "C" void func_000D15C0(void);
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000E9D30(void);
extern "C" void CStateMachineBase_CStateBase_Construct(void);
extern "C" void func_00163F80(void);
extern "C" void func_00164070(void);
extern "C" void func_0016E760(void);
extern "C" void func_0016EF40(void);
extern "C" void func_001832D0(void);
extern "C" void func_00185AB0(void);
extern "C" void func_0018A3D0(void);
extern "C" void func_0018A420(void);
extern "C" void func_00208B10(void);
extern "C" void func_0027D160(void);
extern "C" void func_0027D280(void);
#pragma schedule off
extern "C" asm void CPlayerSpeedStateTrickJump_CStateQTE_vfunc07(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_00164070
    daddu s0, a0, zero
    jal func_00164070
    daddu a0, v0, zero
    daddu s2, v0, zero
    jal func_0018A420
    daddu a0, s2, zero
    daddu s1, v0, zero
    lui v0, 0xBF80
    lwc1 $f12, -0x7DE4(gp)
    mtc1 v0, $f13
    jal func_0018A3D0
    daddu a0, s2, zero
    jal func_0016EF40
    daddu a0, s2, zero
    lwc1 $f1, 0x0(v0)
    daddu a0, s1, zero
    lwc1 $f0, -0x7DE4(gp)
    div.s $f12, $f1, $f0
    nop
    nop
    jal func_0027D160
    nop
    beql v0, zero, L00208A48
    ld ra, 0x40(sp)
    jal func_0027D280
    daddu a0, s1, zero
    beql v0, zero, L00208848
    addiu a0, zero, 0x5C
    lw v0, 0x5C(s0)
    daddu a0, s0, zero
    addiu v0, v0, 0x1
    jal func_00164070
    sw v0, 0x5C(s0)
    lw v0, 0x6C(v0)
    lw v1, 0x5C(s0)
    sltu at, v1, v0
    beql at, zero, L002085F8
    daddu a0, s0, zero
    lui a1, 0x7C
    addiu a0, sp, 0x98
    jal func_000DCC90
    addiu a1, a1, 0x4170
    lw t9, 0x0(s2)
    daddu a0, s2, zero
    lw t9, 0x94(t9)
    jalr ra, t9
    addiu a1, sp, 0x98
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    lw a1, 0x5C(s0)
    jal func_00208B10
    daddu a0, s0, zero
    b L00208840
    nop
L002085F8:
    jal func_00164070
    nop
    addiu a1, v0, 0xB0
    jal func_001832D0
    daddu a0, s2, zero
    lw a1, -0x6CC8(gp)
    jal func_000DCC90
    addiu a0, sp, 0x88
    daddu a0, s2, zero
    jal func_0016E760
    addiu a1, sp, 0x88
    addiu a0, sp, 0x88
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_00164070
    daddu a0, s0, zero
    lwc1 $f12, 0xC0(v0)
    jal func_00185AB0
    daddu a0, s2, zero
    jal func_000D6BD0
    addiu a0, zero, 0x5C
    beqz v0, L00208674
    daddu s3, v0, zero
    jal CStateMachineBase_CStateBase_Construct
    daddu a0, s3, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x350
    addiu v0, v0, -0x470
    sw v1, 0x0(s3)
    sw v0, 0x0(s3)
L00208674:
    addiu a0, zero, 0x20
    sw s3, 0x80(sp)
    addiu s1, sp, 0x80
    jal func_000D6BD0
    sw zero, 0x84(sp)
    beql v0, zero, L002086BC
    sw v0, 0x84(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x440
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s3, 0x18(v0)
    sw v0, 0x84(sp)
L002086BC:
    bnel v0, zero, L00208704
    addiu a0, s1, 0x4
    beqz s3, L002086E0
    nop
    lw t9, 0x0(s3)
    daddu a0, s3, zero
    lw t9, 0x14(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L002086E0:
    lui v0, 0x85
    addiu a0, sp, 0xAC
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0xAC(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xAC(sp)
    addiu a0, s1, 0x4
L00208704:
    daddu a1, s3, zero
    jal func_000E9D30
    daddu a2, s3, zero
    lw v1, 0x80(sp)
    lw v0, 0x84(sp)
    sw v1, 0x78(sp)
    beqz v0, L00208734
    sw v0, 0x7C(sp)
    lw v1, 0x7C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00208734:
    daddu a1, s0, zero
    addiu a0, sp, 0x70
    mtc1 zero, $f12
    jal func_00163F80
    addiu a2, sp, 0x78
    lw s0, 0x74(sp)
    beql s0, zero, L00208798
    lw s0, 0x7C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00208794
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00208794
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00208794:
    lw s0, 0x7C(sp)
L00208798:
    beql s0, zero, L002087E4
    lw s0, 0x84(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002087E0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002087E0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002087E0:
    lw s0, 0x84(sp)
L002087E4:
    beql s0, zero, L00208830
    lw t9, 0x0(s2)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0020882C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0020882C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0020882C:
    lw t9, 0x0(s2)
L00208830:
    daddu a0, s2, zero
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x13
L00208840:
    b L00208A44
    nop
L00208848:
    jal func_000D6BD0
    nop
    beqz v0, L00208878
    daddu s3, v0, zero
    jal CStateMachineBase_CStateBase_Construct
    daddu a0, s3, zero
    lui v1, 0x85
    lui v0, 0x85
    addiu v1, v1, -0x350
    addiu v0, v0, -0x470
    sw v1, 0x0(s3)
    sw v0, 0x0(s3)
L00208878:
    addiu a0, zero, 0x20
    sw s3, 0x68(sp)
    addiu s1, sp, 0x68
    jal func_000D6BD0
    sw zero, 0x6C(sp)
    beql v0, zero, L002088C0
    sw v0, 0x6C(sp)
    lui v1, 0x85
    addiu a0, zero, 0x1
    addiu v1, v1, -0x58E0
    sw v1, 0x10(v0)
    lui v1, 0x85
    sd a0, 0x0(v0)
    addiu v1, v1, -0x440
    sd a0, 0x8(v0)
    sw v1, 0x10(v0)
    sw s3, 0x18(v0)
    sw v0, 0x6C(sp)
L002088C0:
    bnel v0, zero, L00208908
    addiu a0, s1, 0x4
    beqz s3, L002088E4
    nop
    lw t9, 0x0(s3)
    daddu a0, s3, zero
    lw t9, 0x14(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L002088E4:
    lui v0, 0x85
    addiu a0, sp, 0xA8
    addiu v0, v0, -0x5950
    jal func_000D15C0
    sw v0, 0xA8(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5960
    sw v0, 0xA8(sp)
    addiu a0, s1, 0x4
L00208908:
    daddu a1, s3, zero
    jal func_000E9D30
    daddu a2, s3, zero
    lw v1, 0x68(sp)
    lw v0, 0x6C(sp)
    sw v1, 0x60(sp)
    beqz v0, L00208938
    sw v0, 0x64(sp)
    lw v1, 0x64(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00208938:
    daddu a1, s0, zero
    addiu a0, sp, 0x58
    mtc1 zero, $f12
    jal func_00163F80
    addiu a2, sp, 0x60
    lw s0, 0x5C(sp)
    beql s0, zero, L0020899C
    lw s0, 0x64(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00208998
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00208998
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00208998:
    lw s0, 0x64(sp)
L0020899C:
    beql s0, zero, L002089E8
    lw s0, 0x6C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002089E4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002089E4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002089E4:
    lw s0, 0x6C(sp)
L002089E8:
    beql s0, zero, L00208A34
    lw t9, 0x0(s2)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00208A30
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00208A30
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00208A30:
    lw t9, 0x0(s2)
L00208A34:
    daddu a0, s2, zero
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x14
L00208A44:
    ld ra, 0x40(sp)
L00208A48:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on
/* CPlayerSpeedStateTrickJump_CStateQTE_vfunc07 was func_00208500 (address 0x00208500); evidence: analysis/naming/names.csv */
