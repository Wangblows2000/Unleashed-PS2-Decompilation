/* ASM FALLBACK: C attempts (shared std::string reserve shape, 4 tries on 0x0098F150) did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void func_00992B00(void) {
    addiu sp, sp, -0x80
    lui at, 0x7FFF
    sd ra, 0x70(sp)
    ori at, at, 0xFFFF
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a1, zero
    sltu at, s0, at
    bnez at, L00992B5C
    daddu s5, a0, zero
    lui v0, 0x78
    lui a1, 0x9A
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x1440
    jal func_0067B560
    nop
L00992B5C:
    lw a0, 0x0(s5)
    andi v1, a0, 0x1
    sltu s6, zero, v1
    bnel s6, zero, L00992B88
    lw s4, 0x4(s5)
    lbu v1, 0x0(s5)
    addiu a1, zero, 0xB
    dsll32 v1, v1, 24
    b L00992B90
    dsrl32 s4, v1, 25
    lw s4, 0x4(s5)
L00992B88:
    dsll32 v1, a0, 0
    dsrl32 a1, v1, 1
L00992B90:
    sltu at, s0, s4
    beql at, zero, L00992BA4
    addiu v1, s0, 0x1
    daddu s0, s4, zero
    addiu v1, s0, 0x1
L00992BA4:
    sltiu at, v1, 0xC
    beql at, zero, L00992BBC
    addiu a0, s0, 0x10
    b L00992BC4
    addiu s0, zero, 0xB
    addiu a0, s0, 0x10
L00992BBC:
    addiu v1, zero, -0x10
    and s0, a0, v1
L00992BC4:
    beql s0, a1, L00992D20
    ld ra, 0x70(sp)
    addiu v0, zero, 0xB
    bnel s0, v0, L00992BEC
    sltu at, a1, s0
    lw s2, 0x8(s5)
    addiu s3, s5, 0x1
    b L00992C88
    daddu s1, zero, zero
    sltu at, a1, s0
L00992BEC:
    beql at, zero, L00992C34
    daddu a0, s0, zero
    jal func_000D6BD0
    daddu a0, s0, zero
    daddu s3, v0, zero
    bnel s3, zero, L00992C74
    daddiu s1, zero, 0x1
    lui v0, 0x78
    lui a1, 0x9A
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x1200
    jal func_0067B560
    nop
    b L00992C70
    nop
    daddu a0, s0, zero
L00992C34:
    jal func_000D6BD0
    nop
    daddu s3, v0, zero
    bnez s3, L00992C68
    nop
    lui v0, 0x78
    lui a1, 0x9A
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x1200
    jal func_0067B560
    nop
L00992C68:
    beqz s3, L00992D1C
    nop
L00992C70:
    daddiu s1, zero, 0x1
L00992C74:
    beql s6, zero, L00992C88
    addiu s2, s5, 0x1
    b L00992C88
    lw s2, 0x8(s5)
    addiu s2, s5, 0x1
L00992C88:
    daddu a0, s3, zero
    daddu a1, s2, zero
    jal func_0067EB10
    daddu a2, s4, zero
    addu v1, s3, s4
    beqz s6, L00992CAC
    sb zero, 0x0(v1)
    jal func_000D6BF0
    daddu a0, s2, zero
L00992CAC:
    lw a1, 0x0(s5)
    addiu v1, zero, -0x2
    andi a0, s1, 0x1
    and v1, a1, v1
    or v1, v1, a0
    bnez s1, L00992CE8
    sw v1, 0x0(s5)
    andi v1, s4, 0x7F
    lbu a1, 0x0(s5)
    sll a0, v1, 1
    addiu v1, zero, -0xFF
    and v1, a1, v1
    or v1, v1, a0
    b L00992D1C
    sb v1, 0x0(s5)
L00992CE8:
    dsll32 v1, s0, 1
    sw s3, 0x8(s5)
    dsrl32 v1, v1, 1
    sw s4, 0x4(s5)
    sll a1, v1, 1
    lw a2, 0x0(s5)
    addiu v1, zero, -0x1
    dsll32 a0, v1, 0
    addiu v1, zero, 0x1
    or v1, v1, a0
    and v1, a2, v1
    or v1, v1, a1
    sw v1, 0x0(s5)
L00992D1C:
    ld ra, 0x70(sp)
L00992D20:
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

