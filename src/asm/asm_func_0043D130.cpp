/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000FD190(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FE420(void);
extern "C" void func_004DEE60(void);
extern "C" void func_00681230(void);
extern "C" void func_00681890(void);
extern "C" void func_006819D8(void);
#pragma schedule off
extern "C" asm void func_0043D130(void) {
    addiu sp, sp, -0x520
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a0, 0x4D0(sp)
    sw a1, 0x4E0(sp)
    sw a2, 0x4F0(sp)
    sw a3, 0x500(sp)
    sw t0, 0x510(sp)
    lw v0, 0x4D0(sp)
    lw v1, 0x60(v0)
    lw v0, 0x4E0(sp)
    bne v1, v0, L0043D204
    nop
    lw v0, 0x4D0(sp)
    addiu a0, v0, 0x64
    lw a1, 0x4F0(sp)
    jal func_00681890
    nop
    bnez v0, L0043D204
    nop
    lw v0, 0x4D0(sp)
    addiu a0, v0, 0x74
    lw a1, 0x500(sp)
    jal func_00681890
    nop
    bnez v0, L0043D204
    nop
    lw v0, 0x4D0(sp)
    addiu a0, v0, 0x84
    lw a1, 0x510(sp)
    jal func_00681890
    nop
    bnez v0, L0043D204
    nop
    lw v0, 0x4D0(sp)
    lw v1, 0x30(v0)
    addiu v0, zero, 0x1
    beq v1, v0, L0043D1F8
    nop
    lw v0, 0x4D0(sp)
    lw v1, 0x30(v0)
    addiu v0, zero, 0x2
    bne v1, v0, L0043D204
    nop
L0043D1F8:
    addiu v0, zero, 0x1
    b L0043D4A0
    nop
L0043D204:
    lw v0, 0x4D0(sp)
    sw zero, 0x30(v0)
    lw v0, 0x4D0(sp)
    addiu a0, v0, 0x34
    jal func_000FD190
    nop
    lw v0, 0x4D0(sp)
    sw zero, 0x60(v0)
    lw v0, 0x4D0(sp)
    addiu a0, v0, 0x64
    lui a1, 0x80
    addiu a1, a1, -0x5CD8
    jal func_00681230
    nop
    lw v0, 0x4D0(sp)
    addiu a0, v0, 0x74
    lui a1, 0x80
    addiu a1, a1, -0x5CD8
    jal func_00681230
    nop
    lw v0, 0x4D0(sp)
    addiu a0, v0, 0x84
    lui a1, 0x80
    addiu a1, a1, -0x5CD8
    jal func_00681230
    nop
    lui a2, 0x76
    addiu a2, a2, 0x5140
    addiu a1, sp, 0x90
    addiu a0, zero, 0x8
L0043D27C:
    lw v1, 0x0(a2)
    lw v0, 0x4(a2)
    addiu a2, a2, 0x8
    addiu a0, a0, -0x1
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a1, a1, 0x8
    bgtz a0, L0043D27C
    nop
    addiu s5, zero, 0x8
    daddu s1, zero, zero
    b L0043D2E8
    nop
L0043D2B0:
    sll v0, s1, 3
    addu v0, v0, sp
    lw a0, 0x4F0(sp)
    lw a1, 0x90(v0)
    jal func_00681890
    nop
    bnez v0, L0043D2E4
    nop
    sll v0, s1, 3
    addu v0, v0, sp
    lw s3, 0x94(v0)
    b L0043D2FC
    nop
L0043D2E4:
    addiu s1, s1, 0x1
L0043D2E8:
    slt v0, s1, s5
    bnez v0, L0043D2B0
    nop
    lui s3, 0x80
    addiu s3, s3, -0x5CD8
L0043D2FC:
    addiu a0, sp, 0x3D0
    lui a1, 0x80
    addiu a1, a1, -0x5C78
    daddu a2, s3, zero
    jal func_00681230
    nop
    lui v1, 0x76
    addiu v1, v1, 0x5180
    addiu v0, sp, 0x80
    lwc1 $f3, 0x0(v1)
    lwc1 $f2, 0x4(v1)
    lwc1 $f1, 0x8(v1)
    lwc1 $f0, 0xC(v1)
    swc1 $f3, 0x0(v0)
    swc1 $f2, 0x4(v0)
    swc1 $f1, 0x8(v0)
    swc1 $f0, 0xC(v0)
    addiu s4, zero, 0x2
    daddu s0, zero, zero
    b L0043D388
    nop
L0043D350:
    sll v0, s0, 3
    addu v0, v0, sp
    lw a0, 0x500(sp)
    lw a1, 0x80(v0)
    jal func_00681890
    nop
    bnez v0, L0043D384
    nop
    sll v0, s0, 3
    addu v0, v0, sp
    lw s2, 0x84(v0)
    b L0043D39C
    nop
L0043D384:
    addiu s0, s0, 0x1
L0043D388:
    slt v0, s0, s4
    bnez v0, L0043D350
    nop
    lui s2, 0x80
    addiu s2, s2, -0x5CD8
L0043D39C:
    addiu a0, sp, 0x2D0
    lui a1, 0x80
    addiu a1, a1, -0x5C78
    daddu a2, s2, zero
    jal func_00681230
    nop
    addiu a0, sp, 0x1D0
    lui a1, 0x80
    addiu a1, a1, -0x5C70
    addiu a2, sp, 0x3D0
    addiu a3, sp, 0x2D0
    lw t0, 0x4E0(sp)
    jal func_00681230
    nop
    addiu a0, sp, 0x1D0
    jal func_000FE420
    nop
    andi v0, v0, 0xFF
    bnez v0, L0043D3F8
    nop
    daddu v0, zero, zero
    b L0043D4A0
    nop
L0043D3F8:
    addiu a0, sp, 0xD0
    lui a1, 0x80
    addiu a1, a1, -0x5C90
    lui a2, 0x80
    addiu a2, a2, -0x5C88
    addiu a3, sp, 0x1D0
    jal func_00681230
    nop
    addiu a0, sp, 0x1D0
    jal func_004DEE60
    nop
    daddu s6, v0, zero
    lw v0, 0x4D0(sp)
    addiu a0, v0, 0x34
    daddu a1, s6, zero
    addiu a2, zero, 0x9
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_000FD460
    nop
    lw v1, 0x4E0(sp)
    lw v0, 0x4D0(sp)
    sw v1, 0x60(v0)
    lw v0, 0x4D0(sp)
    addiu a0, v0, 0x64
    lw a1, 0x4F0(sp)
    jal func_006819D8
    nop
    lw v0, 0x4D0(sp)
    addiu a0, v0, 0x74
    lw a1, 0x500(sp)
    jal func_006819D8
    nop
    lw v0, 0x4D0(sp)
    addiu a0, v0, 0x84
    lw a1, 0x510(sp)
    jal func_006819D8
    nop
    addiu v1, zero, 0x1
    lw v0, 0x4D0(sp)
    sw v1, 0x30(v0)
    addiu v0, zero, 0x1
L0043D4A0:
    ld ra, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    addiu sp, sp, 0x520
    jr ra
    nop
}
#pragma schedule on

