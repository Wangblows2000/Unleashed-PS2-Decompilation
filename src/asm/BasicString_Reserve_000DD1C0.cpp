/* ASM FALLBACK: C attempts did not reproduce the original (dead branch-likely source copies kept) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void BasicString_Reserve(void) {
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
    bnez at, L000DD21C
    daddu s5, a0, zero
    lui v0, 0x78
    lui a1, 0x7A
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x6B00
    jal func_0067B560
    nop
L000DD21C:
    lw a0, 0x0(s5)
    andi v1, a0, 0x1
    sltu s6, zero, v1
    bnel s6, zero, L000DD248
    lw s4, 0x4(s5)
    lbu v1, 0x0(s5)
    addiu a1, zero, 0xB
    dsll32 v1, v1, 24
    b L000DD250
    dsrl32 s4, v1, 25
    lw s4, 0x4(s5)
L000DD248:
    dsll32 v1, a0, 0
    dsrl32 a1, v1, 1
L000DD250:
    sltu at, s0, s4
    beql at, zero, L000DD264
    addiu v1, s0, 0x1
    daddu s0, s4, zero
    addiu v1, s0, 0x1
L000DD264:
    sltiu at, v1, 0xC
    beql at, zero, L000DD27C
    addiu a0, s0, 0x10
    b L000DD284
    addiu s0, zero, 0xB
    addiu a0, s0, 0x10
L000DD27C:
    addiu v1, zero, -0x10
    and s0, a0, v1
L000DD284:
    beql s0, a1, L000DD3E0
    ld ra, 0x70(sp)
    addiu v0, zero, 0xB
    bnel s0, v0, L000DD2AC
    sltu at, a1, s0
    lw s2, 0x8(s5)
    addiu s3, s5, 0x1
    b L000DD348
    daddu s1, zero, zero
    sltu at, a1, s0
L000DD2AC:
    beql at, zero, L000DD2F4
    daddu a0, s0, zero
    jal func_000D6BD0
    daddu a0, s0, zero
    daddu s3, v0, zero
    bnel s3, zero, L000DD334
    daddiu s1, zero, 0x1
    lui v0, 0x78
    lui a1, 0x7A
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x6B30
    jal func_0067B560
    nop
    b L000DD330
    nop
    daddu a0, s0, zero
L000DD2F4:
    jal func_000D6BD0
    nop
    daddu s3, v0, zero
    bnez s3, L000DD328
    nop
    lui v0, 0x78
    lui a1, 0x7A
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x6B30
    jal func_0067B560
    nop
L000DD328:
    beqz s3, L000DD3DC
    nop
L000DD330:
    daddiu s1, zero, 0x1
L000DD334:
    beql s6, zero, L000DD348
    addiu s2, s5, 0x1
    b L000DD348
    lw s2, 0x8(s5)
    addiu s2, s5, 0x1
L000DD348:
    daddu a0, s3, zero
    daddu a1, s2, zero
    jal func_0067EB10
    daddu a2, s4, zero
    addu v1, s3, s4
    beqz s6, L000DD36C
    sb zero, 0x0(v1)
    jal func_000D6BF0
    daddu a0, s2, zero
L000DD36C:
    lw a1, 0x0(s5)
    addiu v1, zero, -0x2
    andi a0, s1, 0x1
    and v1, a1, v1
    or v1, v1, a0
    bnez s1, L000DD3A8
    sw v1, 0x0(s5)
    andi v1, s4, 0x7F
    lbu a1, 0x0(s5)
    sll a0, v1, 1
    addiu v1, zero, -0xFF
    and v1, a1, v1
    or v1, v1, a0
    b L000DD3DC
    sb v1, 0x0(s5)
L000DD3A8:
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
L000DD3DC:
    ld ra, 0x70(sp)
L000DD3E0:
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
/* BasicString_Reserve was func_000DD1C0 (address 0x000DD1C0); evidence: analysis/naming/names.csv */
