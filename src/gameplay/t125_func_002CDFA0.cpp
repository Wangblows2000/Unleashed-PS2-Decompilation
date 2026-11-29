/* ASM FALLBACK: C attempts (limit 6) did not reproduce the compiler output */
#include "common.h"
#pragma schedule off
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
extern "C" void func_0067EB10(void);
extern "C" asm void func_002CDFA0(void) {
    addiu sp, sp, -0x70
    addiu v0, zero, -0x1
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    bne s4, v0, L_002CDFE4
    sq s0, 0x0(sp)
    bne s4, v0, L_002CDFDC
    nop
    daddu s4, zero, zero
L_002CDFDC:
    b L_002CE234
    daddu v0, s4, zero
L_002CDFE4:
    lw v1, 0x14(s5)
    beql v1, zero, L_002CE044
    lbu v0, 0x21(s5)
    lw v0, 0x18(s5)
    sltu at, v1, v0
    beqz at, L_002CE040
    nop
    lw v1, 0x14(s5)
    dsll32 a1, s4, 24
    lw v0, 0x18(s5)
    sltu at, v1, v0
    beqz at, L_002CE028
    dsra32 a1, a1, 24
    addiu v0, v1, 0x1
    sw v0, 0x14(s5)
    b L_002CE038
    sb a1, 0x0(v1)
L_002CE028:
    lw t9, 0x0(a0)
    lw t9, 0x34(t9)
    jalr ra, t9
    andi a1, a1, 0xFF
L_002CE038:
    b L_002CE234
    daddu v0, s4, zero
L_002CE040:
    lbu v0, 0x21(s5)
L_002CE044:
    andi v0, v0, 0x10
    andi v0, v0, 0xFF
    bnez v0, L_002CE05C
    nop
    b L_002CE234
    addiu v0, zero, -0x1
L_002CE05C:
    bnel v1, zero, L_002CE06C
    lw v1, 0x18(s5)
    b L_002CE074
    daddu s3, zero, zero
L_002CE06C:
    lw v0, 0x4(s5)
    subu s3, v1, v0
L_002CE074:
    srl a0, s3, 1
    sltiu at, a0, 0x100
    beqz at, L_002CE088
    daddu s2, s3, zero
    addiu a0, zero, 0x100
L_002CE088:
    lw s0, 0x4(s5)
    daddu s1, zero, zero
    b L_002CE098
    addiu v1, zero, -0x1
L_002CE098:
    beqz a0, L_002CE0B0
    nop
    subu v0, v1, a0
    sltu v0, v0, s2
    bnel v0, zero, L_002CE098
    srl a0, a0, 1
L_002CE0B0:
    beqz a0, L_002CE0F0
    nop
    addu s2, s2, a0
    jal func_000D6BD0
    daddu a0, s2, zero
    daddu s1, v0, zero
    bnez s1, L_002CE0F0
    nop
    lui v0, 0x78
    lui a1, 0x7A
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    jal func_0067D008
    addiu a1, a1, 0x6B30
    jal func_0067B560
    nop
L_002CE0F0:
    beql s3, zero, L_002CE10C
    lbu v0, 0x20(s5)
    daddu a0, s1, zero
    daddu a1, s0, zero
    jal func_0067EB10
    daddu a2, s3, zero
    lbu v0, 0x20(s5)
L_002CE10C:
    beql v0, zero, L_002CE120
    addiu v0, zero, 0x1
    jal func_000D6BF0
    daddu a0, s0, zero
    addiu v0, zero, 0x1
L_002CE120:
    bnez s3, L_002CE170
    sb v0, 0x20(s5)
    sw s1, 0x1C(s5)
    addu v0, s1, s2
    sw s1, 0x14(s5)
    sw s1, 0x10(s5)
    sw v0, 0x18(s5)
    lbu v0, 0x21(s5)
    andi v0, v0, 0x8
    andi v0, v0, 0xFF
    beql v0, zero, L_002CE164
    sw s1, 0x4(s5)
    sw s1, 0x4(s5)
    addiu v0, s1, 0x1
    sw s1, 0x8(s5)
    b L_002CE1F4
    sw v0, 0xC(s5)
L_002CE164:
    sw zero, 0x8(s5)
    b L_002CE1F4
    sw s1, 0xC(s5)
L_002CE170:
    lw v1, 0x1C(s5)
    addu v0, s1, s2
    subu v1, v1, s0
    addu v1, s1, v1
    sw v1, 0x1C(s5)
    lw a3, 0x10(s5)
    lw a2, 0x14(s5)
    lw a1, 0x8(s5)
    lw a0, 0x4(s5)
    subu v1, a3, s0
    addu v1, s1, v1
    subu a2, a2, a3
    sw v1, 0x14(s5)
    sw v1, 0x10(s5)
    sw v0, 0x18(s5)
    lw v0, 0x14(s5)
    addu v0, v0, a2
    sw v0, 0x14(s5)
    lbu v0, 0x21(s5)
    andi v0, v0, 0x8
    andi v0, v0, 0xFF
    beqz v0, L_002CE1E8
    subu a0, a1, a0
    lw v1, 0x14(s5)
    addu v0, s1, a0
    sw s1, 0x4(s5)
    addiu v1, v1, 0x1
    sw v0, 0x8(s5)
    b L_002CE1F4
    sw v1, 0xC(s5)
L_002CE1E8:
    sw s1, 0x4(s5)
    sw zero, 0x8(s5)
    sw s1, 0xC(s5)
L_002CE1F4:
    lw v1, 0x14(s5)
    dsll32 a0, s4, 24
    lw v0, 0x18(s5)
    sltu at, v1, v0
    beqz at, L_002CE21C
    dsra32 a0, a0, 24
    addiu v0, v1, 0x1
    sw v0, 0x14(s5)
    b L_002CE230
    sb a0, 0x0(v1)
L_002CE21C:
    lw t9, 0x0(s5)
    andi a1, a0, 0xFF
    lw t9, 0x34(t9)
    jalr ra, t9
    daddu a0, s5, zero
L_002CE230:
    daddu v0, s4, zero
L_002CE234:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
