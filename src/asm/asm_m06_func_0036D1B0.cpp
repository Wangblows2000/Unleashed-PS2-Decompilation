/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001EE0A0(void);
extern "C" void func_00368270(void);
extern "C" void func_003725C0(void);
extern "C" void func_0041FB30(void);
extern "C" void func_0041FB50(void);
extern "C" void func_0041FDC0(void);
extern "C" void func_00420340(void);
extern "C" void func_00420540(void);
extern "C" void func_00420550(void);
#pragma schedule off
extern "C" asm void func_0036D1B0(void) {
    addiu sp, sp, -0x60
    lui v1, 0x76
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    lw v1, 0x590(v1)
    slt v1, s1, v1
    bnez v1, L0036D330
    daddu s0, a2, zero
    lui v1, 0x76
    lw v1, 0x594(v1)
    slt at, v1, s1
    beql at, zero, L0036D200
    lbu v1, -0x4BB4(gp)
    b L0036D334
    ld ra, 0x30(sp)
    lbu v1, -0x4BB4(gp)
L0036D200:
    bnez v1, L0036D330
    nop
    lw a0, -0x75D4(gp)
    addiu v1, zero, 0x6
    bne a0, v1, L0036D330
    nop
    lui v0, 0x1
    addiu v1, zero, 0x1
    addu v0, s2, v0
    sltiu at, s1, 0xA
    beqz at, L0036D318
    sw v1, -0x5FE8(v0)
    lui v1, 0x7F
    sll v0, s1, 2
    addiu v1, v1, -0x4470
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    jal func_00420340
    nop
    jal func_00420540
    daddu a0, v0, zero
    daddu a0, v0, zero
    daddu a1, s1, zero
    daddu a2, s0, zero
    jal func_0041FDC0
    addiu a3, zero, 0x1
    b L0036D31C
    lw a0, -0x5028(gp)
    jal func_00420340
    nop
    jal func_00420550
    daddu a0, v0, zero
    daddu a0, v0, zero
    andi a1, s0, 0xFFFF
    jal func_0041FB50
    addiu a2, zero, 0x1
    b L0036D318
    nop
    jal func_00420340
    nop
    jal func_00420550
    daddu a0, v0, zero
    daddu a0, v0, zero
    andi a1, s0, 0xFFFF
    jal func_0041FB30
    addiu a2, zero, 0x1
    b L0036D318
    nop
    lui a2, 0x76
    addiu a1, sp, 0x40
    addiu a2, a2, 0xA20
    addiu a0, zero, 0x3
L0036D2D8:
    lw v1, 0x0(a2)
    addiu a0, a0, -0x1
    lw v0, 0x4(a2)
    sw v1, 0x0(a1)
    sw v0, 0x4(a1)
    addiu a2, a2, 0x8
    bgtz a0, L0036D2D8
    addiu a1, a1, 0x8
    andi v0, s0, 0xFFFF
    addiu a2, s1, -0x6
    sll v0, v0, 2
    daddu a0, s2, zero
    addu v0, v0, sp
    lw a1, 0x40(v0)
    jal func_00368270
    addiu a3, zero, 0x1
L0036D318:
    lw a0, -0x5028(gp)
L0036D31C:
    andi a2, s0, 0xFFFF
    jal func_001EE0A0
    daddu a1, s1, zero
    jal func_003725C0
    daddu a0, s2, zero
L0036D330:
    ld ra, 0x30(sp)
L0036D334:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

