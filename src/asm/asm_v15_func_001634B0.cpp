/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000F5530(void);
extern "C" void func_00162940(void);
extern "C" void func_00162970(void);
extern "C" void func_001640C0(void);
extern "C" void func_00164470(void);
extern "C" void func_001645D0(void);
extern "C" void func_00164990(void);
extern "C" void func_00164C70(void);
extern "C" void func_001653B0(void);
extern "C" void func_001654C0(void);
extern "C" void func_00165EB0(void);
extern "C" void func_00165FA0(void);
#pragma schedule off
extern "C" asm void func_001634B0(void) {
    addiu sp, sp, -0xE0
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a1, zero
    sq s2, 0x30(sp)
    daddu s3, a2, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    sw zero, 0xC8(sp)
    mov.s $f20, $f12
    sw zero, 0xCC(sp)
    lw v1, 0x0(a2)
    lw v0, 0x8(v1)
    sw v0, 0xC0(sp)
    lw v0, 0xC(v1)
    beqz v0, L00163510
    sw v0, 0xC4(sp)
    lw v1, 0xC4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00163510:
    addiu a0, sp, 0xB8
    jal func_001640C0
    daddu a1, s1, zero
    lw v1, 0xC0(sp)
    lw v0, 0xB8(sp)
    lw s0, 0xBC(sp)
    xor s2, v1, v0
    beqz s0, L00163574
    sltiu s2, s2, 0x1
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00163574
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00163574
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00163574:
    lw v0, 0x0(s3)
    daddu a1, s4, zero
    addiu a0, sp, 0xDC
    addiu a2, sp, 0xD8
    jal func_00165EB0
    sw v0, 0xD8(sp)
    addiu a0, sp, 0xB0
    jal func_001640C0
    daddu a1, s1, zero
    lw a0, 0xB0(sp)
    lw s0, 0xB4(sp)
    lw v1, 0xCC(sp)
    beq s0, v1, L00163610
    sw a0, 0xC8(sp)
    beql s0, zero, L001635C4
    lw s3, 0xCC(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(s0)
    lw s3, 0xCC(sp)
L001635C4:
    beql s3, zero, L00163610
    sw s0, 0xCC(sp)
    ld v1, 0x0(s3)
    daddiu v1, v1, -0x1
    bnez v1, L0016360C
    sd v1, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v1, 0x8(s3)
    daddiu v1, v1, -0x1
    bnez v1, L0016360C
    sd v1, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L0016360C:
    sw s0, 0xCC(sp)
L00163610:
    lw s0, 0xB4(sp)
    beqz s0, L0016365C
    nop
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0016365C
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L0016365C
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L0016365C:
    bnel s2, zero, L0016367C
    lw v1, 0x30(s1)
    lw a0, 0xC0(sp)
    lw t9, 0x0(a0)
    lw t9, 0x28(t9)
    jalr ra, t9
    nop
    lw v1, 0x30(s1)
L0016367C:
    mtc1 zero, $f0
    nop
    c.le.s $f20, $f0
    daddu s0, zero, zero
    addiu v1, v1, -0x1
    bc1f L00163704
    sw v1, 0x30(s1)
    lw a0, 0x50(s1)
    daddu a1, zero, zero
    daddu v1, zero, zero
    sw a1, 0x50(s1)
    lw s0, 0x54(s1)
    sw a0, 0x88(sp)
    sw v1, 0x54(s1)
    beqz s0, L001636FC
    sw s0, 0x8C(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L001636FC
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L001636FC
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001636FC:
    b L001639F4
    daddiu s0, zero, 0x1
L00163704:
    beql s2, zero, L001639CC
    lw a0, 0x50(s1)
    lw v0, 0x50(s1)
    beql v0, zero, L0016387C
    addiu a0, zero, 0x20
    sw zero, 0xC(v0)
    lw a0, 0x50(s1)
    lw a1, 0xC8(sp)
    jal func_001653B0
    addiu a2, zero, 0x2
    addiu a0, zero, 0x20
    daddu s4, zero, zero
    jal func_000D6BD0
    daddu s3, zero, zero
    beql v0, zero, L001637AC
    daddu a1, v0, zero
    lw v1, 0x50(s1)
    sw v1, 0xA0(sp)
    lw v1, 0x54(s1)
    beqz v1, L00163768
    sw v1, 0xA4(sp)
    lw a0, 0xA4(sp)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L00163768:
    lw a0, 0xC8(sp)
    addiu s3, zero, 0x1
    lw v1, 0xCC(sp)
    sw a0, 0xA8(sp)
    beqz v1, L00163790
    sw v1, 0xAC(sp)
    lw a0, 0xAC(sp)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L00163790:
    daddu a0, v0, zero
    addiu a1, sp, 0xA0
    addiu a2, sp, 0xA8
    addiu s4, zero, 0x1
    jal func_00164C70
    mov.s $f12, $f20
    daddu a1, v0, zero
L001637AC:
    jal func_00162970
    addiu a0, sp, 0x80
    addiu a0, sp, 0x80
    jal func_00162940
    addiu a1, s1, 0x50
    addiu a0, sp, 0x80
    jal func_000F5530
    addiu a1, zero, -0x1
    beqz s3, L00163820
    nop
    lw s3, 0xA4(sp)
    beqz s3, L00163820
    nop
    ld v1, 0x0(s3)
    daddiu v1, v1, -0x1
    bnez v1, L00163820
    sd v1, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v1, 0x8(s3)
    daddiu v1, v1, -0x1
    bnez v1, L00163820
    sd v1, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00163820:
    beqz s4, L001639F4
    nop
    lw s3, 0xAC(sp)
    beqz s3, L001639F4
    nop
    ld v1, 0x0(s3)
    daddiu v1, v1, -0x1
    bnez v1, L001639F4
    sd v1, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v1, 0x8(s3)
    daddiu v1, v1, -0x1
    bnez v1, L001639F4
    sd v1, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
    b L001639F4
    nop
L0016387C:
    daddu s4, zero, zero
    jal func_000D6BD0
    daddu s3, zero, zero
    beql v0, zero, L001638FC
    daddu a1, v0, zero
    lw a0, 0xC0(sp)
    lw v1, 0xC4(sp)
    sw a0, 0x90(sp)
    beqz v1, L001638B4
    sw v1, 0x94(sp)
    lw a0, 0x94(sp)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L001638B4:
    lw a0, 0xC8(sp)
    addiu s3, zero, 0x1
    lw v1, 0xCC(sp)
    sw a0, 0x98(sp)
    beqz v1, L001638DC
    sw v1, 0x9C(sp)
    lw a0, 0x9C(sp)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L001638DC:
    daddu a0, v0, zero
    addiu a1, sp, 0x90
    addiu a2, sp, 0x98
    daddu a3, zero, zero
    mov.s $f12, $f20
    jal func_00164990
    addiu s4, zero, 0x1
    daddu a1, v0, zero
L001638FC:
    jal func_00162970
    addiu a0, sp, 0x78
    addiu a0, sp, 0x78
    jal func_00162940
    addiu a1, s1, 0x50
    addiu a0, sp, 0x78
    jal func_000F5530
    addiu a1, zero, -0x1
    beqz s3, L00163970
    nop
    lw s3, 0x94(sp)
    beqz s3, L00163970
    nop
    ld v1, 0x0(s3)
    daddiu v1, v1, -0x1
    bnez v1, L00163970
    sd v1, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v1, 0x8(s3)
    daddiu v1, v1, -0x1
    bnez v1, L00163970
    sd v1, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L00163970:
    beqz s4, L001639F4
    nop
    lw s3, 0x9C(sp)
    beqz s3, L001639F4
    nop
    ld v1, 0x0(s3)
    daddiu v1, v1, -0x1
    bnez v1, L001639F4
    sd v1, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v1, 0x8(s3)
    daddiu v1, v1, -0x1
    bnez v1, L001639F4
    sd v1, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
    b L001639F4
    nop
L001639CC:
    beqz a0, L001639F4
    nop
    jal func_001654C0
    lw a1, 0xC0(sp)
    beql v0, zero, L001639F4
    daddiu s0, zero, 0x1
    lw a0, 0x50(s1)
    lw a1, 0xC0(sp)
    jal func_001653B0
    daddu a2, zero, zero
L001639F4:
    beqz s0, L00163A48
    nop
    lw a0, 0xC0(sp)
    jal func_00164470
    addiu a1, sp, 0xC8
    lw a0, 0xC0(sp)
    lw t9, 0x0(a0)
    lw t9, 0x20(t9)
    jalr ra, t9
    nop
    jal func_001645D0
    lw a0, 0xC0(sp)
    lw v1, 0xC0(sp)
    addiu v0, s1, 0x48
    addiu a1, s1, 0x44
    addiu a0, sp, 0xD4
    addiu a2, sp, 0xD0
    addiu a3, sp, 0xC0
    sw zero, 0x24(v1)
    jal func_00165FA0
    sw v0, 0xD0(sp)
L00163A48:
    beql s2, zero, L00163A98
    lw s0, 0xC4(sp)
    lw a0, 0xC8(sp)
    beqz a0, L00163A94
    nop
    lw t9, 0x0(a0)
    lw t9, 0x28(t9)
    jalr ra, t9
    nop
    mtc1 zero, $f0
    nop
    c.le.s $f20, $f0
    bc1fl L00163A90
    lw v1, 0xC8(sp)
    lw v1, 0xC8(sp)
    lui a0, 0x3F80
    b L00163A94
    sw a0, 0x24(v1)
L00163A90:
    swc1 $f0, 0x24(v1)
L00163A94:
    lw s0, 0xC4(sp)
L00163A98:
    beql s0, zero, L00163AE4
    lw s0, 0xCC(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00163AE0
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00163AE0
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00163AE0:
    lw s0, 0xCC(sp)
L00163AE4:
    beql s0, zero, L00163B30
    ld ra, 0x60(sp)
    ld v1, 0x0(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00163B2C
    sd v1, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v1, 0x8(s0)
    daddiu v1, v1, -0x1
    bnez v1, L00163B2C
    sd v1, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00163B2C:
    ld ra, 0x60(sp)
L00163B30:
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

