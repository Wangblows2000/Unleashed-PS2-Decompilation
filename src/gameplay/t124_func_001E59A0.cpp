/* ASM FALLBACK: beqz+nop vs beql delay-slot placement not reproduced in C */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_0016E760(void);
extern "C" void func_0016EB70(void);
extern "C" void func_0017AC90(void);
extern "C" void func_00182E50(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856D0(void);
extern "C" void func_001856E0(void);
extern "C" void func_0018A450(void);
extern "C" void func_0018E9E0(void);
extern "C" void func_001C3A00(void);
extern "C" void func_001E3810(void);
extern "C" void func_001E5C50(void);
extern "C" void func_001E5D20(void);
extern "C" void func_001E5FD0(void);
extern "C" void func_001E6020(void);
extern "C" void func_001E60D0(void);
extern "C" void func_001E6150(void);
extern "C" void CVector_Construct10(void);
extern "C" void func_001E6A50(void);
extern "C" void func_001E7150(void);
extern "C" void func_001E7210(void);
extern "C" void func_001E73C0(void);
extern "C" void __dynamic_cast(void);
#pragma schedule off
extern "C" asm void func_001E59A0(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    daddu s7, a3, zero
    sq s5, 0x50(sp)
    daddu s6, a2, zero
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    jal func_0018A450
    sq s0, 0x0(sp)
    beql v0, zero, L001E59EC
    daddu a0, s4, zero
    b L001E5C1C
    daddu v0, zero, zero
L001E59EC:
    jal func_001E6A50
    nop
    andi s5, v0, 0xFF
    daddu a0, s4, zero
    addiu a1, zero, 0x2B
    daddiu s2, zero, 0x1
    daddu s1, zero, zero
    jal func_001856C0
    daddu s0, zero, zero
    beqz v0, L001E5A44
    nop
    lw a1, -0x6F0C(gp)
    jal func_000DCC90
    addiu a0, sp, 0xA0
    daddu a0, s4, zero
    jal func_0016E760
    addiu a1, sp, 0xA0
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    jal func_001E3810
    daddu a0, s4, zero
L001E5A44:
    beql s5, zero, L001E5A9C
    daddu a0, s4, zero
    andi v0, s6, 0xFF
    bnez v0, L001E5A64
    nop
    jal func_001E5FD0
    daddu a0, s4, zero
    andi s2, v0, 0xFF
L001E5A64:
    beql s2, zero, L001E5A80
    lw v1, 0x113C(s4)
    lui v0, 0x3E80
    mtc1 v0, f12
    jal func_001E5C50
    daddu a0, s4, zero
    lw v1, 0x113C(s4)
L001E5A80:
    lw v0, 0xC(s3)
    bnel v1, v0, L001E5A94
    daddu s0, v1, zero
    b L001E5A98
    daddiu s1, zero, 0x1
L001E5A94:
    daddu s1, zero, zero
L001E5A98:
    daddu a0, s4, zero
L001E5A9C:
    jal func_001856D0
    addiu a1, zero, 0x30
    beql s2, zero, L001E5AB4
    addiu v0, zero, 0x1
    jal func_001E6020
    daddu a0, s4, zero
L001E5AB4:
    andi v0, v0, 0xFF
    beql v0, zero, L001E5C0C
    daddu a0, s4, zero
    lw v0, -0x5288(gp)
    lw v0, 0x6F8(v0)
    beql v0, zero, L001E5AD8
    daddu a0, s4, zero
    sb zero, 0x68C(v0)
    daddu a0, s4, zero
L001E5AD8:
    jal func_00182E50
    nop
    beql v0, zero, L001E5B10
    daddu a0, s4, zero
    lw a1, -0x6F0C(gp)
    jal func_000DCC90
    addiu a0, sp, 0x90
    daddu a0, s4, zero
    jal func_0016E760
    addiu a1, sp, 0x90
    addiu a0, sp, 0x90
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a0, s4, zero
L001E5B10:
    jal func_0018E9E0
    addiu a1, zero, 0x3
    daddu a0, s4, zero
    jal func_001856D0
    addiu a1, zero, 0x43
    daddu a0, s4, zero
    jal CVector_Construct10
    daddu a1, s3, zero
    lw a1, 0x11F0(s4)
    jal func_001E6150
    daddu a0, s4, zero
    daddu a1, s7, zero
    jal func_001E73C0
    daddu a0, s4, zero
    addiu a1, s3, 0x20
    jal func_001E60D0
    daddu a0, s4, zero
    bnel s1, zero, L001E5BAC
    daddu a0, s4, zero
    beql s5, zero, L001E5B9C
    lw a1, 0x113C(s4)
    daddu a0, s4, zero
    jal func_001856D0
    addiu a1, zero, 0x31
    daddu a1, s0, zero
    jal func_001E7210
    daddu a0, s4, zero
    daddu a0, s4, zero
    jal func_001856E0
    addiu a1, zero, 0x31
    lw a1, 0x113C(s4)
    jal func_001E7150
    daddu a0, s4, zero
    b L001E5BEC
    lw s0, 0xD0(s4)
L001E5B9C:
    jal func_001E7150
    daddu a0, s4, zero
    b L001E5BE8
    nop
L001E5BAC:
    jal func_0016EB70
    nop
    lui a2, 0x7B
    lui a3, 0x7B
    daddu a0, v0, zero
    daddu a1, zero, zero
    addiu a2, a2, 0x2958
    addiu a3, a3, -0x2818
    jal __dynamic_cast
    daddu t0, zero, zero
    lw t9, 0x0(v0)
    daddu a0, v0, zero
    lw t9, 0x34(t9)
    jalr ra, t9
    daddu a1, zero, zero
L001E5BE8:
    lw s0, 0xD0(s4)
L001E5BEC:
    jal func_0017AC90
    daddu a0, s0, zero
    daddu a0, s0, zero
    daddu a1, v0, zero
    jal func_001C3A00
    addiu a2, zero, 0x2
    b L001E5C1C
    addiu v0, zero, 0x1
L001E5C0C:
    mtc1 zero, f12
    jal func_001E5D20
    nop
    daddu v0, zero, zero
L001E5C1C:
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
    addiu sp, sp, 0xB0
}
