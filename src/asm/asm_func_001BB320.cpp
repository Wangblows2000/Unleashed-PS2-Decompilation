/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00164070(void);
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_0016DE60(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0016E680(void);
extern "C" void func_0016E8B0(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_00183250(void);
extern "C" void func_001832D0(void);
extern "C" void func_00183720(void);
extern "C" void func_00184230(void);
extern "C" void func_001856D0(void);
extern "C" void func_001856E0(void);
extern "C" void func_001859B0(void);
extern "C" void func_00185AB0(void);
extern "C" void func_001871A0(void);
extern "C" void func_00188DC0(void);
extern "C" void Message_MsgDecideHomingAttackTarget_MakeSharedPtr(void);
extern "C" void func_001E81E0(void);
extern "C" void func_001E81F0(void);
extern "C" void func_001E8200(void);
extern "C" void func_001E8220(void);
extern "C" void func_001F93C0(void);
extern "C" void func_002D62C0(void);
#pragma schedule off
extern "C" asm void CSonicStateHomingAttack_vfunc04(void) {
    addiu sp, sp, -0x150
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    jal func_00164070
    swc1 $f20, 0x0(sp)
    daddu s1, v0, zero
    addiu a1, zero, 0x2
    jal func_0016E2C0
    daddu a0, s1, zero
    jal func_001E81E0
    daddu a0, s1, zero
    sw v0, 0x6C(s2)
    jal func_001E8220
    daddu a0, s1, zero
    sw v0, 0x70(s2)
    sb zero, 0x78(s2)
    lw v0, 0x6C(s2)
    beql v0, zero, L001BB520
    addiu a0, sp, 0x110
    addiu a0, sp, 0xF0
    jal func_001E8200
    daddu a1, s1, zero
    addiu a0, sp, 0xE0
    jal func_0016DE60
    daddu a1, s1, zero
    addiu a0, sp, 0xD0
    addiu a1, sp, 0xF0
    jal func_000ED2F0
    addiu a2, sp, 0xE0
    addiu a0, sp, 0xC0
    jal func_001F93C0
    addiu a1, sp, 0xD0
    lw a0, 0x114(s1)
    addiu a1, sp, 0x14C
    addiu a2, sp, 0x148
    jal func_00167510
    addiu a3, zero, 0xD4
    beql v0, zero, L001BB3D8
    lwc1 $f12, -0x507C(gp)
    jal func_00167660
    lw a0, 0x14C(sp)
    lwc1 $f1, 0x148(sp)
    mul.s $f12, $f1, $f0
L001BB3D8:
    addiu a0, sp, 0xB0
    jal func_0016F6D0
    addiu a1, sp, 0xC0
    daddu a0, s1, zero
    jal func_001832D0
    addiu a1, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    sw v0, 0xBC(sp)
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    jal Message_MsgDecideHomingAttackTarget_MakeSharedPtr
    sw v0, 0xFC(sp)
    lw v1, 0x130(sp)
    lw v0, 0x134(sp)
    sw v1, 0x128(sp)
    beqz v0, L001BB438
    sw v0, 0x12C(sp)
    lw v1, 0x12C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L001BB438:
    lw a3, 0x6C(s2)
    lui a1, 0x7B
    daddu a0, s1, zero
    addiu a1, a1, 0x7BB0
    addiu a2, zero, 0x2B
    jal func_0016E8B0
    addiu t0, sp, 0x128
    lw s0, 0x12C(sp)
    beql s0, zero, L001BB4A4
    lw s0, 0x134(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BB4A0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BB4A0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001BB4A0:
    lw s0, 0x134(sp)
L001BB4A4:
    beql s0, zero, L001BB4F0
    addiu a0, s1, 0x3FC
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BB4EC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001BB4EC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001BB4EC:
    addiu a0, s1, 0x3FC
L001BB4F0:
    jal func_002D62C0
    addiu a1, zero, 0x5
    addiu a0, s1, 0x3FC
    jal func_002D62C0
    addiu a1, zero, 0x10
    daddu a0, s1, zero
    jal func_001856D0
    addiu a1, zero, 0x15
    jal func_001E81F0
    daddu a0, s1, zero
    b L001BB60C
    sb v0, 0x78(s2)
L001BB520:
    jal func_0016E680
    daddu a1, s1, zero
    addiu a0, sp, 0xA0
    jal func_00183720
    daddu a1, s1, zero
    lw a0, 0x114(s1)
    addiu a1, sp, 0x144
    addiu a2, sp, 0x140
    jal func_00167510
    addiu a3, zero, 0xE4
    beql v0, zero, L001BB560
    lwc1 $f12, -0x507C(gp)
    jal func_00167660
    lw a0, 0x144(sp)
    lwc1 $f1, 0x140(sp)
    mul.s $f12, $f1, $f0
L001BB560:
    addiu a0, sp, 0x90
    jal func_0016F6D0
    addiu a1, sp, 0x110
    addiu a0, sp, 0x80
    addiu a1, sp, 0xA0
    jal func_000ED300
    addiu a2, sp, 0x90
    addiu a0, sp, 0x100
    jal func_001F93C0
    addiu a1, sp, 0x80
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
    jal func_00184230
    sw v0, 0xAC(sp)
    lw a0, 0x114(s1)
    mov.s $f20, $f0
    addiu a1, sp, 0x13C
    addiu a2, sp, 0x138
    jal func_00167510
    addiu a3, zero, 0xD4
    beql v0, zero, L001BB5D4
    lwc1 $f12, -0x507C(gp)
    jal func_00167660
    lw a0, 0x13C(sp)
    lwc1 $f1, 0x138(sp)
    mul.s $f12, $f1, $f0
L001BB5D4:
    c.le.s $f12, $f20
    bc1tl L001BB5E0
    mov.s $f12, $f20
L001BB5E0:
    addiu a0, sp, 0x70
    jal func_0016F6D0
    addiu a1, sp, 0x110
    daddu a0, s1, zero
    jal func_001832D0
    addiu a1, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    sw v0, 0x10C(sp)
    sw v0, 0x11C(sp)
L001BB60C:
    addiu a0, sp, 0x60
    jal func_00183250
    daddu a1, s1, zero
    lwc1 $f0, 0x64(sp)
    lui v1, 0x85
    lui v0, 0xBF80
    addiu v1, v1, -0x5D40
    daddu a0, s1, zero
    swc1 $f0, 0x74(s2)
    mtc1 v0, $f12
    jal func_001871A0
    sw v1, 0x6C(sp)
    daddu a0, s1, zero
    jal func_001856E0
    addiu a1, zero, 0x1A
    daddu a0, s1, zero
    jal func_001856D0
    addiu a1, zero, 0x19
    lui v0, 0xBF80
    mtc1 v0, $f12
    jal func_00185AB0
    daddu a0, s1, zero
    lw a1, -0x4DA4(gp)
    jal func_00188DC0
    daddu a0, s1, zero
    addiu a0, sp, 0x50
    jal func_00183250
    daddu a1, s1, zero
    daddu a0, s1, zero
    jal func_001859B0
    addiu a1, sp, 0x50
    lui v0, 0x85
    daddu a0, s1, zero
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    lw t9, 0x0(s1)
    lw t9, 0x98(t9)
    jalr ra, t9
    addiu a1, zero, 0x2
    ld ra, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on
/* CSonicStateHomingAttack_vfunc04 was func_001BB320 (address 0x001BB320); evidence: analysis/naming/names.csv */
