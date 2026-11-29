/* ASM FALLBACK: non-MW style output (redundant null tests, nop before jr); MW C cannot reproduce */
#include "common.h"
#pragma schedule off
extern "C" asm void func_00537AE0(void) {
    lhu v1, 0x4(a0)
    lw t0, 0x1C(a0)
    sll a3, v1, 6
    addu v1, a0, a3
    beqz t0, L537B20
    addiu a2, v1, 0x20
    beqz t0, L537B20
    nop
    lw v1, 0xC(a2)
L537B04:
    addu a1, t0, a3
    sw v1, 0x2C(a1)
    lw v1, 0x20(a2)
    sw v1, 0x40(a1)
    lw t0, 0x1C(t0)
    bnel t0, zero, L537B04
    lw v1, 0xC(a2)
L537B20:
    lw a1, 0x18(a0)
    beqz a1, L537B58
    nop
    beqz a1, L537B58
    nop
    lw v1, 0xC(a2)
L537B38:
    addu a0, a1, a3
    sw v1, 0x2C(a0)
    lw v1, 0x20(a2)
    sw v1, 0x40(a0)
    lw a1, 0x18(a1)
    bnel a1, zero, L537B38
    lw v1, 0xC(a2)
    nop
L537B58:
    jr ra
    nop
}
