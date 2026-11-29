/* ASM FALLBACK: library code with pipeline nops not emitted by mwccps2 3.0.1 -O4,s game settings */
#include "common.h"
extern "C" void func_00539C80(void);
extern "C" void func_00539ED0(void);
extern "C" void func_0053A0D0(void);
extern "C" void func_0053A170(void);
extern "C" void func_0053A7F0(void);
extern "C" void func_0053B000(void);
extern "C" void func_0053B4D0(void);
#pragma schedule off
extern "C" asm void func_0053A390(void) {
    addiu sp, sp, -0x380
    sd ra, 0x60(sp)
    addiu a3, sp, 0xC0
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a2, zero
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    addiu t0, s4, 0x20
    sq s0, 0x0(sp)
    addiu a2, zero, 0x15
    lw v0, 0x0(a1)
    sw v0, 0x80(sp)
    lw v0, 0x4(a1)
    sw v0, 0x84(sp)
    lw v0, 0x8(a1)
    sw v0, 0x88(sp)
    lw v0, 0xC(a1)
    sw v0, 0x8C(sp)
    lw v0, 0x10(a1)
    sw v0, 0x90(sp)
    lwc1 $f0, 0x14(a1)
    swc1 $f0, 0x94(sp)
    lw v0, 0x0(a0)
    sw v0, 0xA0(sp)
    lw v0, 0x4(a0)
    sw v0, 0xA4(sp)
    lw v0, 0x8(a0)
    sw v0, 0xA8(sp)
    lw v0, 0xC(a0)
    sw v0, 0xAC(sp)
    lw v0, 0x10(a0)
    sw v0, 0xB0(sp)
    lw v0, 0x14(a0)
    sw v0, 0xB4(sp)
    lw v0, 0x18(a0)
    sw v0, 0xB8(sp)
    lw v0, 0x1C(a0)
    sw v0, 0xBC(sp)
L0053A438:
    lq v1, 0x0(t0)
    addiu a2, a2, -0x1
    lq v0, 0x10(t0)
    sq v1, 0x0(a3)
    addiu t0, t0, 0x20
    sq v0, 0x10(a3)
    bgtz a2, L0053A438
    addiu a3, a3, 0x20
    lw v0, 0x88(sp)
    beql v0, zero, L0053A46C
    daddu v0, zero, zero
    lbu v0, 0x0(v0)
    andi v0, v0, 0x1F
L0053A46C:
    andi v0, v0, 0xFF
L0053A470:
    andi v0, v0, 0xFF
    sltiu at, v0, 0x10
    beqz at, L0053A638
    nop
    lui v1, 0x81
    sll v0, v0, 2
    addiu v1, v1, 0x7F50
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    nop
    lw a3, 0x88(sp)
    lbu v0, 0x2(a3)
    addiu a0, a3, 0x5
    lbu v1, 0x3(a3)
    lbu a1, 0x1(a3)
    sll a2, v0, 8
    lbu v0, 0x4(a3)
    sll v1, v1, 16
    or a1, a1, a2
    or v1, v1, a1
    sll v0, v0, 24
    or v0, v0, v1
    beqz v0, L0053A4E0
    sw v0, 0x370(sp)
    b L0053A4E8
    sw v0, 0x370(sp)
L0053A4E0:
    daddu v0, zero, zero
    sw v0, 0x370(sp)
L0053A4E8:
    jal func_0053A0D0
    addiu a1, sp, 0x374
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0x378
    lw a0, 0x0(s4)
    lw a1, 0x370(sp)
    jal func_00539C80
    daddu a2, s5, zero
    bnez v0, L0053A660
    nop
    b L0053A64C
    addiu a0, sp, 0x80
    nop
    lw v0, 0x88(sp)
    addiu a1, sp, 0x70
    jal func_0053A0D0
    addiu a0, v0, 0x1
    daddu a0, v0, zero
    jal func_0053A0D0
    addiu a1, sp, 0x74
    daddu a0, v0, zero
    jal func_0053A170
    addiu a1, sp, 0x78
    sw v0, 0x7C(sp)
    daddu s1, v0, zero
    lw v0, 0x70(sp)
    lw s2, 0x0(s4)
    beqz v0, L0053A5C8
    daddu s0, zero, zero
L0053A560:
    lbu v0, 0x1(s1)
    lbu v1, 0x2(s1)
    daddu a0, s2, zero
    lbu a1, 0x0(s1)
    addiu a2, sp, 0x368
    sll a3, v0, 8
    lbu v0, 0x3(s1)
    sll v1, v1, 16
    or a1, a1, a3
    or v1, v1, a1
    sll v0, v0, 24
    jal func_00539C80
    or a1, v0, v1
    sltu v0, zero, v0
    xori v0, v0, 0x1
    bnez v0, L0053A5B0
    nop
    b L0053A5D0
    addiu v0, zero, 0x1
    nop
L0053A5B0:
    lw v0, 0x70(sp)
    addiu s0, s0, 0x1
    sltu v0, s0, v0
    bnez v0, L0053A560
    addiu s1, s1, 0x4
    nop
L0053A5C8:
    daddu v0, zero, zero
    nop
L0053A5D0:
    bnez v0, L0053A648
    nop
    lw s0, 0x88(sp)
    daddu a0, s4, zero
    daddu a1, s3, zero
    jal func_0053A7F0
    daddu a2, s0, zero
    lw a2, 0x18(s4)
    daddu a0, s4, zero
    lw v1, 0x78(sp)
    daddu a1, s3, zero
    lw v0, 0x4(s4)
    addu v1, a2, v1
    sw v0, 0x0(v1)
    lw v0, 0x0(s4)
    sw v0, 0x4(v1)
    lw v0, 0x8(s4)
    sw v0, 0x8(v1)
    sw s0, 0x14(v1)
    lw v1, 0x0(s3)
    lw v0, 0x74(sp)
    jal func_0053B4D0
    addu a2, v1, v0
    b L0053A648
    nop
    nop
L0053A638:
    jal func_00539ED0
    nop
    b L0053A660
    nop
L0053A648:
    addiu a0, sp, 0x80
L0053A64C:
    jal func_0053B000
    nop
    b L0053A470
    andi v0, v0, 0xFF
    nop
L0053A660:
    lw v0, 0x88(sp)
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x380
}
#pragma schedule on

