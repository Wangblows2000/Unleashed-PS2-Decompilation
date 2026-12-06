/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00182E50(void);
extern "C" void func_001856C0(void);
extern "C" void func_001E0370(void);
extern "C" void func_001E8070(void);
extern "C" void func_001E80A0(void);
extern "C" void func_001E80D0(void);
extern "C" void func_001E8110(void);
extern "C" void func_001E8150(void);
extern "C" void func_001E81A0(void);
extern "C" void func_001ED970(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void CsdDisp_HandleLockonEvent(void);
#pragma schedule off
extern "C" asm void func_001E0090(void) {
    addiu sp, sp, -0xA0
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_00182E50
    daddu s0, a0, zero
    bnel v0, zero, L001E00F0
    daddu a0, s0, zero
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x7
    bnez v0, L001E00EC
    nop
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x9
    bnez v0, L001E00EC
    nop
    daddu a0, s0, zero
    jal func_001856C0
    addiu a1, zero, 0x17
    beql v0, zero, L001E01C8
    daddu a0, s0, zero
L001E00EC:
    daddu a0, s0, zero
L001E00F0:
    jal func_001E8070
    nop
    bnez v0, L001E0110
    nop
    jal func_001E80A0
    daddu a0, s0, zero
    beql v0, zero, L001E0354
    ld ra, 0x20(sp)
L001E0110:
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x80
    sw v0, 0x8C(sp)
    addiu a1, a1, 0x2DD0
    jal func_001F9760
    addiu s1, zero, 0x2
    jal func_001ED970
    lw a0, -0x5028(gp)
    daddu a0, v0, zero
    daddu a1, s1, zero
    jal CsdDisp_HandleLockonEvent
    addiu a2, sp, 0x80
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    addiu a1, zero, 0x17
    jal func_001856C0
    sw v0, 0x8C(sp)
    beql v0, zero, L001E01B0
    daddu a0, s0, zero
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x70
    sw v0, 0x7C(sp)
    addiu a1, a1, 0x2DD0
    jal func_001F9760
    addiu s1, zero, 0x4
    jal func_001ED970
    lw a0, -0x5028(gp)
    daddu a0, v0, zero
    daddu a1, s1, zero
    jal CsdDisp_HandleLockonEvent
    addiu a2, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x7C(sp)
    daddu a0, s0, zero
L001E01B0:
    jal func_001E80D0
    nop
    jal func_001E8110
    daddu a0, s0, zero
    b L001E0350
    nop
L001E01C8:
    jal func_001E8070
    nop
    beql v0, zero, L001E02F4
    daddu a0, s0, zero
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x9C(sp)
    daddu a0, s0, zero
    jal func_001E0370
    addiu a1, sp, 0x90
    jal func_001E80A0
    daddu a0, s0, zero
    bnel v0, zero, L001E024C
    daddu a0, s0, zero
    lui v0, 0x85
    addiu a0, sp, 0x60
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x90
    sw v0, 0x6C(sp)
    jal func_001F9760
    daddu s1, zero, zero
    jal func_001ED970
    lw a0, -0x5028(gp)
    daddu a0, v0, zero
    daddu a1, s1, zero
    jal CsdDisp_HandleLockonEvent
    addiu a2, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L001E02DC
    sw v0, 0x6C(sp)
L001E024C:
    jal func_001E81A0
    nop
    beql v0, zero, L001E02A0
    lui v0, 0x85
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x90
    sw v0, 0x5C(sp)
    jal func_001F9760
    addiu s1, zero, 0x1
    jal func_001ED970
    lw a0, -0x5028(gp)
    daddu a0, v0, zero
    daddu a1, s1, zero
    jal CsdDisp_HandleLockonEvent
    addiu a2, sp, 0x50
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L001E02DC
    sw v0, 0x5C(sp)
L001E02A0:
    addiu a0, sp, 0x40
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x90
    sw v0, 0x4C(sp)
    jal func_001F9760
    addiu s1, zero, 0x3
    jal func_001ED970
    lw a0, -0x5028(gp)
    daddu a0, v0, zero
    daddu a1, s1, zero
    jal CsdDisp_HandleLockonEvent
    addiu a2, sp, 0x40
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x4C(sp)
L001E02DC:
    jal func_001E8150
    daddu a0, s0, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L001E0350
    sw v1, 0x9C(sp)
L001E02F4:
    jal func_001E80A0
    nop
    beqz v0, L001E0350
    nop
    lui v0, 0x85
    lui a1, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x30
    sw v0, 0x3C(sp)
    addiu a1, a1, 0x2DD0
    jal func_001F9760
    addiu s1, zero, 0x2
    jal func_001ED970
    lw a0, -0x5028(gp)
    daddu a0, v0, zero
    daddu a1, s1, zero
    jal CsdDisp_HandleLockonEvent
    addiu a2, sp, 0x30
    lui v0, 0x85
    daddu a0, s0, zero
    addiu v0, v0, -0x5D40
    jal func_001E8110
    sw v0, 0x3C(sp)
L001E0350:
    ld ra, 0x20(sp)
L001E0354:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

