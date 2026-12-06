/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001DA790(void);
extern "C" void func_001EF220(void);
extern "C" void func_001F9D70(void);
extern "C" void func_001FA490(void);
extern "C" void func_002676B0(void);
extern "C" void func_00274450(void);
extern "C" void func_00275280(void);
extern "C" void func_002F72F0(void);
extern "C" void func_002F7310(void);
extern "C" void func_003EB6D0(void);
extern "C" void func_003EC830(void);
#pragma schedule off
extern "C" asm void func_00273F10(void) {
    addiu sp, sp, -0xC0
    addiu v0, zero, 0x1
    sd ra, 0x40(sp)
    mtc1 zero, $f0
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lwc1 $f1, 0x64(a0)
    c.le.s $f1, $f0
    bc1f L00273F48
    daddu s2, a1, zero
    daddu v0, zero, zero
L00273F48:
    bnel v0, zero, L00273F60
    andi v0, v0, 0xFF
    lbu v0, 0x47(s3)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    andi v0, v0, 0xFF
L00273F60:
    beql v0, zero, L00273F74
    addiu a0, sp, 0x70
    b L0027425C
    daddu v0, zero, zero
    addiu a0, sp, 0x70
L00273F74:
    jal func_001FA490
    addiu a1, s2, 0x80
    lui v0, 0x85
    addiu a0, sp, 0x50
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x70
    sw v0, 0x6C(sp)
    addiu a2, sp, 0x60
    lui v0, 0x3F00
    sw zero, 0x60(sp)
    sw v0, 0x68(sp)
    jal func_001DA790
    sw zero, 0x64(sp)
    addiu a0, sp, 0x70
    jal func_001F9D70
    addiu a1, sp, 0x50
    addiu a0, s2, 0x25B0
    addiu a1, zero, 0x1
    jal func_002F72F0
    daddu a2, s2, zero
    addiu a0, s2, 0x25B0
    addiu a1, s2, 0x860
    addiu a2, sp, 0x70
    jal func_002F7310
    daddu a3, s2, zero
    beqz v0, L00274248
    nop
    lw v0, 0x730(s3)
    beqz v0, L00274248
    nop
    jal func_00275280
    addiu a0, sp, 0xB8
    lw v1, 0xB8(sp)
    lw v0, 0xBC(sp)
    sw v1, 0xB0(sp)
    beqz v0, L00274018
    sw v0, 0xB4(sp)
    lw v1, 0xB4(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L00274018:
    lw a3, 0x730(s3)
    lui a1, 0x7D
    addiu a0, s2, 0x20
    addiu a1, a1, -0x57D0
    addiu a2, zero, 0x1CF3
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0xB0
    lw s1, 0xB4(sp)
    beqz s1, L00274080
    andi s0, v0, 0xFF
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00274080
    sd v0, 0x0(s1)
    lw t9, 0x10(s1)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s1, zero
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    bnez v0, L00274080
    sd v0, 0x8(s1)
    lw t9, 0x10(s1)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s1, zero
L00274080:
    beql s0, zero, L00274200
    lw s0, 0xBC(sp)
    lw s0, 0xB8(sp)
    addiu a1, zero, 0x1
    lw v0, 0x60(s0)
    bne v0, a1, L002741FC
    nop
    lw v1, 0x10(s0)
    beql v1, a1, L00274148
    addiu a0, s2, 0x2820
    addiu v0, zero, 0x3
    beql v1, v0, L002740C0
    daddu a0, s2, zero
    b L00274144
    nop
    daddu a0, s2, zero
L002740C0:
    jal func_001EF220
    nop
    lwc1 $f1, 0x4(v0)
    lwc1 $f0, 0x54(s0)
    c.le.s $f1, $f0
    bc1fl L00274144
    addiu a1, zero, 0x1
    lw s0, 0xBC(sp)
    beqz s0, L00274128
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00274128
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00274128
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00274128:
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x5C(sp)
    b L0027425C
    sw v1, 0x6C(sp)
    addiu a1, zero, 0x1
L00274144:
    addiu a0, s2, 0x2820
L00274148:
    jal func_003EB6D0
    nop
    daddu a0, s3, zero
    jal func_00274450
    daddu a1, zero, zero
    beqz v0, L002741FC
    nop
    lw v0, 0xB8(sp)
    addiu a0, s3, 0x750
    lw v0, 0x10(v0)
    sw v0, 0x734(s3)
    lw v0, 0xB8(sp)
    jal func_001FA490
    addiu a1, v0, 0x20
    jal func_003EC830
    addiu a0, s3, 0x7B0
    daddu a0, s3, zero
    daddu a2, s2, zero
    jal func_002676B0
    addiu a1, zero, 0x1D
    lw s0, 0xBC(sp)
    beqz s0, L002741E4
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002741E4
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002741E4
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002741E4:
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x5C(sp)
    b L0027425C
    sw v1, 0x6C(sp)
L002741FC:
    lw s0, 0xBC(sp)
L00274200:
    beqz s0, L00274248
    nop
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00274248
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L00274248
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L00274248:
    lui v1, 0x85
    daddu v0, zero, zero
    addiu v1, v1, -0x5D40
    sw v1, 0x5C(sp)
    sw v1, 0x6C(sp)
L0027425C:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

