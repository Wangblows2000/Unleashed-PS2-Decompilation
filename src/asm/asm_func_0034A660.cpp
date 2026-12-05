/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000D6BF0(void);
extern "C" void func_0067B560(void);
extern "C" void func_0067D008(void);
#pragma schedule off
extern "C" asm void func_0034A660(void) {
    addiu sp, sp, -0x1C0
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a0, 0x180(sp)
    sw a1, 0x190(sp)
    sw a2, 0x1A0(sp)
    sw a3, 0x1B0(sp)
    lw s3, 0x1A0(sp)
    beqz s3, L0034AE38
    nop
    lw s6, 0x180(sp)
    sw s6, 0x110(sp)
    lui v1, 0xCCC
    ori v1, v1, 0xCCCC
    sw v1, 0x10C(sp)
    lw v1, 0x10C(sp)
    sw v1, 0x108(sp)
    lw v1, 0x108(sp)
    sw v1, 0x104(sp)
    lw v1, 0x104(sp)
    sw v1, 0x17C(sp)
    lw a0, 0x1A0(sp)
    lw v1, 0x17C(sp)
    sltu at, v1, a0
    bnez at, L0034A708
    nop
    lw v1, 0x180(sp)
    lw a1, 0x4(v1)
    lw a0, 0x17C(sp)
    lw v1, 0x1A0(sp)
    subu v1, a0, v1
    sltu at, v1, a1
    beqz at, L0034A734
    nop
L0034A708:
    lui v0, 0x78
    lw v1, -0x8A0(v0)
    lw a0, 0xC(v1)
    lui a1, 0x7D
    addiu a1, a1, 0x5840
    jal func_0067D008
    nop
    daddu v1, v0, zero
    jal func_0067B560
    nop
    daddu v1, v0, zero
L0034A734:
    lw v1, 0x180(sp)
    sw v1, 0x100(sp)
    lw v1, 0x100(sp)
    lw a0, 0x0(v1)
    sw a0, 0xFC(sp)
    lw v1, 0x180(sp)
    lw a0, 0x4(v1)
    lw v1, 0x1A0(sp)
    addu a0, a0, v1
    lw v1, 0xFC(sp)
    sltu at, v1, a0
    bnez at, L0034AA94
    nop
    lw a0, 0x180(sp)
    addiu v1, a0, 0x8
    sw v1, 0xF8(sp)
    lw v1, 0x180(sp)
    lw a0, 0x4(v1)
    sll v1, a0, 2
    addu v1, v1, a0
    sll a0, v1, 2
    lw v1, 0xF8(sp)
    lw v1, 0x0(v1)
    addu v1, v1, a0
    sw v1, 0xF4(sp)
    lw s2, 0xF4(sp)
    lw v1, 0x190(sp)
    subu a0, s2, v1
    addiu v1, zero, 0x14
    div a0, v1
    mflo v1
    sw v1, 0x178(sp)
    lw s0, 0x1B0(sp)
    lw a0, 0x1A0(sp)
    lw v1, 0x178(sp)
    sltu at, v1, a0
    beqz at, L0034A8CC
    nop
    daddu fp, s2, zero
    b L0034A834
    nop
L0034A7D8:
    sw fp, 0xF0(sp)
    lw v1, 0xF0(sp)
    sw v1, 0x160(sp)
    beqz v1, L0034A814
    nop
    lw a2, 0x1B0(sp)
    lw a1, 0x160(sp)
    addiu a0, zero, 0x5
L0034A7F8:
    lw v1, 0x0(a2)
    addiu a2, a2, 0x4
    addiu a0, a0, -0x1
    sw v1, 0x0(a1)
    addiu a1, a1, 0x4
    bgtz a0, L0034A7F8
    nop
L0034A814:
    addiu fp, fp, 0x14
    lw v1, 0x1A0(sp)
    addiu v1, v1, -0x1
    sw v1, 0x1A0(sp)
    lw a0, 0x180(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x4(a0)
L0034A834:
    lw a0, 0x1A0(sp)
    lw v1, 0x178(sp)
    sltu at, v1, a0
    bnez at, L0034A7D8
    nop
    lw v1, 0x190(sp)
    sw v1, 0x174(sp)
    b L0034A8B4
    nop
L0034A858:
    sw fp, 0xEC(sp)
    lw v1, 0xEC(sp)
    sw v1, 0x15C(sp)
    beqz v1, L0034A894
    nop
    lw a2, 0x174(sp)
    lw a1, 0x15C(sp)
    addiu a0, zero, 0x5
L0034A878:
    lw v1, 0x0(a2)
    addiu a2, a2, 0x4
    addiu a0, a0, -0x1
    sw v1, 0x0(a1)
    addiu a1, a1, 0x4
    bgtz a0, L0034A878
    nop
L0034A894:
    lw v1, 0x174(sp)
    addiu v1, v1, 0x14
    sw v1, 0x174(sp)
    addiu fp, fp, 0x14
    lw a0, 0x180(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x4(a0)
L0034A8B4:
    lw v1, 0x174(sp)
    sltu v1, v1, s2
    bnez v1, L0034A858
    nop
    b L0034AA34
    nop
L0034A8CC:
    lw a0, 0x1A0(sp)
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 2
    subu v1, s2, v1
    sw v1, 0x170(sp)
    sw s2, 0x16C(sp)
    b L0034A958
    nop
L0034A8F0:
    lw v1, 0x16C(sp)
    sw v1, 0xE8(sp)
    lw v1, 0xE8(sp)
    sw v1, 0x158(sp)
    beqz v1, L0034A930
    nop
    lw a2, 0x170(sp)
    lw a1, 0x158(sp)
    addiu a0, zero, 0x5
L0034A914:
    lw v1, 0x0(a2)
    addiu a2, a2, 0x4
    addiu a0, a0, -0x1
    sw v1, 0x0(a1)
    addiu a1, a1, 0x4
    bgtz a0, L0034A914
    nop
L0034A930:
    lw v1, 0x170(sp)
    addiu v1, v1, 0x14
    sw v1, 0x170(sp)
    lw v1, 0x16C(sp)
    addiu v1, v1, 0x14
    sw v1, 0x16C(sp)
    lw a0, 0x180(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x4(a0)
L0034A958:
    lw v1, 0x170(sp)
    sltu v1, v1, s2
    bnez v1, L0034A8F0
    nop
    lw a0, 0x178(sp)
    lw v1, 0x1A0(sp)
    subu a0, a0, v1
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 2
    subu v1, s2, v1
    sltu at, s0, v1
    bnez at, L0034A9B0
    nop
    sltu at, s0, s2
    beqz at, L0034A9B0
    nop
    lw a0, 0x1A0(sp)
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu s0, s0, v1
L0034A9B0:
    sw s2, 0x134(sp)
    lw a0, 0x178(sp)
    lw v1, 0x1A0(sp)
    subu a0, a0, v1
    sll v1, a0, 2
    addu v1, v1, a0
    sll a0, v1, 2
    lw v1, 0x190(sp)
    addu v1, v1, a0
    sw v1, 0x138(sp)
    b L0034AA20
    nop
L0034A9E0:
    lw v1, 0x138(sp)
    addiu s4, v1, -0x14
    sw s4, 0x138(sp)
    lw v1, 0x134(sp)
    addiu s5, v1, -0x14
    sw s5, 0x134(sp)
    lw v1, 0x0(s4)
    sw v1, 0x0(s5)
    lw v1, 0x4(s4)
    sw v1, 0x4(s5)
    lw v1, 0x8(s4)
    sw v1, 0x8(s5)
    lwc1 $f0, 0xC(s4)
    swc1 $f0, 0xC(s5)
    lw v1, 0x10(s4)
    sw v1, 0x10(s5)
L0034AA20:
    lw a0, 0x138(sp)
    lw v1, 0x190(sp)
    sltu at, v1, a0
    bnez at, L0034A9E0
    nop
L0034AA34:
    lw v1, 0x1A0(sp)
    sw v1, 0x130(sp)
    lw s1, 0x190(sp)
    b L0034AA80
    nop
L0034AA48:
    lw v1, 0x0(s0)
    sw v1, 0x0(s1)
    lw v1, 0x4(s0)
    sw v1, 0x4(s1)
    lw v1, 0x8(s0)
    sw v1, 0x8(s1)
    lwc1 $f0, 0xC(s0)
    swc1 $f0, 0xC(s1)
    lw v1, 0x10(s0)
    sw v1, 0x10(s1)
    addiu s1, s1, 0x14
    lw v1, 0x130(sp)
    addiu v1, v1, -0x1
    sw v1, 0x130(sp)
L0034AA80:
    lw v1, 0x130(sp)
    bnez v1, L0034AA48
    nop
    b L0034AE38
    nop
L0034AA94:
    lw v0, 0x180(sp)
    sw v0, 0xE4(sp)
    lw v0, 0xE4(sp)
    sw v0, 0x154(sp)
    sw zero, 0xA8(sp)
    sw zero, 0xAC(sp)
    sw zero, 0xB0(sp)
    lw v0, 0x180(sp)
    lw v1, 0x4(v0)
    lw v0, 0x1A0(sp)
    addu v0, v1, v0
    sw v0, 0x168(sp)
    lw v0, 0x180(sp)
    sw v0, 0xE0(sp)
    lw v0, 0xE0(sp)
    lw v0, 0x0(v0)
    beqz v0, L0034AAF8
    nop
    lw v0, 0x180(sp)
    sw v0, 0xDC(sp)
    lw v0, 0xDC(sp)
    lw v0, 0x0(v0)
    sw v0, 0xD8(sp)
    b L0034AB00
    nop
L0034AAF8:
    addiu v0, zero, 0x1
    sw v0, 0xD8(sp)
L0034AB00:
    lw s7, 0xD8(sp)
    b L0034AB34
    nop
L0034AB0C:
    lw v1, 0x17C(sp)
    addiu v0, zero, 0x2
    srl v0, v1, 1
    sltu at, s7, v0
    beqz at, L0034AB30
    nop
    sll s7, s7, 1
    b L0034AB34
    nop
L0034AB30:
    lw s7, 0x17C(sp)
L0034AB34:
    lw v0, 0x168(sp)
    sltu at, s7, v0
    bnez at, L0034AB0C
    nop
    addiu v0, sp, 0xA8
    sw v0, 0x150(sp)
    sll v0, s7, 2
    addu v0, v0, s7
    sll a0, v0, 2
    jal func_000D6BD0
    nop
    sw v0, 0x148(sp)
    lw v1, 0x148(sp)
    bnez v1, L0034AB94
    nop
    lui v0, 0x78
    lw v0, -0x8A0(v0)
    lw a0, 0xC(v0)
    lui a1, 0x7D
    addiu a1, a1, 0x58A0
    jal func_0067D008
    nop
    jal func_0067B560
    nop
L0034AB94:
    lw v1, 0x148(sp)
    sw v1, 0x14C(sp)
    lw v1, 0x14C(sp)
    sw v1, 0xB0(sp)
    addiu v1, sp, 0xA8
    sw v1, 0xD4(sp)
    lw v1, 0xD4(sp)
    sw s7, 0x0(v1)
    lw s6, 0xB0(sp)
    lw v1, 0x180(sp)
    addiu v1, v1, 0x8
    sw v1, 0xD0(sp)
    lw v1, 0xD0(sp)
    lw v1, 0x0(v1)
    sw v1, 0xCC(sp)
    lw s3, 0xCC(sp)
    lw v1, 0x180(sp)
    addiu v1, v1, 0x8
    sw v1, 0xC8(sp)
    lw v1, 0x180(sp)
    lw a0, 0x4(v1)
    sll v1, a0, 2
    addu v1, v1, a0
    sll a0, v1, 2
    lw v1, 0xC8(sp)
    lw v1, 0x0(v1)
    addu v1, v1, a0
    sw v1, 0xC4(sp)
    lw v1, 0xC4(sp)
    sw v1, 0x164(sp)
    b L0034AC64
    nop
L0034AC14:
    sw s6, 0xC0(sp)
    lw v1, 0xC0(sp)
    sw v1, 0x144(sp)
    beqz v1, L0034AC50
    nop
    lw a1, 0x144(sp)
    addiu a0, zero, 0x5
    daddu a2, s3, zero
L0034AC34:
    lw v1, 0x0(a2)
    addiu a2, a2, 0x4
    addiu a0, a0, -0x1
    sw v1, 0x0(a1)
    addiu a1, a1, 0x4
    bgtz a0, L0034AC34
    nop
L0034AC50:
    addiu s3, s3, 0x14
    addiu s6, s6, 0x14
    lw v1, 0xAC(sp)
    addiu v1, v1, 0x1
    sw v1, 0xAC(sp)
L0034AC64:
    lw v1, 0x190(sp)
    sltu v1, s3, v1
    bnez v1, L0034AC14
    nop
    b L0034ACD4
    nop
L0034AC7C:
    sw s6, 0xBC(sp)
    lw v1, 0xBC(sp)
    sw v1, 0x140(sp)
    beqz v1, L0034ACB8
    nop
    lw a2, 0x1B0(sp)
    lw a1, 0x140(sp)
    addiu a0, zero, 0x5
L0034AC9C:
    lw v1, 0x0(a2)
    addiu a2, a2, 0x4
    addiu a0, a0, -0x1
    sw v1, 0x0(a1)
    addiu a1, a1, 0x4
    bgtz a0, L0034AC9C
    nop
L0034ACB8:
    addiu s6, s6, 0x14
    lw v1, 0x1A0(sp)
    addiu v1, v1, -0x1
    sw v1, 0x1A0(sp)
    lw v1, 0xAC(sp)
    addiu v1, v1, 0x1
    sw v1, 0xAC(sp)
L0034ACD4:
    lw v1, 0x1A0(sp)
    bnez v1, L0034AC7C
    nop
    b L0034AD38
    nop
L0034ACE8:
    sw s6, 0xB8(sp)
    lw v1, 0xB8(sp)
    sw v1, 0x13C(sp)
    beqz v1, L0034AD24
    nop
    lw a1, 0x13C(sp)
    addiu a0, zero, 0x5
    daddu a2, s3, zero
L0034AD08:
    lw v1, 0x0(a2)
    addiu a2, a2, 0x4
    addiu a0, a0, -0x1
    sw v1, 0x0(a1)
    addiu a1, a1, 0x4
    bgtz a0, L0034AD08
    nop
L0034AD24:
    addiu s3, s3, 0x14
    addiu s6, s6, 0x14
    lw v1, 0xAC(sp)
    addiu v1, v1, 0x1
    sw v1, 0xAC(sp)
L0034AD38:
    lw v1, 0x164(sp)
    sltu v1, s3, v1
    bnez v1, L0034ACE8
    nop
    addiu v1, sp, 0xA8
    lw a0, 0x180(sp)
    beq v1, a0, L0034ADB8
    nop
    lw v1, 0xA8(sp)
    sw v1, 0x114(sp)
    lw v1, 0x180(sp)
    lw a1, 0x0(v1)
    sw a1, 0xA8(sp)
    lw a0, 0x114(sp)
    lw v1, 0x180(sp)
    sw a0, 0x0(v1)
    lw v1, 0xB0(sp)
    sw v1, 0x120(sp)
    lw v1, 0x180(sp)
    lw a0, 0x8(v1)
    sw a0, 0xB0(sp)
    lw a1, 0x120(sp)
    lw v1, 0x180(sp)
    sw a1, 0x8(v1)
    lw v1, 0xAC(sp)
    sw v1, 0x11C(sp)
    lw v1, 0x180(sp)
    lw v1, 0x4(v1)
    sw v1, 0xAC(sp)
    lw a0, 0x11C(sp)
    lw v1, 0x180(sp)
    sw a0, 0x4(v1)
L0034ADB8:
    lw a0, 0xB0(sp)
    sw a0, 0x12C(sp)
    lw v1, 0xAC(sp)
    sll a0, v1, 2
    addu v1, a0, v1
    sll a0, v1, 2
    lw v1, 0x12C(sp)
    addu v1, v1, a0
    sw v1, 0x128(sp)
    b L0034ADF8
    nop
L0034ADE4:
    lw a0, 0x128(sp)
    addiu v1, a0, -0x14
    sw v1, 0x128(sp)
    sw v1, 0x118(sp)
    lw v1, 0x118(sp)
L0034ADF8:
    lw a0, 0x128(sp)
    lw v1, 0x12C(sp)
    sltu at, v1, a0
    bnez at, L0034ADE4
    nop
    sw zero, 0xAC(sp)
    lw v1, 0xB0(sp)
    beqz v1, L0034AE38
    nop
    lw v1, 0xB0(sp)
    sw v1, 0x124(sp)
    lw s2, 0x124(sp)
    daddu a0, s2, zero
    jal func_000D6BF0
    nop
    daddu v1, v0, zero
L0034AE38:
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    addiu sp, sp, 0x1C0
    jr ra
    nop
}
#pragma schedule on

