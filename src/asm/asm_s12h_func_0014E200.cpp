/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0011C850(void);
extern "C" void sq_base_register(void);
extern "C" void func_0013EAD0(void);
extern "C" void func_0013EAE0(void);
extern "C" void SQTable_Construct(void);
#pragma schedule off
extern "C" asm void func_0014E200(void) {
    addiu sp, sp, -0x70
    lui v1, 0x100
    sd ra, 0x40(sp)
    ori v1, v1, 0x1
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    lw v0, 0x20(a0)
    daddu s0, a2, zero
    sw zero, 0x5C(sp)
    sltu at, v0, s0
    beqz at, L0014E264
    sw v1, 0x58(sp)
    beql s0, zero, L0014E24C
    addiu s1, zero, 0x4
    daddu s1, s0, zero
L0014E24C:
    lw a0, 0x18(s3)
    sll a1, v0, 3
    jal func_0013EAE0
    sll a2, s1, 3
    sw v0, 0x18(s3)
    sw s1, 0x20(s3)
L0014E264:
    lw v0, 0x1C(s3)
    sltu at, v0, s0
    beql at, zero, L0014E330
    daddu s1, s0, zero
    lw a1, 0x58(sp)
    b L0014E2C8
    lui a0, 0x800
L0014E280:
    sll v1, v1, 3
    addu v1, v0, v1
    beql v1, zero, L0014E2C0
    lw v0, 0x1C(s3)
    lwc1 $f0, 0x5C(sp)
    sw a1, 0x0(v1)
    swc1 $f0, 0x4(v1)
    lw v0, 0x0(v1)
    and v0, v0, a0
    beqz v0, L0014E2BC
    nop
    lw v1, 0x4(v1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014E2BC:
    lw v0, 0x1C(s3)
L0014E2C0:
    addiu v0, v0, 0x1
    sw v0, 0x1C(s3)
L0014E2C8:
    lw v1, 0x1C(s3)
    sltu v0, v1, s0
    bnel v0, zero, L0014E280
    lw v0, 0x18(s3)
    b L0014E348
    lw v1, 0x58(sp)
L0014E2E0:
    sll v1, s1, 3
    addu a0, v0, v1
    beql a0, zero, L0014E330
    addiu s1, s1, 0x1
    lw v1, 0x0(a0)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0014E32C
    nop
    lw v1, 0x4(a0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0014E32C
    sw v0, 0x4(v1)
    lw a0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014E32C:
    addiu s1, s1, 0x1
L0014E330:
    lw v0, 0x1C(s3)
    sltu v0, s1, v0
    bnel v0, zero, L0014E2E0
    lw v0, 0x18(s3)
    sw s0, 0x1C(s3)
    lw v1, 0x58(sp)
L0014E348:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014E380
    addiu v0, zero, 0x4
    lw a0, 0x5C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014E37C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014E37C:
    addiu v0, zero, 0x4
L0014E380:
    sw v0, 0x68(s3)
    sw zero, 0x64(s3)
    lw v1, 0x68(s3)
    sll v0, v1, 1
    addu v0, v0, v1
    sll v0, v0, 2
    addu v0, v0, v1
    jal func_0011C850
    sll a0, v0, 2
    sw v0, 0x60(s3)
    sw zero, 0x34(s3)
    bnez s2, L0014E4B4
    sw zero, 0x30(s3)
    lw s1, 0x80(s3)
    jal func_0013EAD0
    addiu a0, zero, 0x2C
    daddu s0, v0, zero
    beql s0, zero, L0014E3E0
    lui v0, 0xA00
    daddu a1, s1, zero
    daddu a0, s0, zero
    jal SQTable_Construct
    daddu a2, zero, zero
    lui v0, 0xA00
L0014E3E0:
    sw zero, 0x18(s0)
    ori v1, v0, 0x20
    sw s0, 0x54(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0014E408
    sw v1, 0x50(sp)
    lw v0, 0x4(s0)
    addiu v0, v0, 0x1
    sw v0, 0x4(s0)
L0014E408:
    lwc1 $f1, 0x3C(s3)
    lw a0, 0x38(s3)
    lwc1 $f0, 0x54(sp)
    lw v1, 0x50(sp)
    lui v0, 0x800
    swc1 $f1, 0x6C(sp)
    swc1 $f0, 0x3C(s3)
    and v0, v1, v0
    beqz v0, L0014E440
    sw v1, 0x38(s3)
    lw v1, 0x3C(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014E440:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014E478
    lw v1, 0x50(sp)
    lw a0, 0x6C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014E474
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014E474:
    lw v1, 0x50(sp)
L0014E478:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L0014E5FC
    daddu a0, s3, zero
    lw a0, 0x54(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014E5F8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L0014E5F8
    nop
L0014E4B4:
    lwc1 $f1, 0x3C(s3)
    lw a0, 0x38(s3)
    lwc1 $f0, 0x3C(s2)
    lui v0, 0x800
    swc1 $f1, 0x68(sp)
    swc1 $f0, 0x3C(s3)
    lw v1, 0x38(s2)
    and v0, v1, v0
    beqz v0, L0014E4EC
    sw v1, 0x38(s3)
    lw v1, 0x3C(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014E4EC:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014E524
    lwc1 $f1, 0x4C(s3)
    lw a0, 0x68(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014E520
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014E520:
    lwc1 $f1, 0x4C(s3)
L0014E524:
    lw a0, 0x48(s3)
    lwc1 $f0, 0x4C(s2)
    lui v0, 0x800
    swc1 $f1, 0x64(sp)
    swc1 $f0, 0x4C(s3)
    lw v1, 0x48(s2)
    and v0, v1, v0
    beqz v0, L0014E558
    sw v1, 0x48(s3)
    lw v1, 0x4C(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014E558:
    lui v0, 0x800
    and v0, a0, v0
    beql v0, zero, L0014E590
    lwc1 $f1, 0x54(s3)
    lw a0, 0x64(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014E58C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014E58C:
    lwc1 $f1, 0x54(s3)
L0014E590:
    lw a0, 0x50(s3)
    lwc1 $f0, 0x54(s2)
    lui v0, 0x800
    swc1 $f1, 0x60(sp)
    swc1 $f0, 0x54(s3)
    lw v1, 0x50(s2)
    and v0, v1, v0
    beqz v0, L0014E5C4
    sw v1, 0x50(s3)
    lw v1, 0x54(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0014E5C4:
    lui v0, 0x800
    and v0, a0, v0
    beqz v0, L0014E5F8
    nop
    lw a0, 0x60(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0014E5F8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0014E5F8:
    daddu a0, s3, zero
L0014E5FC:
    jal sq_base_register
    nop
    ld ra, 0x40(sp)
    addiu v0, zero, 0x1
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

