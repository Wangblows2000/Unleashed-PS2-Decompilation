/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0010B540(void);
extern "C" void func_001171C0(void);
extern "C" void func_0011AB80(void);
extern "C" void func_0011CBE0(void);
extern "C" void func_0013EAD0(void);
extern "C" void func_001576B0(void);
#pragma schedule off
extern "C" asm void func_0011EF10(void) {
    addiu sp, sp, -0x80
    lui v0, 0x100
    sd ra, 0x40(sp)
    ori v0, v0, 0x1
    sq s3, 0x30(sp)
    addiu a1, sp, 0x7C
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    addiu a2, sp, 0x78
    sq s0, 0x0(sp)
    addiu a3, sp, 0x68
    sw v0, 0x68(sp)
    jal func_0011CBE0
    sw zero, 0x6C(sp)
    addiu v1, zero, -0x1
    bnel v0, v1, L0011EFA0
    lw v1, 0x7C(sp)
    lw v1, 0x68(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011F2D8
    addiu v0, zero, -0x1
    lw v1, 0x6C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011EF94
    sw v0, 0x4(v1)
    lw a0, 0x6C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011EF94:
    addiu v0, zero, -0x1
    b L0011F2D8
    nop
L0011EFA0:
    bgezl v1, L0011EFBC
    lw v1, 0x78(sp)
    lw v0, 0x6C(sp)
    lw v0, 0x1C(v0)
    addu v0, v1, v0
    sw v0, 0x7C(sp)
    lw v1, 0x78(sp)
L0011EFBC:
    bgezl v1, L0011EFE0
    dsll32 v0, v1, 0
    lw v0, 0x6C(sp)
    lw v0, 0x1C(v0)
    addu v0, v1, v0
    dsll32 v1, v0, 0
    sw v0, 0x78(sp)
    dsra32 v1, v1, 0
    dsll32 v0, v1, 0
L0011EFE0:
    lw v1, 0x7C(sp)
    dsra32 v0, v0, 0
    slt at, v0, v1
    beql at, zero, L0011F050
    lw s2, 0x80(s3)
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_0011AB80
    addiu a1, a1, -0x4F88
    lw v1, 0x68(sp)
    daddu s0, v0, zero
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011F2D8
    daddu v0, s0, zero
    lw v1, 0x6C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011F044
    sw v0, 0x4(v1)
    lw a0, 0x6C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011F044:
    daddu v0, s0, zero
    b L0011F2D8
    nop
L0011F050:
    subu s1, v0, v1
    jal func_0013EAD0
    addiu a0, zero, 0x24
    daddu s0, v0, zero
    addiu a0, zero, 0x24
    jal func_0010B540
    daddu a1, s0, zero
    beql v0, zero, L0011F088
    lui v0, 0x100
    daddu a0, v0, zero
    daddu a1, s2, zero
    jal func_001171C0
    daddu a2, s1, zero
    lui v0, 0x100
L0011F088:
    lw s1, 0x7C(sp)
    ori v0, v0, 0x1
    sw zero, 0x64(sp)
    daddu s2, zero, zero
    b L0011F1E4
    sw v0, 0x60(sp)
L0011F0A0:
    bltz s1, L0011F14C
    lw v1, 0x6C(sp)
    lw v0, 0x1C(v1)
    slt at, s1, v0
    beql at, zero, L0011F150
    daddu v1, s2, zero
    lw v1, 0x18(v1)
    sll a0, s1, 3
    lui v0, 0x801
    addu a0, v1, a0
    lw v1, 0x0(a0)
    beql v1, v0, L0011F0DC
    lw v0, 0x4(a0)
    b L0011F0E4
    lwc1 $f0, 0x4(a0)
L0011F0DC:
    addiu a0, v0, 0xC
    lwc1 $f0, 0x4(a0)
L0011F0E4:
    lw a1, 0x60(sp)
    lw v0, 0x64(sp)
    lui v1, 0x800
    lw a0, 0x0(a0)
    swc1 $f0, 0x64(sp)
    and v1, a0, v1
    beqz v1, L0011F114
    sw a0, 0x60(sp)
    lw a0, 0x64(sp)
    lw v1, 0x4(a0)
    addiu v1, v1, 0x1
    sw v1, 0x4(a0)
L0011F114:
    lui v1, 0x800
    and v1, a1, v1
    beqz v1, L0011F14C
    nop
    dsll32 a0, v0, 0
    dsra32 a0, a0, 0
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011F14C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011F14C:
    daddu v1, s2, zero
L0011F150:
    bltz v1, L0011F1E0
    addiu s2, s2, 0x1
    lw v0, 0x1C(s0)
    slt at, v1, v0
    beql at, zero, L0011F1E4
    addiu s1, s1, 0x1
    lw a0, 0x18(s0)
    sll a1, v1, 3
    lwc1 $f0, 0x64(sp)
    lw v1, 0x60(sp)
    lui v0, 0x800
    addu a1, a0, a1
    lwc1 $f1, 0x4(a1)
    lw a0, 0x0(a1)
    and v0, v1, v0
    swc1 $f0, 0x4(a1)
    swc1 $f1, 0x70(sp)
    beqz v0, L0011F1AC
    sw v1, 0x0(a1)
    lw v1, 0x4(a1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0011F1AC:
    lui v0, 0x800
    and v0, a0, v0
    beqz v0, L0011F1E0
    nop
    lw a0, 0x70(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011F1E0
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011F1E0:
    addiu s1, s1, 0x1
L0011F1E4:
    lw v0, 0x78(sp)
    slt v0, s1, v0
    bnez v0, L0011F0A0
    nop
    lui v0, 0x800
    sw s0, 0x5C(sp)
    ori v1, v0, 0x40
    and v0, v1, v0
    beqz v0, L0011F218
    sw v1, 0x58(sp)
    lw v0, 0x4(s0)
    addiu v0, v0, 0x1
    sw v0, 0x4(s0)
L0011F218:
    daddu a0, s3, zero
    jal func_001576B0
    addiu a1, sp, 0x58
    lw v1, 0x58(sp)
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011F264
    lw v1, 0x60(sp)
    lw v1, 0x5C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011F260
    sw v0, 0x4(v1)
    lw a0, 0x5C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011F260:
    lw v1, 0x60(sp)
L0011F264:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011F29C
    lw v1, 0x68(sp)
    lw a0, 0x64(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0011F298
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011F298:
    lw v1, 0x68(sp)
L0011F29C:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0011F2D8
    addiu v0, zero, 0x1
    lw v1, 0x6C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0011F2D4
    sw v0, 0x4(v1)
    lw a0, 0x6C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0011F2D4:
    addiu v0, zero, 0x1
L0011F2D8:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

