/* ASM FALLBACK: 6 C attempts; string temp stack slot order not reproduced */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00100740(void);
extern "C" void func_0016E570(void);
extern "C" void func_0016E760(void);
extern "C" void func_0016E820(void);
extern "C" void func_0016FF70(void);
extern "C" void func_0017AC90(void);
extern "C" void func_00182E50(void);
extern "C" void func_00183250(void);
extern "C" void func_001835F0(void);
extern "C" void func_00184850(void);
extern "C" void func_00184920(void);
extern "C" void func_001856C0(void);
extern "C" void func_001856E0(void);
extern "C" void func_00189010(void);
extern "C" void func_0018EAC0(void);
extern "C" void func_001C3A00(void);
extern "C" void func_001E6A50(void);
extern "C" void func_001E7210(void);
#pragma schedule off
extern "C" asm void func_001E5D20(void) {
    addiu sp, sp, -0xB0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_001E6A50
    sq s0, 0x0(sp)
    beql v0, zero, L001E5FB8
    ld ra, 0x30(sp)
    lw s0, -0x6EBC(gp)
    jal func_0016E820
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal func_00100740
    daddu a0, v0, zero
    bnel v0, zero, L001E5DD8
    lw s0, -0x6EC8(gp)
    lw a1, -0x6F08(gp)
    jal func_000DCC90
    addiu a0, sp, 0xA0
    daddu a0, s1, zero
    jal func_0016E760
    addiu a1, sp, 0xA0
    addiu a0, sp, 0xA0
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x14
    beqz v0, L001E5DD4
    nop
    daddu a0, s1, zero
    jal func_001856C0
    addiu a1, zero, 0x14
    beqz v0, L001E5DD4
    nop
    lw a1, -0x6E6C(gp)
    jal func_000DCC90
    addiu a0, sp, 0x80
    daddu a0, s1, zero
    jal func_0016E570
    addiu a1, sp, 0x80
    addiu a0, sp, 0x80
    jal func_000D2760
    addiu a1, zero, -0x1
L001E5DD4:
    lw s0, -0x6EC8(gp)
L001E5DD8:
    jal func_0016E820
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal func_00100740
    daddu a0, v0, zero
    beql v0, zero, L001E5E18
    lw a1, -0x6F08(gp)
    lw s0, -0x6ECC(gp)
    jal func_0016E820
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal func_00100740
    daddu a0, v0, zero
    bnel v0, zero, L001E5E3C
    daddu a0, s1, zero
    lw a1, -0x6F08(gp)
L001E5E18:
    jal func_000DCC90
    addiu a0, sp, 0x90
    daddu a0, s1, zero
    jal func_0016E760
    addiu a1, sp, 0x90
    addiu a0, sp, 0x90
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a0, s1, zero
L001E5E3C:
    jal func_001E6A50
    nop
    beql v0, zero, L001E5EE0
    daddu a0, s1, zero
    sw zero, 0x11F0(s1)
    lw v0, 0xDC8(s1)
    beqz v0, L001E5EDC
    nop
    lw v1, 0xDC8(s1)
    daddu a0, zero, zero
    daddu v0, zero, zero
    sw a0, 0xDC8(s1)
    lw s0, 0xDCC(s1)
    sw v1, 0x78(sp)
    sw v0, 0xDCC(s1)
    beqz s0, L001E5EC0
    sw s0, 0x7C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001E5EC0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001E5EC0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001E5EC0:
    jal func_00184920
    daddu a0, s1, zero
    daddu a1, v0, zero
    jal func_00184850
    daddu a0, s1, zero
    sw zero, 0xEA4(s1)
    sw zero, 0xDD4(s1)
L001E5EDC:
    daddu a0, s1, zero
L001E5EE0:
    jal func_001856E0
    addiu a1, zero, 0x43
    addiu a0, sp, 0x60
    jal func_00183250
    daddu a1, s1, zero
    daddu a0, s1, zero
    jal func_0018EAC0
    addiu a1, sp, 0x60
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    lw a1, 0x113C(s1)
    jal func_001E7210
    daddu a0, s1, zero
    lw s2, 0xD0(s1)
    jal func_00184920
    daddu a0, s1, zero
    beql v0, zero, L001E5F30
    daddu s0, zero, zero
    addiu s0, zero, 0x1
L001E5F30:
    jal func_0017AC90
    daddu a0, s2, zero
    daddu a0, s2, zero
    daddu a1, v0, zero
    jal func_001C3A00
    daddu a2, s0, zero
    daddu a0, s1, zero
    jal func_001856E0
    addiu a1, zero, 0x30
    lw v0, -0x5288(gp)
    lw v1, 0x6F8(v0)
    beql v1, zero, L001E5F70
    daddu a0, s1, zero
    addiu v0, zero, 0x1
    sb v0, 0x68C(v1)
    daddu a0, s1, zero
L001E5F70:
    jal func_00182E50
    nop
    bnez v0, L001E5FB4
    nop
    addiu a0, sp, 0x50
    jal func_00189010
    daddu a1, s1, zero
    addiu a0, sp, 0x40
    jal func_0016FF70
    addiu a1, sp, 0x50
    daddu a0, s1, zero
    jal func_001835F0
    addiu a1, sp, 0x40
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x4C(sp)
    sw v1, 0x5C(sp)
L001E5FB4:
    ld ra, 0x30(sp)
L001E5FB8:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xB0
}
