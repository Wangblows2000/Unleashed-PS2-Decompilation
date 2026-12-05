/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000F9970(void);
extern "C" void func_000FEA60(void);
extern "C" void func_00163F00(void);
extern "C" void func_00164730(void);
extern "C" void func_00164CD0(void);
extern "C" void func_00164F90(void);
extern "C" void func_001661C0(void);
#pragma schedule off
extern "C" asm void func_00161D50(void) {
    addiu sp, sp, -0x90
    sd ra, 0x40(sp)
    addiu a2, sp, 0x80
    sq s3, 0x30(sp)
    addiu a3, sp, 0x7C
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    addiu v0, s0, 0x48
    addiu a1, s0, 0x44
    sw v0, 0x7C(sp)
    lw v0, 0x4C(a0)
    sw v0, 0x80(sp)
    jal func_000F9970
    addiu a0, sp, 0x84
    lwc1 $f0, 0x0(s3)
    swc1 $f0, 0x3C(s0)
    lw v1, 0x4(s3)
    sw v1, 0x40(s0)
    lwc1 $f1, 0x38(s0)
    lwc1 $f0, 0x0(s3)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x38(s0)
    lw a0, 0x50(s0)
    beql a0, zero, L00161E9C
    lw v1, 0x2C(s0)
    sw zero, 0x60(sp)
    sw zero, 0x64(sp)
    lwc1 $f12, 0x0(s3)
    jal func_00164CD0
    addiu a1, sp, 0x60
    lw s2, 0x64(sp)
    beqz s2, L00161E20
    andi s1, v0, 0xFF
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00161E20
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L00161E20
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L00161E20:
    bnel s1, zero, L00161E90
    lw a0, 0x50(s0)
    lw v1, 0x50(s0)
    daddu a0, zero, zero
    daddu v0, zero, zero
    sw a0, 0x50(s0)
    lw s1, 0x54(s0)
    sw v1, 0x58(sp)
    sw v0, 0x54(s0)
    beqz s1, L00161E8C
    sw s1, 0x5C(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00161E8C
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00161E8C
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00161E8C:
    lw a0, 0x50(s0)
L00161E90:
    jal func_00164F90
    daddu a1, s3, zero
    lw v1, 0x2C(s0)
L00161E9C:
    b L00162090
    sw v1, 0x8C(sp)
L00161EA4:
    bnel v1, zero, L00162060
    addiu s2, s1, 0x14
    jal func_000FEA60
    addiu a0, sp, 0x8C
    addiu a0, s0, 0x20
    addiu a1, sp, 0x78
    jal func_001661C0
    sw s1, 0x78(sp)
    b L00162094
    lw s1, 0x8C(sp)
L00161ECC:
    dsra32 v0, v0, 0
    lw v0, 0x0(v0)
    lw v1, 0x8(v0)
    lw v0, 0xC(v0)
    sw v1, 0x68(sp)
    beqz v0, L00161EF8
    sw v0, 0x6C(sp)
    lw v1, 0x6C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00161EF8:
    jal func_00163F00
    lw a0, 0x68(sp)
    bnel v0, zero, L00161FA4
    lw v1, 0x8C(sp)
    jal func_00164730
    lw a0, 0x68(sp)
    bnez v0, L00161FA0
    nop
    lw a0, 0x68(sp)
    lwc1 $f1, 0x3C(s0)
    lwc1 $f0, 0xC(a0)
    add.s $f0, $f0, $f1
    swc1 $f0, 0xC(a0)
    lw t9, 0x0(a0)
    lw t9, 0x1C(t9)
    jalr ra, t9
    nop
    lw a0, 0x68(sp)
    daddu a1, zero, zero
    lw s1, 0x6C(sp)
    daddu v1, zero, zero
    sw a0, 0x50(sp)
    sw a1, 0x68(sp)
    sw v1, 0x6C(sp)
    beqz s1, L00161FA0
    sw s1, 0x54(sp)
    ld v1, 0x0(s1)
    daddiu v1, v1, -0x1
    bnez v1, L00161FA0
    sd v1, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v1, 0x8(s1)
    daddiu v1, v1, -0x1
    bnez v1, L00161FA0
    sd v1, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00161FA0:
    lw v1, 0x8C(sp)
L00161FA4:
    dsll32 a0, s2, 0
    dsra32 a0, a0, 0
    lw v1, 0x18(v1)
    bnel a0, v1, L0016200C
    lw s1, 0x6C(sp)
    lw s1, 0x6C(sp)
    beql s1, zero, L0016207C
    lw a0, 0x8C(sp)
    ld v1, 0x0(s1)
    daddiu v1, v1, -0x1
    bnez v1, L00162078
    sd v1, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v1, 0x8(s1)
    daddiu v1, v1, -0x1
    bnez v1, L00162078
    sd v1, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
    b L00162078
    nop
L0016200C:
    beql s1, zero, L00162058
    dsll32 v1, s2, 0
    ld v1, 0x0(s1)
    daddiu v1, v1, -0x1
    bnez v1, L00162054
    sd v1, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v1, 0x8(s1)
    daddiu v1, v1, -0x1
    bnez v1, L00162054
    sd v1, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00162054:
    dsll32 v1, s2, 0
L00162058:
    dsra32 v1, v1, 0
    lw s2, 0x0(v1)
L00162060:
    lw v1, 0x8C(sp)
    dsll32 a0, s2, 0
    dsra32 a0, a0, 0
    lw v1, 0x18(v1)
    bnel a0, v1, L00161ECC
    dsll32 v0, s2, 0
L00162078:
    lw a0, 0x8C(sp)
L0016207C:
    addiu v1, s0, 0x24
    beql a0, v1, L001620A4
    ld ra, 0x40(sp)
    jal func_000FEA60
    addiu a0, sp, 0x8C
L00162090:
    lw s1, 0x8C(sp)
L00162094:
    addiu v1, s0, 0x24
    bnel s1, v1, L00161EA4
    lw v1, 0x10(s1)
    ld ra, 0x40(sp)
L001620A4:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

