/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000E9D30(void);
extern "C" void func_00228CF0(void);
extern "C" void func_0022A080(void);
extern "C" void CPathController_SharedCountConstruct(void);
extern "C" void func_00238260(void);
#pragma schedule off
extern "C" asm void func_00237630(void) {
    addiu sp, sp, -0x80
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a1, 0x10(a1)
    daddu s0, a0, zero
    addiu a0, sp, 0x68
    sw zero, 0x78(sp)
    sw zero, 0x7C(sp)
    sw zero, 0x70(sp)
    jal func_00228CF0
    sw zero, 0x74(sp)
    lw v1, 0x68(sp)
    lw s1, 0x6C(sp)
    lw v0, 0x7C(sp)
    beq s1, v0, L002376E0
    sw v1, 0x78(sp)
    beql s1, zero, L00237694
    lw s2, 0x7C(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s1)
    lw s2, 0x7C(sp)
L00237694:
    beql s2, zero, L002376E0
    sw s1, 0x7C(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002376DC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002376DC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002376DC:
    sw s1, 0x7C(sp)
L002376E0:
    lw s1, 0x6C(sp)
    beql s1, zero, L00237730
    lw a1, 0x78(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0023772C
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L0023772C
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L0023772C:
    lw a1, 0x78(sp)
L00237730:
    jal func_0022A080
    addiu a0, sp, 0x60
    lw v1, 0x60(sp)
    lw s1, 0x64(sp)
    lw v0, 0x74(sp)
    beq s1, v0, L002377B0
    sw v1, 0x70(sp)
    beql s1, zero, L00237764
    lw s2, 0x74(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s1)
    lw s2, 0x74(sp)
L00237764:
    beql s2, zero, L002377B0
    sw s1, 0x74(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002377AC
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002377AC
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002377AC:
    sw s1, 0x74(sp)
L002377B0:
    lw s1, 0x64(sp)
    beql s1, zero, L00237800
    addiu a0, zero, 0x60
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002377FC
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L002377FC
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L002377FC:
    addiu a0, zero, 0x60
L00237800:
    daddu s3, zero, zero
    jal func_000D6BD0
    daddu s2, zero, zero
    beqz v0, L00237878
    daddu s1, v0, zero
    lw v1, 0x78(sp)
    lw v0, 0x7C(sp)
    sw v1, 0x50(sp)
    beqz v0, L00237838
    sw v0, 0x54(sp)
    lw v1, 0x54(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00237838:
    lw v1, 0x70(sp)
    addiu s2, zero, 0x1
    lw v0, 0x74(sp)
    sw v1, 0x58(sp)
    beqz v0, L00237860
    sw v0, 0x5C(sp)
    lw v1, 0x5C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00237860:
    daddu a0, s1, zero
    addiu a1, sp, 0x50
    addiu a2, sp, 0x58
    jal func_00238260
    addiu s3, zero, 0x1
    daddu s1, v0, zero
L00237878:
    addiu a0, s0, 0x4
    daddu a1, s1, zero
    jal CPathController_SharedCountConstruct
    sw s1, 0x0(s0)
    addiu a0, s0, 0x4
    daddu a1, s1, zero
    jal func_000E9D30
    daddu a2, s1, zero
    beqz s2, L002378EC
    nop
    lw s0, 0x54(sp)
    beqz s0, L002378EC
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002378EC
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002378EC
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002378EC:
    beql s3, zero, L00237944
    lw s0, 0x74(sp)
    lw s0, 0x5C(sp)
    beqz s0, L00237940
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00237940
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00237940
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00237940:
    lw s0, 0x74(sp)
L00237944:
    beql s0, zero, L00237990
    lw s0, 0x7C(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0023798C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L0023798C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0023798C:
    lw s0, 0x7C(sp)
L00237990:
    beql s0, zero, L002379DC
    ld ra, 0x40(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002379D8
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002379D8
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002379D8:
    ld ra, 0x40(sp)
L002379DC:
    daddu v0, zero, zero
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

