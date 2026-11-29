/* ASM FALLBACK: 1 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000F5530(void);
extern "C" void func_000F9970(void);
extern "C" void func_001628F0(void);
extern "C" void func_00162940(void);
extern "C" void func_00162970(void);
extern "C" void func_001643C0(void);
extern "C" void func_001643D0(void);
extern "C" void func_001643E0(void);
extern "C" void func_00164470(void);
extern "C" void func_00164520(void);
extern "C" void func_001645D0(void);
extern "C" void func_00164650(void);
extern "C" void func_001646E0(void);
extern "C" void func_00164700(void);
extern "C" void func_001648B0(void);
extern "C" void func_00164990(void);
extern "C" void func_00164C70(void);
extern "C" void func_001653B0(void);
extern "C" void func_00165770(void);
extern "C" void func_00165EB0(void);
extern "C" void func_00165FA0(void);
extern "C" void func_001660B0(void);
extern "C" void func_001660D0(void);
extern "C" void func_001660F0(void);
extern "C" void func_00166280(void);
extern "C" void func_00166360(void);
#pragma schedule off
extern "C" asm void func_00162200(void) {
    addiu sp, sp, -0x150
    sd ra, 0x70(sp)
    addiu a3, sp, 0x144
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f20, 0x0(sp)
    addiu v0, s1, 0x18
    sw v0, 0x144(sp)
    daddu s0, a2, zero
    lw v0, 0x1C(a1)
    mov.s $f20, $f12
    addiu a0, sp, 0x14C
    addiu a2, sp, 0x148
    sw v0, 0x148(sp)
    jal func_000F9970
    addiu a1, s1, 0x14
    daddu a0, s1, zero
    sw zero, 0xF0(sp)
    jal func_001648B0
    sw zero, 0xF4(sp)
    daddu s5, v0, zero
    beql s5, zero, L001626C0
    lw v0, 0x0(s0)
    lw a0, 0x8(s5)
    lw v0, 0xF4(sp)
    lw v1, 0x8(a0)
    sw v1, 0xF0(sp)
    lw s3, 0xC(a0)
    beql s3, v0, L001622F8
    lw v0, 0x8(s5)
    beql s3, zero, L001622A8
    lw s4, 0xF4(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s3)
    lw s4, 0xF4(sp)
L001622A8:
    beql s4, zero, L001622F4
    sw s3, 0xF4(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001622F0
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L001622F0
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L001622F0:
    sw s3, 0xF4(sp)
L001622F4:
    lw v0, 0x8(s5)
L001622F8:
    daddu a1, s5, zero
    addiu a0, sp, 0x140
    addiu a2, sp, 0x13C
    jal func_00165EB0
    sw v0, 0x13C(sp)
    lw v0, 0x30(s1)
    addiu v0, v0, -0x1
    sw v0, 0x30(s1)
    jal func_001646E0
    lw a0, 0xF0(sp)
    mtc1 zero, $f0
    nop
    c.le.s $f20, $f0
    bc1fl L001623EC
    lw v0, 0x50(s1)
    lw a0, 0xF0(sp)
    jal func_00164470
    daddu a1, s0, zero
    lw a0, 0xF0(sp)
    lw t9, 0x0(a0)
    lw t9, 0x20(t9)
    jalr ra, t9
    nop
    jal func_001645D0
    lw a0, 0xF0(sp)
    lw v1, 0xF0(sp)
    addiu v0, s1, 0x48
    addiu a0, sp, 0x138
    addiu a1, s1, 0x44
    addiu a2, sp, 0x134
    addiu a3, sp, 0xF0
    sw zero, 0x24(v1)
    jal func_00165FA0
    sw v0, 0x134(sp)
    lw v1, 0x50(s1)
    daddu a0, zero, zero
    daddu v0, zero, zero
    sw a0, 0x50(s1)
    lw s3, 0x54(s1)
    sw v1, 0xB0(sp)
    sw v0, 0x54(s1)
    beqz s3, L001626A0
    sw s3, 0xB4(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001626A0
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001626A0
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
    b L001626A4
    lw v0, 0x0(s0)
L001623EC:
    beql v0, zero, L00162558
    addiu a0, zero, 0x20
    sw zero, 0xC(v0)
    lw a0, 0x50(s1)
    lw a1, 0x0(s0)
    jal func_001653B0
    addiu a2, zero, 0x2
    addiu a0, zero, 0x20
    daddu s4, zero, zero
    jal func_000D6BD0
    daddu s3, zero, zero
    beql v0, zero, L00162488
    daddu a1, v0, zero
    lw v1, 0x50(s1)
    sw v1, 0xE0(sp)
    lw v1, 0x54(s1)
    beqz v1, L00162444
    sw v1, 0xE4(sp)
    lw a0, 0xE4(sp)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L00162444:
    lw a0, 0x0(s0)
    addiu s3, zero, 0x1
    lw v1, 0x4(s0)
    sw a0, 0xE8(sp)
    beqz v1, L0016246C
    sw v1, 0xEC(sp)
    lw a0, 0xEC(sp)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L0016246C:
    daddu a0, v0, zero
    addiu a1, sp, 0xE0
    addiu a2, sp, 0xE8
    addiu s4, zero, 0x1
    jal func_00164C70
    mov.s $f12, $f20
    daddu a1, v0, zero
L00162488:
    jal func_00162970
    addiu a0, sp, 0xA8
    addiu a0, sp, 0xA8
    jal func_00162940
    addiu a1, s1, 0x50
    addiu a0, sp, 0xA8
    jal func_000F5530
    addiu a1, zero, -0x1
    beqz s3, L001624FC
    nop
    lw s3, 0xE4(sp)
    beqz s3, L001624FC
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001624FC
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001624FC
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L001624FC:
    beqz s4, L001626A0
    nop
    lw s3, 0xEC(sp)
    beqz s3, L001626A0
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001626A0
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001626A0
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
    b L001626A0
    nop
L00162558:
    daddu s4, zero, zero
    jal func_000D6BD0
    daddu s3, zero, zero
    beql v0, zero, L001625D8
    daddu a1, v0, zero
    lw a0, 0xF0(sp)
    lw v1, 0xF4(sp)
    sw a0, 0xD0(sp)
    beqz v1, L00162590
    sw v1, 0xD4(sp)
    lw a0, 0xD4(sp)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L00162590:
    lw a0, 0x0(s0)
    addiu s3, zero, 0x1
    lw v1, 0x4(s0)
    sw a0, 0xD8(sp)
    beqz v1, L001625B8
    sw v1, 0xDC(sp)
    lw a0, 0xDC(sp)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
L001625B8:
    daddu a0, v0, zero
    addiu a1, sp, 0xD0
    addiu a2, sp, 0xD8
    daddu a3, zero, zero
    mov.s $f12, $f20
    jal func_00164990
    addiu s4, zero, 0x1
    daddu a1, v0, zero
L001625D8:
    jal func_00162970
    addiu a0, sp, 0xA0
    addiu a0, sp, 0xA0
    jal func_00162940
    addiu a1, s1, 0x50
    addiu a0, sp, 0xA0
    jal func_000F5530
    addiu a1, zero, -0x1
    beqz s3, L0016264C
    nop
    lw s3, 0xD4(sp)
    beqz s3, L0016264C
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0016264C
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L0016264C
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L0016264C:
    beqz s4, L001626A0
    nop
    lw s3, 0xDC(sp)
    beqz s3, L001626A0
    nop
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001626A0
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L001626A0
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L001626A0:
    lw v0, 0x0(s0)
L001626A4:
    beqz v0, L001626BC
    nop
    addiu a0, v0, 0x38
    lw v0, 0xF0(sp)
    jal func_00166360
    addiu a1, v0, 0x28
L001626BC:
    lw v0, 0x0(s0)
L001626C0:
    beql v0, zero, L0016285C
    lw v0, 0x0(s0)
    lw v0, 0x20(s1)
    bnel v0, zero, L00162794
    addiu v0, s1, 0x24
    jal func_001660D0
    addiu a0, sp, 0xB8
    addiu a0, sp, 0x90
    daddu a1, zero, zero
    jal func_001628F0
    addiu a2, sp, 0xB8
    lw v0, 0x90(sp)
    addiu s3, sp, 0x84
    daddu a0, s3, zero
    addiu a1, sp, 0x94
    jal func_001660B0
    sw v0, 0x80(sp)
    lw a1, 0x9C(sp)
    daddu a0, s3, zero
    jal func_00165770
    addiu a2, sp, 0x98
    addiu a0, sp, 0xC8
    addiu a1, s1, 0x20
    jal func_00166280
    addiu a2, sp, 0x80
    lw v0, 0x8C(sp)
    addiu v1, sp, 0x88
    sw v1, 0x108(sp)
    addiu a0, sp, 0x110
    daddu a1, s3, zero
    addiu a2, sp, 0x10C
    sw v0, 0x10C(sp)
    jal func_000F9970
    addiu a3, sp, 0x108
    lw v0, 0x9C(sp)
    addiu v1, sp, 0x98
    sw v1, 0xFC(sp)
    addiu a0, sp, 0x104
    addiu a1, sp, 0x94
    addiu a2, sp, 0x100
    sw v0, 0x100(sp)
    jal func_000F9970
    addiu a3, sp, 0xFC
    lw v0, 0xC0(sp)
    addiu v1, sp, 0xBC
    sw v1, 0x114(sp)
    addiu a0, sp, 0x11C
    addiu a1, sp, 0xB8
    addiu a2, sp, 0x118
    sw v0, 0x118(sp)
    jal func_000F9970
    addiu a3, sp, 0x114
    addiu v0, s1, 0x24
L00162794:
    addiu a0, sp, 0x128
    jal func_001660F0
    sw v0, 0x128(sp)
    lw v0, 0x128(sp)
    lw a0, 0x0(s0)
    lw a1, 0x34(s1)
    jal func_001643C0
    addiu s3, v0, 0x10
    lw a0, 0x0(s0)
    jal func_001643E0
    daddu a1, s1, zero
    mtc1 zero, $f12
    jal func_001643D0
    lw a0, 0x0(s0)
    mtc1 zero, $f0
    nop
    c.le.s $f20, $f0
    bc1tl L001627F0
    lw v0, 0x0(s0)
    lw v0, 0xF0(sp)
    bnel v0, zero, L001627FC
    lw v0, 0x0(s0)
    lw v0, 0x0(s0)
L001627F0:
    lui v1, 0x3F80
    b L00162800
    sw v1, 0x24(v0)
L001627FC:
    swc1 $f0, 0x24(v0)
L00162800:
    lw v0, 0x8(s3)
    daddu a1, s3, zero
    addiu a0, sp, 0x130
    addiu a2, sp, 0x12C
    daddu a3, s0, zero
    jal func_00165FA0
    sw v0, 0x12C(sp)
    lw v0, 0x30(s1)
    addiu v0, v0, 0x1
    sw v0, 0x30(s1)
    jal func_00164700
    lw a0, 0x0(s0)
    lw a0, 0x0(s0)
    jal func_00164520
    addiu a1, sp, 0xF0
    lw a0, 0x0(s0)
    lw t9, 0x0(a0)
    lw t9, 0x18(t9)
    jalr ra, t9
    nop
    jal func_00164650
    lw a0, 0x0(s0)
    lw v0, 0x0(s0)
L0016285C:
    sw v0, 0x0(s2)
    lw v1, 0x4(s0)
    beqz v1, L00162878
    sw v1, 0x4(s2)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00162878:
    lw s0, 0xF4(sp)
    beql s0, zero, L001628C8
    ld ra, 0x70(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001628C4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L001628C4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L001628C4:
    ld ra, 0x70(sp)
L001628C8:
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    daddu v0, zero, zero
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x150
}
#pragma schedule on

