/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00552A30(void);
extern "C" void hkIArchive_Construct(void);
extern "C" void hkBaseObject_Construct34(void);
extern "C" void func_00555230(void);
extern "C" void hkpExtendedMeshShape_Construct(void);
extern "C" void hkpMoppBvTreeShape_Construct(void);
extern "C" void func_00593080(void);
extern "C" void func_00594300(void);
extern "C" void func_00649D50(void);
#pragma schedule off
extern "C" asm void func_0022A4E0(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    lw a0, -0x5018(gp)
    daddu s0, a2, zero
    addiu a1, zero, 0xC0
    addiu a2, zero, 0x26
    jal func_00552A30
    sw zero, 0xCC(sp)
    addiu v1, zero, 0xC0
    daddu a0, v0, zero
    beqz a0, L0022A538
    sh v1, 0x4(v0)
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal hkpExtendedMeshShape_Construct
    addiu a1, zero, 0xC
    daddu a0, v0, zero
L0022A538:
    addiu v1, zero, 0x1
    sb zero, 0x80(sp)
    sb v1, 0x81(sp)
    addiu a1, sp, 0x80
    sh zero, 0x88(sp)
    sh zero, 0x82(sp)
    sh v1, 0x8A(sp)
    sw zero, 0x8C(sp)
    sw zero, 0x84(sp)
    sb zero, 0xB9(sp)
    sw zero, 0xAC(sp)
    sw zero, 0xA8(sp)
    sw zero, 0xA4(sp)
    sw zero, 0xA0(sp)
    lw v0, 0x4(s2)
    sw v0, 0x94(sp)
    lw v0, 0x8(s2)
    sw v0, 0x98(sp)
    lw v0, 0x0(s2)
    sw v0, 0x9C(sp)
    lw v0, 0xC(s2)
    sw v0, 0x90(sp)
    lw v0, 0x10(s2)
    sw v0, 0xB0(sp)
    lw v0, 0x14(s2)
    sw v0, 0xB4(sp)
    sb v1, 0xB8(sp)
    lw t9, 0x0(a0)
    lw t9, 0x58(t9)
    jalr ra, t9
    sw a0, 0xC8(sp)
    lwc1 $f0, -0x7AE0(gp)
    lw v0, 0xC8(sp)
    beqz s1, L0022A664
    swc1 $f0, 0xB0(v0)
    dsll32 a3, zero, 24
    daddu a1, s1, zero
    daddu a2, s0, zero
    addiu a0, sp, 0x70
    jal hkIArchive_Construct
    dsra32 a3, a3, 24
    addiu a0, sp, 0xC0
    jal func_00555230
    addiu a1, sp, 0x70
    addiu v0, sp, 0xC0
    lb v0, 0x0(v0)
    beql v0, zero, L0022A654
    addiu a0, sp, 0x70
    jal func_00649D50
    addiu a0, sp, 0x70
    lw a0, 0xCC(sp)
    beqz a0, L0022A64C
    daddu s0, v0, zero
    lhu v0, 0x4(a0)
    beqz v0, L0022A64C
    nop
    lh v0, 0x6(a0)
    addiu v0, v0, -0x1
    sh v0, 0x6(a0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L0022A64C
    nop
    beqz a0, L0022A64C
    nop
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0022A64C:
    sw s0, 0xCC(sp)
    addiu a0, sp, 0x70
L0022A654:
    jal hkBaseObject_Construct34
    addiu a1, zero, -0x1
    b L0022A6DC
    lw a0, -0x5018(gp)
L0022A664:
    jal func_00593080
    addiu a0, sp, 0x40
    lw a0, 0xC8(sp)
    beql a0, zero, L0022A680
    addiu a1, sp, 0x40
    addiu a0, a0, 0x10
    addiu a1, sp, 0x40
L0022A680:
    jal func_00594300
    daddu a2, zero, zero
    lw a0, 0xCC(sp)
    beqz a0, L0022A6D4
    daddu s0, v0, zero
    lhu v0, 0x4(a0)
    beqz v0, L0022A6D4
    nop
    lh v0, 0x6(a0)
    addiu v0, v0, -0x1
    sh v0, 0x6(a0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L0022A6D4
    nop
    beqz a0, L0022A6D4
    nop
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0022A6D4:
    sw s0, 0xCC(sp)
    lw a0, -0x5018(gp)
L0022A6DC:
    addiu a1, zero, 0x40
    jal func_00552A30
    addiu a2, zero, 0x26
    addiu v1, zero, 0x40
    daddu a0, v0, zero
    beqz a0, L0022A708
    sh v1, 0x4(v0)
    lw a2, 0xCC(sp)
    jal hkpMoppBvTreeShape_Construct
    lw a1, 0xC8(sp)
    daddu a0, v0, zero
L0022A708:
    daddu s0, a0, zero
    lw a0, 0xC8(sp)
    beql a0, zero, L0022A760
    lw a0, 0xCC(sp)
    lhu v0, 0x4(a0)
    beql v0, zero, L0022A75C
    sw zero, 0xC8(sp)
    lh v0, 0x6(a0)
    addiu v0, v0, -0x1
    sh v0, 0x6(a0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L0022A758
    nop
    beqz a0, L0022A758
    nop
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0022A758:
    sw zero, 0xC8(sp)
L0022A75C:
    lw a0, 0xCC(sp)
L0022A760:
    beql a0, zero, L0022A7B0
    daddu v0, s0, zero
    lhu v0, 0x4(a0)
    beql v0, zero, L0022A7AC
    sw zero, 0xCC(sp)
    lh v0, 0x6(a0)
    addiu v0, v0, -0x1
    sh v0, 0x6(a0)
    dsll32 v0, v0, 16
    dsra32 v0, v0, 16
    bnez v0, L0022A7A8
    nop
    beqz a0, L0022A7A8
    nop
    lw t9, 0x0(a0)
    lw t9, 0x8(t9)
    jalr ra, t9
    addiu a1, zero, 0x1
L0022A7A8:
    sw zero, 0xCC(sp)
L0022A7AC:
    daddu v0, s0, zero
L0022A7B0:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

