/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_00163F10(void);
extern "C" void func_00164070(void);
extern "C" void func_0016E2C0(void);
extern "C" void func_0016E3B0(void);
extern "C" void func_001768F0(void);
extern "C" void func_00176A80(void);
extern "C" void func_00176AD0(void);
extern "C" void func_0018FD90(void);
extern "C" void func_001B5E50(void);
extern "C" void func_001B62F0(void);
extern "C" void func_001B6350(void);
extern "C" void func_001D82E0(void);
extern "C" void func_001D8950(void);
extern "C" void func_001DC4E0(void);
extern "C" void func_001E2B90(void);
extern "C" void func_001E47D0(void);
extern "C" void func_00681890(void);
#pragma schedule off
extern "C" asm void func_001B58C0(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    jal func_00164070
    sq s0, 0x0(sp)
    daddu s1, v0, zero
    daddu a1, zero, zero
    jal func_001DC4E0
    daddu a0, s1, zero
    jal func_001E47D0
    daddu a0, s1, zero
    beql v0, zero, L001B5980
    daddu a0, s1, zero
    lw a1, -0x7030(gp)
    jal func_000DCC90
    addiu a0, sp, 0xA8
    daddu a1, s2, zero
    addiu a0, sp, 0xA0
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0xA8
    lw s0, 0xA4(sp)
    beql s0, zero, L001B5970
    addiu a0, sp, 0xA8
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B596C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B596C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001B596C:
    addiu a0, sp, 0xA8
L001B5970:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L001B5C6C
    ld ra, 0x40(sp)
L001B5980:
    jal func_0018FD90
    nop
    beql v0, zero, L001B5A10
    lui a1, 0x7B
    lw a1, -0x7044(gp)
    jal func_000DCC90
    addiu a0, sp, 0x90
    daddu a1, s2, zero
    addiu a0, sp, 0x88
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x90
    lw s0, 0x8C(sp)
    beql s0, zero, L001B5A00
    addiu a0, sp, 0x90
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B59FC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B59FC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001B59FC:
    addiu a0, sp, 0x90
L001B5A00:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L001B5C68
    nop
L001B5A10:
    addiu a0, sp, 0x78
    addiu a1, a1, 0x7278
    jal func_000DCC90
    daddu s0, zero, zero
    addiu a0, sp, 0xBC
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x78
    lw v1, 0xBC(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L001B5A94
    daddu s3, zero, zero
    lw a0, 0x18(v1)
    beql a0, zero, L001B5A64
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L001B5A6C
    lw a0, 0x0(v0)
L001B5A64:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L001B5A6C:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x1790(v0)
    bnel v0, zero, L001B5A94
    daddu s3, zero, zero
    lw v0, 0xBC(sp)
    jal func_00176A80
    addiu a0, v0, 0x18
    andi s0, v0, 0xFF
    daddiu s3, zero, 0x1
L001B5A94:
    addiu a0, sp, 0x78
    jal func_000D2760
    addiu a1, zero, -0x1
    beql s3, zero, L001B5B34
    daddu a0, s2, zero
    beqz s0, L001B5B30
    nop
    lw a1, -0x7038(gp)
    jal func_000DCC90
    addiu a0, sp, 0x68
    daddu a1, s2, zero
    addiu a0, sp, 0x60
    mtc1 zero, $f12
    jal func_00163F10
    addiu a2, sp, 0x68
    lw s0, 0x64(sp)
    beql s0, zero, L001B5B20
    addiu a0, sp, 0x68
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B5B1C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001B5B1C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001B5B1C:
    addiu a0, sp, 0x68
L001B5B20:
    jal func_000D2760
    addiu a1, zero, -0x1
    b L001B5C68
    nop
L001B5B30:
    daddu a0, s2, zero
L001B5B34:
    jal func_001B62F0
    nop
    bnez v0, L001B5C68
    nop
    jal func_001B6350
    daddu a0, s2, zero
    bnez v0, L001B5C68
    nop
    jal func_001B5E50
    daddu a0, s2, zero
    jal func_001E2B90
    daddu a0, s1, zero
    beql v0, zero, L001B5B94
    daddu a0, s2, zero
    jal func_001E2B90
    daddu a0, s1, zero
    daddu s0, v0, zero
    jal func_001D8950
    daddu a0, s1, zero
    daddu a1, s0, zero
    daddu a2, v0, zero
    jal func_001D82E0
    daddu a0, s1, zero
    daddu a0, s2, zero
L001B5B94:
    jal func_001768F0
    nop
    lui a1, 0x7B
    sw zero, 0x70(s2)
    addiu a0, sp, 0x50
    addiu a1, a1, 0x7290
    daddu s0, zero, zero
    jal func_000DCC90
    sb zero, 0x74(s2)
    addiu a0, sp, 0xB8
    addiu a1, s2, 0x38
    jal func_00176AD0
    addiu a2, sp, 0x50
    lw v1, 0xB8(sp)
    addiu v0, s2, 0x3C
    beql v1, v0, L001B5C2C
    addiu a0, sp, 0x50
    lw a0, 0x18(v1)
    beql a0, zero, L001B5BFC
    lui v0, 0x7A
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L001B5C04
    lw a0, 0x0(v0)
L001B5BFC:
    addiu v0, v0, 0x6000
    lw a0, 0x0(v0)
L001B5C04:
    lui v0, 0x7B
    jal func_00681890
    lw a1, -0x1790(v0)
    bnez v0, L001B5C28
    nop
    lw v0, 0xB8(sp)
    jal func_00176A80
    addiu a0, v0, 0x18
    andi s0, v0, 0xFF
L001B5C28:
    addiu a0, sp, 0x50
L001B5C2C:
    jal func_000D2760
    addiu a1, zero, -0x1
    bnel s0, zero, L001B5C5C
    daddu a0, s1, zero
    jal func_001B62F0
    daddu a0, s2, zero
    bnez v0, L001B5C58
    nop
    daddu a0, s1, zero
    jal func_0016E2C0
    addiu a1, zero, 0x1
L001B5C58:
    daddu a0, s1, zero
L001B5C5C:
    jal func_0016E3B0
    nop
    swc1 $f0, 0x78(s2)
L001B5C68:
    ld ra, 0x40(sp)
L001B5C6C:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

