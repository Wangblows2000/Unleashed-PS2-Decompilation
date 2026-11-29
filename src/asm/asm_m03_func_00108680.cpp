/* ASM FALLBACK: C attempts left one delay-slot instruction swapped */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00108680(void) {
    beqz a0, L00108798
    nop
    beqz a0, L00108694
    nop
    sw zero, 0x0(a0)
L00108694:
    beql a1, zero, L001086A4
    lw a3, 0x0(a2)
    sw zero, 0x0(a1)
    lw a3, 0x0(a2)
L001086A4:
    lui v1, 0x4649
    ori v1, v1, 0x534E
    bne a3, v1, L00108798
    nop
    lw t0, 0x14(a2)
    daddu t5, zero, zero
    lw v1, 0xC(a2)
    addiu t2, zero, -0x4
    lw a3, 0x8(a2)
    addu t0, a2, t0
    lw t3, 0x8(t0)
    addu v1, a2, v1
    daddu a2, v1, zero
    b L00108700
    addiu t4, t0, 0x10
    lw t0, 0x0(t4)
L001086E4:
    addiu t5, t5, 0x1
    and t0, t0, t2
    addiu t4, t4, 0x4
    addu t1, v1, t0
    lw t0, 0x0(t1)
    addu t0, t0, v1
    sw t0, 0x0(t1)
L00108700:
    slt t0, t5, t3
    bnel t0, zero, L001086E4
    lw t0, 0x0(t4)
    lui t0, 0x4C54
    daddu t4, zero, zero
    ori t3, t0, 0x534E
    lui t0, 0x424F
    ori t2, t0, 0x534E
    lui t0, 0x444E
    b L0010878C
    ori t1, t0, 0x454E
    lw t0, 0x0(a2)
L00108730:
    bne t0, t3, L00108750
    nop
    beql a1, zero, L00108780
    lw t0, 0x4(a2)
    lw t0, 0x8(a2)
    addu t0, v1, t0
    b L0010877C
    sw t0, 0x0(a1)
L00108750:
    bne t0, t2, L00108774
    nop
    beqz a0, L00108798
    nop
    lw a1, 0x8(a2)
    addu v1, v1, a1
    sw v1, 0x0(a0)
    b L00108798
    nop
L00108774:
    beq t0, t1, L00108798
    nop
L0010877C:
    lw t0, 0x4(a2)
L00108780:
    addiu t4, t4, 0x1
    addu a2, t0, a2
    addiu a2, a2, 0x8
L0010878C:
    slt t0, t4, a3
    bnel t0, zero, L00108730
    lw t0, 0x0(a2)
L00108798:
    jr ra
    nop
}
#pragma schedule on

