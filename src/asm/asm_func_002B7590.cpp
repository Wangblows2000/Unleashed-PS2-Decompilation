/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000D6BD0(void);
extern "C" void func_000DB420(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000E9D30(void);
extern "C" void Vector_Insert(void);
extern "C" void func_001FA1B0(void);
extern "C" void func_001FA410(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA500(void);
extern "C" void CVector_Construct20(void);
extern "C" void func_00235610(void);
extern "C" void func_00235BA0(void);
extern "C" void func_00235F00(void);
extern "C" void func_002369C0(void);
extern "C" void func_00236EE0(void);
extern "C" void SplinePathInstance_SharedCountConstruct(void);
extern "C" void func_002B7E20(void);
extern "C" void CBinaryStream_Construct(void);
extern "C" void CBinaryStream_Destruct(void);
extern "C" void func_002B7FD0(void);
extern "C" void func_002B8020(void);
extern "C" void func_002B8070(void);
extern "C" void func_002B80C0(void);
extern "C" void func_002B8110(void);
#pragma schedule off
extern "C" asm void func_002B7590(void) {
    addiu sp, sp, -0x300
    dsll32 a2, a2, 0
    sd ra, 0xC0(sp)
    dsra32 a2, a2, 0
    sq fp, 0xB0(sp)
    sq s7, 0xA0(sp)
    sq s6, 0x90(sp)
    sq s5, 0x80(sp)
    sq s4, 0x70(sp)
    sq s3, 0x60(sp)
    sq s2, 0x50(sp)
    sq s1, 0x40(sp)
    sq s0, 0x30(sp)
    daddu s1, a0, zero
    swc1 $f30, 0x28(sp)
    addiu a0, sp, 0x2A0
    swc1 $f29, 0x24(sp)
    swc1 $f28, 0x20(sp)
    swc1 $f27, 0x1C(sp)
    swc1 $f26, 0x18(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    jal CBinaryStream_Construct
    swc1 $f20, 0x0(sp)
    addiu a0, sp, 0x2A0
    addiu a1, sp, 0x280
    jal func_002B8110
    addiu a2, zero, 0x4
    jal func_002B7FD0
    addiu a0, sp, 0x2A0
    sw v0, 0x284(sp)
    jal func_002B7FD0
    addiu a0, sp, 0x2A0
    sw v0, 0x288(sp)
    jal func_002B7FD0
    addiu a0, sp, 0x2A0
    sw v0, 0x28C(sp)
    jal func_002B7FD0
    addiu a0, sp, 0x2A0
    sw v0, 0x290(sp)
    jal func_002B7FD0
    addiu a0, sp, 0x2A0
    jal func_002B7FD0
    addiu a0, sp, 0x2A0
    daddu s0, v0, zero
    b L002B76F0
    daddu s2, zero, zero
L002B7658:
    jal func_002B8020
    addiu a0, sp, 0x2A0
    andi s3, v0, 0xFFFF
    jal func_002B8020
    addiu a0, sp, 0x2A0
    andi a1, v0, 0xFFFF
    jal func_002B80C0
    addiu a0, sp, 0x2A0
    daddu s4, v0, zero
    addiu a0, sp, 0x270
    jal func_000DCC90
    daddu a1, s4, zero
    andi v0, s3, 0xFFFF
    addiu a0, sp, 0x2D0
    sw v0, 0x27C(sp)
    daddu a1, s1, zero
    jal func_00236EE0
    addiu a2, sp, 0x270
    addiu a0, sp, 0x270
    jal func_000D2760
    addiu a1, zero, -0x1
    daddu a1, s4, zero
    jal func_000DCC90
    addiu a0, sp, 0x2C0
    lw a1, 0x20(s1)
    addiu a0, s1, 0x1C
    lw v0, 0x24(s1)
    addiu a2, zero, 0x1
    addiu a3, sp, 0x2C0
    sll v1, a1, 1
    addu v1, v1, a1
    sll v1, v1, 2
    jal Vector_Insert
    addu a1, v0, v1
    addiu a0, sp, 0x2C0
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu s2, s2, 0x1
L002B76F0:
    sltu v0, s2, s0
    bnez v0, L002B7658
    nop
    jal func_002B7FD0
    addiu a0, sp, 0x2A0
    jal func_002B7FD0
    addiu a0, sp, 0x2A0
    daddu s7, v0, zero
    sw zero, 0x2F0(sp)
    sw zero, 0x2F4(sp)
    daddu s4, zero, zero
    beqz s7, L002B7C3C
    sw zero, 0x2F8(sp)
    b L002B7C34
    sltu v0, s4, s7
L002B772C:
    jal func_002B7FD0
    addiu a0, sp, 0x2A0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f20, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f21, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f22, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f23, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f24, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f25, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f26, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f27, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f28, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f29, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f30, $f0
    jal func_000D6BD0
    addiu a0, zero, 0x80
    daddu s0, v0, zero
    beql s0, zero, L002B77E0
    addiu v0, sp, 0x2E8
    daddu a0, s0, zero
    jal CVector_Construct20
    daddu a1, s1, zero
    daddu s0, v0, zero
    addiu v0, sp, 0x2E8
L002B77E0:
    daddu a1, s0, zero
    addiu a0, v0, 0x4
    jal SplinePathInstance_SharedCountConstruct
    sw s0, 0x2E8(sp)
    addiu v0, sp, 0x2E8
    daddu a1, s0, zero
    addiu a0, v0, 0x4
    jal func_000E9D30
    daddu a2, s0, zero
    lui v0, 0x85
    addiu a0, sp, 0x250
    addiu v0, v0, -0x5D40
    addiu a2, sp, 0x260
    sw v0, 0x26C(sp)
    swc1 $f20, 0x260(sp)
    lw v0, 0x2E8(sp)
    swc1 $f21, 0x264(sp)
    swc1 $f22, 0x268(sp)
    addiu s0, v0, 0x10
    jal func_000DB420
    addiu a1, s0, 0x10
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, -0x5D40
    daddu a1, s0, zero
    jal func_001FA1B0
    sw v0, 0x25C(sp)
    addiu a0, sp, 0x1D0
    jal func_001FA410
    addiu a1, s0, 0x10
    addiu a0, sp, 0x210
    addiu a1, sp, 0x1D0
    jal func_001FA500
    addiu a2, sp, 0x190
    addiu a0, s0, 0x20
    jal func_001FA490
    addiu a1, sp, 0x210
    lui v1, 0x85
    lw v0, 0x2E8(sp)
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0xD0
    sw v1, 0x26C(sp)
    swc1 $f23, 0x10(v0)
    addiu s0, v0, 0x10
    swc1 $f24, 0x14(v0)
    daddu a1, s0, zero
    swc1 $f25, 0x18(v0)
    jal func_001FA1B0
    swc1 $f26, 0x1C(v0)
    addiu a0, sp, 0x110
    jal func_001FA410
    addiu a1, s0, 0x10
    addiu a0, sp, 0x150
    addiu a1, sp, 0x110
    jal func_001FA500
    addiu a2, sp, 0xD0
    addiu a0, s0, 0x20
    jal func_001FA490
    addiu a1, sp, 0x150
    lw v0, 0x2E8(sp)
    addiu a0, sp, 0x2A0
    swc1 $f27, 0x70(v0)
    swc1 $f28, 0x74(v0)
    jal func_002B7FD0
    swc1 $f29, 0x78(v0)
    jal func_002B7FD0
    addiu a0, sp, 0x2A0
    daddu s6, v0, zero
    addiu a0, sp, 0x2E0
    jal func_00235BA0
    daddu a1, zero, zero
    lw v0, 0x2E0(sp)
    daddu a1, s6, zero
    jal func_00235F00
    addiu a0, v0, 0x4
    lw v0, 0x2E0(sp)
    daddu s0, zero, zero
    b L002B7AE8
    swc1 $f30, 0x0(v0)
L002B791C:
    jal func_002B7FD0
    addiu a0, sp, 0x2A0
    jal func_002B7FD0
    addiu a0, sp, 0x2A0
    daddu s2, v0, zero
    jal func_002B7FD0
    addiu a0, sp, 0x2A0
    daddu s3, v0, zero
    sltu a2, zero, s2
    addiu a0, sp, 0x2D8
    jal func_00235610
    daddu a1, s3, zero
    b L002B7A00
    daddu s5, zero, zero
L002B7954:
    sll v1, s5, 6
    addiu a0, sp, 0x2A0
    lw v0, 0x0(v0)
    jal func_002B7FD0
    addu s2, v0, v1
    daddu fp, v0, zero
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f27, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f26, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f25, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f24, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f23, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f22, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f21, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    mov.s $f20, $f0
    jal func_002B8070
    addiu a0, sp, 0x2A0
    sw fp, 0x0(s2)
    addiu s5, s5, 0x1
    swc1 $f27, 0x10(s2)
    swc1 $f26, 0x14(s2)
    swc1 $f25, 0x18(s2)
    swc1 $f24, 0x20(s2)
    swc1 $f23, 0x24(s2)
    swc1 $f22, 0x28(s2)
    swc1 $f21, 0x30(s2)
    swc1 $f20, 0x34(s2)
    swc1 $f0, 0x38(s2)
L002B7A00:
    sltu v0, s5, s3
    bnel v0, zero, L002B7954
    lw v0, 0x2D8(sp)
    lw v1, 0x2E0(sp)
    sll a0, s0, 3
    lw v0, 0x2D8(sp)
    lw v1, 0xC(v1)
    addu s3, v1, a0
    sw v0, 0x0(s3)
    lw s2, 0x2DC(sp)
    lw v0, 0x4(s3)
    beql s2, v0, L002B7A9C
    lw s2, 0x2DC(sp)
    beql s2, zero, L002B7A4C
    lw s5, 0x4(s3)
    ld v0, 0x0(s2)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s2)
    lw s5, 0x4(s3)
L002B7A4C:
    beql s5, zero, L002B7A98
    sw s2, 0x4(s3)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    bnez v0, L002B7A94
    sd v0, 0x0(s5)
    lw t9, 0x10(s5)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s5, zero
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    bnez v0, L002B7A94
    sd v0, 0x8(s5)
    lw t9, 0x10(s5)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s5, zero
L002B7A94:
    sw s2, 0x4(s3)
L002B7A98:
    lw s2, 0x2DC(sp)
L002B7A9C:
    beql s2, zero, L002B7AE8
    addiu s0, s0, 0x1
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002B7AE4
    sd v0, 0x0(s2)
    lw t9, 0x10(s2)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s2, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    bnez v0, L002B7AE4
    sd v0, 0x8(s2)
    lw t9, 0x10(s2)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s2, zero
L002B7AE4:
    addiu s0, s0, 0x1
L002B7AE8:
    sltu v0, s0, s6
    bnez v0, L002B791C
    nop
    lw v1, 0x2E8(sp)
    lw v0, 0x2E0(sp)
    sw v0, 0x4(v1)
    lw v0, 0x8(v1)
    lw s0, 0x2E4(sp)
    beq s0, v0, L002B7B74
    addiu s2, v1, 0x4
    beql s0, zero, L002B7B28
    lw s3, 0x4(s2)
    ld v0, 0x0(s0)
    daddiu v0, v0, 0x1
    sd v0, 0x0(s0)
    lw s3, 0x4(s2)
L002B7B28:
    beql s3, zero, L002B7B74
    sw s0, 0x4(s2)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002B7B70
    sd v0, 0x0(s3)
    lw t9, 0x10(s3)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s3, zero
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    bnez v0, L002B7B70
    sd v0, 0x8(s3)
    lw t9, 0x10(s3)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s3, zero
L002B7B70:
    sw s0, 0x4(s2)
L002B7B74:
    lw v1, 0x14(s1)
    addiu a0, s1, 0x10
    lw v0, 0x18(s1)
    addiu a2, zero, 0x1
    addiu a3, sp, 0x2E8
    sll v1, v1, 3
    jal func_002369C0
    addu a1, v0, v1
    lw s0, 0x2E4(sp)
    beql s0, zero, L002B7BE4
    lw s0, 0x2EC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002B7BE0
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002B7BE0
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002B7BE0:
    lw s0, 0x2EC(sp)
L002B7BE4:
    beql s0, zero, L002B7C30
    addiu s4, s4, 0x1
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002B7C2C
    sd v0, 0x0(s0)
    lw t9, 0x10(s0)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s0, zero
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    bnez v0, L002B7C2C
    sd v0, 0x8(s0)
    lw t9, 0x10(s0)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s0, zero
L002B7C2C:
    addiu s4, s4, 0x1
L002B7C30:
    sltu v0, s4, s7
L002B7C34:
    bnez v0, L002B772C
    nop
L002B7C3C:
    addiu a0, sp, 0x2F0
    jal func_002B7E20
    daddu a1, zero, zero
    addiu a0, sp, 0x2A0
    jal CBinaryStream_Destruct
    addiu a1, zero, -0x1
    ld ra, 0xC0(sp)
    lwc1 $f30, 0x28(sp)
    lq fp, 0xB0(sp)
    lwc1 $f29, 0x24(sp)
    lq s7, 0xA0(sp)
    lwc1 $f28, 0x20(sp)
    lq s6, 0x90(sp)
    lwc1 $f27, 0x1C(sp)
    lq s5, 0x80(sp)
    lwc1 $f26, 0x18(sp)
    lq s4, 0x70(sp)
    lwc1 $f25, 0x14(sp)
    lq s3, 0x60(sp)
    lwc1 $f24, 0x10(sp)
    lq s2, 0x50(sp)
    lwc1 $f23, 0xC(sp)
    lq s1, 0x40(sp)
    lwc1 $f22, 0x8(sp)
    lq s0, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    addiu v0, zero, 0x1
    jr ra
    addiu sp, sp, 0x300
}
#pragma schedule on

