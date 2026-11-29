/* ASM FALLBACK: C attempts did not reproduce the original register allocation */
#include "common.h"
#pragma schedule off
extern "C" asm void func_0029E6D0(void) {
    beqz a0, L0029E7FC
    nop
    sw zero, 0x0(a0)
    lui v1, 0x4649
    lw a2, 0x0(a1)
    ori v1, v1, 0x534E
    bne a2, v1, L0029E7FC
    nop
    lw t0, 0x14(a1)
    lui v1, 0x2345
    lw a2, 0xC(a1)
    ori v1, v1, 0x6789
    lw a3, 0x8(a1)
    addu t3, a1, t0
    lw t0, 0xC(t3)
    addu a2, a1, a2
    beq t0, v1, L0029E764
    daddu a1, a2, zero
    lw t2, 0x8(t3)
    addiu t4, t3, 0x10
    daddu t5, zero, zero
    b L0029E74C
    addiu t1, zero, -0x4
    lw v1, 0x0(t4)
L0029E730:
    addiu t5, t5, 0x1
    and v1, v1, t1
    addiu t4, t4, 0x4
    addu t0, a2, v1
    lw v1, 0x0(t0)
    addu v1, v1, a2
    sw v1, 0x0(t0)
L0029E74C:
    slt v1, t5, t2
    bnel v1, zero, L0029E730
    lw v1, 0x0(t4)
    lui v1, 0x2345
    ori v1, v1, 0x6789
    sw v1, 0xC(t3)
L0029E764:
    lui v1, 0x414D
    lui t1, 0x444E
    daddu t0, zero, zero
    ori v1, v1, 0x534E
    ori t7, t1, 0x454E
    lui t5, 0xFF00
    b L0029E7F0
    lui t4, 0xFF
    lw t1, 0x0(a1)
L0029E788:
    bne t1, v1, L0029E7AC
    nop
    beqz a0, L0029E7FC
    nop
    lw v1, 0x8(a1)
    addu v1, a2, v1
    sw v1, 0x0(a0)
    b L0029E7FC
    nop
L0029E7AC:
    beq t1, t7, L0029E7FC
    nop
    lw t6, 0x4(a1)
    addiu t0, t0, 0x1
    and t2, t6, t5
    and t1, t6, t4
    srl t2, t2, 24
    sra t1, t1, 8
    or t3, t2, t1
    andi t1, t6, 0xFF00
    sll t2, t1, 8
    andi t1, t6, 0xFF
    or t2, t2, t3
    sll t1, t1, 24
    or t1, t1, t2
    addu a1, t1, a1
    addiu a1, a1, 0x8
L0029E7F0:
    slt t1, t0, a3
    bnel t1, zero, L0029E788
    lw t1, 0x0(a1)
L0029E7FC:
    jr ra
    nop
}
#pragma schedule on

