/* ASM FALLBACK: C attempts (shared std::string reserve shape, 4 tries on 0x0098F150) did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void func_00996670(void) {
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
    bnez at, L009966CC
    daddu s5, a0, zero
    lui v0, 0x78
    lui a1, 0x9A
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0x17F0
    jal func_0067B560
    nop
L009966CC:
    lw a0, 0x0(s5)
    andi v1, a0, 0x1
    sltu s6, zero, v1
    bnel s6, zero, L009966F8
    lw s4, 0x4(s5)
    lbu v1, 0x0(s5)
    addiu a1, zero, 0xB
    dsll32 v1, v1, 24
    b L00996700
    dsrl32 s4, v1, 25
    lw s4, 0x4(s5)
L009966F8:
    dsll32 v1, a0, 0
    dsrl32 a1, v1, 1
L00996700:
    sltu at, s0, s4
    beql at, zero, L00996714
    addiu v1, s0, 0x1
    daddu s0, s4, zero
    addiu v1, s0, 0x1
L00996714:
    sltiu at, v1, 0xC
    beql at, zero, L0099672C
    addiu a0, s0, 0x10
    b L00996734
    addiu s0, zero, 0xB
    addiu a0, s0, 0x10
L0099672C:
    addiu v1, zero, -0x10
    and s0, a0, v1
L00996734:
    beql s0, a1, L00996890
    ld ra, 0x70(sp)
    addiu v0, zero, 0xB
    bnel s0, v0, L0099675C
    sltu at, a1, s0
    lw s2, 0x8(s5)
    addiu s3, s5, 0x1
    b L009967F8
    daddu s1, zero, zero
    sltu at, a1, s0
L0099675C:
    beql at, zero, L009967A4
    daddu a0, s0, zero
    jal func_000D6BD0
    daddu a0, s0, zero
    daddu s3, v0, zero
    bnel s3, zero, L009967E4
    daddiu s1, zero, 0x1
    lui v0, 0x78
    lui a1, 0x9A
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0xD90
    jal func_0067B560
    nop
    b L009967E0
    nop
    daddu a0, s0, zero
L009967A4:
    jal func_000D6BD0
    nop
    daddu s3, v0, zero
    bnez s3, L009967D8
    nop
    lui v0, 0x78
    lui a1, 0x9A
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, -0xD90
    jal func_0067B560
    nop
L009967D8:
    beqz s3, L0099688C
    nop
L009967E0:
    daddiu s1, zero, 0x1
L009967E4:
    beql s6, zero, L009967F8
    addiu s2, s5, 0x1
    b L009967F8
    lw s2, 0x8(s5)
    addiu s2, s5, 0x1
L009967F8:
    daddu a0, s3, zero
    daddu a1, s2, zero
    jal func_0067EB10
    daddu a2, s4, zero
    addu v1, s3, s4
    beqz s6, L0099681C
    sb zero, 0x0(v1)
    jal func_000D6BF0
    daddu a0, s2, zero
L0099681C:
    lw a1, 0x0(s5)
    addiu v1, zero, -0x2
    andi a0, s1, 0x1
    and v1, a1, v1
    or v1, v1, a0
    bnez s1, L00996858
    sw v1, 0x0(s5)
    andi v1, s4, 0x7F
    lbu a1, 0x0(s5)
    sll a0, v1, 1
    addiu v1, zero, -0xFF
    and v1, a1, v1
    or v1, v1, a0
    b L0099688C
    sb v1, 0x0(s5)
L00996858:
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
L0099688C:
    ld ra, 0x70(sp)
L00996890:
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

