/* ASM FALLBACK: temporary/struct-copy stack layout and absolute global field addressing not reproduced in C (4 C attempts) */
#include "common.h"
extern "C" void func_0010D300(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void CockpitHud_PlayVitalMpOpen(void);
extern "C" void func_003B8CC0(void);
#pragma schedule off
extern "C" asm void func_003ACA00(void) {
    addiu sp, sp, -0xA0
    lui a1, 0x7F
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    lw a0, 0x86C(a0)
    jal func_00217920
    addiu a1, a1, 0x688
    lw a0, 0x86C(s0)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x6F0
    lw a0, 0x86C(s0)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x468
    lw a0, 0x86C(s0)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x458
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x90
    addiu a2, a2, 0x688
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x90(sp)
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x88
    addiu a2, a2, 0x6F0
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x88
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x88(sp)
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x80
    addiu a2, a2, 0x468
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x80
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x80(sp)
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x78
    addiu a2, a2, 0x458
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x78
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x78(sp)
    lw a0, 0x86C(s0)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0x458
    lw a0, 0x86C(s0)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0x468
    lw a0, 0x86C(s0)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0x7B8
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x98
    addiu a2, a2, 0xC0
    addiu a3, a3, -0x130
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x98
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x98(sp)
    lw a0, 0x86C(s0)
    lui a1, 0x7F
    jal func_002178B0
    addiu a1, a1, 0xC0
    lui v0, 0x88
    lui a2, 0x88
    lw v0, -0x7C0(v0)
    addiu a2, a2, -0x7B8
    addiu a1, sp, 0x30
    addiu a0, zero, 0x3
    sw v0, 0x28(sp)
L003ACBC4:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L003ACBC4
    addiu a1, a1, 0x8
    lui v0, 0x88
    lui v1, 0x88
    lw a1, -0x7A0(v0)
    lw a0, -0x79C(v1)
    lui v0, 0x88
    sw a1, 0x48(sp)
    sw a0, 0x4C(sp)
    addiu v1, zero, 0x67
    lw v0, -0x790(v0)
    lw a0, 0x28(sp)
    beq a0, v1, L003ACC74
    sw v0, 0x58(sp)
    addiu v0, zero, 0x64
    beql a0, v0, L003ACC28
    lw a0, 0x86C(s0)
    b L003ACCBC
    nop
L003ACC28:
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x7D8
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x70
    addiu a2, a2, 0x7D8
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x70
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x70(sp)
    b L003ACCBC
    nop
L003ACC74:
    lw a0, 0x86C(s0)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0x4F8
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x68
    addiu a2, a2, 0x4F8
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x68
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x68(sp)
L003ACCBC:
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    beql v0, zero, L003ACD1C
    daddu a0, s0, zero
    lw a1, 0x86C(s0)
    lui a2, 0x7F
    lui a3, 0x7F
    addiu a0, sp, 0x60
    addiu a2, a2, 0xA50
    addiu a3, a3, -0x128
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x60(sp)
    lw a0, 0x86C(s0)
    lui a1, 0x7F
    jal func_00217920
    addiu a1, a1, 0xA50
    daddu a0, s0, zero
L003ACD1C:
    jal CockpitHud_PlayVitalMpOpen
    nop
    jal func_003B8CC0
    daddu a0, s0, zero
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

